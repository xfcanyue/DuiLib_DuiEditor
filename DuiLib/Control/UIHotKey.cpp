#include "StdAfx.h"
#include "UIHotKey.h"

#ifdef DUILIB_WIN32
namespace DuiLib{
CHotKeyWnd::CHotKeyWnd(void) : m_pOwner(NULL), m_hBkBrush(NULL), m_bInit(false)
{
}
void CHotKeyWnd::Init(CHotKeyUI * pOwner)
{
	m_pOwner = pOwner;
	do 
	{
		if (NULL == m_pOwner)
		{
			break;
		}
		CDuiRect rcPos = CalPos();
		UINT uStyle = WS_CHILD | ES_AUTOHSCROLL;
		HWND hWnd = Create(m_pOwner->GetManager()->GetPaintWindow(), NULL, uStyle, 0, rcPos.left, rcPos.top, rcPos.GetWidth(), rcPos.GetHeight());
		if (!IsWindow(hWnd))
		{
			break;
		}
		m_font = MakeRefPtr<UIFont>(m_pOwner->CloneFontObject());
		::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)m_font->GetHFONT(), (LPARAM)uiTrue);
		SetHotKey(m_pOwner->m_wVirtualKeyCode, m_pOwner->m_wModifiers);
		m_pOwner->m_sText = GetHotKeyName();
		::EnableWindow(m_hWnd, m_pOwner->IsEnabled() == true);
		::ShowWindow(m_hWnd, SW_SHOWNOACTIVATE);
		::SetFocus(m_hWnd);
		m_bInit = true;   
	} while (0); 
}


CDuiRect CHotKeyWnd::CalPos()
{
	CDuiRect rcPos = m_pOwner->GetPos();
	CDuiRect rcInset = m_pOwner->GetTextPadding();
	rcPos.SetInset(rcInset);
	LONG lHeight = m_pOwner->GetFontHeight();
	if( lHeight < rcPos.GetHeight() ) {
		rcPos.top += (rcPos.GetHeight() - lHeight) / 2;
		rcPos.bottom = rcPos.top + lHeight;
	}
	return rcPos;
}


LPCTSTR CHotKeyWnd::GetWindowClassName() const
{
	return _T("HotKeyClass");
}


void CHotKeyWnd::OnFinalMessage(HWND /*hWnd*/)
{
	// Clear reference and die
	if( m_hBkBrush != NULL ) ::DeleteObject(m_hBkBrush);
	m_pOwner->m_pWindow = NULL;
	delete this;
}

LRESULT CHotKeyWnd::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	LRESULT lRes = 0;
	uiBool bHandled = uiTrue;
	if( uMsg == WM_KILLFOCUS ) lRes = OnKillFocus(uMsg, wParam, lParam, bHandled);
	else if( uMsg == OCM_COMMAND ) {
		if( GET_WM_COMMAND_CMD(wParam, lParam) == EN_CHANGE ) lRes = OnEditChanged(uMsg, wParam, lParam, bHandled);
		else if( GET_WM_COMMAND_CMD(wParam, lParam) == EN_UPDATE ) {
			CDuiRect rcClient;
			::GetClientRect(m_hWnd, &rcClient);
			::InvalidateRect(m_hWnd, &rcClient, uiFalse);
		}
	}
	else if( uMsg == WM_KEYDOWN && TCHAR(wParam) == VK_RETURN ) {
		m_pOwner->GetManager()->SendNotify(m_pOwner, _T("return"));
	}
	else if ( (uMsg == WM_NCACTIVATE) || (uMsg == WM_NCACTIVATE) || (uMsg == WM_NCCALCSIZE) )
	{
		return 0;
	}
	else if (uMsg == WM_PAINT)
	{
		PAINTSTRUCT ps = { 0 };
		HDC hDC = ::BeginPaint(m_hWnd, &ps);
		CDuiColor dwTextColor = m_pOwner->GetTextColor();
		CDuiColor dwBkColor = m_pOwner->GetNativeBkColor();
		CDuiString strText = GetHotKeyName();
		::RECT rect;
		::GetClientRect(m_hWnd, &rect);
		::SetBkMode(hDC, TRANSPARENT);
		::SetTextColor(hDC, dwTextColor.ToCOLORREF());
		HBRUSH hBrush =  CreateSolidBrush(dwBkColor.ToCOLORREF());
		::FillRect(hDC, &rect, hBrush);
		::DeleteObject(hBrush);
		HFONT hOldFont = (HFONT)SelectObject(hDC, GetWindowFont(m_hWnd));
		::SIZE size = { 0 };
		::GetTextExtentPoint32(hDC, strText.GetData(), strText.GetLength(), &size) ;
		::DrawText(hDC, strText.GetData(), -1, &rect, DT_LEFT|DT_SINGLELINE|DT_END_ELLIPSIS|DT_NOPREFIX);
		::SelectObject(hDC, hOldFont);
		::SetCaretPos(size.cx, 0);
		::EndPaint(m_hWnd, &ps);
		bHandled = uiTrue;
	}
	else bHandled = uiFalse;
	if( !bHandled ) return DefaultWndProc(uMsg, wParam, lParam);
	return lRes;
}


LPCTSTR CHotKeyWnd::GetSuperClassName() const
{
	return HOTKEY_CLASS;
}


LRESULT CHotKeyWnd::OnKillFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	LRESULT lRes = ::DefWindowProc(m_hWnd, uMsg, wParam, lParam);
	::SendMessage(m_hWnd, WM_CLOSE, 0, 0);
	return lRes;
}


LRESULT CHotKeyWnd::OnEditChanged(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	if( !m_bInit ) return 0;
	if( m_pOwner == NULL ) return 0;
	GetHotKey(m_pOwner->m_wVirtualKeyCode, m_pOwner->m_wModifiers);
	if (m_pOwner->m_wVirtualKeyCode == 0)
	{
		m_pOwner->m_sText = _T("无");
		m_pOwner->m_wModifiers = 0;
	}
	else
	{
		m_pOwner->m_sText = GetHotKeyName();
	}
	m_pOwner->GetManager()->SendNotify(m_pOwner, _T("textchanged"));
	return 0;
}


void CHotKeyWnd::SetHotKey(WORD wVirtualKeyCode, WORD wModifiers)
{
	ASSERT(::IsWindow(m_hWnd));  
	::SendMessage(m_hWnd, HKM_SETHOTKEY, MAKEWORD(wVirtualKeyCode, wModifiers), 0L);
}

DWORD CHotKeyWnd::GetHotKey() const
{
	ASSERT(::IsWindow(m_hWnd));
	return (::SendMessage(m_hWnd, HKM_GETHOTKEY, 0, 0L));
}

void CHotKeyWnd::GetHotKey(WORD &wVirtualKeyCode, WORD &wModifiers) const
{
	//ASSERT(::IsWindow(m_hWnd));
	//LRESULT dw = ::SendMessage(m_hWnd, HKM_GETHOTKEY, 0, 0L);
	DWORD dw = GetHotKey();
	wVirtualKeyCode = LOBYTE(LOWORD(dw));
	wModifiers = HIBYTE(LOWORD(dw));
}

void CHotKeyWnd::SetRules(WORD wInvalidComb, WORD wModifiers)
{ 
	ASSERT(::IsWindow(m_hWnd));  
	::SendMessage(m_hWnd, HKM_SETRULES, wInvalidComb, MAKELPARAM(wModifiers, 0)); 
}


CDuiString CHotKeyWnd::GetKeyName(UINT vk, uiBool fExtended)
{
	UINT nScanCode = ::MapVirtualKeyEx( vk, 0, ::GetKeyboardLayout( 0 ) );
	switch( vk )
	{
		// Keys which are "extended" (except for Return which is Numeric Enter as extended)
	case VK_INSERT:
	case VK_DELETE:
	case VK_HOME:
	case VK_END:
	case VK_NEXT: // Page down
	case VK_PRIOR: // Page up
	case VK_LEFT:
	case VK_RIGHT:
	case VK_UP:
	case VK_DOWN:
		nScanCode |= 0x100; // Add extended bit
	}
	if (fExtended)
		nScanCode |= 0x01000000L;

	TCHAR szStr[ MAX_PATH ] = {0};
	::GetKeyNameText( nScanCode << 16, szStr, MAX_PATH );

	return CDuiString(szStr);
}


CDuiString CHotKeyWnd::GetHotKeyName()
{
	ASSERT(::IsWindow(m_hWnd));

	CDuiString strKeyName;
	WORD wCode = 0;
	WORD wModifiers = 0;
	const TCHAR szPlus[] = _T(" + ");

	GetHotKey(wCode, wModifiers);
	if (wCode != 0 || wModifiers != 0)
	{
		if (wModifiers & HOTKEYF_CONTROL)
		{
			strKeyName += GetKeyName(VK_CONTROL, uiFalse);
			strKeyName += szPlus;
		}


		if (wModifiers & HOTKEYF_SHIFT)
		{
			strKeyName += GetKeyName(VK_SHIFT, uiFalse);
			strKeyName += szPlus;
		}


		if (wModifiers & HOTKEYF_ALT)
		{
			strKeyName += GetKeyName(VK_MENU, uiFalse);
			strKeyName += szPlus;
		}


		strKeyName += GetKeyName(wCode, wModifiers & HOTKEYF_EXT);
	}

	return strKeyName;
}


//////////////////////////////////////////////////////////////////////////
IMPLEMENT_DUICONTROL(CHotKeyUI)

CHotKeyUI::CHotKeyUI() : m_pWindow(NULL), m_wVirtualKeyCode(0), m_wModifiers(0), m_dwHotKeybkColor(0xFFFFFFFF)
{
	SetTextPadding(CDuiRect(4, 3, 4, 3));
	SetBkColor(0xFFFFFFFF);
}

LPCTSTR CHotKeyUI::GetClass() const
{
	return _T("HotKey");
}

LPVOID CHotKeyUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcscmp(pstrName, _T("HotKey")) == 0 ) return static_cast<CHotKeyUI *>(this);
	return CLabelUI::GetInterface(pstrName);
}

UINT CHotKeyUI::GetControlFlags() const
{
	if( !IsEnabled() ) return CControlUI::GetControlFlags();

	return UIFLAG_SETCURSOR | UIFLAG_TABSTOP;
}

void CHotKeyUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pParent != NULL ) m_pParent->DoEvent(event);
		else CLabelUI::DoEvent(event);
		return;
	}

	if( event.Type == UIEVENT_SETCURSOR && IsEnabled() )
	{
		GetManager()->SetCursor(DUI_IBEAM);
		return;
	}
	if( event.Type == UIEVENT_WINDOWSIZE )
	{
		if( m_pWindow != NULL ) m_pManager->SetFocusNeeded(this);
	}
	if( event.Type == UIEVENT_SCROLLWHEEL )
	{
		if( m_pWindow != NULL ) return;
	}
	if( event.Type == UIEVENT_SETFOCUS && IsEnabled() ) 
	{
		if( m_pWindow ) return;
		m_pWindow = new CHotKeyWnd();
		ASSERT(m_pWindow);
		m_pWindow->Init(this);
		Invalidate();
	}
	if( event.Type == UIEVENT_KILLFOCUS && IsEnabled() ) 
	{
		Invalidate();
	}
	if( event.Type == UIEVENT_BUTTONDOWN || event.Type == UIEVENT_DBLCLICK || event.Type == UIEVENT_RBUTTONDOWN) 
	{
		if( IsEnabled() ) {
			GetManager()->ReleaseCapture();
			if( IsFocused() && m_pWindow == NULL )
			{
				m_pWindow = new CHotKeyWnd();
				ASSERT(m_pWindow);
				m_pWindow->Init(this);
			}
		}
		return;
	}
	if( event.Type == UIEVENT_MOUSEMOVE ) 
	{
		return;
	}
	if( event.Type == UIEVENT_BUTTONUP ) 
	{
		return;
	}
	if( event.Type == UIEVENT_CONTEXTMENU )
	{
		return;
	}
	if( event.Type == UIEVENT_MOUSEENTER )
	{
		if( IsEnabled() ) {
			SetHotState(true);
			Invalidate();
		}
		return;
	}
	if( event.Type == UIEVENT_MOUSELEAVE )
	{
		if( IsEnabled() ) {
			SetHotState(false);
			Invalidate();
		}
		return;
	}
	CLabelUI::DoEvent(event);
}

void CHotKeyUI::SetText(LPCTSTR pstrText)
{
	m_sText = pstrText;
	if( m_pWindow != NULL ) Edit_SetText(*m_pWindow, m_sText);
	Invalidate();
}

void CHotKeyUI::SetNativeBkColor(CDuiColor dwBkColor)
{
	m_dwHotKeybkColor = dwBkColor;
}

CDuiColor CHotKeyUI::GetNativeBkColor() const
{
	return m_dwHotKeybkColor;
}

void CHotKeyUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	CControlUI::SetPos(rc, bNeedInvalidate);
	if( m_pWindow != NULL ) {
		CDuiRect rcPos = m_pWindow->CalPos();
		::SetWindowPos(m_pWindow->GetHWND(), NULL, rcPos.left, rcPos.top, rcPos.GetWidth(),
			rcPos.GetHeight(), SWP_NOZORDER | SWP_NOACTIVATE);
	}
}

void CHotKeyUI::SetVisible(bool bVisible)
{
	CControlUI::SetVisible(bVisible);
	if( !IsVisible() && m_pWindow != NULL ) m_pManager->SetFocus(NULL);
}

void CHotKeyUI::SetInternVisible(bool bVisible)
{
	if( !IsVisible() && m_pWindow != NULL ) m_pManager->SetFocus(NULL);
}

CDuiSize CHotKeyUI::EstimateSize(CDuiSize szAvailable)
{
	if( GetFixedHeight() == 0 ) return CDuiSize(GetFixedWidth(), GetFontHeight() + LogicalToPixel(6));
	return CControlUI::EstimateSize(szAvailable);
}

void CHotKeyUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcscmp(pstrName, _T("nativebkcolor")) == 0 ) SetNativeBkColor(pstrValue);
	else CLabelUI::SetAttribute(pstrName, pstrValue);
}

DWORD CHotKeyUI::GetHotKey() const
{
	return (MAKEWORD(m_wVirtualKeyCode, m_wModifiers));
}

void CHotKeyUI::GetHotKey(WORD &wVirtualKeyCode, WORD &wModifiers) const
{
	wVirtualKeyCode = m_wVirtualKeyCode;
	wModifiers = m_wModifiers;
}

void CHotKeyUI::SetHotKey(WORD wVirtualKeyCode, WORD wModifiers)
{
	m_wVirtualKeyCode = wVirtualKeyCode;
	m_wModifiers = wModifiers;

	if( m_pWindow ) return;
	m_pWindow = new CHotKeyWnd();
	ASSERT(m_pWindow);
	m_pWindow->Init(this);
	Invalidate();
}

} // namespace DuiLib
#endif //#ifdef DUILIB_WIN32

