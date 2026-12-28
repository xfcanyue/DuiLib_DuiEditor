#include "StdAfx.h"
#include "UIMenuWndSdl.h"

#ifdef DUILIB_SDL
namespace DuiLib {

CMenuWndSdl::CMenuWndSdl() : CMenuWnd() {}
CMenuWndSdl::~CMenuWndSdl() {}

void CMenuWndSdl::DoCreate(CPaintManagerUI* pMainPaintManager)
{
    Create((m_pOwner == NULL) ? pMainPaintManager->GetPaintWindow()
                              : m_pOwner->GetManager()->GetPaintWindow(),
           NULL, WS_POPUP, WS_EX_TOOLWINDOW | WS_EX_TOPMOST, 0, 0, 0, 0);
}

void CMenuWndSdl::Close(UINT nRet)
{
    CWindowSdl::Close(nRet);
    isClosing = true;
}

LRESULT CMenuWndSdl::OnCreate(UINT, WPARAM, LPARAM, uiBool& bHandled)
{
    if (m_pOwner != NULL)
    {
        CDuiRect rcClient;
        GetClientRect(&rcClient);
        SetWindowPos(rcClient.left, rcClient.top,
                     rcClient.GetWidth(), rcClient.GetHeight(),
                     SWP_FRAMECHANGED);
    }

    bool bShowShadow = false;
    InitializePaintManager(bShowShadow);
    ShowAndActivateChildWindow();
    return 0;
}

LRESULT CMenuWndSdl::OnKillFocus(UINT, WPARAM wParam, LPARAM, uiBool& bHandled)
{
    if (!IsFocusInMenuWindowList((UIWND)wParam))
    {
        CMenuManager::Instance().CloseAll();
    }
    return 0;
}

LRESULT CMenuWndSdl::OnKeyDown(UINT, WPARAM wParam, LPARAM, uiBool& bHandled)
{
    if (wParam == VK_ESCAPE || wParam == VK_LEFT) Close();
    bHandled = uiFalse;
    return 0;
}

LRESULT CMenuWndSdl::OnClose(UINT, WPARAM, LPARAM, uiBool& bHandled)
{
    CloseToOwner();
    bHandled = uiFalse;
    return 0;
}

void CMenuWndSdl::ResizeMenu()
{
    CPaintManagerUI* pPM = GetPaintManager();
    CMenuUI* pMenuRoot = dynamic_cast<CMenuUI*>(pPM->GetRoot());
    if (!pMenuRoot) return;

    SDL_Point ptBase = { m_BasedPoint.x, m_BasedPoint.y };
    SDL_DisplayID displayID = SDL_GetDisplayForPoint(&ptBase);
    if (displayID == 0) displayID = SDL_GetPrimaryDisplay();

    SDL_Rect rcWork;
    if (!SDL_GetDisplayUsableBounds(displayID, &rcWork))
        if(!SDL_GetDisplayBounds(displayID, &rcWork))
			SDL_zero(rcWork);

    CDuiSize szAvailable = rcWork;
    szAvailable = pMenuRoot->EstimateSize(szAvailable);
    CDuiRect rcInset = pMenuRoot->GetInset();
    szAvailable.Inflate(rcInset.left + rcInset.right, rcInset.top + rcInset.bottom);
    pPM->SetInitSize(szAvailable.cx, szAvailable.cy);

    int nWidth  = pPM->GetInitSize().cx;
    int nHeight = pPM->GetInitSize().cy;

    int x = m_BasedPoint.x;
    int y = m_BasedPoint.y;

    if (x < rcWork.x)
        x = rcWork.x;
    else if (x + nWidth > rcWork.x + rcWork.w)
        x = rcWork.x + rcWork.w - nWidth;

    if (y + nHeight > rcWork.y + rcWork.h)
        y = rcWork.y + rcWork.h - nHeight;
    if (y < rcWork.y)
        y = rcWork.y;

    SetWindowPos(x, y, nWidth, nHeight, SWP_SHOWWINDOW);
}

void CMenuWndSdl::ResizeSubMenu()
{
	SDL_Window* pParentWnd = m_pOwner->GetManager()->GetPaintWindow();
	if (!pParentWnd) return;

	int parentX, parentY, parentW, parentH;
	SDL_GetWindowPosition(pParentWnd, &parentX, &parentY);
	SDL_GetWindowSize(pParentWnd, &parentW, &parentH);

	CDuiRect rcOwner = m_pOwner->GetPos();
	CDuiRect rcOwnerScreen(
		rcOwner.left + parentX,
		rcOwner.top + parentY,
		rcOwner.right + parentX,
		rcOwner.bottom + parentY);

	SDL_Point ptBase = { rcOwnerScreen.left, rcOwnerScreen.top };
	SDL_DisplayID displayID = SDL_GetDisplayForPoint(&ptBase);
	if (displayID == 0) displayID = SDL_GetPrimaryDisplay();

	SDL_Rect rcWork;
	if (!SDL_GetDisplayUsableBounds(displayID, &rcWork))
		if (!SDL_GetDisplayBounds(displayID, &rcWork))
			SDL_zero(rcWork);

	CDuiSize szAvailable = rcWork;

	int cxFixed = 0, cyFixed = 0;
	for (int it = 0; it < m_pOwner->GetCount(); ++it)
	{
		CControlUI* pControl = static_cast<CControlUI*>(m_pOwner->GetItemAt(it));
		if (pControl->GetInterface(_T("MenuElement")) != nullptr)
		{
			CDuiSize sz = pControl->EstimateSize(szAvailable);
			cyFixed += sz.cy;
			if (cxFixed < sz.cx) cxFixed = sz.cx;
		}
	}

	CDuiRect rcWindow = { parentX, parentY, parentX + parentW, parentY + parentH };

	CDuiRect rc = rcOwnerScreen;
	rc.bottom = rc.top + cyFixed;
	rc.left = rcWindow.right;
	rc.right = rcWindow.right + cxFixed + 2;

	bool bReachBottom = false, bReachRight = false;
	const std::vector<CMenuWnd*>& windows = CMenuManager::Instance().GetWindows();
	for (int i = (int)windows.size() - 1; i >= 0; --i)
	{
		CMenuWnd* pContextMenu = windows[i];
		if (pContextMenu != NULL)
		{
			CDuiRect rcPreWindow;
			if (pContextMenu->GetWindowRect(&rcPreWindow))
			{
				bReachRight = (rcPreWindow.left >= rcWindow.right);
				bReachBottom = (rcPreWindow.top >= rcWindow.bottom);
			}
			if (pContextMenu->GetHWND() == (UIWND)pParentWnd || bReachBottom || bReachRight)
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

	if (rc.bottom > rcWork.y + rcWork.h)
	{
		int bottom = rc.top;
		rc.top = bottom - cyFixed;
		rc.bottom = bottom;
	}
	if (rc.right > rcWork.x + rcWork.w)
	{
		rc.left = rcWindow.left - cxFixed;
		rc.right = rcWindow.left;
	}
	if (rc.top < rcWork.y)
	{
		rc.top = rcOwnerScreen.top;
		rc.bottom = rcOwnerScreen.top + cyFixed;
	}
	if (rc.left < rcWork.x)
	{
		rc.left = rcWindow.right;
		rc.right = rcWindow.right + cxFixed;
	}

	int finalHeight = rc.GetHeight()
		+ m_pLayout->GetInset().top + m_pLayout->GetInset().bottom;
	SDL_SetWindowPosition(m_hWnd, rc.left, rc.top);
	SDL_SetWindowSize(m_hWnd, rc.GetWidth(), finalHeight);
}

} // namespace DuiLib
#endif // DUILIB_SDL