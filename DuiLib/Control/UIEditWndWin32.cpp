#include "StdAfx.h"
#include "UIEditWndWin32.h"

#ifdef DUILIB_WIN32
#include <vector>

namespace DuiLib
{
CEditWndWin32::CEditWndWin32(CControlUI *pOwner)
	: CEditWnd(pOwner), m_bDrawCaret(false), m_initializing(false), m_hasClip(false), m_uFontDpi(0)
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

	RefreshFont();
	UpdateClip(CalPos());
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

UIWND CEditWndWin32::GetHWND()
{
	return CWindowWin32::GetHWND();
}

CDuiRect CEditWndWin32::CalPos()
{
	CDuiRect rcPos = m_pOwner->GetClientPos();
	rcPos.Deflate(m_pOwner->GetTextPadding());
	if (!IsMultiLine())
	{
		LONG lEditHeight = m_pOwner->GetFontHeight();
		if( lEditHeight < rcPos.GetHeight() ) {
			rcPos.top += (rcPos.GetHeight() - lEditHeight) / 2;
			rcPos.bottom = rcPos.top + lEditHeight;
		}
	}

	return rcPos;
}

uiBool CEditWndWin32::SetWindowPos(int x, int y, int cx, int cy, UINT uFlags)
{
	if (!::IsWindow(m_hWnd) || !m_pOwner || !m_pOwner->GetManager()) return uiFalse;
	RefreshFont();
	CPaintManagerUI* manager = m_pOwner->GetManager();
	CDuiRect full(x, y, x + cx, y + cy);
	if (!(uFlags & (SWP_NOMOVE | SWP_NOSIZE))) UpdateClip(full);
	if (manager->IsLayered()) {
		POINT origin = { 0, 0 };
		::ClientToScreen(manager->GetPaintWindow(), &origin);
		full.Offset(origin.x, origin.y);
	}
	RECT current;
	if (uFlags == (SWP_NOZORDER | SWP_NOACTIVATE) && ::GetWindowRect(m_hWnd, &current)) {
		if (!manager->IsLayered()) ::MapWindowPoints(NULL, manager->GetPaintWindow(), reinterpret_cast<POINT*>(&current), 2);
		if (::EqualRect(&current, &full)) return uiTrue;
	}
	return CWindowWin32::SetWindowPos(full.left, full.top, cx, cy, uFlags);
}

void CEditWndWin32::RefreshFont()
{
	UINT uDPI = m_pOwner->GetManager()->GetDPIObj()->GetDPI();
	RefUIFont source = m_pOwner->GetRuntimeFont();
	if (!source || (m_font && uDPI == m_uFontDpi && m_font->GetKey() == source->GetKey())) return;

	RefUIFont next = MakeRefPtr<UIFont>(source->Clone());
	if (!next || !next->GetHFONT()) return;
	// EDIT 借用 HFONT，须先安装新字体再释放旧字体。
	::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)next->GetHFONT(), (LPARAM)uiTrue);
	m_font = next;
	m_uFontDpi = uDPI;
}

void CEditWndWin32::UpdateClip(const CDuiRect& full)
{
	// 保留完整的编辑区域和文字原点，仅裁剪超出可视区域的部分。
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
}

void CEditWndWin32::UpdateBrush()
{
	const CDuiColor color = GetNativeEditBkColor();
	if (color == CDuiColor::White) {
		m_brush.Release();
		m_bmpBrush.Release();
		m_solidColor = 0;
	} else if (color.IsAlpha()) {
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
		Edit_SetText(m_hWnd, sText);
}

void CEditWndWin32::SetSel(long nStartChar, long nEndChar)
{
	if (::IsWindow(m_hWnd)) Edit_SetSel(m_hWnd, nStartChar, nEndChar);
}

bool CEditWndWin32::GetSel(long& nStartChar, long& nEndChar)
{
	if (!::IsWindow(m_hWnd)) return false;
	::SendMessage(m_hWnd, EM_GETSEL, reinterpret_cast<WPARAM>(&nStartChar), reinterpret_cast<LPARAM>(&nEndChar));
	return true;
}

void CEditWndWin32::ReplaceSel(LPCTSTR lpszReplace)
{
	if (::IsWindow(m_hWnd) && lpszReplace) ::SendMessage(m_hWnd, EM_REPLACESEL, TRUE, reinterpret_cast<LPARAM>(lpszReplace));
}

bool CEditWndWin32::GetCaretPos(CDuiRect& rcCaret)
{
	if (!::IsWindow(m_hWnd)) return false;
	CDuiPoint pt;
	if (!::GetCaretPos(&pt)) return false;
	int h = m_pOwner->GetFontHeight();
	rcCaret.SetRect(pt.x, pt.y, pt.x + 1, pt.y + h);
	return true;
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
	CPaintManagerWin32UI *pManager = static_cast<CPaintManagerWin32UI*>(m_pOwner->GetManager());
	if (pManager && pManager->IsLayered()) pManager->RemoveNativeWindow(hWnd);

	// Create 失败也可能触发此回调，此时由 Init 负责释放。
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
		const bool systemBackground = GetNativeEditBkColor() == CDuiColor::White;
		if (systemBackground && text.IsTransparent()) return 0;
		if (text.IsTransparent()) text = m_pOwner->GetRuntimeTextColor();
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
	else if (uMsg == WM_SIZE) {
		UpdateBrush();
		bHandled = uiFalse;
	}
	else if( uMsg == WM_PAINT) {
		//if (m_pOwner->GetManager()->IsLayered()) {
		//	m_pOwner->GetManager()->AddNativeWindow(m_pOwner, m_hWnd);
		//}
		bHandled = uiFalse;
	}
	else if( uMsg == WM_PRINT ) {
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
	HWND hWnd = m_hWnd;
	LRESULT lRes = DefaultWndProc(uMsg, wParam, lParam);
	::PostMessage(hWnd, CLOSE_IF_UNFOCUSED, 0, 0);
	return lRes;
}

LRESULT CEditWndWin32::OnEditChanged(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, uiBool& /*bHandled*/)
{
	if( m_pOwner == NULL ) return 0;
	// 避免长文本耗尽栈空间。
	const int length = ::GetWindowTextLength(m_hWnd);
	if (length == INT_MAX) return 0;
	std::vector<TCHAR> text(static_cast<size_t>(length) + 1);
	::GetWindowText(m_hWnd, text.data(), length + 1);
	SetOwnerText(text.data());
	if (m_pOwner->GetManager()->IsLayered()) m_pOwner->Invalidate();
	// 通知处理函数可能同步销毁编辑框。
	m_pOwner->GetManager()->SendNotify(m_pOwner, DUI_MSGTYPE_TEXTCHANGED);
	return 0;
}
} // namespace DuiLib
#endif // #ifdef DUILIB_WIN32
