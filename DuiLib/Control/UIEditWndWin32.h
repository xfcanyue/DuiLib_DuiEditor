#ifndef __UIEDIT_WND_WIN32_H__
#define __UIEDIT_WND_WIN32_H__

#pragma once

#ifdef DUILIB_WIN32
namespace DuiLib
{
class CEditWndWin32 : public CWindowWin32, public CEditWnd
{
public:
	CEditWndWin32(CControlUI *pOwner);

	virtual void Init() override;
	virtual UIWND  GetHWND() override;
	virtual CDuiRect CalPos() override;
	virtual uiBool SetWindowPos(int x, int y, int cx, int cy, UINT uFlags) override;

	void UpdateBrush();

	virtual void SetEditText(LPCTSTR sText) override;

	virtual void SetSel(long nStartChar, long nEndChar) override;
	virtual bool GetSel(long& nStartChar, long& nEndChar) override;
	virtual void ReplaceSel(LPCTSTR lpszReplace) override;
	virtual bool GetCaretPos(CDuiRect& rcCaret) override;

	virtual LPCTSTR GetWindowClassName() const override;
	virtual LPCTSTR GetSuperClassName() const override;
	virtual void OnFinalMessage(HWND hWnd) override;

	virtual LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) override;
	virtual LRESULT OnKillFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	LRESULT OnEditChanged(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled);

protected:
	enum {
		DEFAULT_TIMERID = 20,
		CLOSE_IF_UNFOCUSED = WM_APP + 0x351,
	};

	CDuiColor m_solidColor;
	bool m_bDrawCaret;
	bool m_initializing;
	bool m_hasClip;
	RECT m_clipRect;
	CStdRefPtr<UIFont> m_font;
	CStdRefPtr<UIBitmap> m_bmpBrush;
	CStdRefPtr<UIBrush> m_brush;

	UINT m_uFontDpi;			//克隆字体时使用的 DPI
	void RefreshFont();
	void UpdateClip(const CDuiRect& full);
};
} // namespace DuiLib
#endif // #ifdef DUILIB_WIN32
#endif // __UIEDIT_H__
