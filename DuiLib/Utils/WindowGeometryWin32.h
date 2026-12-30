#pragma once

#ifdef DUILIB_WIN32
namespace DuiLib { namespace WindowGeometry {

inline void ApplyWorkArea(MINMAXINFO& limits, const MONITORINFO& monitor, CDuiSize minSize, CDuiSize maxSize)
{
    const RECT& work = monitor.rcWork;
    // ptMaxPosition 相对显示器，而不是虚拟屏或工作区原点。保留副屏左/上任务栏偏移。
    limits.ptMaxPosition.x = work.left - monitor.rcMonitor.left;
    limits.ptMaxPosition.y = work.top - monitor.rcMonitor.top;
    limits.ptMaxSize.x = work.right - work.left;
    limits.ptMaxSize.y = work.bottom - work.top;
    limits.ptMaxTrackSize.x = maxSize.cx > 0 ? maxSize.cx : limits.ptMaxSize.x;
    limits.ptMaxTrackSize.y = maxSize.cy > 0 ? maxSize.cy : limits.ptMaxSize.y;
    limits.ptMinTrackSize.x = minSize.cx < limits.ptMaxTrackSize.x ? minSize.cx : limits.ptMaxTrackSize.x;
    limits.ptMinTrackSize.y = minSize.cy < limits.ptMaxTrackSize.y ? minSize.cy : limits.ptMaxTrackSize.y;
}

inline void UpdateRegion(HWND hwnd, CDuiSize corner)
{
    if (::IsIconic(hwnd)) return;
    // 未启用圆角的普通窗口无需每帧分配区域、触发非客户区重绘。
    const wchar_t* marker = L"DuiLib.WindowGeometry.RoundRegion";
    if (corner.cx <= 0 || corner.cy <= 0 || ::IsZoomed(hwnd)) {
        if (::GetPropW(hwnd, marker) && ::SetWindowRgn(hwnd, NULL, TRUE)) ::RemovePropW(hwnd, marker);
        return;
    }
    RECT rc;
    if (!::GetWindowRect(hwnd, &rc)) return;
    HRGN region = ::CreateRoundRectRgn(0, 0, rc.right - rc.left + 1, rc.bottom - rc.top + 1, corner.cx, corner.cy);
    if (!region) return;
 
	const bool hadMarker = ::GetPropW(hwnd, marker) != NULL;
	if (!hadMarker && !::SetPropW(hwnd, marker, hwnd))
	{
		::DeleteObject(region);
		return;
	}
	if (!::SetWindowRgn(hwnd, region, TRUE))
	{
		::DeleteObject(region);
		if (!hadMarker)
			::RemovePropW(hwnd, marker);
	}
}

} } // namespace DuiLib::WindowGeometry
#endif
