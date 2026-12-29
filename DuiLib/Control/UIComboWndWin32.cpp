#include "StdAfx.h"
#include "UIComboWndWin32.h"


#ifdef DUILIB_WIN32
namespace DuiLib {

/////////////////////////////////////////////////////////////////////////////////////
//
//
CComboWndWin32::CComboWndWin32(CComboUI* pOwner) : CComboWnd(pOwner)
{
}

void CComboWndWin32::Init()
{
	m_iOldSel = m_pOwner->GetCurSel();

	CDPI* pDPI = m_pOwner->GetManager()->GetDPIObj();
	CDuiRect rc;
	if (pDPI->GetScale() == 100) {
		rc = CalcDropRect();
	}
	else {
		// GetPos 和 EstimateSize 已是物理像素，只转换下拉框的逻辑尺寸和边距。
		CDuiSize szDrop = pDPI->LogicalToPixel(m_pOwner->GetDropBoxSize());
		rc = m_pOwner->GetPos();
		rc.top = rc.bottom;
		if (szDrop.cx > 0) rc.right = rc.left + szDrop.cx;
		CDuiSize szAvail(rc.GetWidth(), szDrop.cy);
		int cyFixed = pDPI->LogicalToPixel(4);
		for (int i = 0; i < m_pOwner->GetCount(); ++i) {
			CControlUI* pItem = m_pOwner->GetItemAt(i);
			if (pItem->IsVisible()) cyFixed += pItem->EstimateSize(szAvail).cy;
		}
		rc.bottom = rc.top + MIN(cyFixed, szDrop.cy);
	}

	HWND hOwner = m_pOwner->GetManager()->GetPaintWindow();
	::MapWindowRect(hOwner, HWND_DESKTOP, &rc);

	MONITORINFO oMonitor = { sizeof(oMonitor) };
	if (::GetMonitorInfo(::MonitorFromWindow(hOwner, MONITOR_DEFAULTTONEAREST), &oMonitor) &&
		rc.bottom > oMonitor.rcWork.bottom) {
		rc.Offset(0, -m_pOwner->GetPos().GetHeight() - rc.GetHeight());
	}

	Create(hOwner, NULL, WS_POPUP, WS_EX_TOOLWINDOW, rc.left, rc.top, rc.GetWidth(), rc.GetHeight());
	// HACK: Don't deselect the parent's caption
	HWND hWndParent = m_hWnd;
	while( ::GetParent(hWndParent) != NULL ) hWndParent = ::GetParent(hWndParent);
	::ShowWindow(m_hWnd, SW_SHOW);
	::SendMessage(hWndParent, WM_NCACTIVATE, uiTrue, 0L);
}

void CComboWndWin32::Close(UINT nRet)
{
	if (m_bClosing) return;
	m_bClosing = true;
	CWindowWin32::Close(nRet);
}

void CComboWndWin32::OnFinalMessage(UIWND hWnd)
{
	if (m_pOwner) 
	{
		m_pOwner->SetPushedState(false);
		m_pOwner->Invalidate();
	}
	delete this;
}

#if(_WIN32_WINNT >= 0x0501)
UINT CComboWndWin32::GetClassStyle() const
{
	if(m_pOwner->IsShowShadow()) {
		return CWindowWin32::GetClassStyle();

	}
	else {
		return CWindowWin32::GetClassStyle() | CS_DROPSHADOW;
	}
}
#endif

LRESULT CComboWndWin32::OnCreate(UINT, WPARAM, LPARAM, uiBool& bHandled)
{
	m_pm.SetForceUseSharedRes(true);
	m_pm.Init(m_hWnd, NULL, this);

	// 同步主窗口 DPI scale，否则 popup 窗口字体按 1.0 scale 比主窗口小
	m_pm.GetDPIObj()->SetScale(m_pOwner->GetManager()->GetDPIObj()->GetScale());

	BuildLayout(&m_pm);

	m_pOwner->GetManager()->GetShadow()->CopyShadow(m_pm.GetShadow());
	m_pm.GetShadow()->ShowShadow(m_pOwner->IsShowShadow());
	m_pm.AttachDialog(m_pLayout);
	m_pm.AddNotifier(this);

	bHandled = uiTrue;
	return 0;
}

LRESULT CComboWndWin32::OnClose(UINT, WPARAM, LPARAM, uiBool& bHandled)
{
	DetachLayout();         // 基类：items 归还 owner + SetPos(0)
	m_pOwner->SetFocus();

	bHandled = uiFalse; 
	return 0;
}

LRESULT CComboWndWin32::OnKeyDown(UINT, WPARAM wParam, LPARAM, uiBool& bHandled)
{
	if (ProcessKeyDown(wParam)) {   // 基类：ESC / RETURN / 方向键 / HOME / END / PGUP / PGDN
		bHandled = uiTrue;          // 已处理，短路
		return 0;
	}
	bHandled = uiFalse;
	return 0;
}

LRESULT CComboWndWin32::OnKillFocus(UINT, WPARAM wParam, LPARAM, uiBool& bHandled)
{
	if ((UIWND)wParam != m_hWnd)
		Close();
	bHandled = uiFalse;
	return 0;
}

LRESULT CComboWndWin32::OnMouseWheel(UINT, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	int zDelta = (int)(short)HIWORD(wParam);
	TEventUI event = { 0 };
	event.Type = UIEVENT_SCROLLWHEEL;
	event.wParam = MAKELPARAM(zDelta < 0 ? SB_LINEDOWN : SB_LINEUP, 0);
	event.lParam = lParam;
	event.dwTimestamp = ::GetTickCount();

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

LRESULT CComboWndWin32::OnLButtonDown(UINT, WPARAM, LPARAM, uiBool& bHandled)
{
	CDuiPoint pt;
	::GetCursorPos(&pt);
	::ScreenToClient(m_pm.GetPaintWindow(), &pt);
	m_bHitItem = IsHitItem(pt);
	bHandled = uiFalse;
	return 0;
}

LRESULT CComboWndWin32::OnLButtonUp(UINT, WPARAM, LPARAM, uiBool& bHandled)
{
	CDuiPoint pt;
	::GetCursorPos(&pt);
	::ScreenToClient(m_pm.GetPaintWindow(), &pt);
	if (m_bHitItem && IsHitItem(pt)) {
		::PostMessage(m_hWnd, WM_KILLFOCUS, 0, 0);
	}
	m_bHitItem = false;
	bHandled = uiFalse;
	return 0;
}
} // namespace DuiLib
#endif // #ifdef DUILIB_WIN32


