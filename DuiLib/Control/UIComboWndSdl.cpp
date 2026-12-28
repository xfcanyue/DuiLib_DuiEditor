#include "StdAfx.h"
#include "UIComboWndSdl.h"

#ifdef DUILIB_SDL
namespace DuiLib {

/////////////////////////////////////////////////////////////////////////////////////
//
//
CComboWndSdl::CComboWndSdl(CComboUI* pOwner) : CComboWnd(pOwner)
{

}

void CComboWndSdl::Init()
{
	m_iOldSel = m_pOwner->GetCurSel();

	CDuiRect rc = CalcDropRect();
	
	SDL_Window* pParentWnd = m_pOwner->GetManager()->GetPaintWindow();
	UIWND pWindow = Create(pParentWnd, NULL, UI_WNDSTYLE_CHILD, 0, rc.left, rc.top, rc.GetWidth(), rc.GetHeight());
	if (!pWindow) return;
}

void CComboWndSdl::Close(UINT nRet)
{ 
	if (m_bClosing) return;
	m_bClosing = true;
	CWindowSdl::Close(nRet); 
}

void CComboWndSdl::OnFinalMessage(UIWND hWnd)
{
	if (m_pOwner) 
	{
		m_pOwner->SetPushedState(false);
		m_pOwner->Invalidate();
	}
	delete this;
}

LRESULT CComboWndSdl::OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	m_pm.SetForceUseSharedRes(true);
	m_pm.Init(m_hWnd, NULL, this);

	// 同步主窗口 DPI scale，否则 popup 窗口字体按 1.0 scale 比主窗口小
	m_pm.GetDPIObj()->SetScale(m_pOwner->GetManager()->GetDPIObj()->GetScale());

	BuildLayout(&m_pm);

	CShadowUI* pShadow = m_pOwner->GetManager()->GetShadow();
	pShadow->CopyShadow(m_pm.GetShadow());
	m_pm.GetShadow()->ShowShadow(m_pOwner->IsShowShadow());
	m_pm.AttachDialog(m_pLayout);
	m_pm.AddNotifier(this);

	ShowAndActivateChildWindow();
	return 0;
}

LRESULT CComboWndSdl::OnClose(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	DetachLayout();
	m_pOwner->SetFocus();
	bHandled = uiFalse;
	return 0;
}

LRESULT CComboWndSdl::OnKeyDown(UINT, WPARAM wParam, LPARAM, uiBool& bHandled)
{
	if (ProcessKeyDown(wParam)) { bHandled = uiTrue; return 0; }
	bHandled = uiFalse;
	return 0;
}

LRESULT CComboWndSdl::OnLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	CDuiPoint pt(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
	m_bHitItem = IsHitItem(pt);
	bHandled = uiFalse;
	return 0;
}

LRESULT CComboWndSdl::OnLButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	CDuiPoint pt(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
	if (m_bHitItem && IsHitItem(pt))
	{
		Close();
	}
	m_bHitItem = false;
	return 0;
}

LRESULT CComboWndSdl::OnKillFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	if ((UIWND)wParam != m_hWnd)
		Close();
	bHandled = uiFalse;
	return 0;
}

LRESULT CComboWndSdl::OnMouseWheel(UINT, WPARAM wParam, LPARAM, uiBool& bHandled)
{
	int zDelta = (int)(short)HIWORD(wParam);
	TEventUI event = { 0 };
	event.Type = UIEVENT_SCROLLWHEEL;
	event.wParam = MAKELPARAM(zDelta < 0 ? SB_LINEDOWN : SB_LINEUP, 0);
	event.dwTimestamp = SDL_GetTicks();

	if (m_pOwner->GetListInfo()->IsScrollSelect()) {
		m_pOwner->DoEvent(event);
		EnsureVisible(m_pOwner->GetCurSel());
	}
	else {
		m_pLayout->DoEvent(event);
	}
	bHandled = uiTrue;
	return 0;
}
} // namespace DuiLib
#endif //#ifdef DUILIB_WIN32

