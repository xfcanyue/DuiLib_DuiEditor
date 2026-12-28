#ifndef __UIIPADDRESS_WND_WIN32_H__
#define __UIIPADDRESS_WND_WIN32_H__

#pragma once

#ifdef DUILIB_WIN32
namespace DuiLib
{

class CIPAddressWndWin32 : public CIPAddressWnd, public CWindowWin32
{
public:
	CIPAddressWndWin32(CIPAddressUI* pOwner);
	
	virtual void Init() override;
	virtual UIWND GetHWND() override { return CWindowWin32::GetHWND(); }
	virtual void ShowWindow(bool bShow = true, bool bTakeFocus = true) override 
	{ CWindowWin32::ShowWindow(bShow, bTakeFocus); }
	virtual void Close(UINT nRet = IDOK) override { CWindowWin32::Close(nRet); }
	virtual uiBool SetWindowPos(int x, int y, int cx, int cy, UINT uFlags) override;
	virtual LPCTSTR GetWindowClassName() const override { return _T("IPAddressWnd"); }
	virtual LPCTSTR GetSuperClassName() const override { return WC_IPADDRESS; }

	virtual void OnFinalMessage(HWND hWnd) override;

	virtual LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;

	static DWORD GetLocalIpAddress();
protected:
	HBRUSH m_hBkBrush;
	CStdRefPtr<UIFont> m_font;
	UINT m_uFontDpi;			//克隆字体时使用的 DPI
	void RefreshFontByDpi();	//DPI 变化后重新克隆字体并同步到原生窗口
	CDuiColor GetOwnerBkColor() const;		//宿主背景色，未设置时回落白色
	CDuiColor GetOwnerTextColor() const;	//宿主文字色，未设置时回落黑色
	HBRUSH GetBkBrush();					//按宿主背景色惰性创建画刷
	void PaintClient(HDC hDC);				//按主题色绘制背景与字段间的分隔点
	void CenterFields();					//按字体高度把 4 个字段垂直居中
};

} // namespace DuiLib //#ifdef DUILIB_WIN32
#endif // DUILIB_WIN32
#endif // __UIEDIT_WND_WIN32_H__
