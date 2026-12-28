#include "StdAfx.h"
#include "UIEditWndSdl.h"

#ifdef DUILIB_SDL
#include <algorithm>

namespace DuiLib
{
static SDL_Rect CalculateCandidatePosition(SDL_Window* window, const SDL_Rect* caretRect, int offset) {
	int winX, winY;
	SDL_GetWindowPosition(window, &winX, &winY);

	int winW, winH;
	SDL_GetWindowSize(window, &winW, &winH);

	SDL_Rect screenRect;
	screenRect.x = winX + caretRect->x + offset;
	screenRect.y = winY + caretRect->y + caretRect->h;
	screenRect.w = caretRect->w;
	screenRect.h = 1;

	SDL_DisplayID display = SDL_GetDisplayForWindow(window);
	SDL_Rect displayRect;
	SDL_GetDisplayUsableBounds(display, &displayRect);

	int candidateHeight = 150;
	if (screenRect.y + candidateHeight > displayRect.y + displayRect.h) {
		screenRect.y = winY + caretRect->y - candidateHeight;
		if (screenRect.y < displayRect.y) {
			screenRect.y = displayRect.y;
		}
	}

	if (screenRect.x + caretRect->w > displayRect.x + displayRect.w) {
		screenRect.x = displayRect.x + displayRect.w - caretRect->w;
	}
	if (screenRect.x < displayRect.x) {
		screenRect.x = displayRect.x;
	}

	SDL_Rect inputArea;
	inputArea.x = screenRect.x - winX;
	inputArea.y = caretRect->y;
	inputArea.w = caretRect->w;
	inputArea.h = caretRect->h;

	return inputArea;
}

CEditWndSdl::CEditWndSdl(CControlUI* pOwner)
	: CEditWnd(pOwner)
	, m_cursorPos(0)
	, m_selStart(0)
	, m_selEnd(0)
	, m_bDrawCaret(true)
	, m_caretTimerID(100)
	, m_bDragging(false)
	, m_compositionCursor(0)
	, m_bLayoutDirty(true)
	, m_nScrollY(0)
{
}

CEditWndSdl::~CEditWndSdl()
{
}

void CEditWndSdl::Init()
{
	CDuiRect rc = CalPos();
	rc.Deflate(1, 1, 1, 1);
	if (rc.GetWidth() <= 0 || rc.GetHeight() <= 0) return;

	CWindowSdl* pParentWnd = (CWindowSdl*)GetOwner()->GetManager()->GetWindow();
	UIWND pWindow = Create(pParentWnd->GetHWND(), NULL, UI_WNDSTYLE_CHILD, 0,
		rc.left, rc.top, rc.GetWidth(), rc.GetHeight());
	if (!pWindow) return;

	m_sText = GetOwner()->GetText();
	m_cursorPos = m_sText.GetLength();
	m_selStart = m_selEnd = m_cursorPos;

	if (IsAutoSelAll() && !m_sText.IsEmpty())
	{
		m_selStart = 0;
		m_selEnd = m_sText.GetLength();
		m_cursorPos = m_selEnd;
	}

	m_bLayoutDirty = true;
}

UIWND CEditWndSdl::GetHWND()
{
	return CWindowSdl::GetHWND();
}

CDuiRect CEditWndSdl::CalPos()
{
	CDuiRect rcPos = m_pOwner->GetClientPos();
	// 【修复】内缩文本边距，子窗口就落在文本编辑区，与 Win32 端 CalPos 语义一致
	rcPos.Deflate(m_pOwner->GetTextPadding());

	CControlUI* pParent = m_pOwner;
	while (pParent = pParent->GetParent())
	{
		if (!pParent->IsVisible())
		{
			rcPos.Empty();
			break;
		}
		CDuiRect rcParent = pParent->GetClientPos();
		if (!rcPos.Intersect(rcPos, rcParent))
		{
			rcPos.Empty();
			break;
		}
	}
	return rcPos;
}

uiBool CEditWndSdl::SetWindowPos(int x, int y, int cx, int cy, UINT uFlags)
{
	uiBool bRet = CWindowSdl::SetWindowPos(x, y, cx, cy, uFlags);
	m_bLayoutDirty = true;
	return bRet;
}

void CEditWndSdl::SetEditText(LPCTSTR sText)
{
	m_sText = sText;
	m_cursorPos = MIN(m_cursorPos, m_sText.GetLength());
	m_selStart = MIN(m_selStart, m_sText.GetLength());
	m_selEnd = MIN(m_selEnd, m_sText.GetLength());

	m_bLayoutDirty = true;
	EnsureCaretVisible();

	SetOwnerText(sText);
	GetOwner()->GetManager()->SendNotify(m_pOwner, DUI_MSGTYPE_TEXTCHANGED);
	Invalidate();
}

void CEditWndSdl::SetSel(long nStartChar, long nEndChar)
{
	int len = m_sText.GetLength();
	if (nStartChar < 0 || nStartChar > len) nStartChar = len;
	if (nEndChar   < 0 || nEndChar   > len) nEndChar = len;
	m_selStart = (int)nStartChar;
	m_selEnd = (int)nEndChar;
	m_cursorPos = (int)nEndChar;

	ResetCaretBlink();
	EnsureCaretVisible();
	Invalidate();
}

bool CEditWndSdl::GetSel(long& nStartChar, long& nEndChar)
{
	nStartChar = m_selStart;
	nEndChar = m_selEnd;
	return true;
}

void CEditWndSdl::ReplaceSel(LPCTSTR lpszReplace)
{
	InsertText(CDuiString(lpszReplace));
	Invalidate();
}

bool CEditWndSdl::GetCaretPos(CDuiRect& rcCaret)
{
	rcCaret = GetCaretPos();
	return true;
}

void CEditWndSdl::OnFinalMessage(UIWND hWnd)
{
	SetOwnerText(m_sText);
	m_pOwner->Invalidate();
	delete this;
}

uiBool CEditWndSdl::OnSdlEvent(const void* pEvent)
{
	SDL_Event* ev = (SDL_Event*)pEvent;

	if (ev->type == SDL_EVENT_TEXT_EDITING)
	{
		m_sComposition = CDuiStringUtf8(ev->edit.text);
		m_compositionCursor = ev->edit.start;
		Invalidate();
		return uiTrue;
	}
	else if (ev->type == SDL_EVENT_TEXT_INPUT)
	{
		if (!m_sComposition.IsEmpty())
		{
			m_sComposition.Empty();
			m_compositionCursor = 0;
		}
		CDuiString s = CDuiStringUtf8(ev->text.text);
		InsertText(s);
		Invalidate();
		return uiTrue;
	}
	else if (ev->type == SDL_EVENT_WINDOW_MOUSE_ENTER)
	{
		GetManager()->SetCursor(DUI_IBEAM);
		return uiTrue;
	}
	else if (ev->type == SDL_EVENT_WINDOW_MOUSE_LEAVE)
	{
		GetManager()->SetCursor(DUI_ARROW);
		return uiTrue;
	}
	else if (ev->type == SDL_EVENT_MOUSE_WHEEL)
	{
		if (!IsMultiLine()) return uiFalse;

		BuildLineLayout();
		ClampScroll();

		int scrollStep = GetMultiLineHeight() * 3;
		if (ev->wheel.y > 0)
			m_nScrollY -= scrollStep;
		else if (ev->wheel.y < 0)
			m_nScrollY += scrollStep;
		else
			return uiTrue;

		ClampScroll();
		Invalidate();
		return uiTrue;
	}
	else if (ev->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
	{
		return uiFalse;
	}
	return uiFalse;
}

LRESULT CEditWndSdl::OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	m_pm.SetForceUseSharedRes(true);
	m_pm.Init(m_hWnd, NULL, this);
	// 同步主窗口 DPI scale，否则 popup 窗口字体按 1.0 scale 比主窗口小
	m_pm.GetDPIObj()->SetScale(m_pOwner->GetManager()->GetDPIObj()->GetScale());
	ShowAndActivateChildWindow();
	return 0;
}

// ================= 行布局与测量 =================

int CEditWndSdl::GetLineHeight()
{
	return m_pOwner->GetFontHeight();
}

int CEditWndSdl::GetMultiLineHeight()
{
	UIFont* pFont = m_pOwner->GetRuntimeFont();
	if (pFont)
	{
		TTF_Font* ttfFont = pFont ? (TTF_Font*)pFont->GetHandle() : NULL;
		if (ttfFont)
		{
			int skip = TTF_GetFontLineSkip(ttfFont);
			if (skip > 0) return skip;
		}
	}
	return GetLineHeight();   // 兜底
}

void CEditWndSdl::BuildLineLayout()
{
	if (!m_bLayoutDirty && !m_lines.empty()) return;
	m_lines.clear();

	CDuiRect rcText;
	GetClientRect(&rcText);
	// 【修复】不再 SetPadding：子窗口客户区本身就是文本编辑区

	const int maxWidth = rcText.GetWidth();
	const int lineHeight = GetMultiLineHeight();
	if (lineHeight <= 0)
	{
		TextLine line = { 0, 0, rcText.top, 0 };
		m_lines.push_back(line);
		m_bLayoutDirty = false;
		return;
	}

	UIFont* pFont = m_pOwner->GetRuntimeFont();
	TTF_Font* ttfFont = pFont ? (TTF_Font*)pFont->GetHandle() : NULL;
	if (!ttfFont)
	{
		TextLine line = { 0, 0, rcText.top, lineHeight };
		m_lines.push_back(line);
		m_bLayoutDirty = false;
		return;
	}

	int curY = rcText.top;
	int lineStart = 0;
	int curX = 0;

	auto pushLine = [&](int endIdx)
	{
		TextLine line;
		line.nStart = lineStart;
		line.nEnd = endIdx;
		line.y = curY;
		line.nHeight = lineHeight;
		m_lines.push_back(line);
		curY += lineHeight;
		curX = 0;
		lineStart = endIdx;
	};

	const int len = m_sText.GetLength();
	for (int i = 0; i < len; ++i)
	{
		TCHAR ch = m_sText[i];

		if (ch == _T('\r'))
		{
			if (i + 1 < len && m_sText[i + 1] == _T('\n')) continue;
			pushLine(i);
			lineStart = i + 1;
			continue;
		}
		if (ch == _T('\n'))
		{
			pushLine(i);
			lineStart = i + 1;
			continue;
		}

		CDuiString chStr;
		chStr += ch;
		if (IsPasswordMode())
		{
			chStr.Empty();
			chStr += GetPasswordChar();
		}
		CDuiStringUtf8 utf8(chStr);
		int w = 0, h = 0;
		TTF_GetStringSize(ttfFont, utf8.toString(), utf8.GetLength(), &w, &h);

		if (maxWidth > 0 && curX + w > maxWidth && curX > 0)
		{
			pushLine(i);
		}
		curX += w;
	}
	pushLine(len);
	m_bLayoutDirty = false;
}

int CEditWndSdl::GetLineIndex(int charIndex)
{
	BuildLineLayout();
	if (m_lines.empty()) return 0;
	for (int i = 0; i < (int)m_lines.size(); ++i)
	{
		if (charIndex >= m_lines[i].nStart && charIndex <= m_lines[i].nEnd)
			return i;
	}
	return (int)m_lines.size() - 1;
}

int CEditWndSdl::GetLineXPos(const TextLine& line, int charIndex)
{
	if (charIndex <= line.nStart) return 0;
	if (charIndex > line.nEnd)   charIndex = line.nEnd;

	CDuiString sub = m_sText.Mid(line.nStart, charIndex - line.nStart);
	if (IsPasswordMode())
	{
		CDuiString masked;
		for (int i = 0; i < sub.GetLength(); ++i) masked += GetPasswordChar();
		sub = masked;
	}

	UIFont* pFont = m_pOwner->GetRuntimeFont();
	TTF_Font* ttfFont = pFont ? (TTF_Font*)pFont->GetHandle() : NULL;
	if (!ttfFont) return 0;

	CDuiStringUtf8 utf8(sub);
	int w = 0, h = 0;
	TTF_GetStringSize(ttfFont, utf8.toString(), utf8.GetLength(), &w, &h);
	return w;
}

int CEditWndSdl::CalcPosInLine(int targetLine, int srcCharIndex)
{
	if (targetLine < 0 || targetLine >= (int)m_lines.size())
		return srcCharIndex;

	const TextLine& dstLine = m_lines[targetLine];
	const TextLine& srcLine = m_lines[GetLineIndex(srcCharIndex)];
	int srcX = GetLineXPos(srcLine, srcCharIndex);

	UIFont* pFont = m_pOwner->GetRuntimeFont();
	TTF_Font* ttfFont = pFont ? (TTF_Font*)pFont->GetHandle() : NULL;
	if (!ttfFont) return dstLine.nStart;

	int curX = 0;
	for (int i = dstLine.nStart; i < dstLine.nEnd; ++i)
	{
		CDuiString ch = m_sText.Mid(i, 1);
		if (IsPasswordMode()) ch = CDuiString(GetPasswordChar());
		CDuiStringUtf8 utf8(ch);
		int w = 0, h = 0;
		TTF_GetStringSize(ttfFont, utf8.toString(), utf8.GetLength(), &w, &h);
		if (srcX < curX + w / 2) return i;
		curX += w;
	}
	return dstLine.nEnd;
}

// ================= 滚动 =================

void CEditWndSdl::ClampScroll()
{
	BuildLineLayout();
	if (m_lines.empty()) { m_nScrollY = 0; return; }

	CDuiRect rcText;
	GetClientRect(&rcText);
	// 【修复】不再 SetPadding

	int totalHeight = m_lines.back().y + m_lines.back().nHeight - rcText.top;
	int visibleHeight = rcText.GetHeight();
	int maxScroll = MAX(0, totalHeight - visibleHeight);
	m_nScrollY = MAX(0, MIN(m_nScrollY, maxScroll));
}

void CEditWndSdl::EnsureCaretVisible()
{
	if (!IsMultiLine()) return;
	BuildLineLayout();
	if (m_lines.empty()) return;

	CDuiRect rcText;
	GetClientRect(&rcText);
	// 【修复】不再 SetPadding

	int li = GetLineIndex(m_cursorPos);
	const TextLine& line = m_lines[li];
	int lineTop = line.y - m_nScrollY;
	int lineBottom = lineTop + line.nHeight;

	if (lineTop < rcText.top)
		m_nScrollY -= (rcText.top - lineTop);
	else if (lineBottom > rcText.bottom)
		m_nScrollY += (lineBottom - rcText.bottom);

	ClampScroll();
}

// ================= 绘制 =================

LRESULT CEditWndSdl::OnPaint(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	CDuiRect rcClient;
	GetClientRect(&rcClient);
	if (rcClient.IsEmpty()) return 0;

	UIRender* pRender = GetManager()->Render();
	pRender->BeginPaint();
	pRender->Resize(rcClient);

	pRender->DrawColor(rcClient, CDuiSize(0, 0), GetNativeEditBkColor());

	CDuiString displayText = m_sText;
	if (IsPasswordMode() && !displayText.IsEmpty())
	{
		CDuiString masked;
		for (int i = 0; i < displayText.GetLength(); ++i)
			masked += GetPasswordChar();
		displayText = masked;
	}

	CDuiColor textColor = GetNativeEditTextColor();
	if (textColor.IsTransparent()) textColor = m_pOwner->GetTextColor();
	if (textColor.IsTransparent()) textColor = GetManager()->GetDefaultFontColor();

	CDuiColor selectedColor = CDuiColor::White;
	CDuiColor selColor(255, 0, 120, 215);

	// 【修复】rcText 直接等于客户区，不再内缩 padding
	CDuiRect rcText = rcClient;

	int lineHeight = GetLineHeight();
	const int selStart = MIN(m_selStart, m_selEnd);
	const int selEnd = MAX(m_selStart, m_selEnd);

	UIFont* pFont = m_pOwner->GetRuntimeFont();
	TTF_Font* ttfFont = pFont ? (TTF_Font*)pFont->GetHandle() : NULL;

	if (IsMultiLine())
	{
		BuildLineLayout();
		lineHeight = GetMultiLineHeight();

		// 选区高亮
		if (selStart != selEnd)
		{
			for (const auto& line : m_lines)
			{
				int lineY = line.y - m_nScrollY;
				if (lineY + line.nHeight < rcText.top || lineY > rcText.bottom) continue;
				if (selStart >= line.nEnd || selEnd <= line.nStart) continue;

				int s = MAX(selStart, line.nStart);
				int e = MIN(selEnd, line.nEnd);
				int xS = rcText.left + GetLineXPos(line, s);
				int xE = rcText.left + GetLineXPos(line, e);
				CDuiRect rcSel(xS, lineY, xE, lineY + line.nHeight);
				pRender->DrawColor(rcSel, CDuiSize(0, 0), selColor);
			}
		}

		// 逐行文本
		if (ttfFont)
		{
			for (const auto& line : m_lines)
			{
				int lineY = line.y - m_nScrollY;
				if (lineY + line.nHeight < rcText.top || lineY > rcText.bottom) continue;

				int curX = rcText.left;
				for (int i = line.nStart; i < line.nEnd; ++i)
				{
					CDuiString ch = m_sText.Mid(i, 1);
					if (IsPasswordMode()) ch = CDuiString(GetPasswordChar());
					CDuiStringUtf8 utf8(ch);
					int w = 0, h = 0;
					TTF_GetStringSize(ttfFont, utf8.toString(), utf8.GetLength(), &w, &h);

					bool sel = (selStart != selEnd && i >= selStart && i < selEnd);
					CDuiColor color = sel ? selectedColor : textColor;
					CDuiRect rcChar(curX, lineY, curX + w, lineY + line.nHeight);
					pRender->DrawText(rcChar, CDuiRect(0, 0, 0, 0), ch, color,
						m_pOwner->GetRuntimeFont(), DT_LEFT | DT_TOP);
					curX += w;
				}
			}
		}
	}
	else
	{
		int cursorPos = GetCharXPos(m_cursorPos);

		if (selStart != selEnd)
		{
			int xStart = GetCharXPos(selStart);
			int xEnd = GetCharXPos(selEnd);
			CDuiRect rcSel;
			rcSel.left = xStart;
			rcSel.right = xEnd;
			CDuiRect rcCaret = GetCaretPos();
			rcSel.top = rcCaret.top;
			rcSel.bottom = rcCaret.bottom;
			pRender->DrawColor(rcSel, CDuiSize(0, 0), selColor);
		}

		int curX = rcText.left;
		int curY = rcText.top;
		if (lineHeight < rcText.GetHeight())
			curY = rcText.top + (rcText.GetHeight() - lineHeight) / 2;

		for (int i = 0; i < displayText.GetLength(); ++i)
		{
			CDuiString ch = displayText.Mid(i, 1);
			CDuiStringUtf8 utf8(ch);
			CDuiSize sz = pRender->GetTextSize(ch.toString(), GetOwner()->GetRuntimeFont(), DT_LEFT | DT_VCENTER);
			if (sz.cy == 0) continue;

			bool selected = (selStart != selEnd && i >= selStart && i < selEnd);
			CDuiColor color = selected ? selectedColor : textColor;
			CDuiRect rcChar = { curX, curY, curX + sz.cx, curY + sz.cy };
			pRender->DrawText(rcChar, CDuiRect(0, 0, 0, 0), ch, color,
				m_pOwner->GetRuntimeFont(), DT_LEFT | DT_TOP);
			curX += sz.cx;
			if (curX > rcText.right) break;
		}
	}

	// IME 组合文本
	if (!m_sComposition.IsEmpty())
	{
		CDuiRect rcCaret = GetCaretPos();
		int baseX = rcCaret.left;
		int baseY = rcCaret.top;

		CDuiSize szCompose = pRender->GetTextSize(m_sComposition, m_pOwner->GetRuntimeFont(), DT_LEFT | DT_VCENTER);
		CDuiRect rcCompose(baseX, baseY, baseX + szCompose.cx, baseY + lineHeight);
		pRender->DrawText(rcCompose, CDuiRect(0, 0, 0, 0), m_sComposition,
			textColor, m_pOwner->GetRuntimeFont(), DT_LEFT | DT_VCENTER);

		int underlineY = rcCompose.bottom - 2;
		int dashLen = 2;
		int gapLen = 2;
		for (int x = rcCompose.left; x < rcCompose.right; x += dashLen + gapLen)
		{
			int endX = x + dashLen;
			if (endX > rcCompose.right) endX = rcCompose.right;
			pRender->DrawLine(x, underlineY, endX, underlineY, 1, textColor);
		}
	}

	// 光标
	if (m_bDrawCaret)
	{
		CDuiRect rcCaret = GetCaretPos();
		int caretX = rcCaret.left;

		if (!m_sComposition.IsEmpty()
			&& m_compositionCursor >= 0
			&& m_compositionCursor <= m_sComposition.GetLength())
		{
			CDuiString leftPart = m_sComposition.Left(m_compositionCursor);
			CDuiSize szLeft = pRender->GetTextSize(leftPart, m_pOwner->GetRuntimeFont(), DT_LEFT | DT_TOP);
			caretX += szLeft.cx;
		}

		rcCaret.left = caretX;
		rcCaret.right = caretX + 1;
		pRender->DrawRect(rcCaret, 1, 0xFF000000);
	}

	pRender->EndPaint();
	return 0;
}

// ================= 键盘 =================

LRESULT CEditWndSdl::OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	if (!m_sComposition.IsEmpty())
	{
		SDL_ClearComposition(m_hWnd);
		m_sComposition.Empty();
		m_compositionCursor = 0;
		Invalidate();
		return 0;
	}

	bool ctrl = GetManager()->IsCtrlKeyDown();
	bool shift = GetManager()->IsShiftKeyDown();

	switch (wParam)
	{
		case VK_LEFT:   MoveCursor(-1, shift); break;
		case VK_RIGHT:  MoveCursor(1, shift); break;
		case VK_HOME:
			if (IsMultiLine() && !ctrl) MoveCursorToLineStart(shift);
			else                        MoveCursorToHome(shift);
			break;
		case VK_END:
			if (IsMultiLine() && !ctrl) MoveCursorToLineEnd(shift);
			else                        MoveCursorToEnd(shift);
			break;
		case VK_UP:
			if (IsMultiLine()) MoveCursorUp(shift);
			break;
		case VK_DOWN:
			if (IsMultiLine()) MoveCursorDown(shift);
			break;
		case VK_BACK:   DeleteBackward(); break;
		case VK_DELETE: DeleteForward(); break;
		case VK_RETURN:
			if (IsMultiLine() && IsWantReturn())
				InsertText(_T("\n"));
			else
				GetOwner()->GetManager()->SendNotify(m_pOwner, DUI_MSGTYPE_RETURN);
			break;
		case 'A':
			if (ctrl) SelectAll();
			break;
		case 'C':
			if (ctrl) CopyToClipboard();
			break;
		case 'X':
			if (ctrl) CutToClipboard();
			break;
		case 'V':
			if (ctrl) PasteFromClipboard();
			break;
		default:
			break;
	}
	Invalidate();
	return 0;
}

LRESULT CEditWndSdl::OnChar(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	return 0;
}

// ================= 鼠标 =================

LRESULT CEditWndSdl::OnLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	CDuiPoint pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
	int newPos = GetCharPosFromPoint(pt);
	if (GetManager()->IsShiftKeyDown())
	{
		MoveCursor(newPos - m_cursorPos, true);
	}
	else
	{
		m_cursorPos = newPos;
		m_selStart = m_selEnd = m_cursorPos;
		m_bDragging = true;
		GetManager()->SetCapture();
	}
	ResetCaretBlink();
	Invalidate();
	return 0;
}

LRESULT CEditWndSdl::OnLButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	if (m_bDragging)
	{
		m_bDragging = false;
		GetManager()->ReleaseCapture();

		CDuiPoint pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
		int newPos = GetCharPosFromPoint(pt);
		if (m_selStart == m_selEnd)
			m_selStart = m_cursorPos;
		m_selEnd = newPos;
		Invalidate();
	}
	return 0;
}

LRESULT CEditWndSdl::OnLButtonDBClick(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	if (GetManager()->IsCaptured())
		GetManager()->ReleaseCapture();
	m_bDragging = false;

	SelectAll();
	ResetCaretBlink();
	Invalidate();
	return 0;
}

LRESULT CEditWndSdl::OnMouseMove(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	if (!m_bDragging) return 0;

	CDuiPoint pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
	int newPos = GetCharPosFromPoint(pt);
	if (newPos != m_selEnd)
	{
		if (m_selStart == m_selEnd)
			m_selStart = m_cursorPos;
		m_selEnd = newPos;
		Invalidate();
	}
	return 0;
}

// ================= 焦点 / 定时器 =================

LRESULT CEditWndSdl::OnSetFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	m_bDragging = false;
	if (GetManager()->IsCaptured())
		GetManager()->ReleaseCapture();
	m_selStart = m_selEnd = m_cursorPos;

	SDL_StartTextInput(m_hWnd);

	CDuiRect rcCaret = GetCaretPos();
	SDL_Rect rc = rcCaret.ToSDL_Rect();
	SDL_Rect rcArea = CalculateCandidatePosition(m_hWnd, &rc, 0);
	SDL_SetTextInputArea(m_hWnd, &rcArea, 0);

	ResetCaretBlink();
	GetManager()->SetCursor(DUI_IBEAM);
	return 0;
}

LRESULT CEditWndSdl::OnKillFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	m_bDragging = false;
	if (GetManager()->IsCaptured())
		GetManager()->ReleaseCapture();

	m_selStart = m_selEnd = m_cursorPos;
	Invalidate();   // 让销毁前的最后一帧不画选区

	// 关闭光标闪烁
	GetManager()->KillTimer(m_pOwner, m_caretTimerID);
	// 清除输入
	SDL_ClearComposition(m_hWnd);
	// 清除文本输入区域设置
	SDL_SetTextInputArea(m_hWnd, NULL, 0);
	// 停止文本输入事件
	SDL_StopTextInput(m_hWnd);

	// 清空组合文本
	m_sComposition.Empty();
	m_compositionCursor = 0;

	GetManager()->SetCursor(DUI_ARROW);
	m_pOwner->GetManager()->SetFocus(NULL);
	Close();
	return 0;
}

LRESULT CEditWndSdl::OnTimer(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	m_bDrawCaret = !m_bDrawCaret;
	Invalidate();
	return 0;
}

// ================= 编辑操作 =================

void CEditWndSdl::InsertText(const CDuiString& text)
{
	if (IsReadOnly()) return;

	const bool numberOnly = IsNumberOnly();
	const bool lower = IsLowerCase();
	const bool upper = IsUpperCase();
	CDuiString filtered;
	for (int i = 0; i < text.GetLength(); ++i)
	{
		TCHAR ch = text[i];
		if (numberOnly && (ch < _T('0') || ch > _T('9'))) continue;
		if (lower)      ch = (TCHAR)_totlower(ch);
		else if (upper) ch = (TCHAR)_totupper(ch);
		filtered += ch;
	}
	if (filtered.IsEmpty()) return;

	int selLen = MAX(m_selStart, m_selEnd) - MIN(m_selStart, m_selEnd);
	UINT maxChar = GetMaxChar();
	if (maxChar > 0)
	{
		int remain = (int)maxChar - m_sText.GetLength() + selLen;
		if (remain <= 0) return;
		if (filtered.GetLength() > remain)
			filtered = filtered.Left(remain);
	}

	if (m_selStart != m_selEnd)
	{
		int start = MIN(m_selStart, m_selEnd);
		int end = MAX(m_selStart, m_selEnd);
		m_sText.Delete(start, end - start);
		m_cursorPos = start;
		m_selStart = m_selEnd = m_cursorPos;
	}

	m_sText.Insert(m_cursorPos, filtered);
	m_cursorPos += filtered.GetLength();
	m_selStart = m_selEnd = m_cursorPos;

	m_bLayoutDirty = true;
	EnsureCaretVisible();

	SetOwnerText(m_sText);
	GetManager()->SendNotify(m_pOwner, DUI_MSGTYPE_TEXTCHANGED);
}

void CEditWndSdl::DeleteBackward()
{
	if (IsReadOnly()) return;
	if (m_selStart != m_selEnd)
	{
		DeleteSelection();
		return;
	}
	if (m_cursorPos > 0)
	{
		m_sText.Delete(m_cursorPos - 1, 1);
		m_cursorPos--;
		m_selStart = m_selEnd = m_cursorPos;

		m_bLayoutDirty = true;
		EnsureCaretVisible();

		SetOwnerText(m_sText);
		GetOwner()->GetManager()->SendNotify(m_pOwner, DUI_MSGTYPE_TEXTCHANGED);
	}
}

void CEditWndSdl::DeleteForward()
{
	if (IsReadOnly()) return;
	if (m_selStart != m_selEnd)
	{
		DeleteSelection();
		return;
	}
	if (m_cursorPos < m_sText.GetLength())
	{
		m_sText.Delete(m_cursorPos, 1);
		m_selStart = m_selEnd = m_cursorPos;

		m_bLayoutDirty = true;
		EnsureCaretVisible();

		SetOwnerText(m_sText);
		GetOwner()->GetManager()->SendNotify(m_pOwner, DUI_MSGTYPE_TEXTCHANGED);
	}
}

void CEditWndSdl::DeleteSelection()
{
	if (m_selStart == m_selEnd) return;
	int start = MIN(m_selStart, m_selEnd);
	int end = MAX(m_selStart, m_selEnd);
	m_sText.Delete(start, end - start);
	m_cursorPos = start;
	m_selStart = m_selEnd = m_cursorPos;

	m_bLayoutDirty = true;
	EnsureCaretVisible();

	SetOwnerText(m_sText);
	GetOwner()->GetManager()->SendNotify(m_pOwner, DUI_MSGTYPE_TEXTCHANGED);
}

void CEditWndSdl::MoveCursor(int delta, bool extendSelection)
{
	int newPos = m_cursorPos + delta;
	newPos = MAX(0, MIN(newPos, m_sText.GetLength()));
	if (extendSelection)
	{
		if (m_selStart == m_selEnd)
			m_selStart = m_cursorPos;
		m_selEnd = newPos;
	}
	else
	{
		m_selStart = m_selEnd = newPos;
	}
	m_cursorPos = newPos;

	ResetCaretBlink();
	EnsureCaretVisible();
	Invalidate();
}

void CEditWndSdl::MoveCursorToHome(bool extendSelection)
{
	MoveCursor(-m_cursorPos, extendSelection);
}

void CEditWndSdl::MoveCursorToEnd(bool extendSelection)
{
	MoveCursor(m_sText.GetLength() - m_cursorPos, extendSelection);
}

void CEditWndSdl::MoveCursorToLineStart(bool extendSelection)
{
	BuildLineLayout();
	int li = GetLineIndex(m_cursorPos);
	int target = m_lines[li].nStart;
	MoveCursor(target - m_cursorPos, extendSelection);
}

void CEditWndSdl::MoveCursorToLineEnd(bool extendSelection)
{
	BuildLineLayout();
	int li = GetLineIndex(m_cursorPos);
	int target = m_lines[li].nEnd;
	MoveCursor(target - m_cursorPos, extendSelection);
}

void CEditWndSdl::MoveCursorUp(bool extendSelection)
{
	BuildLineLayout();
	int li = GetLineIndex(m_cursorPos);
	if (li <= 0) return;
	int target = CalcPosInLine(li - 1, m_cursorPos);
	MoveCursor(target - m_cursorPos, extendSelection);
}

void CEditWndSdl::MoveCursorDown(bool extendSelection)
{
	BuildLineLayout();
	int li = GetLineIndex(m_cursorPos);
	if (li >= (int)m_lines.size() - 1) return;
	int target = CalcPosInLine(li + 1, m_cursorPos);
	MoveCursor(target - m_cursorPos, extendSelection);
}

void CEditWndSdl::SelectAll()
{
	m_selStart = 0;
	m_selEnd = m_sText.GetLength();
	m_cursorPos = m_selEnd;

	EnsureCaretVisible();
	Invalidate();
}

void CEditWndSdl::CopyToClipboard()
{
	if (m_selStart != m_selEnd)
	{
		int start = MIN(m_selStart, m_selEnd);
		int end = MAX(m_selStart, m_selEnd);
		CDuiString selected = m_sText.Mid(start, end - start);
		CDuiStringUtf8 utf8(selected);
		SDL_SetClipboardText(utf8.toString());
	}
}

void CEditWndSdl::CutToClipboard()
{
	if (IsReadOnly()) return;
	CopyToClipboard();
	DeleteSelection();
}

void CEditWndSdl::PasteFromClipboard()
{
	if (IsReadOnly()) return;
	char* utf8 = SDL_GetClipboardText();
	if (utf8)
	{
		CDuiString text = CDuiStringUtf8(utf8);
		SDL_free(utf8);
		InsertText(text);
	}
}

// ================= 位置查询 =================

int CEditWndSdl::GetCharPosFromPoint(const CDuiPoint& pt)
{
	CDuiRect rcClient;
	GetClientRect(&rcClient);
	// 【修复】文本编辑区就是子窗口客户区，pt 已相对客户区

	if (!IsMultiLine())
	{
		int x = pt.x;
		if (x <= 0) return 0;

		UIFont* pFont = m_pOwner->GetRuntimeFont();
		TTF_Font* ttfFont = pFont ? (TTF_Font*)pFont->GetHandle() : NULL;
		if (!ttfFont) return 0;

		CDuiString displayText = m_sText;
		if (IsPasswordMode())
		{
			CDuiString masked;
			for (int i = 0; i < displayText.GetLength(); ++i)
				masked += GetPasswordChar();
			displayText = masked;
		}

		int curX = 0;
		for (int i = 0; i < displayText.GetLength(); ++i)
		{
			CDuiString ch = displayText.Mid(i, 1);
			CDuiStringUtf8 utf8(ch);
			int w, h;
			TTF_GetStringSize(ttfFont, utf8.toString(), utf8.GetLength(), &w, &h);
			if (x < curX + w / 2) return i;
			curX += w;
		}
		return displayText.GetLength();
	}

	// 多行
	BuildLineLayout();
	if (m_lines.empty()) return 0;

	int y = pt.y + m_nScrollY;
	int li = (int)m_lines.size() - 1;
	for (int i = 0; i < (int)m_lines.size(); ++i)
	{
		if (y >= m_lines[i].y && y < m_lines[i].y + m_lines[i].nHeight)
		{
			li = i;
			break;
		}
	}
	const TextLine& line = m_lines[li];

	int x = pt.x;
	if (x <= 0) return line.nStart;

	UIFont* pFont = m_pOwner->GetRuntimeFont();
	TTF_Font* ttfFont = pFont ? (TTF_Font*)pFont->GetHandle() : NULL;
	if (!ttfFont) return line.nStart;

	int curX = 0;
	for (int i = line.nStart; i < line.nEnd; ++i)
	{
		CDuiString ch = m_sText.Mid(i, 1);
		if (IsPasswordMode()) ch = CDuiString(GetPasswordChar());
		CDuiStringUtf8 utf8(ch);
		int w, h;
		TTF_GetStringSize(ttfFont, utf8.toString(), utf8.GetLength(), &w, &h);
		if (x < curX + w / 2) return i;
		curX += w;
	}
	return line.nEnd;
}

int CEditWndSdl::GetCharXPos(int charIndex)
{
	// 【修复】文本起始 X 就是子窗口客户区 0 点，不再加 padding.left
	if (charIndex <= 0) return 0;

	CDuiString textBefore = m_sText.Left(charIndex);
	if (IsPasswordMode())
	{
		CDuiString masked;
		for (int i = 0; i < textBefore.GetLength(); ++i)
			masked += GetPasswordChar();
		textBefore = masked;
	}

	UIFont* pFont = m_pOwner->GetRuntimeFont();
	TTF_Font* ttfFont = pFont ? (TTF_Font*)pFont->GetHandle() : NULL;
	if (!ttfFont) return 0;

	CDuiStringUtf8 utf8(textBefore);
	int w, h;
	TTF_GetStringSize(ttfFont, utf8.toString(), utf8.GetLength(), &w, &h);
	return w;
}

CDuiRect CEditWndSdl::GetCaretPos()
{
	CDuiRect rcCaret;
	CDuiRect rcClient;
	GetClientRect(&rcClient);
	// 【修复】不再 SetPadding

	if (!IsMultiLine())
	{
		int x = GetCharXPos(m_cursorPos);
		int caretHeight = GetLineHeight() + 6;
		if (caretHeight > rcClient.GetHeight()) caretHeight = rcClient.GetHeight();

		int top = rcClient.top + (rcClient.GetHeight() - caretHeight) / 2;
		rcCaret.SetRect(x, top, x + 1, top + caretHeight);
		return rcCaret;
	}

	BuildLineLayout();
	if (m_lines.empty())
	{
		rcCaret.SetRect(0, 0, 1, GetLineHeight());
		return rcCaret;
	}

	int li = GetLineIndex(m_cursorPos);
	const TextLine& line = m_lines[li];
	int x = GetLineXPos(line, m_cursorPos);
	int yTop = line.y - m_nScrollY;

	rcCaret.SetRect(x, yTop, x + 1, yTop + line.nHeight);
	return rcCaret;
}

void CEditWndSdl::ResetCaretBlink()
{
	m_bDrawCaret = true;
	GetManager()->KillTimer(m_pOwner, m_caretTimerID);
	GetManager()->SetTimer(m_pOwner, m_caretTimerID, 800);
}
} // namespace DuiLib
#endif // DUILIB_SDL