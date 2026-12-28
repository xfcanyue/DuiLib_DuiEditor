#include "StdAfx.h"
#include "UISlider.h"

namespace DuiLib
{
IMPLEMENT_DUICONTROL(CSliderUI)
	CSliderUI::CSliderUI() : m_nStep(1),m_bSendMove(false)
{
	m_uTextStyle = DT_SINGLELINE | DT_CENTER;
	m_szThumb.SetSize(10, 10);
}

LPCTSTR CSliderUI::GetClass() const
{
	return _T("Slider");
}

UINT CSliderUI::GetControlFlags() const
{
	if( IsEnabled() ) return UIFLAG_SETCURSOR;
	else return 0;
}

LPVOID CSliderUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_SLIDER) == 0 ) return static_cast<CSliderUI*>(this);
	return CProgressUI::GetInterface(pstrName);
}

int CSliderUI::GetChangeStep()
{
	return m_nStep;
}

void CSliderUI::SetChangeStep(int step)
{
	m_nStep = step;
}

void CSliderUI::SetThumbSize(CDuiSize szXY)
{
	m_szThumb = szXY;
}

CDuiRect CSliderUI::GetThumbRect(bool bUseNew) const
{
	CDuiRect rcThumb;
	CDuiSize szThumb = CSliderUI::m_szThumb;
	if (GetManager() != NULL) 
	{
		szThumb = LogicalToPixel(szThumb);
	}
	if( m_bHorizontal ) {
		int left = m_rcItem.left + (m_rcItem.GetWidth() - szThumb.cx) * (m_nValue - m_nMin) / (m_nMax - m_nMin);
		int top = (m_rcItem.bottom + m_rcItem.top - szThumb.cy) / 2;
		rcThumb = CDuiRect(left, top, left + szThumb.cx, top + szThumb.cy); 
	}
	else {
		int left = (m_rcItem.right + m_rcItem.left - szThumb.cx) / 2;
		int top = m_rcItem.bottom - szThumb.cy - (m_rcItem.GetHeight() - szThumb.cy) * (m_nValue - m_nMin) / (m_nMax - m_nMin);
		rcThumb = CDuiRect(left, top, left + szThumb.cx, top + szThumb.cy); 
	}
	if(m_pManager != NULL) {
		//m_pManager->GetDPIObj()->Scale(&rcThumb);
	}
	return rcThumb;
}

void CSliderUI::SetValue(int nValue)
{
	if( IsCaptureState() ) return;
	CProgressUI::SetValue(nValue);
}

void CSliderUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pParent != NULL ) m_pParent->DoEvent(event);
		else CProgressUI::DoEvent(event);
		return;
	}

	if( event.Type == UIEVENT_BUTTONDOWN || event.Type == UIEVENT_DBLCLICK ) {
		if( IsEnabled() ) {
			SetCaptureState(true);

			int nValue;
			if( m_bHorizontal ) {
				if( event.ptMouse.x >= m_rcItem.right - m_szThumb.cx / 2 ) nValue = m_nMax;
				else if( event.ptMouse.x <= m_rcItem.left + m_szThumb.cx / 2 ) nValue = m_nMin;
				else nValue = m_nMin + (m_nMax - m_nMin) * (event.ptMouse.x - m_rcItem.left - m_szThumb.cx / 2 ) / (m_rcItem.GetWidth() - m_szThumb.cx);
			}
			else {
				if( event.ptMouse.y >= m_rcItem.bottom - m_szThumb.cy / 2 ) nValue = m_nMin;
				else if( event.ptMouse.y <= m_rcItem.top + m_szThumb.cy / 2  ) nValue = m_nMax;
				else nValue = m_nMin + (m_nMax - m_nMin) * (m_rcItem.bottom - event.ptMouse.y - m_szThumb.cy / 2 ) / (m_rcItem.GetHeight() - m_szThumb.cy);
			}
			if(m_nValue != nValue && nValue >= m_nMin && nValue <= m_nMax) {
				m_nValue = nValue;
				Invalidate();
			}
			UpdateText();
		}
		return;
	}

	if( event.Type == UIEVENT_BUTTONUP || event.Type == UIEVENT_RBUTTONUP) {
		if( IsEnabled() ) {
			int nValue = 0;
			if( IsCaptureState() ) {
				SetCaptureState(false);
			}
			if( m_bHorizontal ) {
				if( event.ptMouse.x >= m_rcItem.right - m_szThumb.cx / 2 ) nValue = m_nMax;
				else if( event.ptMouse.x <= m_rcItem.left + m_szThumb.cx / 2 ) nValue = m_nMin;
				else nValue = m_nMin + (m_nMax - m_nMin) * (event.ptMouse.x - m_rcItem.left - m_szThumb.cx / 2 ) / (m_rcItem.GetWidth() - m_szThumb.cx);
			}
			else {
				if( event.ptMouse.y >= m_rcItem.bottom - m_szThumb.cy / 2 ) nValue = m_nMin;
				else if( event.ptMouse.y <= m_rcItem.top + m_szThumb.cy / 2  ) nValue = m_nMax;
				else nValue = m_nMin + (m_nMax - m_nMin) * (m_rcItem.bottom - event.ptMouse.y - m_szThumb.cy / 2 ) / (m_rcItem.GetHeight() - m_szThumb.cy);
			}
			if(nValue >= m_nMin && nValue <= m_nMax) {
				m_nValue =nValue;
				m_pManager->SendNotify(this, DUI_MSGTYPE_VALUECHANGED);
				Invalidate();
			}
			UpdateText();
			return;
		}
	}
	if( event.Type == UIEVENT_CONTEXTMENU )
	{
		return;
	}
	if( event.Type == UIEVENT_SCROLLWHEEL ) 
	{
		if( IsEnabled() ) {
			switch( LOWORD(event.wParam) ) {
			case SB_LINEUP:
				SetValue(GetValue() + GetChangeStep());
				m_pManager->SendNotify(this, DUI_MSGTYPE_VALUECHANGED);
				return;
			case SB_LINEDOWN:
				SetValue(GetValue() - GetChangeStep());
				m_pManager->SendNotify(this, DUI_MSGTYPE_VALUECHANGED);
				return;
			}
		}
	}
	if( event.Type == UIEVENT_MOUSEMOVE ) {
		if( IsCaptureState() ) {
			if( m_bHorizontal ) {
				if( event.ptMouse.x >= m_rcItem.right - m_szThumb.cx / 2 ) m_nValue = m_nMax;
				else if( event.ptMouse.x <= m_rcItem.left + m_szThumb.cx / 2 ) m_nValue = m_nMin;
				else m_nValue = m_nMin + (m_nMax - m_nMin) * (event.ptMouse.x - m_rcItem.left - m_szThumb.cx / 2 ) / (m_rcItem.GetWidth() - m_szThumb.cx);
			}
			else {
				if( event.ptMouse.y >= m_rcItem.bottom - m_szThumb.cy / 2 ) m_nValue = m_nMin;
				else if( event.ptMouse.y <= m_rcItem.top + m_szThumb.cy / 2  ) m_nValue = m_nMax;
				else m_nValue = m_nMin + (m_nMax - m_nMin) * (m_rcItem.bottom - event.ptMouse.y - m_szThumb.cy / 2 ) / (m_rcItem.GetHeight() - m_szThumb.cy);
			}
			if (m_bSendMove) {
				UpdateText();
				m_pManager->SendNotify(this, DUI_MSGTYPE_VALUECHANGED_MOVE);
			}
			Invalidate();
		}

		CDuiPoint pt = event.ptMouse;
		CDuiRect rcThumb = GetThumbRect();
		if( IsEnabled() && rcThumb.PtInRect(event.ptMouse) ) 
		{
			SetHotState(true);
			Invalidate();
		}
		else 
		{
			SetHotState(false);
			Invalidate();
		}
		return;
	}
	if( event.Type == UIEVENT_SETCURSOR )
	{
		CDuiRect rcThumb = GetThumbRect();
		if( IsEnabled()) {
			GetManager()->SetCursor(DUI_HAND);
			return;
		}
	}
	if( event.Type == UIEVENT_MOUSELEAVE )
	{
		if( IsEnabled() ) {
			SetHotState(false);
			Invalidate();
		}
		return;
	}
	CControlUI::DoEvent(event);
}

void CSliderUI::SetCanSendMove(bool bCanSend)
{
	m_bSendMove = bCanSend;
}
bool CSliderUI::GetCanSendMove() const
{
	return m_bSendMove;
}

void CSliderUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("thumbsize")) == 0 ) SetThumbSize(pstrValue);
	else if( _tcsicmp(pstrName, _T("step")) == 0 ) {
		SetChangeStep(_ttoi(pstrValue));
	}
	else if( _tcsicmp(pstrName, _T("sendmove")) == 0 ) {
		SetCanSendMove(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	else CProgressUI::SetAttribute(pstrName, pstrValue);
}

void CSliderUI::PaintForeImage(UIRender *pRender)
{
	CDuiRect rcThumb = GetThumbRect();
	rcThumb.Offset(-m_rcItem.left, -m_rcItem.top);

	//滑块使用前景图族绘制，常态/悬停/禁用等状态由图集自动切换
	UIImageAttr *pThumbImage = GetRuntimeForeImage();
	if( pThumbImage != NULL ) 
	{
		pThumbImage->SetDest(rcThumb);
		DrawImage(pRender, pThumbImage);
	}
}
} // namespace DuiLib


