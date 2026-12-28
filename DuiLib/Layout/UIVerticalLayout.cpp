#include "StdAfx.h"
#include "UIVerticalLayout.h"

namespace DuiLib
{
IMPLEMENT_DUICONTROL(CVerticalLayoutUI)
CVerticalLayoutUI::CVerticalLayoutUI() : m_iSepHeight(0), m_bImmMode(false)
{
	
}

LPCTSTR CVerticalLayoutUI::GetClass() const
{
	return _T("VerticalLayout");
}

LPVOID CVerticalLayoutUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_VERTICALLAYOUT) == 0 ) return static_cast<CVerticalLayoutUI*>(this);
	return CContainerUI::GetInterface(pstrName);
}

UINT CVerticalLayoutUI::GetControlFlags() const
{
	if( IsEnabled() && m_iSepHeight != 0 ) return UIFLAG_SETCURSOR;
	else return 0;
}

CDuiSize CVerticalLayoutUI::EstimateSize(CDuiSize szAvailable)
{
	if(IsAnimationRunning(ANIMATION_ID_SHOW) || IsAnimationRunning(ANIMATION_ID_HIDE)) {
		return m_szAnimationCurrect;
	}

	if(!IsPaneVisible())
	{
		return m_szAnimationCurrect;
	}

	if(IsAutoCalcWidth() || IsAutoCalcHeight())
	{
		CDuiSize sz;
		const int nCount = GetCount();
		for (int it=0; it<nCount; it++)
		{
			CDuiSize szControl;
			CControlUI *pControl = GetItemAt(it);
			if(!pControl->IsVisible()) continue;
			szControl = pControl->EstimateSize(szAvailable);
			CDuiRect padding = pControl->GetPadding();
			if(IsAutoCalcWidth())
			{
				if(sz.cx < szControl.cx + padding.left + padding.right)
					sz.cx = szControl.cx + padding.left + padding.right;
			}

			if(IsAutoCalcHeight())
			{	
				sz.Inflate(0, szControl.cy + padding.top + padding.bottom);
			}
		}

		CDuiRect rcInset = GetInset();
		if(IsAutoCalcWidth())
		{
			sz.Inflate(rcInset.left + rcInset.right, 0);
		}
		if(IsAutoCalcHeight())
		{
			sz.Inflate(0, rcInset.top + rcInset.bottom);
			if(nCount > 1) sz.Inflate(0, (nCount - 1) * GetChildPadding()); //注意此处ChildPadding需要经过DPI计算。
		}

		return sz;
	}
	return CControlUI::EstimateSize(szAvailable);
}

void CVerticalLayoutUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	SetPosVerticalLayout(rc, bNeedInvalidate);
}

void CVerticalLayoutUI::DoPostPaint(UIRender *pRender, const CDuiRect& rcPaint)
{
	if( IsCaptureState() && !m_bImmMode ) {
		CDuiRect rcSeparator = GetThumbRect(true);
		pRender->DrawColor(rcSeparator, CDuiSize(0,0), 0xAA000000);
	}
}

void CVerticalLayoutUI::SetSepHeight(int iHeight)
{
	m_iSepHeight = iHeight;
}

int CVerticalLayoutUI::GetSepHeight() const
{
	return m_iSepHeight;
}

void CVerticalLayoutUI::SetSepImmMode(bool bImmediately)
{
	if( m_bImmMode == bImmediately ) return;
	if( IsCaptureState() && !m_bImmMode && m_pManager != NULL ) {
		m_pManager->RemovePostPaint(this);
	}

	m_bImmMode = bImmediately;
}

bool CVerticalLayoutUI::IsSepImmMode() const
{
	return m_bImmMode;
}

void CVerticalLayoutUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("sepheight")) == 0 ) SetSepHeight(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("sepimm")) == 0 ) SetSepImmMode(_tcsicmp(pstrValue, _T("true")) == 0);
	else CContainerUI::SetAttribute(pstrName, pstrValue);
}

void CVerticalLayoutUI::DoEvent(TEventUI& event)
{
	if( m_iSepHeight != 0 ) {
		if( event.Type == UIEVENT_BUTTONDOWN && IsEnabled() )
		{
			CDuiRect rcSeparator = GetThumbRect(false);
			if( rcSeparator.PtInRect(event.ptMouse) ) 
			{
				SetCaptureState(true);
				m_ptLastMouse = event.ptMouse;
				m_rcNewPos = m_rcItem;
				if( !m_bImmMode && m_pManager ) m_pManager->AddPostPaint(this);
				return;
			}
		}
		if( event.Type == UIEVENT_BUTTONUP )
		{
			if( IsCaptureState() ) 
			{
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
				LONG cy = event.ptMouse.y - m_ptLastMouse.y;
				m_ptLastMouse = event.ptMouse;
				CDuiRect rc = m_rcNewPos;
				if( m_iSepHeight >= 0 ) {
					if( cy > 0 && event.ptMouse.y < m_rcNewPos.bottom + m_iSepHeight ) return;
					if( cy < 0 && event.ptMouse.y > m_rcNewPos.bottom ) return;
					rc.Inflate(0, 0, 0, cy);
					if( rc.GetHeight() <= GetMinHeight() ) {
						if( m_rcNewPos.GetHeight() <= GetMinHeight() ) return;
						rc.bottom = rc.top + GetMinHeight();
					}
					if( rc.GetHeight() >= GetMaxHeight() ) {
						if( m_rcNewPos.GetHeight() >= GetMaxHeight() ) return;
						rc.bottom = rc.top + GetMaxHeight();
					}
				}
				else {
					if( cy > 0 && event.ptMouse.y < m_rcNewPos.top ) return;
					if( cy < 0 && event.ptMouse.y > m_rcNewPos.top + m_iSepHeight ) return;
					rc.top += cy;
					if( rc.GetHeight() <= GetMinHeight() ) {
						if( m_rcNewPos.GetHeight() <= GetMinHeight() ) return;
						rc.top = rc.bottom - GetMinHeight();
					}
					if( rc.GetHeight() >= GetMaxHeight() ) {
						if( m_rcNewPos.GetHeight() >= GetMaxHeight() ) return;
						rc.top = rc.bottom - GetMaxHeight();
					}
				}

				CDuiRect rcInvalidate = GetThumbRect(true);
				m_rcNewPos = rc;
				m_cxyFixed.cy = PixelToLogical(m_rcNewPos.GetHeight());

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
				GetManager()->SetCursor(DUI_SIZENS);
				return;
			}
		}
	}
	CContainerUI::DoEvent(event);
}

CDuiRect CVerticalLayoutUI::GetThumbRect(bool bUseNew) const
{
	if( IsCaptureState() && bUseNew) {
		if( m_iSepHeight >= 0 ) 
			return CDuiRect(m_rcNewPos.left, MAX(m_rcNewPos.bottom - m_iSepHeight, m_rcNewPos.top), 
			m_rcNewPos.right, m_rcNewPos.bottom);
		else 
			return CDuiRect(m_rcNewPos.left, m_rcNewPos.top, m_rcNewPos.right, 
			MIN(m_rcNewPos.top - m_iSepHeight, m_rcNewPos.bottom));
	}
	else {
		if( m_iSepHeight >= 0 ) 
			return CDuiRect(m_rcItem.left, MAX(m_rcItem.bottom - m_iSepHeight, m_rcItem.top), m_rcItem.right, 
			m_rcItem.bottom);
		else 
			return CDuiRect(m_rcItem.left, m_rcItem.top, m_rcItem.right, 
			MIN(m_rcItem.top - m_iSepHeight, m_rcItem.bottom));

	}
}

bool CVerticalLayoutUI::CalcPos(CControlUI *pChildControl, CDuiRect &rcChild) //子控件调用这个，计算子空间的rect
{
	return CContainerUI::CalcPos(pChildControl, rcChild);
}
} // namespace DuiLib

