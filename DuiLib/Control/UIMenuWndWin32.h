// UIMenuWndWin32.h
#ifndef __UIMENU_WND_WIN32_H__
#define __UIMENU_WND_WIN32_H__

#pragma once

#ifdef DUILIB_WIN32
#include "UIMenuWnd.h"

namespace DuiLib {

class UILIB_API CMenuWndWin32 : public CMenuWnd, public CWindowWin32
{
public:
    CMenuWndWin32();
protected:
    virtual ~CMenuWndWin32();

public:
    virtual void Close(UINT nRet = IDOK) override;
    virtual UIWND GetHWND() override { return CWindowWin32::GetHWND(); }
    virtual CWindowWnd* GetWindowWnd() override { return this; }
    virtual void ShowWindow(bool bShow = true, bool bTakeFocus = true) override
    { CWindowWin32::ShowWindow(bShow, bTakeFocus); }
    virtual uiBool SetWindowPos(int x, int y, int cx, int cy, UINT uFlags) override
    { return CWindowWin32::SetWindowPos(x, y, cx, cy, uFlags); }
    virtual uiBool GetWindowRect(LPRECT lpRect) override
    { return CWindowWin32::GetWindowRect(lpRect); }
    virtual CPaintManagerUI* GetPaintManager() override { return &m_pm; }
    virtual LPCTSTR GetWindowClassName() const override { return _T("DuiMenuWnd"); }

	virtual void OnFinalMessage(UIWND hWnd) override
	{
		CMenuWnd::OnMenuFinalMessage(hWnd);
	}

    virtual void ResizeMenu() override;
    virtual void ResizeSubMenu() override;

    virtual LRESULT OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
    virtual LRESULT OnKillFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
    virtual LRESULT OnSize(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
    virtual LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) override;

protected:
    virtual void DoCreate(CPaintManagerUI* pMainPaintManager) override;
};

} // namespace DuiLib
#endif
#endif