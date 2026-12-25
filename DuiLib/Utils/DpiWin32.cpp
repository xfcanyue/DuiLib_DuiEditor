#include "StdAfx.h"
#include "DpiWin32.h"

#ifdef DUILIB_WIN32
namespace DuiLib
{
	//96 DPI = 100% scaling
	//120 DPI = 125% scaling
	//144 DPI = 150% scaling
	//168 DPI = 175% scaling
	//192 DPI = 200% scaling

	typedef HRESULT (WINAPI *LPSetProcessDpiAwareness)(
		_In_ PROCESS_DPI_AWARENESS value
		);

	typedef HRESULT (WINAPI *LPGetProcessDpiAwareness)(
		_In_  HANDLE                hprocess,
		_Out_ PROCESS_DPI_AWARENESS *value
		);


	typedef HRESULT (WINAPI *LPGetDpiForMonitor)(
		_In_  HMONITOR         hmonitor,
		_In_  MONITOR_DPI_TYPE dpiType,
		_Out_ UINT             *dpiX,
		_Out_ UINT             *dpiY
		);


	// Resolve optional Windows 8.1 APIs once. The module stays loaded while its
	// function pointers can be used; older systems simply take the GDI fallback.
	namespace {
		HMODULE LoadSystemShcore() {
			TCHAR path[MAX_PATH];
			const TCHAR suffix[] = _T("\\Shcore.dll");
			const UINT length = ::GetSystemDirectory(path, MAX_PATH);
			if (!length || length >= MAX_PATH || length + _countof(suffix) > MAX_PATH) return NULL;
			::lstrcat(path, suffix);
			return ::LoadLibrary(path);
		}
		struct ShcoreApi {
			HMODULE module;
			LPGetDpiForMonitor getMonitor;
			LPGetProcessDpiAwareness getAwareness;
			LPSetProcessDpiAwareness setAwareness;
			ShcoreApi() : module(LoadSystemShcore()), getMonitor(NULL),
				getAwareness(NULL), setAwareness(NULL) {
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
		ShcoreApi& GetShcoreApi() { static ShcoreApi api; return api; }

		UINT GetSystemDpi() {
			HDC screen = ::GetDC(NULL);
			if (!screen) return 96;
			const int dpi = ::GetDeviceCaps(screen, LOGPIXELSX);
			::ReleaseDC(NULL, screen);
			return dpi > 0 ? static_cast<UINT>(dpi) : 96;
		}
	}

	CDpiWin32::CDpiWin32()
	{
		m_Awareness = PROCESS_PER_MONITOR_DPI_AWARE;
	}

	int CDpiWin32::GetDPIOfMonitor(HMONITOR hMonitor)
	{
		UINT dpix = 0, dpiy = 0;
		LPGetDpiForMonitor getMonitor = GetShcoreApi().getMonitor;
		if (hMonitor && getMonitor && SUCCEEDED(getMonitor(hMonitor, MDT_EFFECTIVE_DPI, &dpix, &dpiy)) && dpix > 0)
			return static_cast<int>(dpix);
		return static_cast<int>(GetSystemDpi());
	}

	int CDpiWin32::GetDPIOfMonitorNearestToPoint(CDuiPoint pt)
	{
		HMONITOR hMonitor;
		hMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
		return GetDPIOfMonitor(hMonitor);
	}

	int CDpiWin32::GetMainMonitorDPI()
	{
		CDuiPoint    pt;
		// Get the DPI for the main monitor
		pt.x = 1;
		pt.y = 1;
		return GetDPIOfMonitorNearestToPoint(pt);
	}

	PROCESS_DPI_AWARENESS CDpiWin32::GetDPIAwareness()
	{
		LPGetProcessDpiAwareness getAwareness = GetShcoreApi().getAwareness;
		PROCESS_DPI_AWARENESS awareness;
		// GetCurrentProcess is a pseudo-handle and must not be closed.
		if (getAwareness && SUCCEEDED(getAwareness(::GetCurrentProcess(), &awareness)))
			m_Awareness = awareness;
		return m_Awareness;
	}

	uiBool CDpiWin32::SetDPIAwareness(PROCESS_DPI_AWARENESS Awareness)
	{
		LPSetProcessDpiAwareness setAwareness = GetShcoreApi().setAwareness;
		if (setAwareness && SUCCEEDED(setAwareness(Awareness))) {
			m_Awareness = Awareness;
			return uiTrue;
		}
		// Preserve the legacy local scaling mode on systems without this API.
		if (!setAwareness) m_Awareness = Awareness;
		return uiFalse;
	}

	UINT DuiLib::CDpiWin32::GetDPI()
	{
		if (m_Awareness == PROCESS_DPI_UNAWARE) {
			return 96;
		}

		if (m_Awareness == PROCESS_SYSTEM_DPI_AWARE) {
			return MulDiv(m_nScaleFactorSDA, 96, 100);
		}

		return MulDiv(m_nScaleFactor, 96, 100);
	}

	UINT CDpiWin32::GetScale()
	{
		if (m_Awareness == PROCESS_DPI_UNAWARE) {
			return 100;
		}
		if (m_Awareness == PROCESS_SYSTEM_DPI_AWARE) {
			return m_nScaleFactorSDA;
		}
		return m_nScaleFactor;
	}

	int  CDpiWin32::ScaleInt(int iValue)
	{
		if (m_Awareness == PROCESS_DPI_UNAWARE) {
			return iValue;
		}
		if (m_Awareness == PROCESS_SYSTEM_DPI_AWARE) {
			return MulDiv(iValue, m_nScaleFactorSDA, 100);
		}
		return MulDiv(iValue, m_nScaleFactor, 100);
	}

	int  CDpiWin32::ScaleIntBack(int iValue) {

		if (m_Awareness == PROCESS_DPI_UNAWARE) {
			return iValue;
		}
		if (m_Awareness == PROCESS_SYSTEM_DPI_AWARE) {
			return MulDiv(iValue,  100, m_nScaleFactorSDA);
		}
		return MulDiv(iValue, 100, m_nScaleFactor);
	}
}
#endif //#ifdef DUILIB_WIN32


