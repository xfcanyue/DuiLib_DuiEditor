#ifndef __UIDATETIME_WND_WIN32_H__
#define __UIDATETIME_WND_WIN32_H__

#pragma once

#ifdef DUILIB_WIN32
namespace DuiLib
{
class CDateTimeWndWin32 : public CDateTimeWnd, public CWindowWin32
{
public:
	CDateTimeWndWin32(CDateTimeUI* pOwner);

	virtual void Init(CDuiRect rcBase, UINT uFormatStyle) override;
	virtual UIWND GetHWND() override { return CWindowWin32::GetHWND(); }
	virtual void ShowWindow(bool bShow = true, bool bTakeFocus = true) override
	{
		CWindowWin32::ShowWindow(bShow, bTakeFocus);
	}
	virtual void Close(UINT nRet = IDOK) override { CWindowWin32::Close(nRet); }
	virtual uiBool SetWindowPos(int x, int y, int cx, int cy, UINT uFlags) override;

	virtual LPCTSTR GetWindowClassName() const override { return _T("DateTimeWnd"); }
	virtual LPCTSTR GetSuperClassName() const override { return DATETIMEPICK_CLASS; }

	virtual void OnFinalMessage(HWND hWnd) override;

	virtual LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) override;
protected:
	bool m_bDropOpen;
	CStdRefPtr<UIFont> m_font;
	UINT m_uFontDpi;			//克隆字体时使用的 DPI
	void RefreshFontByDpi();	//DPI 变化后重新克隆字体并同步到原生窗口
};
} // namespace DuiLib
#endif // #ifdef DUILIB_WIN32
#endif // __UIDATETIME_H__

