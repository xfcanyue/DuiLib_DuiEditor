#pragma once
#include "UIWindow.h"
#include "UITrackerMuliti.h"
#include <list>
// CUIWindowEx

class CUIWindowDesignView : public CUIWindow, public WindowImplBase
{
public:
	CUIWindowDesignView();
	virtual ~CUIWindowDesignView();
	virtual CDuiString GetSkinFolder() { return _T(""); }
	virtual CDuiString GetSkinFile() { return _T(""); }
	virtual LPCTSTR GetWindowClassName(void) const { return _T("UIWindowEx"); }

	virtual CPaintManagerUI *GetManager() { return &m_pm; }

	virtual HWND GetSafeHwnd() { return GetHWND(); }
	virtual HWND CreateUiWindow(HWND hwndParent, LPCTSTR pstrWindowName,DWORD dwStyle, DWORD dwExStyle) 
	{ return Create(hwndParent, pstrWindowName, dwStyle, dwExStyle, 0, 0, 0, 0); }
public:
	CUITrackerMuliti m_tracker;
	CContainerUI *m_pDragToControl;
	CRect m_rcHot;
	CStdRefPtr<UIRender> m_pRender;
public:
	BOOL OnDragingFromToolBox(CPoint point);
	void OnDragEndFromToolBox();
	void AddNewControlFromToolBox(CControlUI *pCurControl, CDuiXmlNode nodeToolBox, CRect rc);
	std::list<CControlUI *>	m_listTrackerSeleted;
	void OnSelectingControl(CControlUI *pControl, const CRect &rcTracker);
	void ResizeWindow();
public:
	virtual LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);
	virtual LRESULT OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	virtual LRESULT OnDestroy(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	virtual LRESULT OnKillFocus(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& bHandled);
	virtual LRESULT OnSetFocus(UINT /*uMsg*/, WPARAM /*wParam*/, LPARAM /*lParam*/, BOOL& bHandled);
	virtual LRESULT OnChar(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	virtual LRESULT OnPaint(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	virtual LRESULT OnLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	virtual LRESULT OnRButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	virtual LRESULT OnMouseMove(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	virtual LRESULT OnSetCursor(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	virtual LRESULT OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
};


