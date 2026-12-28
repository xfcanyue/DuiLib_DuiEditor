#include "StdAfx.h"
#include "UIMenuWndWin32.h"

#ifdef DUILIB_WIN32
namespace DuiLib {

CMenuWndWin32::CMenuWndWin32() : CMenuWnd() {}
CMenuWndWin32::~CMenuWndWin32() {}

void CMenuWndWin32::DoCreate(CPaintManagerUI* pMainPaintManager)
{
    Create((m_pOwner == NULL) ? pMainPaintManager->GetPaintWindow()
                              : m_pOwner->GetManager()->GetPaintWindow(),
           NULL, WS_POPUP, WS_EX_TOOLWINDOW | WS_EX_TOPMOST, 0, 0, 0, 0);

    HWND hWndParent = m_hWnd;
    while (::GetParent(hWndParent) != NULL) hWndParent = ::GetParent(hWndParent);
    ::ShowWindow(m_hWnd, SW_SHOW);
    ::SendMessage(hWndParent, WM_NCACTIVATE, uiTrue, 0L);
}

void CMenuWndWin32::Close(UINT nRet)
{
    ASSERT(::IsWindow(m_hWnd));
    if (!::IsWindow(m_hWnd)) return;
    ::PostMessage(m_hWnd, WM_CLOSE, (WPARAM)nRet, 0L);
    isClosing = true;
}

LRESULT CMenuWndWin32::OnCreate(UINT, WPARAM, LPARAM, uiBool& bHandled)
{
    if (m_pOwner != NULL)
    {
        LONG styleValue = ::GetWindowLong(*this, GWL_STYLE);
        styleValue &= ~WS_CAPTION;
        ::SetWindowLong(*this, GWL_STYLE, styleValue | WS_CLIPSIBLINGS | WS_CLIPCHILDREN);
        CDuiRect rcClient;
        ::GetClientRect(*this, &rcClient);
        ::SetWindowPos(*this, NULL, rcClient.left, rcClient.top,
                       rcClient.GetWidth(), rcClient.GetHeight(),
                       SWP_FRAMECHANGED);
    }

    bool bShowShadow = false;
    InitializePaintManager(bShowShadow);
    return 0;
}

LRESULT CMenuWndWin32::OnKillFocus(UINT, WPARAM wParam, LPARAM, uiBool& bHandled)
{
    if (!IsFocusInMenuWindowList((UIWND)wParam))
    {
        CMenuManager::Instance().CloseAll();
    }
    return 0;
}

LRESULT CMenuWndWin32::OnSize(UINT, WPARAM, LPARAM, uiBool& bHandled)
{
    CDuiSize szRoundCorner = GetPaintManager()->GetRoundCorner();
    if (!::IsIconic(*this))
    {
        CDuiRect rcWnd;
        ::GetWindowRect(*this, &rcWnd);
        rcWnd.Offset(-rcWnd.left, -rcWnd.top);
        rcWnd.right++; rcWnd.bottom++;
        HRGN hRgn = ::CreateRoundRectRgn(rcWnd.left, rcWnd.top, rcWnd.right, rcWnd.bottom,
                                         szRoundCorner.cx, szRoundCorner.cy);
        ::SetWindowRgn(*this, hRgn, uiTrue);
        //::DeleteObject(hRgn); //系统已接管，不应删
    }
    bHandled = uiFalse;
    return 0;
}

LRESULT CMenuWndWin32::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    LRESULT lRes = 0;
    uiBool bHandled = uiTrue;
    switch (uMsg)
    {
    case WM_CREATE:     lRes = OnCreate(uMsg, wParam, lParam, bHandled);    break;
    case WM_KILLFOCUS:  lRes = OnKillFocus(uMsg, wParam, lParam, bHandled); break;
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE || wParam == VK_LEFT) Close();
        break;
    case WM_SIZE:       lRes = OnSize(uMsg, wParam, lParam, bHandled);      break;
    case WM_CLOSE:      CloseToOwner();                                     break;
    case WM_RBUTTONDOWN:
    case WM_CONTEXTMENU:
    case WM_RBUTTONUP:
    case WM_RBUTTONDBLCLK:
        return 0L;
    default:
        bHandled = uiFalse;
        break;
    }

    if (GetPaintManager()->MessageHandler(uMsg, wParam, lParam, lRes)) return lRes;
    return DefaultWndProc(uMsg, wParam, lParam);
}

void CMenuWndWin32::ResizeMenu()
{
    CPaintManagerUI* pPM = GetPaintManager();
    CMenuUI* pMenuRoot = dynamic_cast<CMenuUI*>(pPM->GetRoot());
    if (!pMenuRoot) return;

    CDuiRect rcWorkArea;
    SystemParametersInfo(SPI_GETWORKAREA, 0, &rcWorkArea, 0);

    CDuiPoint ptBase = m_BasedPoint;
    HMONITOR hMonitor = MonitorFromPoint(ptBase, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = { sizeof(mi) };
    if (!GetMonitorInfo(hMonitor, &mi)) return;

    CDuiSize szAvailable = rcWorkArea;
    szAvailable = pMenuRoot->EstimateSize(szAvailable);
    CDuiRect rcInset = pMenuRoot->GetInset();
    szAvailable.Inflate(rcInset.left + rcInset.right, rcInset.top + rcInset.bottom);
    pPM->SetInitSize(szAvailable.cx, szAvailable.cy);

    const int nWidth  = pPM->GetInitSize().cx;
    const int nHeight = pPM->GetInitSize().cy;

    if (ptBase.x < mi.rcWork.left)
        ptBase.x = mi.rcWork.left;
    else if (ptBase.x + nWidth > mi.rcWork.right)
        ptBase.x = mi.rcWork.right - nWidth;

    if (ptBase.y + nHeight > mi.rcWork.bottom)
        ptBase.y = mi.rcWork.bottom - nHeight;
    if (ptBase.y < mi.rcWork.top)
        ptBase.y = mi.rcWork.top;

    ::SetWindowPos(m_hWnd, HWND_TOPMOST, ptBase.x, ptBase.y, nWidth, nHeight, SWP_SHOWWINDOW);
    ::MoveWindow(m_hWnd, ptBase.x, ptBase.y, nWidth, nHeight, uiFalse);
}

void CMenuWndWin32::ResizeSubMenu()
{
    CPaintManagerUI* pPM = GetPaintManager();

    CDuiRect rcOwner = m_pOwner->GetPos();
    CDuiRect rc = rcOwner;

    int cxFixed = 0;
    int cyFixed = 0;

    MONITORINFO oMonitor = {};
    oMonitor.cbSize = sizeof(oMonitor);
    ::GetMonitorInfo(::MonitorFromWindow(*this, MONITOR_DEFAULTTOPRIMARY), &oMonitor);
    CDuiRect rcWork = oMonitor.rcWork;

    CDuiSize szAvailable = rcWork;

    for (int it = 0; it < m_pOwner->GetCount(); it++)
    {
        if (m_pOwner->GetItemAt(it)->GetInterface(_T("MenuElement")) != NULL)
        {
            CControlUI* pControl = static_cast<CControlUI*>(m_pOwner->GetItemAt(it));
            CDuiSize sz = pControl->EstimateSize(szAvailable);
            cyFixed += sz.cy;
            if (cxFixed < sz.cx) cxFixed = sz.cx;
        }
    }

    CDuiRect rcWindow;
    m_pOwner->GetManager()->GetWindowRect(&rcWindow);

    rc.top = rcOwner.top;
    rc.bottom = rcOwner.top + cyFixed;
    ::MapWindowRect(m_pOwner->GetManager()->GetPaintWindow(), HWND_DESKTOP, &rc);
    rc.left = rcWindow.right;
    rc.right = rcWindow.right + cxFixed + 2;

    bool bReachBottom = false;
    bool bReachRight  = false;

	CDuiRect rcPreWindow;
	const std::vector<CMenuWnd*>& windows = CMenuManager::Instance().GetWindows();
	for (int i = (int)windows.size() - 1; i >= 0; --i)
	{
		CMenuWnd* pContextMenu = windows[i];
		if (pContextMenu != NULL)
		{
			if (!pContextMenu->GetWindowRect(&rcPreWindow)) continue;

			bReachRight  = rcPreWindow.left >= rcWindow.right;
			bReachBottom = rcPreWindow.top  >= rcWindow.bottom;
			if (pContextMenu->GetHWND() == m_pOwner->GetManager()->GetPaintWindow()
				|| bReachBottom || bReachRight)
				break;
		}
	}

    if (bReachBottom)
    {
        rc.top = rcWindow.top - cyFixed;
        rc.bottom = rcWindow.top;
    }
    if (bReachRight)
    {
        rc.left = rcWindow.left - cxFixed;
        rc.right = rcWindow.left;
    }

    if (rc.bottom > rcWork.bottom)
    {
        int bottom = rc.top;
        rc.top = bottom - cyFixed;
        rc.bottom = bottom;
    }
    if (rc.right > rcWork.right)
    {
        rc.left = rcWindow.left - cxFixed;
        rc.right = rcWindow.left;
    }
    if (rc.top < rcWork.top)
    {
        rc.top = rcOwner.top;
        rc.bottom = rcOwner.top + cyFixed;
    }
    if (rc.left < rcWork.left)
    {
        rc.left = rcWindow.right;
        rc.right = rcWindow.right + cxFixed;
    }

    MoveWindow(m_hWnd, rc.left, rc.top, rc.GetWidth(),
               rc.GetHeight() + m_pLayout->GetInset().top + m_pLayout->GetInset().bottom, uiFalse);
}

} // namespace DuiLib
#endif // DUILIB_WIN32