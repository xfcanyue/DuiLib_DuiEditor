#include "StdAfx.h"
#include "UIHorizontalLayout.h"

namespace DuiLib
{
IMPLEMENT_DUICONTROL(CHorizontalLayoutUI)
CHorizontalLayoutUI::CHorizontalLayoutUI() : m_iSepWidth(0), m_bImmMode(false)
{
	
}

LPCTSTR CHorizontalLayoutUI::GetClass() const
{
	return _T("HorizontalLayout");
}

LPVOID CHorizontalLayoutUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_HORIZONTALLAYOUT) == 0 ) return static_cast<CHorizontalLayoutUI*>(this);
	return CContainerUI::GetInterface(pstrName);
}

UINT CHorizontalLayoutUI::GetControlFlags() const
{
	if( IsEnabled() && m_iSepWidth != 0 ) return UIFLAG_SETCURSOR;
	else return 0;
}

CDuiSize CHorizontalLayoutUI::EstimateSize(CDuiSize szAvailable)
{
	if (IsAnimationRunning(ANIMATION_ID_SHOW) || IsAnimationRunning(ANIMATION_ID_HIDE)) {
		return m_szAnimationCurrect;
	}

	if (!IsPaneVisible())
	{
		return m_szAnimationCurrect;
	}

	if (IsAutoCalcWidth() || IsAutoCalcHeight())
	{
		CDuiSize sz;
		const int nCount = GetCount();
		for (int it = 0; it < nCount; it++)
		{
			CDuiSize szControl;
			CControlUI* pControl = GetItemAt(it);
			if (!pControl->IsVisible()) continue;
			szControl = pControl->EstimateSize(szAvailable);
			CDuiRect padding = pControl->GetPadding();
			if (IsAutoCalcWidth())
			{
				sz.Inflate(szControl.cx + padding.left + padding.right, 0);
			}

			if (IsAutoCalcHeight())
			{
				if (sz.cy < szControl.cy + padding.top + padding.bottom)
				{
					sz.cy = szControl.cy + padding.top + padding.bottom;
				}
			}
		}

		CDuiRect rcInset = GetInset();
		if (IsAutoCalcWidth())
		{
			sz.Inflate(rcInset.left + rcInset.right, 0);
			if (nCount > 1) sz.Inflate((nCount - 1) * GetChildPadding(), 0); //注意此处ChildPadding需要经过DPI计算。
		}
		if (IsAutoCalcHeight())
		{
			sz.Inflate(0, rcInset.top + rcInset.bottom);
		}

		return sz;
	}
	return CControlUI::EstimateSize(szAvailable);
}

void CHorizontalLayoutUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	SetPosHorizontalLayout(rc, bNeedInvalidate);
}

void CHorizontalLayoutUI::DoPostPaint(UIRender *pRender, const CDuiRect& rcPaint)
{
	if( IsCaptureState() && !m_bImmMode ) {
		CDuiRect rcSeparator = GetThumbRect(true);
		pRender->DrawColor(rcSeparator, CDuiSize(0,0), 0xAA000000);
	}
}

void CHorizontalLayoutUI::SetSepWidth(int iWidth)
{
	m_iSepWidth = iWidth;
}

int CHorizontalLayoutUI::GetSepWidth() const
{
	return m_iSepWidth;
}

void CHorizontalLayoutUI::SetSepImmMode(bool bImmediately)
{
	if( m_bImmMode == bImmediately ) return;
	if( IsCaptureState() && !m_bImmMode && m_pManager != NULL ) {
		m_pManager->RemovePostPaint(this);
	}

	m_bImmMode = bImmediately;
}

bool CHorizontalLayoutUI::IsSepImmMode() const
{
	return m_bImmMode;
}

void CHorizontalLayoutUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("sepwidth")) == 0 ) SetSepWidth(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("sepimm")) == 0 ) SetSepImmMode(_tcsicmp(pstrValue, _T("true")) == 0);
	else CContainerUI::SetAttribute(pstrName, pstrValue);
}

void CHorizontalLayoutUI::DoEvent(TEventUI& event)
{
	if( m_iSepWidth != 0 ) {
		if( event.Type == UIEVENT_BUTTONDOWN && IsEnabled() )
		{
			CDuiRect rcSeparator = GetThumbRect(false);
			if( rcSeparator.PtInRect(event.ptMouse) ) {
				SetCaptureState(true);
				m_ptLastMouse = event.ptMouse;
				m_rcNewPos = m_rcItem;
				if( !m_bImmMode && m_pManager ) m_pManager->AddPostPaint(this);
				return;
			}
		}
		if( event.Type == UIEVENT_BUTTONUP )
		{
			if( IsCaptureState() ) {
				SetCaptureState(false);
				m_rcItem = m_rcNewPos;
				if( !m_bImmMode && m_pManager ) m_pManager->RemovePostPaint(this);
				NeedParentUpdate();
				return;
			}
		}
		if( event.Type == UIEVENT_MOUSEMOVE )
		{
			if( IsCaptureState() ) {
				LONG cx = event.ptMouse.x - m_ptLastMouse.x;
				m_ptLastMouse = event.ptMouse;
				CDuiRect rc = m_rcNewPos;
				if( m_iSepWidth >= 0 ) {
					if( cx > 0 && event.ptMouse.x < m_rcNewPos.right - m_iSepWidth ) return;
					if( cx < 0 && event.ptMouse.x > m_rcNewPos.right ) return;
					rc.right += cx;
					if( rc.GetWidth() <= GetMinWidth() ) {
						if( m_rcNewPos.GetWidth() <= GetMinWidth() ) return;
						rc.right = rc.left + GetMinWidth();
					}
					if( rc.GetWidth() >= GetMaxWidth() ) {
						if( m_rcNewPos.GetWidth() >= GetMaxWidth() ) return;
						rc.right = rc.left + GetMaxWidth();
					}
				}
				else {
					if( cx > 0 && event.ptMouse.x < m_rcNewPos.left ) return;
					if( cx < 0 && event.ptMouse.x > m_rcNewPos.left - m_iSepWidth ) return;
					rc.left += cx;
					if( rc.GetWidth() <= GetMinWidth() ) {
						if( m_rcNewPos.GetWidth() <= GetMinWidth() ) return;
						rc.left = rc.right - GetMinWidth();
					}
					if( rc.GetWidth() >= GetMaxWidth() ) {
						if( m_rcNewPos.GetWidth() >= GetMaxWidth() ) return;
						rc.left = rc.right - GetMaxWidth();
					}
				}

				CDuiRect rcInvalidate = GetThumbRect(true);
				m_rcNewPos = rc;
				m_cxyFixed.cx = PixelToLogical(m_rcNewPos.GetWidth());

				if( m_bImmMode ) {
					m_rcItem = m_rcNewPos;
					NeedParentUpdate();
				}
				else {
					rcInvalidate.Join(GetThumbRect(true));
					rcInvalidate.Join(GetThumbRect(false));
					if( m_pManager ) m_pManager->Invalidate(rcInvalidate);
				}
				return;
			}
		}
		if( event.Type == UIEVENT_SETCURSOR )
		{
			CDuiRect rcSeparator = GetThumbRect(false);
			if( IsEnabled() && rcSeparator.PtInRect(event.ptMouse) ) 
			{
				GetManager()->SetCursor(DUI_SIZEWE);
				return;
			}
		}
	}
	CContainerUI::DoEvent(event);
}

CDuiRect CHorizontalLayoutUI::GetThumbRect(bool bUseNew) const
{
	if( IsCaptureState() && bUseNew) {
		if( m_iSepWidth >= 0 ) return CDuiRect(m_rcNewPos.right - m_iSepWidth, m_rcNewPos.top, m_rcNewPos.right, m_rcNewPos.bottom);
		else return CDuiRect(m_rcNewPos.left, m_rcNewPos.top, m_rcNewPos.left - m_iSepWidth, m_rcNewPos.bottom);
	}
	else {
		if( m_iSepWidth >= 0 ) return CDuiRect(m_rcItem.right - m_iSepWidth, m_rcItem.top, m_rcItem.right, m_rcItem.bottom);
		else return CDuiRect(m_rcItem.left, m_rcItem.top, m_rcItem.left - m_iSepWidth, m_rcItem.bottom);
	}
}

bool CHorizontalLayoutUI::CalcPos(CControlUI *pChildControl, CDuiRect &rcChild)
{
	return CContainerUI::CalcPos(pChildControl, rcChild);
}
} // namespace DuiLib

