#ifndef __UIMENU_H__
#define __UIMENU_H__

#pragma once

namespace DuiLib {

enum MenuAlignment
{
	eMenuAlignment_Left = 1 << 1,
	eMenuAlignment_Top = 1 << 2,
	eMenuAlignment_Right = 1 << 3,
	eMenuAlignment_Bottom = 1 << 4,
};

enum MenuItemDefaultInfo
{
	ITEM_DEFAULT_HEIGHT = 30,		//每一个item的默认高度（只在竖状排列时自定义）
	ITEM_DEFAULT_WIDTH = 150,		//窗口的默认宽度

	ITEM_DEFAULT_ICON_WIDTH = 26,	//默认图标所占宽度
	ITEM_DEFAULT_ICON_SIZE = 16,	//默认图标的大小

	ITEM_DEFAULT_EXPLAND_ICON_WIDTH = 20,	//默认下级菜单扩展图标所占宽度
	ITEM_DEFAULT_EXPLAND_ICON_SIZE = 9,		//默认下级菜单扩展图标的大小

	DEFAULT_LINE_LEFT_INSET = ITEM_DEFAULT_ICON_WIDTH + 3,	//默认分隔线的左边距
	DEFAULT_LINE_RIGHT_INSET = 7,	//默认分隔线的右边距
	DEFAULT_LINE_HEIGHT = 6,		//默认分隔线所占高度
	DEFAULT_LINE_COLOR = 0xFFBCBFC4	//默认分隔线颜色

};

/////////////////////////////////////////////////////////////////////////////////////
//

//class CListUI;
class CMenuWnd;
class UILIB_API CMenuUI : public CListUI
{
	DECLARE_DUICONTROL(CMenuUI)
public:
	CMenuUI();
	virtual ~CMenuUI();
	CMenuWnd*	m_pWindow;

    virtual LPCTSTR GetClass() const override;
    virtual LPVOID GetInterface(LPCTSTR pstrName) override;
	virtual UINT GetListType() override;

	virtual void DoEvent(TEventUI& event) override;

    virtual bool Add(CControlUI* pControl) override;
    virtual bool AddAt(CControlUI* pControl, int iIndex) override;

    virtual int GetItemIndex(CControlUI* pControl) const override;
    virtual bool SetItemIndex(CControlUI* pControl, int iIndex) override;
    virtual bool Remove(CControlUI* pControl, bool bDoNotDestroy=false) override;

	virtual CDuiSize EstimateSize(CDuiSize szAvailable) override;

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;

	void SetExpandIcon(LPCTSTR strIcon);
	CDuiString GetExpandIcon();
	UIImageAttr* GetExpandIconAttr() { return m_pExpandIcon; }
	void SetCheckIcon(LPCTSTR strIcon);
	CDuiString GetCheckIcon();
	UIImageAttr* GetCheckIconAttr() { return m_pCheckIcon; }

	void SetIconWidth(int nWidth);
	int GetIconWidth();
	void SetIconBkColor(CDuiColor dwColor);
	CDuiColor GetIconBkColor();
private:
	CStdRefPtr<UIImageAttr> m_pExpandIcon;
	CStdRefPtr<UIImageAttr> m_pCheckIcon;
	int m_nIconWidth;
	CDuiColor m_dwIconBkColor;
};

/////////////////////////////////////////////////////////////////////////////////////
//
//class CListContainerElementUI;
class UILIB_API CMenuElementUI : public CListContainerElementUI
{
	DECLARE_DUICONTROL(CMenuElementUI)
	friend CMenuWnd;
public:
    CMenuElementUI();
	~CMenuElementUI();

    virtual LPCTSTR GetClass() const override;
    virtual LPVOID GetInterface(LPCTSTR pstrName) override;
    virtual bool DoPaint(UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl) override;
	virtual void DrawItemText(UIRender *pRender, const CDuiRect& rcItem) override;
	void DrawItemBorder(UIRender *pRender, const CDuiRect& rcItem);
	virtual CDuiSize EstimateSize(CDuiSize szAvailable) override;

	virtual void DoEvent(TEventUI& event) override;

	CMenuWnd* GetMenuWnd();
	CMenuUI* GetMenuUI();
	void CreateMenuWnd();
	
	void SetLineType();
	void SetLineColor(CDuiColor color);
	CDuiColor GetLineColor() const;
	void SetLinePadding(CDuiRect rcInset);
	CDuiRect GetLinePadding() const;
	void SetIcon(LPCTSTR strIcon);
	void SetUnCheckIcon(LPCTSTR strIcon);
	void SetIconSize(LONG cx, LONG cy);
	void DrawItemIcon(UIRender *pRender, const CDuiRect& rcItem);
	void SetChecked(bool bCheck = true);
	bool GetChecked();
	void SetCheckItem(bool bCheckItem = false);
	bool GetCheckItem() const;

	void SetShowExplandIcon(bool bShow);
	void DrawItemExpland(UIRender *pRender, const CDuiRect& rcItem);

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;

	void OnCommandUI();         // 触发命令（菜单项被点击时）
	void OnUpdateCommandUI();   // 更新 UI 状态（菜单打开/刷新时）

protected:
	CMenuWnd*	m_pWindow;

	bool		m_bDrawLine;	//画分隔线
	CDuiColor		m_dwLineColor;  //分隔线颜色
	CDuiRect		m_rcLinePadding;	//分割线的左右边距

	CDuiSize		m_szIconSize; 		//画图标
	CStdRefPtr<UIImageAttr> m_pIcon;
	CStdRefPtr<UIImageAttr> m_pUnCheckIcon;	//未选中时的图标
	bool		m_bCheckItem;	//菜单是否拥有复选框
	bool		m_bCheck;		//复选框是否选中

	bool		m_bShowExplandIcon;
};

class CMenuCmdUI
{
	friend class CMenuElementUI;
public:
	CMenuCmdUI(CMenuElementUI *p);
	virtual void Enable(uiBool bEnable = uiTrue);
	virtual uiBool IsEnable();

	virtual void SetCheck(uiBool bCheck = uiTrue);
	virtual uiBool IsCheck();

	virtual void SetText(LPCTSTR lpszText);
	virtual CDuiString GetText();

	virtual CDuiString GetName();

	virtual CMenuElementUI *GetMenuElementUI() const;
private:
	CMenuElementUI *pMenuElement;
};

class UILIB_API CMenuManager
{
public:
	static CMenuManager& Instance();

	void SetMainManager(CPaintManagerUI* pManager);
	CPaintManagerUI* GetMainManager() const;

	void Register(CMenuWnd* pWnd);
	void Unregister(CMenuWnd* pWnd);

	void CloseAll();
	void CloseChildren(UIWND hParent);

	bool IsMenuWindow(UIWND hWnd) const;

	const std::vector<CMenuWnd*>& GetWindows() const;

private:
	CMenuManager();
	~CMenuManager();
	CMenuManager(const CMenuManager&);
	CMenuManager& operator=(const CMenuManager&);

private:
	std::vector<CMenuWnd*> m_windows;
	CPaintManagerUI*       m_pMainManager;
};

} // namespace DuiLib

#endif // __UIMENU_H__


