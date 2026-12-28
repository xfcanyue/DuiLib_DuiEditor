#pragma once

#ifndef WIN_IMPL_BASE_HPP
#define WIN_IMPL_BASE_HPP

#ifdef DUILIB_WIN32
namespace DuiLib
{
class UILIB_API WindowImplBase
	: public CWindowWin32
	, public CNotifyPump
	, public INotifyUI
	, public IMessageFilterUI
{
public:
	WindowImplBase();
	virtual ~WindowImplBase(){};
	// 只需主窗口重写（初始化资源与多语言接口）
	virtual void InitResource(){};
	// 每个窗口都可以重写
	virtual void __InitWindow(){};
	virtual void OnFinalMessage( HWND hWnd ) override;
	virtual void Notify(TNotifyUI& msg) override;

	//modify by liqs99
	//DUI_DECLARE_MESSAGE_MAP()
	//virtual void OnClick(TNotifyUI& msg);
	virtual uiBool IsInStaticControl(CControlUI *pControl);
protected:
	std::vector<CDuiString> m_vctStaticName;
protected:
	virtual CDuiString GetSkinFile() = 0;
	virtual LPCTSTR GetWindowClassName(void) const override = 0 ;
	virtual LPCTSTR GetManagerName() { return NULL; }
	virtual LRESULT ResponseDefaultKeyEvent(WPARAM wParam) override;

public:
	virtual UINT GetClassStyle() const override;
	virtual CControlUI* CreateControl(LPCTSTR pstrClass);

	virtual LRESULT MessageHandler(UINT uMsg, WPARAM wParam, LPARAM /*lParam*/, bool& /*bHandled*/) override;
	virtual LRESULT OnClose(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, uiBool& bHandled) override;
	virtual LRESULT OnDestroy(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, uiBool& bHandled) override;

#if defined(WIN32) && !defined(UNDER_CE)
	virtual LRESULT OnNcActivate(UINT /*uMsg*/, WPARAM wParam, LPARAM /*lParam*/, uiBool& bHandled) override;
	virtual LRESULT OnNcCalcSize(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnNcPaint(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, uiBool& /*bHandled*/) override;
	virtual LRESULT OnNcHitTest(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnGetMinMaxInfo(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnMouseWheel(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, uiBool& bHandled) override;
	virtual LRESULT OnMouseHover(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
#endif
	virtual LRESULT OnSize(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnChar(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnSysCommand(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnKeyDown(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, uiBool& bHandled) override;
	virtual LRESULT OnKillFocus(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, uiBool& bHandled) override;
	virtual LRESULT OnSetFocus(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, uiBool& bHandled) override;
	virtual LRESULT OnLButtonDown(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, uiBool& bHandled) override;
	virtual LRESULT OnLButtonUp(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, uiBool& bHandled) override;
	virtual LRESULT OnMouseMove(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, uiBool& bHandled) override;
	virtual LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) override;
	virtual LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LONG GetStyle();
};
} // namespace DuiLib

#endif //#ifdef DUILIB_WIN32
#endif // WIN_IMPL_BASE_HPP

