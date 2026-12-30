#include "StdAfx.h"
#include "DpiWin32.h"

#ifdef DUILIB_WIN32

namespace {

typedef HRESULT(WINAPI* LPSetProcessDpiAwareness)(_In_ PROCESS_DPI_AWARENESS value);
typedef HRESULT(WINAPI* LPGetProcessDpiAwareness)(_In_ HANDLE hprocess, _Out_ PROCESS_DPI_AWARENESS* value);
typedef HRESULT(WINAPI* LPGetDpiForMonitor)(_In_ HMONITOR hmonitor, _In_ MONITOR_DPI_TYPE dpiType, _Out_ UINT* dpiX, _Out_ UINT* dpiY);

// 按系统目录加载可选的 Shcore API，不依赖应用清单报告的系统版本。
HMODULE LoadSystemShcore()
{
	TCHAR path[MAX_PATH];
	const TCHAR suffix[] = _T("\\Shcore.dll");
	const UINT length = ::GetSystemDirectory(path, MAX_PATH);
	if (!length || length >= MAX_PATH || length + _countof(suffix) > MAX_PATH) return NULL;
	::lstrcat(path, suffix);
	return ::LoadLibrary(path);
}

struct ShcoreApi
{
	HMODULE module;
	LPGetDpiForMonitor getMonitor;
	LPGetProcessDpiAwareness getAwareness;
	LPSetProcessDpiAwareness setAwareness;

	ShcoreApi() : module(LoadSystemShcore()), getMonitor(NULL), getAwareness(NULL), setAwareness(NULL)
	{
		if (module) {
			getMonitor = (LPGetDpiForMonitor)::GetProcAddress(module, "GetDpiForMonitor");
			getAwareness = (LPGetProcessDpiAwareness)::GetProcAddress(module, "GetProcessDpiAwareness");
			setAwareness = (LPSetProcessDpiAwareness)::GetProcAddress(module, "SetProcessDpiAwareness");
		}
	}
	~ShcoreApi() { if (module) ::FreeLibrary(module); }
private:
	ShcoreApi(const ShcoreApi&);
	ShcoreApi& operator=(const ShcoreApi&);
};

const ShcoreApi& GetShcoreApi()
{
	static ShcoreApi api;
	return api;
}

} // namespace

namespace DuiLib {

CDpiWin32::CDpiWin32()
	: m_nScaleSDA(0)
	, m_Awareness(PROCESS_PER_MONITOR_DPI_AWARE)
{
	//不主动探测，强制默认为 PROCESS_PER_MONITOR_DPI_AWARE
	//若需要必须在程序入口处（_tWinMain）调用，CDpiWin32::SetPerMonitorV2Awareness();
	//GetDPIAwareness(); 
}

UINT CDpiWin32::GetScale() const
{
	switch (m_Awareness) {
		case PROCESS_DPI_UNAWARE:        return 100;
		case PROCESS_SYSTEM_DPI_AWARE:   return m_nScaleSDA > 0 ? m_nScaleSDA : 100;
		default:                         return m_nScale;
	}
}

int CDpiWin32::GetDPIOfMonitor(HMONITOR hMonitor)
{
	UINT xdpi = 0, ydpi = 0;
	LPGetDpiForMonitor getMonitor = GetShcoreApi().getMonitor;
	if (hMonitor && getMonitor && SUCCEEDED(getMonitor(hMonitor, MDT_EFFECTIVE_DPI, &xdpi, &ydpi)) && xdpi > 0)
		return static_cast<int>(xdpi);

	// Win7 或 Shcore 调用失败时的回退
	HDC screen = ::GetDC(NULL);
	if (!screen) return 96;
	const int dpi = ::GetDeviceCaps(screen, LOGPIXELSX);
	::ReleaseDC(NULL, screen);
	return dpi > 0 ? dpi : 96;
}

static BOOL CALLBACK FindPrimaryProc(HMONITOR hMon, HDC, LPRECT, LPARAM lp)
{
	MONITORINFO mi = { sizeof(mi) };
	if (::GetMonitorInfo(hMon, &mi) && (mi.dwFlags & MONITORINFOF_PRIMARY)) {
		*(HMONITOR*)lp = hMon;
		return FALSE;
	}
	return TRUE;
}

int CDpiWin32::GetMainMonitorDPI()
{
	HMONITOR hPrimary = NULL;
	::EnumDisplayMonitors(NULL, NULL, FindPrimaryProc, (LPARAM)&hPrimary);
	POINT pt = { 0, 0 };
	if (hPrimary == NULL) hPrimary = ::MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
	return GetDPIOfMonitor(hPrimary);
}

PROCESS_DPI_AWARENESS CDpiWin32::GetDPIAwareness()
{
	LPGetProcessDpiAwareness getAwareness = GetShcoreApi().getAwareness;
	if (getAwareness) 
	{
		PROCESS_DPI_AWARENESS awareness = m_Awareness;
		if (SUCCEEDED(getAwareness(::GetCurrentProcess(), &awareness)))
			m_Awareness = awareness;
	}
	else if (m_Awareness == PROCESS_PER_MONITOR_DPI_AWARE) 
	{
		// Win7 等没有 Shcore DPI API 的系统
		m_Awareness = PROCESS_DPI_UNAWARE;
	}

	UpdateSDAScale();
	return m_Awareness;
}

uiBool CDpiWin32::SetDPIAwareness(PROCESS_DPI_AWARENESS Awareness)
{
	LPSetProcessDpiAwareness setAwareness = GetShcoreApi().setAwareness;
	if (!setAwareness) 
	{
		// Win7 等没有 Shcore DPI API：保留旧行为
		if (Awareness == PROCESS_PER_MONITOR_DPI_AWARE) 
		{
			m_Awareness = PROCESS_SYSTEM_DPI_AWARE;
			UpdateSDAScale();
			return uiFalse;
		}

		m_Awareness = Awareness;
		UpdateSDAScale();
		return uiTrue;
	}

	if (FAILED(setAwareness(Awareness))) 
	{
		GetDPIAwareness();
		return uiFalse;
	}

	m_Awareness = Awareness;
	UpdateSDAScale();
	return uiTrue;
}

uiBool CDpiWin32::SetDPIAwarenessContext(DPI_AWARENESS_CONTEXT context)
{
	typedef BOOL (WINAPI *LPSetProcessDpiAwarenessContext)(DPI_AWARENESS_CONTEXT);

	HMODULE hUser32 = ::LoadLibrary(_T("User32.dll"));
	if (hUser32 == NULL) return uiFalse;

	LPSetProcessDpiAwarenessContext SetProcessDpiAwarenessContext =
		(LPSetProcessDpiAwarenessContext)::GetProcAddress(hUser32, "SetProcessDpiAwarenessContext");

	uiBool bRet = uiFalse;
	if (SetProcessDpiAwarenessContext != NULL &&
		SetProcessDpiAwarenessContext(context))
	{
		bRet = uiTrue;
	}

	::FreeLibrary(hUser32);
	return bRet;
}

uiBool CDpiWin32::SetPerMonitorV2Awareness()
{
	if (SetDPIAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2))
		return uiTrue;

	LPSetProcessDpiAwareness SetProcessDpiAwareness = GetShcoreApi().setAwareness;

	uiBool bRet = uiFalse;
	if (SetProcessDpiAwareness != NULL &&
		SetProcessDpiAwareness(PROCESS_PER_MONITOR_DPI_AWARE) == S_OK)
	{
		bRet = uiTrue;
	}

	return bRet;	
}


void CDpiWin32::UpdateSDAScale()
{
	if (m_Awareness == PROCESS_SYSTEM_DPI_AWARE && m_nScaleSDA == 0) 
	{
		int dpi = GetMainMonitorDPI();
		m_nScaleSDA = MulDiv(dpi, 100, 96);
		if (m_nScaleSDA == 0) 
		{
			m_nScaleSDA = 100; 
		}
	}
}

} // namespace DuiLib
#endif //#ifdef DUILIB_WIN32


