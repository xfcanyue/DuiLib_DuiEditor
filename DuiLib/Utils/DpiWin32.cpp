#include "StdAfx.h"
#include "DpiWin32.h"

#ifdef DUILIB_WIN32

namespace {

typedef HRESULT(WINAPI* LPSetProcessDpiAwareness)(_In_ PROCESS_DPI_AWARENESS value);
typedef HRESULT(WINAPI* LPGetProcessDpiAwareness)(_In_ HANDLE hprocess, _Out_ PROCESS_DPI_AWARENESS* value);
typedef HRESULT(WINAPI* LPGetDpiForMonitor)(_In_ HMONITOR hmonitor, _In_ MONITOR_DPI_TYPE dpiType, _Out_ UINT* dpiX, _Out_ UINT* dpiY);

HMODULE GetShcoreModule()
{
	static HMODULE s_hShcore = ::LoadLibrary(_T("Shcore.dll"));
	return s_hShcore;
}

LPGetDpiForMonitor GetGetDpiForMonitorProc()
{
	static LPGetDpiForMonitor s_fn =
		(LPGetDpiForMonitor)::GetProcAddress(GetShcoreModule(), "GetDpiForMonitor");
	return s_fn;
}

LPGetProcessDpiAwareness GetGetProcessDpiAwarenessProc()
{
	static LPGetProcessDpiAwareness s_fn =
		(LPGetProcessDpiAwareness)::GetProcAddress(GetShcoreModule(), "GetProcessDpiAwareness");
	return s_fn;
}

LPSetProcessDpiAwareness GetSetProcessDpiAwarenessProc()
{
	static LPSetProcessDpiAwareness s_fn =
		(LPSetProcessDpiAwareness)::GetProcAddress(GetShcoreModule(), "SetProcessDpiAwareness");
	return s_fn;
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
	UINT xdpi = 96, ydpi = 96;
	if (IsWindows8OrGreater())
	{
		LPGetDpiForMonitor GetDpiForMonitor = GetGetDpiForMonitorProc();
		if (GetDpiForMonitor != NULL &&
			GetDpiForMonitor(hMonitor, MDT_EFFECTIVE_DPI, &xdpi, &ydpi) == S_OK)
		{
			return xdpi;
		}
	}

	// Win7 或 Shcore 调用失败时的回退
	HDC screen = GetDC(0);
	xdpi = GetDeviceCaps(screen, LOGPIXELSX);
	ReleaseDC(0, screen);
	return xdpi;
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
	if (IsWindows8OrGreater())
	{
		LPGetProcessDpiAwareness GetProcessDpiAwareness = GetGetProcessDpiAwarenessProc();
		if (GetProcessDpiAwareness != NULL)
		{
			PROCESS_DPI_AWARENESS awareness = m_Awareness;
			if (GetProcessDpiAwareness(GetCurrentProcess(), &awareness) == S_OK)
			{
				m_Awareness = awareness;
			}
		}
	}
	else 
	{
		if (m_Awareness == PROCESS_PER_MONITOR_DPI_AWARE) {
			m_Awareness = PROCESS_DPI_UNAWARE;
		}
	}

	UpdateSDAScale();
	return m_Awareness;
}

uiBool CDpiWin32::SetDPIAwareness(PROCESS_DPI_AWARENESS Awareness)
{
	uiBool bRet = uiFalse;
	if (IsWindows8OrGreater())
	{
		LPSetProcessDpiAwareness SetProcessDpiAwareness = GetSetProcessDpiAwarenessProc();
		if (SetProcessDpiAwareness != NULL)
		{
			if (SetProcessDpiAwareness(Awareness) == S_OK)
			{
				m_Awareness = Awareness;
				bRet = uiTrue;
			}
			else
			{
				GetDPIAwareness();
			}
		}
	}
	else
	{
		if (Awareness == PROCESS_PER_MONITOR_DPI_AWARE)
		{
			m_Awareness = PROCESS_SYSTEM_DPI_AWARE;
			bRet = uiFalse;
		}
		else
		{
			m_Awareness = Awareness;
			bRet = uiTrue;
		}
	}

	UpdateSDAScale();
	return bRet;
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

	LPSetProcessDpiAwareness SetProcessDpiAwareness =GetSetProcessDpiAwarenessProc();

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


