#include "StdAfx.h"
#include "UIScrollBar.h"

namespace DuiLib
{
IMPLEMENT_DUICONTROL(CScrollBarUI)

CScrollBarUI::CScrollBarUI() : m_bHorizontal(false), m_nRange(100), m_nScrollPos(0), m_nLineSize(8), 
	m_pOwner(NULL), m_nLastScrollPos(0), m_nLastScrollOffset(0), m_nScrollRepeatDelay(0), m_uButton1State(0), \
	m_uButton2State(0), m_uThumbState(0), m_bShowButton1(true), m_bShowButton2(true)
{
	m_cxyFixed.cx = DEFAULT_SCROLLBAR_SIZE;
}

LPCTSTR CScrollBarUI::GetClass() const
{
	if (m_bHorizontal) 
		return _T("HScrollBar");
	else 
		return _T("VScrollBar");
	return _T("ScrollBar");
}

LPVOID CScrollBarUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_SCROLLBAR) == 0 ) return static_cast<CScrollBarUI*>(this);
	return CControlUI::GetInterface(pstrName);
}

CContainerUI* CScrollBarUI::GetOwner() const
{
	return m_pOwner;
}

void CScrollBarUI::SetOwner(CContainerUI* pOwner)
{
	m_pOwner = pOwner;
}

void CScrollBarUI::SetVisible(bool bVisible)
{
	if( m_bVisible == bVisible ) return;

	bool v = IsVisible();
	m_bVisible = bVisible;

	if( IsFocused() ) SetFocusState(false);

}

void CScrollBarUI::SetEnabled(bool bEnable)
{
	CControlUI::SetEnabled(bEnable);
	if( !IsEnabled() ) {
		m_uButton1State = 0;
		m_uButton2State = 0;
		m_uThumbState = 0;
	}
}

void CScrollBarUI::SetFocus()
{
	if( m_pOwner != NULL ) m_pOwner->SetFocus();
	else CControlUI::SetFocus();
}

bool CScrollBarUI::IsHorizontal()
{
	return m_bHorizontal;
}

void CScrollBarUI::SetHorizontal(bool bHorizontal)
{
	if( m_bHorizontal == bHorizontal ) return;

	m_bHorizontal = bHorizontal;
	if( m_bHorizontal ) {
		if( m_cxyFixed.cy == 0 ) {
			m_cxyFixed.cx = 0;
			m_cxyFixed.cy = DEFAULT_SCROLLBAR_SIZE;
		}
	}
	else {
		if( m_cxyFixed.cx == 0 ) {
			m_cxyFixed.cx = DEFAULT_SCROLLBAR_SIZE;
			m_cxyFixed.cy = 0;
		}
	}

	if( m_pOwner != NULL ) m_pOwner->NeedUpdate(); else NeedParentUpdate();
}

int CScrollBarUI::GetScrollRange() const
{
	return m_nRange;
}

void CScrollBarUI::SetScrollRange(int nRange)
{
	if( m_nRange == nRange ) return;

	m_nRange = nRange;
	if( m_nRange < 0 ) m_nRange = 0;
	if( m_nScrollPos > m_nRange ) m_nScrollPos = m_nRange;
	SetPos(m_rcItem);
}

int CScrollBarUI::GetScrollPos() const
{
	return m_nScrollPos;
}

void CScrollBarUI::SetScrollPos(int nPos)
{
	if( m_nScrollPos == nPos ) return;

	m_nScrollPos = nPos;
	if( m_nScrollPos < 0 ) m_nScrollPos = 0;
	if( m_nScrollPos > m_nRange ) m_nScrollPos = m_nRange;
	SetPos(m_rcItem);
}

int CScrollBarUI::GetLineSize() const
{
	return m_nLineSize;
}

void CScrollBarUI::SetLineSize(int nSize)
{
	m_nLineSize = nSize;
}

bool CScrollBarUI::GetShowButton1()
{
	return m_bShowButton1;
}

void CScrollBarUI::SetShowButton1(bool bShow)
{
	m_bShowButton1 = bShow;
	SetPos(m_rcItem);
}

CDuiString CScrollBarUI::GetButton1NormalImage()
{
	return m_pButton1NormalImage != NULL ? m_pButton1NormalImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetButton1NormalImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pButton1NormalImage, pStrImage);
}

CDuiString CScrollBarUI::GetButton1HotImage()
{
	return m_pButton1HotImage != NULL ? m_pButton1HotImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetButton1HotImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pButton1HotImage, pStrImage);
}

CDuiString CScrollBarUI::GetButton1PushedImage()
{
	return m_pButton1PushedImage != NULL ? m_pButton1PushedImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetButton1PushedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pButton1PushedImage, pStrImage);
}

CDuiString CScrollBarUI::GetButton1DisabledImage()
{
	return m_pButton1DisabledImage != NULL ? m_pButton1DisabledImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetButton1DisabledImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pButton1DisabledImage, pStrImage);
}

bool CScrollBarUI::GetShowButton2()
{
	return m_bShowButton2;
}

void CScrollBarUI::SetShowButton2(bool bShow)
{
	m_bShowButton2 = bShow;
	SetPos(m_rcItem);
}

CDuiString CScrollBarUI::GetButton2NormalImage()
{
	return m_pButton2NormalImage != NULL ? m_pButton2NormalImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetButton2NormalImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pButton2NormalImage, pStrImage);
}

CDuiString CScrollBarUI::GetButton2HotImage()
{
	return m_pButton2HotImage != NULL ? m_pButton2HotImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetButton2HotImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pButton2HotImage, pStrImage);
}

CDuiString CScrollBarUI::GetButton2PushedImage()
{
	return m_pButton2PushedImage != NULL ? m_pButton2PushedImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetButton2PushedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pButton2PushedImage, pStrImage);
}

CDuiString CScrollBarUI::GetButton2DisabledImage()
{
	return m_pButton2DisabledImage != NULL ? m_pButton2DisabledImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetButton2DisabledImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pButton2DisabledImage, pStrImage);
}

CDuiString CScrollBarUI::GetThumbNormalImage()
{
	return m_pThumbNormalImage != NULL ? m_pThumbNormalImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetThumbNormalImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pThumbNormalImage, pStrImage);
}

CDuiString CScrollBarUI::GetThumbHotImage()
{
	return m_pThumbHotImage != NULL ? m_pThumbHotImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetThumbHotImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pThumbHotImage, pStrImage);
}

CDuiString CScrollBarUI::GetThumbPushedImage()
{
	return m_pThumbPushedImage != NULL ? m_pThumbPushedImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetThumbPushedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pThumbPushedImage, pStrImage);
}

CDuiString CScrollBarUI::GetThumbDisabledImage()
{
	return m_pThumbDisabledImage != NULL ? m_pThumbDisabledImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetThumbDisabledImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pThumbDisabledImage, pStrImage);
}

CDuiString CScrollBarUI::GetRailNormalImage()
{
	return m_pRailNormalImage != NULL ? m_pRailNormalImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetRailNormalImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pRailNormalImage, pStrImage);
}

CDuiString CScrollBarUI::GetRailHotImage()
{
	return m_pRailHotImage != NULL ? m_pRailHotImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetRailHotImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pRailHotImage, pStrImage);
}

CDuiString CScrollBarUI::GetRailPushedImage()
{
	return m_pRailPushedImage != NULL ? m_pRailPushedImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetRailPushedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pRailPushedImage, pStrImage);
}

CDuiString CScrollBarUI::GetRailDisabledImage()
{
	return m_pRailDisabledImage != NULL ? m_pRailDisabledImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetRailDisabledImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pRailDisabledImage, pStrImage);
}

CDuiString CScrollBarUI::GetBkNormalImage()
{
	return m_pBkNormalImage != NULL ? m_pBkNormalImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetBkNormalImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pBkNormalImage, pStrImage);
}

CDuiString CScrollBarUI::GetBkHotImage()
{
	return m_pBkHotImage != NULL ? m_pBkHotImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetBkHotImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pBkHotImage, pStrImage);
}

CDuiString CScrollBarUI::GetBkPushedImage()
{
	return m_pBkPushedImage != NULL ? m_pBkPushedImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetBkPushedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pBkPushedImage, pStrImage);
}

CDuiString CScrollBarUI::GetBkDisabledImage()
{
	return m_pBkDisabledImage != NULL ? m_pBkDisabledImage->GetAttrString() : CDuiString();
}

void CScrollBarUI::SetBkDisabledImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pBkDisabledImage, pStrImage);
}

void CScrollBarUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	CControlUI::SetPos(rc, bNeedInvalidate);
	CDuiSize m_cxyFixed = LogicalToPixel(CScrollBarUI::m_cxyFixed);
	rc = m_rcItem;
	if( m_bHorizontal ) {
		int cx = rc.GetWidth();
		if( m_bShowButton1 ) cx -= m_cxyFixed.cy;
		if( m_bShowButton2 ) cx -= m_cxyFixed.cy;
		if( cx > m_cxyFixed.cy ) {
			if( m_bShowButton1 ) {
				m_rcButton1.SetRect(rc.left, rc.top,
					rc.left + m_cxyFixed.cy, rc.top + m_cxyFixed.cy);
			}
			else {
				m_rcButton1.SetRect(rc.left, rc.top, rc.left, rc.top);
			}

			if( m_bShowButton2 ) {
				m_rcButton2.SetRect(rc.right - m_cxyFixed.cy, rc.top,
					rc.right, rc.top + m_cxyFixed.cy);
			}
			else {
				m_rcButton2.SetRect(rc.right, rc.top, rc.right, rc.top);
			}

			m_rcThumb.SetRect(rc.left, rc.top, rc.left, rc.top + m_cxyFixed.cy);
			if( m_nRange > 0 ) {
				int cxThumb = cx * rc.GetWidth() / (m_nRange + rc.GetWidth());
				if( cxThumb < m_cxyFixed.cy ) cxThumb = m_cxyFixed.cy;

				int left = m_nScrollPos * (cx - cxThumb) / m_nRange + m_rcButton1.right;
				m_rcThumb.left = left;
				m_rcThumb.right = left + cxThumb;
				if( m_rcThumb.right > m_rcButton2.left ) {
					m_rcThumb.left = m_rcButton2.left - cxThumb;
					m_rcThumb.right = m_rcButton2.left;
				}
			}
			else {
				m_rcThumb.left = m_rcButton1.right;
				m_rcThumb.right = m_rcButton2.left;
			}
		}
		else {
			int cxButton = rc.GetWidth() / 2;
			if( cxButton > m_cxyFixed.cy ) cxButton = m_cxyFixed.cy;
			if( m_bShowButton1 ) {
				m_rcButton1.SetRect(rc.left, rc.top,
					rc.left + cxButton, rc.top + m_cxyFixed.cy);
			}
			else {
				m_rcButton1.SetRect(rc.left, rc.top, rc.left, rc.top);
			}

			if( m_bShowButton2 ) {
				m_rcButton2.SetRect(rc.right - cxButton, rc.top,
					rc.right, rc.top + m_cxyFixed.cy);
			}
			else {
				m_rcButton2.SetRect(rc.right, rc.top, rc.right, rc.top);
			}

			m_rcThumb.Empty();
		}
	}
	else {
		int cy = rc.GetHeight();
		if( m_bShowButton1 ) cy -= m_cxyFixed.cx;
		if( m_bShowButton2 ) cy -= m_cxyFixed.cx;
		if( cy > m_cxyFixed.cx ) {
			if( m_bShowButton1 ) {
				m_rcButton1.SetRect(rc.left, rc.top,
					rc.left + m_cxyFixed.cx, rc.top + m_cxyFixed.cx);
			}
			else {
				m_rcButton1.SetRect(rc.left, rc.top, rc.left, rc.top);
			}

			if( m_bShowButton2 ) {
				m_rcButton2.SetRect(rc.left, rc.bottom - m_cxyFixed.cx,
					rc.left + m_cxyFixed.cx, rc.bottom);
			}
			else {
				m_rcButton2.SetRect(rc.left, rc.bottom, rc.left, rc.bottom);
			}

			m_rcThumb.SetRect(rc.left, rc.top, rc.left + m_cxyFixed.cx, rc.top);
			if( m_nRange > 0 ) {
				int cyThumb = cy * rc.GetHeight() / (m_nRange + rc.GetHeight());
				if( cyThumb < m_cxyFixed.cx ) cyThumb = m_cxyFixed.cx;

				int top = m_nScrollPos * (cy - cyThumb) / m_nRange + m_rcButton1.bottom;
				m_rcThumb.top = top;
				m_rcThumb.bottom = top + cyThumb;
				if( m_rcThumb.bottom > m_rcButton2.top ) {
					m_rcThumb.top = m_rcButton2.top - cyThumb;
					m_rcThumb.bottom = m_rcButton2.top;
				}
			}
			else {
				m_rcThumb.top = m_rcButton1.bottom;
				m_rcThumb.bottom = m_rcButton2.top;
			}
		}
		else {
			int cyButton = rc.GetHeight() / 2;
			if( cyButton > m_cxyFixed.cx ) cyButton = m_cxyFixed.cx;
			if( m_bShowButton1 ) {
				m_rcButton1.SetRect(rc.left, rc.top,
					rc.left + m_cxyFixed.cx, rc.top + cyButton);
			}
			else {
				m_rcButton1.SetRect(rc.left, rc.top, rc.left, rc.top);
			}

			if( m_bShowButton2 ) {
				m_rcButton2.SetRect(rc.left, rc.bottom - cyButton,
					rc.left + m_cxyFixed.cx, rc.bottom);
			}
			else {
				m_rcButton2.SetRect(rc.left, rc.bottom, rc.left, rc.bottom);
			}

			m_rcThumb.Empty();
		}
	}
}

void CScrollBarUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pOwner != NULL ) m_pOwner->DoEvent(event);
		else CControlUI::DoEvent(event);
		return;
	}

	if( event.Type == UIEVENT_SETFOCUS ) 
	{
		return;
	}
	if( event.Type == UIEVENT_KILLFOCUS ) 
	{
		return;
	}
	if( event.Type == UIEVENT_BUTTONDOWN || event.Type == UIEVENT_DBLCLICK )
	{
		if( !IsEnabled() ) return;

		m_nLastScrollOffset = 0;
		m_nScrollRepeatDelay = 0;
		m_pManager->SetTimer(this, DEFAULT_TIMERID, 50U);

		if( m_rcButton1.PtInRect(event.ptMouse) ) {
			m_uButton1State |= UISTATE_PUSHED;
			if( !m_bHorizontal ) {
				if( m_pOwner != NULL ) m_pOwner->LineUp(); 
				else SetScrollPos(m_nScrollPos - m_nLineSize);
			}
			else {
				if( m_pOwner != NULL ) m_pOwner->LineLeft(); 
				else SetScrollPos(m_nScrollPos - m_nLineSize);
			}
		}
		else if( m_rcButton2.PtInRect(event.ptMouse) ) {
			m_uButton2State |= UISTATE_PUSHED;
			if( !m_bHorizontal ) {
				if( m_pOwner != NULL ) m_pOwner->LineDown(); 
				else SetScrollPos(m_nScrollPos + m_nLineSize);
			}
			else {
				if( m_pOwner != NULL ) m_pOwner->LineRight(); 
				else SetScrollPos(m_nScrollPos + m_nLineSize);
			}
		}
		else if( m_rcThumb.PtInRect(event.ptMouse) ) {
			m_uThumbState |= UISTATE_CAPTURED | UISTATE_PUSHED;
			m_ptLastMouse = event.ptMouse;
			m_nLastScrollPos = m_nScrollPos;
		}
		else {
			if( !m_bHorizontal ) {
				if( event.ptMouse.y < m_rcThumb.top ) {
					if( m_pOwner != NULL ) m_pOwner->PageUp(); 
					else SetScrollPos(m_nScrollPos + m_rcItem.top - m_rcItem.bottom);
				}
				else if ( event.ptMouse.y > m_rcThumb.bottom ){
					if( m_pOwner != NULL ) m_pOwner->PageDown(); 
					else SetScrollPos(m_nScrollPos - m_rcItem.top + m_rcItem.bottom);                    
				}
			}
			else {
				if( event.ptMouse.x < m_rcThumb.left ) {
					if( m_pOwner != NULL ) m_pOwner->PageLeft(); 
					else SetScrollPos(m_nScrollPos + m_rcItem.left - m_rcItem.right);
				}
				else if ( event.ptMouse.x > m_rcThumb.right ){
					if( m_pOwner != NULL ) m_pOwner->PageRight(); 
					else SetScrollPos(m_nScrollPos - m_rcItem.left + m_rcItem.right);                    
				}
			}
		}
		if( m_pManager != NULL) m_pManager->SendNotify(this, DUI_MSGTYPE_SCROLL);
		return;
	}
	if( event.Type == UIEVENT_BUTTONUP )
	{
		m_nScrollRepeatDelay = 0;
		m_nLastScrollOffset = 0;
		m_pManager->KillTimer(this, DEFAULT_TIMERID);

		if( (m_uThumbState & UISTATE_CAPTURED) != 0 ) {
			m_uThumbState &= ~( UISTATE_CAPTURED | UISTATE_PUSHED );
			Invalidate();
		}
		else if( (m_uButton1State & UISTATE_PUSHED) != 0 ) {
			m_uButton1State &= ~UISTATE_PUSHED;
			Invalidate();
		}
		else if( (m_uButton2State & UISTATE_PUSHED) != 0 ) {
			m_uButton2State &= ~UISTATE_PUSHED;
			Invalidate();
		}
		return;
	}
	if( event.Type == UIEVENT_MOUSEMOVE )
	{
		if( (m_uThumbState & UISTATE_CAPTURED) != 0 ) {
			if( !m_bHorizontal ) {
				int vRange = m_rcItem.GetHeight() - m_rcThumb.GetHeight() - 2 * m_cxyFixed.cx;
				if (vRange != 0) m_nLastScrollOffset = (event.ptMouse.y - m_ptLastMouse.y) * m_nRange / abs(vRange);
			}
			else {
				int hRange = m_rcItem.GetWidth() - m_rcThumb.GetWidth() - 2 * m_cxyFixed.cy;
				if (hRange != 0) m_nLastScrollOffset = (event.ptMouse.x - m_ptLastMouse.x) * m_nRange / abs(hRange);
			}
		}
		else {
			if( (m_uThumbState & UISTATE_HOT) != 0 ) {
				if( !m_rcThumb.PtInRect(event.ptMouse) ) {
					m_uThumbState &= ~UISTATE_HOT;
					Invalidate();
				}
			}
			else {
				if( !IsEnabled() ) return;
				if( m_rcThumb.PtInRect(event.ptMouse) ) {
					m_uThumbState |= UISTATE_HOT;
					Invalidate();
				}
			}
		}
		return;
	}
	if( event.Type == UIEVENT_CONTEXTMENU )
	{
		return;
	}
	if( event.Type == UIEVENT_TIMER && event.wParam == DEFAULT_TIMERID )
	{
		++m_nScrollRepeatDelay;
		if( (m_uThumbState & UISTATE_CAPTURED) != 0 ) {
			if( !m_bHorizontal ) {
				if( m_pOwner != NULL ) m_pOwner->SetScrollPos(CDuiSize(m_pOwner->GetScrollPos().cx, \
					m_nLastScrollPos + m_nLastScrollOffset)); 
				else SetScrollPos(m_nLastScrollPos + m_nLastScrollOffset);
			}
			else {
				if( m_pOwner != NULL ) m_pOwner->SetScrollPos(CDuiSize(m_nLastScrollPos + m_nLastScrollOffset, \
					m_pOwner->GetScrollPos().cy)); 
				else SetScrollPos(m_nLastScrollPos + m_nLastScrollOffset);
			}
			Invalidate();
		}
		else if( (m_uButton1State & UISTATE_PUSHED) != 0 ) {
			if( m_nScrollRepeatDelay <= 5 ) return;
			if( !m_bHorizontal ) {
				if( m_pOwner != NULL ) m_pOwner->LineUp(); 
				else SetScrollPos(m_nScrollPos - m_nLineSize);
			}
			else {
				if( m_pOwner != NULL ) m_pOwner->LineLeft(); 
				else SetScrollPos(m_nScrollPos - m_nLineSize);
			}
		}
		else if( (m_uButton2State & UISTATE_PUSHED) != 0 ) {
			if( m_nScrollRepeatDelay <= 5 ) return;
			if( !m_bHorizontal ) {
				if( m_pOwner != NULL ) m_pOwner->LineDown(); 
				else SetScrollPos(m_nScrollPos + m_nLineSize);
			}
			else {
				if( m_pOwner != NULL ) m_pOwner->LineRight(); 
				else SetScrollPos(m_nScrollPos + m_nLineSize);
			}
		}
		else {
			if( m_nScrollRepeatDelay <= 5 ) return;
			CDuiPoint pt;
			GetManager()->GetCursorPos(&pt);
			GetManager()->ScreenToClient(&pt);
			if( !m_bHorizontal ) {
				if( pt.y < m_rcThumb.top ) {
					if( m_pOwner != NULL ) m_pOwner->PageUp(); 
					else SetScrollPos(m_nScrollPos + m_rcItem.top - m_rcItem.bottom);
				}
				else if ( pt.y > m_rcThumb.bottom ){
					if( m_pOwner != NULL ) m_pOwner->PageDown(); 
					else SetScrollPos(m_nScrollPos - m_rcItem.top + m_rcItem.bottom);                    
				}
			}
			else {
				if( pt.x < m_rcThumb.left ) {
					if( m_pOwner != NULL ) m_pOwner->PageLeft(); 
					else SetScrollPos(m_nScrollPos + m_rcItem.left - m_rcItem.right);
				}
				else if ( pt.x > m_rcThumb.right ){
					if( m_pOwner != NULL ) m_pOwner->PageRight(); 
					else SetScrollPos(m_nScrollPos - m_rcItem.left + m_rcItem.right);                    
				}
			}
		}
		if( m_pManager != NULL ) m_pManager->SendNotify(this, DUI_MSGTYPE_SCROLL);
		return;
	}
	if( event.Type == UIEVENT_MOUSEENTER )
	{
		if( IsEnabled() ) {
			m_uButton1State |= UISTATE_HOT;
			m_uButton2State |= UISTATE_HOT;
			if( m_rcThumb.PtInRect(event.ptMouse) ) m_uThumbState |= UISTATE_HOT;
			Invalidate();
		}
		return;
	}
	if( event.Type == UIEVENT_MOUSELEAVE )
	{
		if( IsEnabled() ) {
			m_uButton1State &= ~UISTATE_HOT;
			m_uButton2State &= ~UISTATE_HOT;
			m_uThumbState &= ~UISTATE_HOT;
			Invalidate();
		}
		return;
	}

	if( m_pOwner != NULL ) m_pOwner->DoEvent(event); else CControlUI::DoEvent(event);
}

void CScrollBarUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("button1normalimage")) == 0 ) SetButton1NormalImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("button1hotimage")) == 0 ) SetButton1HotImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("button1pushedimage")) == 0 ) SetButton1PushedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("button1disabledimage")) == 0 ) SetButton1DisabledImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("button2normalimage")) == 0 ) SetButton2NormalImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("button2hotimage")) == 0 ) SetButton2HotImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("button2pushedimage")) == 0 ) SetButton2PushedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("button2disabledimage")) == 0 ) SetButton2DisabledImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("thumbnormalimage")) == 0 ) SetThumbNormalImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("thumbhotimage")) == 0 ) SetThumbHotImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("thumbpushedimage")) == 0 ) SetThumbPushedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("thumbdisabledimage")) == 0 ) SetThumbDisabledImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("railnormalimage")) == 0 ) SetRailNormalImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("railhotimage")) == 0 ) SetRailHotImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("railpushedimage")) == 0 ) SetRailPushedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("raildisabledimage")) == 0 ) SetRailDisabledImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("bknormalimage")) == 0 ) SetBkNormalImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("bkhotimage")) == 0 ) SetBkHotImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("bkpushedimage")) == 0 ) SetBkPushedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("bkdisabledimage")) == 0 ) SetBkDisabledImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("hor")) == 0 ) SetHorizontal(_tcsicmp(pstrValue, _T("true")) == 0);
	else if( _tcsicmp(pstrName, _T("linesize")) == 0 ) SetLineSize(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("range")) == 0 ) SetScrollRange(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("value")) == 0 ) SetScrollPos(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("showbutton1")) == 0 ) SetShowButton1(_tcsicmp(pstrValue, _T("true")) == 0);
	else if( _tcsicmp(pstrName, _T("showbutton2")) == 0 ) SetShowButton2(_tcsicmp(pstrValue, _T("true")) == 0);
	else CControlUI::SetAttribute(pstrName, pstrValue);
}

bool CScrollBarUI::DoPaint(UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl)
{
	PaintBkColor(pRender);
	PaintBkImage(pRender);
	PaintBk(pRender);
	PaintButton1(pRender);
	PaintButton2(pRender);
	PaintThumb(pRender);
	PaintRail(pRender);
	PaintBorder(pRender);
	return true;
}

void CScrollBarUI::PaintBk(UIRender *pRender)
{
	if( !IsEnabled() ) m_uThumbState |= UISTATE_DISABLED;
	else m_uThumbState &= ~ UISTATE_DISABLED;

	if( (m_uThumbState & UISTATE_DISABLED) != 0 ) {
		if( m_pBkDisabledImage != NULL ) {
			if( !DrawImage(pRender, m_pBkDisabledImage) ) {}
			else return;
		}
	}
	else if( (m_uThumbState & UISTATE_PUSHED) != 0 ) {
		if( m_pBkPushedImage != NULL ) {
			if( !DrawImage(pRender, m_pBkPushedImage) ) {}
			else return;
		}
	}
	else if( (m_uThumbState & UISTATE_HOT) != 0 ) {
		if( m_pBkHotImage != NULL ) {
			if( !DrawImage(pRender, m_pBkHotImage) ) {}
			else return;
		}
	}

	if( m_pBkNormalImage != NULL ) {
		if( !DrawImage(pRender, m_pBkNormalImage) ) {}
		else return;
	}
}

void CScrollBarUI::PaintButton1(UIRender *pRender)
{
	if( !m_bShowButton1 ) return;

	if( !IsEnabled() ) m_uButton1State |= UISTATE_DISABLED;
	else m_uButton1State &= ~ UISTATE_DISABLED;

	CDuiRect rcButton = m_rcButton1;
	rcButton.Offset(-m_rcItem.left, -m_rcItem.top);

	if( (m_uButton1State & UISTATE_DISABLED) != 0 ) 
	{
		if( m_pButton1DisabledImage != NULL ) 
		{
			m_pButton1DisabledImage->SetDest(rcButton);
			if( !DrawImage(pRender, m_pButton1DisabledImage) ) {}
			else return;
		}
	}
	else if( (m_uButton1State & UISTATE_PUSHED) != 0 ) 
	{
		if( m_pButton1PushedImage != NULL ) 
		{
			m_pButton1PushedImage->SetDest(rcButton);
			if( !DrawImage(pRender, m_pButton1PushedImage) ) {}
			else return;
		}
	}
	else if( (m_uButton1State & UISTATE_HOT) != 0 ) 
	{
		if( m_pButton1HotImage != NULL ) 
		{
			m_pButton1HotImage->SetDest(rcButton);
			if( !DrawImage(pRender, m_pButton1HotImage) ) {}
			else return;
		}
	}

	if( m_pButton1NormalImage != NULL ) 
	{
		m_pButton1NormalImage->SetDest(rcButton);
		if( !DrawImage(pRender, m_pButton1NormalImage) ) {}
		else return;
	}

	CDuiColor dwBorderColor = 0xFF85E4FF;
	int nBorderSize = 2;
	pRender->DrawRect(m_rcButton1, nBorderSize, dwBorderColor);
}

void CScrollBarUI::PaintButton2(UIRender *pRender)
{
	if( !m_bShowButton2 ) return;

	if( !IsEnabled() ) m_uButton2State |= UISTATE_DISABLED;
	else m_uButton2State &= ~ UISTATE_DISABLED;
	CDuiRect rcButton = m_rcButton2;
	rcButton.Offset(-m_rcItem.left, -m_rcItem.top);

	if( (m_uButton2State & UISTATE_DISABLED) != 0 ) {
		if (m_pButton2DisabledImage != NULL) {
			m_pButton2DisabledImage->SetDest(rcButton);
			if( !DrawImage(pRender, m_pButton2DisabledImage) ) {}
			else return;
		}
	}
	else if( (m_uButton2State & UISTATE_PUSHED) != 0 ) {
		if( m_pButton2PushedImage != NULL ) {
			m_pButton2PushedImage->SetDest(rcButton);
			if( !DrawImage(pRender, m_pButton2PushedImage) ) {}
			else return;
		}
	}
	else if( (m_uButton2State & UISTATE_HOT) != 0 ) {
		if( m_pButton2HotImage != NULL ) {
			m_pButton2HotImage->SetDest(rcButton);
			if( !DrawImage(pRender, m_pButton2HotImage) ) {}
			else return;
		}
	}

	if( m_pButton2NormalImage != NULL ) {
		m_pButton2NormalImage->SetDest(rcButton);
		if( !DrawImage(pRender, m_pButton2NormalImage) ) {}
		else return;
	}

	CDuiColor dwBorderColor = 0xFF85E4FF;
	int nBorderSize = 2;
	pRender->DrawRect(m_rcButton2, nBorderSize, dwBorderColor);
}

void CScrollBarUI::PaintThumb(UIRender *pRender)
{
	if( m_rcThumb.left == 0 && m_rcThumb.top == 0 && m_rcThumb.right == 0 && m_rcThumb.bottom == 0 ) return;
	if( !IsEnabled() ) m_uThumbState |= UISTATE_DISABLED;
	else m_uThumbState &= ~ UISTATE_DISABLED;
	CDuiRect rcThumb = m_rcThumb;
	rcThumb.Offset(-m_rcItem.left, -m_rcItem.top);

	if( (m_uThumbState & UISTATE_DISABLED) != 0 ) {
		if( m_pThumbDisabledImage != NULL ) {
			m_pThumbDisabledImage->SetDest(rcThumb);
			if( !DrawImage(pRender, m_pThumbDisabledImage) ) {}
			else return;
		}
	}
	else if( (m_uThumbState & UISTATE_PUSHED) != 0 ) {
		if( m_pThumbPushedImage != NULL ) {
			m_pThumbPushedImage->SetDest(rcThumb);
			if( !DrawImage(pRender, m_pThumbPushedImage) ) {}
			else return;
		}
	}
	else if( (m_uThumbState & UISTATE_HOT) != 0 ) {
		if( m_pThumbHotImage != NULL ) {
			m_pThumbHotImage->SetDest(rcThumb);
			if( !DrawImage(pRender, m_pThumbHotImage) ) {}
			else return;
		}
	}

	if( m_pThumbNormalImage != NULL ) {
		m_pThumbNormalImage->SetDest(rcThumb);
		if( !DrawImage(pRender, m_pThumbNormalImage) ) {}
		else return;
	}

	CDuiColor dwBorderColor = 0xFF85E4FF;
	int nBorderSize = 2;
	pRender->DrawRect(m_rcThumb, nBorderSize, dwBorderColor);
}

void CScrollBarUI::PaintRail(UIRender *pRender)
{
	if( m_rcThumb.left == 0 && m_rcThumb.top == 0 && m_rcThumb.right == 0 && m_rcThumb.bottom == 0 ) return;
	if( !IsEnabled() ) m_uThumbState |= UISTATE_DISABLED;
	else m_uThumbState &= ~ UISTATE_DISABLED;

	CDuiRect rcRail;
	if( !m_bHorizontal ) {
		int railThickness = LogicalToPixel(m_cxyFixed.cx);
		int centerY = (m_rcThumb.top + m_rcThumb.bottom) / 2 - m_rcItem.top;
		rcRail = CDuiRect(m_rcThumb.left - m_rcItem.left, centerY - railThickness / 2,
			m_rcThumb.right - m_rcItem.left, centerY + railThickness - railThickness / 2);
	}
	else {
		int railThickness = LogicalToPixel(m_cxyFixed.cy);
		int centerX = (m_rcThumb.left + m_rcThumb.right) / 2 - m_rcItem.left;
		rcRail = CDuiRect(centerX - railThickness / 2, m_rcThumb.top - m_rcItem.top,
			centerX + railThickness - railThickness / 2, m_rcThumb.bottom - m_rcItem.top);
	}

	if( (m_uThumbState & UISTATE_DISABLED) != 0 ) {
		if( m_pRailDisabledImage != NULL ) {
			m_pRailDisabledImage->SetDest(rcRail);
			if( !DrawImage(pRender, m_pRailDisabledImage) ) {}
			else return;
		}
	}
	else if( (m_uThumbState & UISTATE_PUSHED) != 0 ) {
		if( m_pRailPushedImage != NULL ) {
			m_pRailPushedImage->SetDest(rcRail);
			if( !DrawImage(pRender, m_pRailPushedImage) ) {}
			else return;
		}
	}
	else if( (m_uThumbState & UISTATE_HOT) != 0 ) {
		if( m_pRailHotImage != NULL ) {
			m_pRailHotImage->SetDest(rcRail);
			if( !DrawImage(pRender, m_pRailHotImage) ) {}
			else return;
		}
	}

	if( m_pRailNormalImage != NULL ) {
		m_pRailNormalImage->SetDest(rcRail);
		if( !DrawImage(pRender, m_pRailNormalImage) ) {}
		else return;
	}
}
} // namespace DuiLib


