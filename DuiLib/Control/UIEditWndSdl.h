#ifndef __UIEDIT_WND_SDL_H__
#define __UIEDIT_WND_SDL_H__

#pragma once

#ifdef DUILIB_SDL

#include <vector>

namespace DuiLib
{
class CEditWndSdl : public CEditWnd, public CWindowSdl
{
public:
	CEditWndSdl(CControlUI* pOwner);
	virtual ~CEditWndSdl();

	virtual void Init() override;
	virtual UIWND  GetHWND() override;
	virtual CDuiRect CalPos() override;
	virtual uiBool SetWindowPos(int x, int y, int cx, int cy, UINT uFlags) override;
	virtual void SetEditText(LPCTSTR sText) override;

	virtual void SetSel(long nStartChar, long nEndChar) override;
	virtual bool GetSel(long& nStartChar, long& nEndChar) override;
	virtual void ReplaceSel(LPCTSTR lpszReplace) override;
	virtual bool GetCaretPos(CDuiRect& rcCaret) override;

	virtual void OnFinalMessage(UIWND hWnd) override;
	virtual uiBool OnSdlEvent(const void* pEvent) override;

protected:
	virtual LRESULT OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnPaint(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnChar(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnLButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnLButtonDBClick(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnMouseMove(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnSetFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnKillFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnTimer(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;

	// 编辑操作
	void InsertText(const CDuiString& text);
	void DeleteBackward();
	void DeleteForward();
	void DeleteSelection();
	void MoveCursor(int delta, bool extendSelection);
	void MoveCursorToHome(bool extendSelection);
	void MoveCursorToEnd(bool extendSelection);
	void SelectAll();
	void CopyToClipboard();
	void CutToClipboard();
	void PasteFromClipboard();

	// 辅助函数
	int GetCharPosFromPoint(const CDuiPoint& pt);
	int GetCharXPos(int charIndex);
	CDuiRect GetCaretPos();
	void ResetCaretBlink();

	// ===== 多行相关 =====
	struct TextLine
	{
		int nStart;    // 行首字符索引（含）
		int nEnd;      // 行尾字符的后一个索引（不含）
		int y;         // 客户端坐标系下的行顶 Y（未应用滚动）
		int nHeight;   // 行高
	};

	void BuildLineLayout();
	int  GetLineIndex(int charIndex);
	int  GetLineXPos(const TextLine& line, int charIndex);
	int  CalcPosInLine(int targetLine, int srcCharIndex);
	void MoveCursorToLineStart(bool extendSelection);
	void MoveCursorToLineEnd(bool extendSelection);
	void MoveCursorUp(bool extendSelection);
	void MoveCursorDown(bool extendSelection);
	void EnsureCaretVisible();
	void ClampScroll();
	int  GetLineHeight();
	int  GetMultiLineHeight();

private:
	CDuiString m_sText;    // 当前编辑的文本
	int m_cursorPos;       // 光标位置（字符索引）
	int m_selStart;        // 选择起点
	int m_selEnd;          // 选择终点
	bool m_bDrawCaret;     // 光标是否显示（闪烁）
	UINT m_caretTimerID;   // 光标闪烁定时器 ID
	bool m_bDragging;

	CDuiString m_sComposition;  // 当前 IME 组合字符串（预编辑文本）
	int m_compositionCursor;    // 组合字符串中的光标位置

	// 多行缓存
	std::vector<TextLine> m_lines;
	bool m_bLayoutDirty;
	int  m_nScrollY;
};
} // namespace DuiLib
#endif // DUILIB_SDL
#endif // __UIEDIT_WND_SDL_H__