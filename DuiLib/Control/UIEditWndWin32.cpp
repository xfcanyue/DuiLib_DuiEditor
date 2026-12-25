#include "StdAfx.h"
#include "UIEditWndWin32.h"

#ifdef DUILIB_WIN32
#include <vector>
namespace DuiLib
{
	CEditWndWin32::CEditWndWin32(CControlUI *pOwner) : CEditWnd(pOwner), m_solidColor(0), m_bDrawCaret(false), m_fontScale(-1), m_fontIndex(-2), m_hasClip(false), m_initializing(false)
	{

	}

	void CEditWndWin32::Init()
	{
		CDuiRect rcPos = CalPos();
		UINT uStyle = 0;
		if(m_pOwner->GetManager()->IsLayered()) {
			uStyle = WS_POPUP | ES_AUTOHSCROLL;
			POINT origin = { 0, 0 };
			::ClientToScreen(m_pOwner->GetManager()->GetPaintWindow(), &origin);
			rcPos.Offset(origin.x, origin.y);
		}
		else {
			uStyle = WS_CHILD | ES_AUTOHSCROLL;
		}
		UINT uTextStyle = m_pOwner->GetTextStyle();
		if(uTextStyle & DT_LEFT) uStyle |= ES_LEFT;
		else if(uTextStyle & DT_CENTER) uStyle |= ES_CENTER;
		else if(uTextStyle & DT_RIGHT) uStyle |= ES_RIGHT;
		if( IsPasswordMode() ) uStyle |= ES_PASSWORD;
		if( IsMultiLine()) uStyle |= ES_MULTILINE | ES_AUTOVSCROLL;
		if( IsWantReturn()) uStyle |= ES_WANTRETURN;
		m_initializing = true;
		Create(m_pOwner->GetManager()->GetPaintWindow(), NULL, uStyle, 0, rcPos.left, rcPos.top, rcPos.GetWidth(), rcPos.GetHeight());
		m_initializing = false;
		if (!::IsWindow(m_hWnd)) { delete this; return; }
		UpdatePosition();
		Edit_LimitText(m_hWnd, GetMaxChar());
		if( IsPasswordMode() ) Edit_SetPasswordChar(m_hWnd, GetPasswordChar());
		Edit_SetText(m_hWnd, m_pOwner->GetText());
		Edit_SetModify(m_hWnd, uiFalse);
		::SendMessage(m_hWnd, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(0, 0));
		Edit_Enable(m_hWnd, m_pOwner->IsEnabled() == true);
		Edit_SetReadOnly(m_hWnd, m_pOwner->IsReadOnly() == true);

		//Styls
		LONG styleValue = ::GetWindowLong(m_hWnd, GWL_STYLE);
		IsNumberOnly()		? styleValue |= ES_NUMBER		: styleValue &= ~ES_NUMBER;
		IsLowerCase()		? styleValue |= ES_LOWERCASE	: styleValue &= ~ES_LOWERCASE;
		IsUpperCase()		? styleValue |= ES_UPPERCASE	: styleValue &= ~ES_UPPERCASE;
		IsPasswordMode()	? styleValue |= ES_PASSWORD		: styleValue &= ~ES_PASSWORD;

		::SetWindowLong(GetHWND(), GWL_STYLE, styleValue);

		::ShowWindow(m_hWnd, SW_SHOWNOACTIVATE);
		::SetFocus(m_hWnd);
		if (IsAutoSelAll())
		{
			int nSize = GetWindowTextLength(m_hWnd);
			if( nSize == 0 ) nSize = 1;
			Edit_SetSel(m_hWnd, 0, nSize);
		}
		else {
			int nSize = GetWindowTextLength(m_hWnd);
			Edit_SetSel(m_hWnd, nSize, nSize);
		}
	}

	CDuiRect CEditWndWin32::CalPos()
	{
		CDuiRect rcPos = m_pOwner->GetClientPos();
		rcPos.Deflate(m_pOwner->GetTextPadding());
		if(m_pOwner && !IsMultiLine())
		{
			LONG lEditHeight = m_pOwner->GetManager()->GetFontHeight(m_pOwner->GetFont());
			if( lEditHeight < rcPos.GetHeight() ) {
				rcPos.top += (rcPos.GetHeight() - lEditHeight) / 2;
				rcPos.bottom = rcPos.top + lEditHeight;
			}
		}

		return rcPos;
	}

	void CEditWndWin32::UpdatePosition()
	{
		if (!::IsWindow(m_hWnd) || m_pOwner == NULL || m_pOwner->GetManager() == NULL) return;
		CPaintManagerUI* manager = m_pOwner->GetManager();
		const int scale = manager->GetDPIObj()->GetScale();
		const int fontIndex = m_pOwner->GetFont();
		// A default font may be mutated in place and a custom ID may be replaced.
		UIFont* source = manager->GetFont(fontIndex);
		if (source && (!m_font || m_fontScale != scale || m_fontIndex != fontIndex || !m_font->HasSameStyle(*source))) {
			CStdRefPtr<UIFont> next = MakeRefPtr<UIFont>(source->Clone(manager));
			if (next && next->GetHFONT(manager)) {
				// EDIT borrows the HFONT. Install the new one before releasing the old clone.
				::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)next->GetHFONT(manager), TRUE);
				m_font = next;
				m_fontScale = scale;
				m_fontIndex = fontIndex;
			}
		}

		CDuiRect full = CalPos();
		CDuiRect visible = full;
		if (!m_pOwner->IsVisible()) visible = CDuiRect(0, 0, 0, 0);
		CControlUI* child = m_pOwner;
		for (CControlUI* parent = child->GetParent(); parent && !visible.IsEmpty(); child = parent, parent = parent->GetParent()) {
			if (!parent->IsVisible()) { visible = CDuiRect(0, 0, 0, 0); break; }
			CDuiRect viewport = parent->GetPos();
			CContainerUI* container = static_cast<CContainerUI*>(parent->GetInterface(DUI_CTR_CONTAINER));
			if (container && !child->IsFloat()) {
				viewport.Deflate(container->GetInset());
				CScrollBarUI* vertical = container->GetVerticalScrollBar();
				CScrollBarUI* horizontal = container->GetHorizontalScrollBar();
				if (vertical && vertical->IsVisible()) viewport.right -= vertical->GetFixedWidth();
				if (horizontal && horizontal->IsVisible()) viewport.bottom -= horizontal->GetFixedHeight();
			}
			CDuiRect intersection;
			if (!intersection.Intersect(visible, viewport)) visible = CDuiRect(0, 0, 0, 0);
			else visible = intersection;
		}
		RECT clip = { 0, 0, 0, 0 };
		if (!visible.IsEmpty()) {
			clip.left = visible.left - full.left; clip.top = visible.top - full.top;
			clip.right = visible.right - full.left; clip.bottom = visible.bottom - full.top;
		}
		const bool needsClip = clip.left != 0 || clip.top != 0 ||
			clip.right != full.GetWidth() || clip.bottom != full.GetHeight();
		if (needsClip && (!m_hasClip || !::EqualRect(&clip, &m_clipRect))) {
			HRGN region = ::CreateRectRgn(clip.left, clip.top, clip.right, clip.bottom);
			if (region && ::SetWindowRgn(m_hWnd, region, TRUE)) { m_clipRect = clip; m_hasClip = true; }
			else if (region) ::DeleteObject(region);
		} else if (!needsClip && m_hasClip) {
			if (::SetWindowRgn(m_hWnd, NULL, TRUE)) m_hasClip = false;
		}
		if (manager->IsLayered()) {
			POINT origin = { 0, 0 };
			::ClientToScreen(manager->GetPaintWindow(), &origin);
			full.Offset(origin.x, origin.y);
		}
		RECT current;
		if (::GetWindowRect(m_hWnd, &current)) {
			if (!manager->IsLayered()) ::MapWindowPoints(NULL, manager->GetPaintWindow(), reinterpret_cast<POINT*>(&current), 2);
			if (::EqualRect(&current, &full)) return;
		}
		::SetWindowPos(m_hWnd, NULL, full.left, full.top, full.GetWidth(), full.GetHeight(),
			SWP_NOZORDER | SWP_NOACTIVATE);
	}

	void CEditWndWin32::UpdateBrush()
	{
		const CDuiColor color = GetNativeEditBkColor();
		if (color == 0xFFFFFFFF) {
			m_brush.Release();
			m_bmpBrush.Release();
			m_solidColor = 0;
		} else if (color < 0xFF000000) {
			m_solidColor = 0;
			auto* manager = static_cast<CPaintManagerWin32UI*>(m_pOwner->GetManager());
			CDuiRect rect = manager->GetNativeWindowRect(m_hWnd);
			m_bmpBrush = MakeRefPtr<UIBitmap>(manager->CreateControlBackBitmap(m_pOwner, rect, color));
			m_brush = MakeRefPtr<UIBrush>(UIGlobal::CreateBrush());
			if (m_brush && m_bmpBrush) m_brush->CreateBitmapBrush(m_bmpBrush);
		} else if (m_solidColor != color || !m_brush || !m_brush->GetHBrush()) {
			m_solidColor = color;
			m_bmpBrush.Release();
			m_brush = MakeRefPtr<UIBrush>(UIGlobal::CreateBrush());
			if (m_brush) m_brush->CreateSolidBrush(color);
		}
	}

	void CEditWndWin32::SetEditText(LPCTSTR sText)
	{
		if(::IsWindow(m_hWnd))
			Edit_SetText(m_hWnd, sText)	;
	}

	LPCTSTR CEditWndWin32::GetWindowClassName() const
	{
		return _T("EditWnd");
	}

	LPCTSTR CEditWndWin32::GetSuperClassName() const
	{
		return WC_EDIT;
	}

	void CEditWndWin32::OnFinalMessage(HWND hWnd)
	{
		m_pOwner->Invalidate();
		// Clear reference and die

		CPaintManagerWin32UI *pManager = (CPaintManagerWin32UI *)m_pOwner->GetManager();
		if (pManager->IsLayered())
		{
			pManager->RemoveNativeWindow(hWnd);
		}

		// Creation can fail after WM_NCCREATE; Init still owns this until Create returns.
		if (!m_initializing) delete this;
	}

	LRESULT CEditWndWin32::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		LRESULT lRes = 0;
		uiBool bHandled = uiTrue;
		if( uMsg == WM_CREATE )
		{
			//m_pOwner->GetManager()->AddNativeWindow(m_pOwner, m_hWnd);
			//if( m_pOwner->GetManager()->IsLayered() ) {
			//	::SetTimer(m_hWnd, DEFAULT_TIMERID, ::GetCaretBlinkTime(), NULL);
			//}
			bHandled = uiFalse;
		}
		else if( uMsg == WM_KILLFOCUS ) lRes = OnKillFocus(uMsg, wParam, lParam, bHandled);
		else if( uMsg == CLOSE_IF_UNFOCUSED ) {
			if (::GetFocus() != m_hWnd) ::DestroyWindow(m_hWnd);
			return 0;
		}
		else if( uMsg == OCM_COMMAND ) {
			if( GET_WM_COMMAND_CMD(wParam, lParam) == EN_CHANGE ) lRes = OnEditChanged(uMsg, wParam, lParam, bHandled);
			else if( GET_WM_COMMAND_CMD(wParam, lParam) == EN_UPDATE ) {
				CDuiRect rcClient;
				::GetClientRect(m_hWnd, &rcClient);
				::InvalidateRect(m_hWnd, &rcClient, uiFalse);
			}
		}
		else if( uMsg == WM_KEYDOWN && TCHAR(wParam) == VK_RETURN )
		{
			if(!IsWantReturn())
				m_pOwner->GetManager()->SendNotify(m_pOwner, DUI_MSGTYPE_RETURN);
		}
		else if( uMsg == WM_KEYDOWN && TCHAR(wParam) == VK_TAB ){
			if (m_pOwner->GetManager()->IsLayered()) {
				m_pOwner->GetManager()->SetNextTabControl();
			}
		}
		else if( uMsg == OCM__BASE + WM_CTLCOLOREDIT  || uMsg == OCM__BASE + WM_CTLCOLORSTATIC )
		{
			CDuiColor text = GetNativeEditTextColor();
			const bool systemBackground = GetNativeEditBkColor() == 0xFFFFFFFF;
			if (systemBackground && text == 0) return 0;
			if (text == 0) text = m_pOwner->GetTextColor();
			HDC dc = reinterpret_cast<HDC>(wParam);
			::SetTextColor(dc, text.ToCOLORREF());
			if (systemBackground || !m_brush || !m_brush->GetHBrush()) {
				const int color = uMsg == OCM__BASE + WM_CTLCOLORSTATIC ? COLOR_3DFACE : COLOR_WINDOW;
				::SetBkMode(dc, OPAQUE);
				::SetBkColor(dc, ::GetSysColor(color));
				return (LRESULT)::GetSysColorBrush(color);
			}
			::SetBkMode(dc, TRANSPARENT);
			return (LRESULT)m_brush->GetHBrush();
		}
		else if (uMsg == WM_SIZE) UpdateBrush();
		else if( uMsg == WM_PAINT) {
			//if (m_pOwner->GetManager()->IsLayered()) {
			//	m_pOwner->GetManager()->AddNativeWindow(m_pOwner, m_hWnd);
			//}
			bHandled = uiFalse;
		}
		else if( uMsg == WM_PRINT ) {
			//if (m_pOwner->GetManager()->IsLayered()) {
			//	lRes = CWindowWnd::HandleMessage(uMsg, wParam, lParam);
			//	if( m_pOwner->IsEnabled() && m_bDrawCaret ) {
			//		RECT rcClient;
			//		::GetClientRect(m_hWnd, &rcClient);
			//		POINT ptCaret;
			//		::GetCaretPos(&ptCaret);
			//		RECT rcCaret = { ptCaret.x, ptCaret.y, ptCaret.x, ptCaret.y+rcClient.bottom-rcClient.top };
			//		CRenderEngine::DrawLine((HDC)wParam, rcCaret, 1, 0xFF000000);
			//	}
			//	return lRes;
			//}
			bHandled = uiFalse;
		}
		else if( uMsg == WM_TIMER ) {
			if (wParam == CARET_TIMERID) {
				m_bDrawCaret = !m_bDrawCaret;
				CDuiRect rcClient;
				::GetClientRect(m_hWnd, &rcClient);
				::InvalidateRect(m_hWnd, &rcClient, uiFalse);
				return 0;
			}
			bHandled = uiFalse;
		}
		else bHandled = uiFalse;

		if( !bHandled ) return DefaultWndProc(uMsg, wParam, lParam);
		return lRes;
	}

	LRESULT CEditWndWin32::OnKillFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
	{
		LRESULT lRes = DefaultWndProc(uMsg, wParam, lParam);
		//if ((HWND)wParam != m_pOwner->GetManager()->GetPaintWindow()) {
		//	::SendMessage(m_pOwner->GetManager()->GetPaintWindow(), WM_KILLFOCUS, wParam, lParam);
		//}
		::PostMessage(m_hWnd, CLOSE_IF_UNFOCUSED, 0, 0);
		return lRes;
	}

	LRESULT CEditWndWin32::OnEditChanged(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, uiBool& /*bHandled*/)
	{
		if( m_pOwner == NULL ) return 0;
		// The host can allow long command lines; don't allocate user-sized text on the stack.
		const int length = ::GetWindowTextLength(m_hWnd);
		if (length == INT_MAX) return 0;
		std::vector<TCHAR> text(static_cast<size_t>(length) + 1);
		::GetWindowText(m_hWnd, text.data(), length + 1);
		SetOwnerText(text.data());
		if (m_pOwner->GetManager()->IsLayered()) m_pOwner->Invalidate();
		// Notification handlers may close the editor synchronously.
		m_pOwner->GetManager()->SendNotify(m_pOwner, DUI_MSGTYPE_TEXTCHANGED);
		return 0;
	}
}
#endif // #ifdef DUILIB_WIN32



