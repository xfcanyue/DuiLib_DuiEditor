// UIMenuWndSdl.h
#ifndef __UIMENU_WND_SDL_H__
#define __UIMENU_WND_SDL_H__

#pragma once

#ifdef DUILIB_SDL
#include "UIMenuWnd.h"

namespace DuiLib {

class UILIB_API CMenuWndSdl : public CMenuWnd, public CWindowSdl
{
public:
    CMenuWndSdl();
protected:
    virtual ~CMenuWndSdl();

public:
    virtual void Close(UINT nRet = IDOK) override;
	virtual UIWND GetHWND() override { return CWindowSdl::GetHWND(); }
	virtual CWindowWnd* GetWindowWnd() override { return this; }
    virtual void ShowWindow(bool bShow = true, bool bTakeFocus = true) override
    { CWindowSdl::ShowWindow(bShow, bTakeFocus); }
    virtual uiBool SetWindowPos(int x, int y, int cx, int cy, UINT uFlags) override
    { return CWindowSdl::SetWindowPos(x, y, cx, cy, uFlags); }
    virtual uiBool GetWindowRect(LPRECT lpRect) override
    { return CWindowSdl::GetWindowRect(lpRect); }
    virtual CPaintManagerUI* GetPaintManager() override { return &m_pm; }

	virtual void OnFinalMessage(UIWND hWnd) override
	{
		CMenuWnd::OnMenuFinalMessage(hWnd);
	}

    virtual void ResizeMenu() override;
    virtual void ResizeSubMenu() override;

    virtual LRESULT OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
    virtual LRESULT OnKillFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
    virtual LRESULT OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
    virtual LRESULT OnClose(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;

protected:
    virtual void DoCreate(CPaintManagerUI* pMainPaintManager) override;
};

} // namespace DuiLib
#endif
#endif