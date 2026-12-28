// UIMenuWnd.h
#ifndef __UIMENU_WND_H__
#define __UIMENU_WND_H__

#pragma once

namespace DuiLib {

class UILIB_API CMenuWnd
    : public INotifyUI
{
public:
    CMenuWnd();
protected:
    virtual ~CMenuWnd();

public:
    static CMenuWnd* CreateMenu(CMenuElementUI* pOwner, CDuiString xml, CDuiPoint point,
        CPaintManagerUI* pMainPaintManager, 
        DWORD dwAlignment = eMenuAlignment_Left | eMenuAlignment_Top);

    // 平台接口
    virtual void Close(UINT nRet = IDOK) = 0;
    virtual CWindowWnd* GetWindowWnd() = 0;
    virtual UIWND GetHWND() = 0;
    virtual void ShowWindow(bool bShow = true, bool bTakeFocus = true) = 0;
    virtual uiBool SetWindowPos(int x, int y, int cx, int cy, UINT uFlags) = 0;
    virtual uiBool GetWindowRect(LPRECT lpRect) = 0;
    virtual CPaintManagerUI* GetPaintManager() = 0;
    virtual void ResizeMenu() = 0;
    virtual void ResizeSubMenu() = 0;

    // 公共
    virtual void Init(CMenuElementUI* pOwner, CDuiString xml, CDuiPoint point,
        CPaintManagerUI* pMainPaintManager,
        DWORD dwAlignment = eMenuAlignment_Left | eMenuAlignment_Top);

    virtual void OnMenuFinalMessage(UIWND hWnd);
    virtual void Notify(TNotifyUI& msg) override;

    CMenuUI* GetMenuUI();
    void setDPI(int DPI);

public:
    CDuiPoint        m_BasedPoint;
    CDuiString       m_xml;
    CMenuElementUI*  m_pOwner;
    CMenuUI*         m_pLayout;
    DWORD            m_dwAlignment;
    bool             isClosing;

protected:
    virtual void DoCreate(CPaintManagerUI* pMainPaintManager) = 0;
    void InitializePaintManager(bool& bShowShadow);
    void CloseToOwner();
    uiBool IsFocusInMenuWindowList(UIWND hFocusWnd);
};

} // namespace DuiLib
#endif