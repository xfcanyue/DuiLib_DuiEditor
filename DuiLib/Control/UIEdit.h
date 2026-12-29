#ifndef __UIEDIT_H__
#define __UIEDIT_H__

#pragma once

namespace DuiLib
{
class CEditWnd;
class UILIB_API CEditUI : public CLabelUI
{
	DECLARE_DUICONTROL(CEditUI)
	friend class CEditWnd;
public:
	CEditUI();
	virtual ~CEditUI();

	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;
	virtual UINT GetControlFlags() const override;

	void SetMaxChar(UINT uMax);
	virtual void SetReadOnly(bool bReadOnly) override;
	UINT GetMaxChar()							{ return m_uMaxChar; }
	void SetPasswordMode(bool bPasswordMode)	{ m_bPasswordMode = bPasswordMode; }
	bool IsPasswordMode() const					{ return m_bPasswordMode; }
	void SetPasswordChar(TCHAR cPasswordChar)	{ m_cPasswordChar = cPasswordChar; }
	TCHAR GetPasswordChar() const				{ return m_cPasswordChar; }
	void SetNumberOnly(bool bNumberOnly)		{ m_bNumberOnly = bNumberOnly; }
	bool IsNumberOnly() const					{ return m_bNumberOnly; }
	void SetLowerCase(bool bLowerCase)			{ m_bLowerCase = bLowerCase; }
	bool IsLowerCase() const					{ return m_bLowerCase; }
	void SetUpperCase(bool bUpperCase)			{ m_bUpperCase = bUpperCase; }
	bool IsUpperCase() const					{ return m_bUpperCase; }
	void SetMultiLine(bool bMultiLine)			{ m_bMultiLine = bMultiLine; }
	bool IsMultiLine() const					{ return m_bMultiLine; }
	void SetWantReturn(bool bWantReturn = true) { m_bWantReturn = bWantReturn; }
	bool IsWantReturn()							{ return m_bWantReturn; }

	void SetNativeEditBkColor(CDuiColor dwColor);
	CDuiColor GetNativeEditBkColor() const			{ return m_dwEditbkColor; }
	void SetNativeEditTextColor(CDuiColor dwColor);
	CDuiColor GetNativeEditTextColor() const		{ return m_dwEditTextColor; }

	bool IsAutoSelAll()							{ return m_bAutoSelAll; }
	void SetAutoSelAll(bool bAutoSelAll)		{ m_bAutoSelAll = bAutoSelAll; }

	void SetTipValue(LPCTSTR pStrTipValue)		{ m_sTipValue = pStrTipValue; }
	CDuiString GetTipValue()					{ return m_sTipValue; }
	void SetTipValueColor(CDuiColor dwColor)		{ m_dwTipValueColor = dwColor; }
	CDuiColor GetTipValueColor()					{ return m_dwTipValueColor; }

	virtual CDuiString GetText() const override;
	virtual void SetText(LPCTSTR pstrText) override;

	void SetSel(long nStartChar, long nEndChar);
	void SetSelAll();
	void SetReplaceSel(LPCTSTR lpszReplace);

#ifdef DUILIB_WIN32
	// 借用句柄，编辑框失焦或销毁后可能失效。
	HWND GetNativeEditWindow() const;
	virtual void SetFocus() override;
	virtual void SetFont(LPCTSTR index) override;
#endif
	// 分层窗口在不触发布局的情况下移动后，也需同步编辑框位置。
	void UpdateNativeWindowPosition();
	virtual void SetPos(CDuiRect rc, bool bNeedInvalidate = true) override;
	virtual void Move(CDuiSize szOffset, bool bNeedInvalidate = true) override;
	virtual CDuiSize EstimateSize(CDuiSize szAvailable) override;
	virtual void DoEvent(TEventUI& event) override;
	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;

	virtual void PaintText(UIRender *pRender) override;

	virtual bool OnEnableResponseDefaultKeyEvent(WPARAM wParam) override;
protected:
	void FocusEditor();
	CEditWnd* m_pWindow;

	UINT m_uMaxChar;
	bool m_bPasswordMode;
	bool m_bAutoSelAll;
	TCHAR m_cPasswordChar;
	bool m_bNumberOnly;
	bool m_bLowerCase;
	bool m_bUpperCase;
	bool m_bMultiLine;
	bool m_bWantReturn;

	CDuiString m_sTipValue;
	CDuiColor m_dwTipValueColor;
	CDuiColor m_dwEditbkColor;
	CDuiColor m_dwEditTextColor;
};

//////////////////////////////////////////////////////////////////////////
class UILIB_API CEditWnd
{
public:
	CEditWnd(CControlUI *pOwner);
	virtual ~CEditWnd();

	CControlUI *GetOwner() const	{ return m_pOwner; }

	virtual void Init() = 0;
	virtual UIWND  GetHWND() = 0;
	virtual CDuiRect CalPos() = 0;
	virtual uiBool SetWindowPos(int x, int y, int cx, int cy, UINT uFlags) = 0;

	virtual void SetEditText(LPCTSTR sText) = 0;
	virtual void SetOwnerText(LPCTSTR sText);

	virtual void SetSel(long nStartChar, long nEndChar) = 0;
	virtual void SetSelAll() { SetSel(0, -1); }
	virtual bool GetSel(long& nStartChar, long& nEndChar) { return false; }
	virtual void ReplaceSel(LPCTSTR lpszReplace) = 0;
	virtual bool GetCaretPos(CDuiRect& rcCaret) { return false; }

	UINT GetMaxChar();
	bool IsReadOnly() const;
	bool IsPasswordMode() const;
	TCHAR GetPasswordChar() const;
	bool IsNumberOnly() const;
	bool IsLowerCase() const;
	bool IsUpperCase() const;
	bool IsMultiLine() const;
	bool IsWantReturn();
	CDuiColor GetNativeEditBkColor() const;
	CDuiColor GetNativeEditTextColor() const;
	bool IsAutoSelAll();
protected:
	CControlUI* m_pOwner;
};

} // namespace DuiLib
#endif // __UIEDIT_H__

