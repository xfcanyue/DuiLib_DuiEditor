#ifndef __UICONTAINER_H__
#define __UICONTAINER_H__

#pragma once

namespace DuiLib {
/////////////////////////////////////////////////////////////////////////////////////
//

class IContainerUI
{
public:
	virtual CControlUI* GetItemAt(int iIndex) const = 0;
	virtual int GetItemIndex(CControlUI* pControl) const  = 0;
	virtual bool SetItemIndex(CControlUI* pControl, int iIndex)  = 0;
	virtual int GetCount() const = 0;
	virtual bool Add(CControlUI* pControl) = 0;
	virtual bool AddAt(CControlUI* pControl, int iIndex)  = 0;
	virtual bool AddAt(CControlUI* pControl,CControlUI* _IndexControl) = 0;
	virtual bool Remove(CControlUI* pControl, bool bDoNotDestroy=false) = 0;
	virtual bool RemoveAt(int iIndex, bool bDoNotDestroy=false)  = 0;
	virtual void RemoveAll() = 0;
};


/////////////////////////////////////////////////////////////////////////////////////
//
class CScrollBarUI;

class UILIB_API CContainerUI : public CControlUI, public IContainerUI
{
	DECLARE_DUICONTROL(CContainerUI)

public:
	CContainerUI();
	virtual ~CContainerUI();

public:
	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	virtual CControlUI* GetItemAt(int iIndex) const override;
	virtual int GetItemIndex(CControlUI* pControl) const override;
	virtual bool SetItemIndex(CControlUI* pControl, int iIndex) override;
	virtual int GetCount() const override;
	virtual bool Add(CControlUI* pControl) override;
	virtual bool AddAt(CControlUI* pControl, int iIndex) override;
	virtual bool AddAt(CControlUI* pControl,CControlUI* _IndexControl) override;
	virtual bool Remove(CControlUI* pControl, bool bDoNotDestroy=false) override;
	virtual bool RemoveAt(int iIndex, bool bDoNotDestroy=false) override;
	virtual void RemoveAll() override;

	virtual void DoEvent(TEventUI& event) override;
	virtual void SetVisible(bool bVisible = true) override;
	virtual void SetInternVisible(bool bVisible = true) override;
	virtual void SetEnabled(bool bEnabled) override;
	virtual void SetMouseEnabled(bool bEnable = true) override;

	virtual CDuiRect GetInset() const;			// (像素值)
	virtual void SetInset(CDuiRect rcInset);	// (逻辑值)
	virtual int GetChildPadding() const;		// (像素值)
	virtual void SetChildPadding(int iPadding);	// (逻辑值)
	virtual UINT GetChildAlign() const;
	virtual void SetChildAlign(UINT iAlign);
	virtual UINT GetChildVAlign() const;
	virtual void SetChildVAlign(UINT iVAlign);
	virtual bool IsAutoDestroy() const;
	virtual void SetAutoDestroy(bool bAuto);
	virtual bool IsDelayedDestroy() const;
	virtual void SetDelayedDestroy(bool bDelayed);
	virtual bool IsMouseChildEnabled() const;
	virtual void SetMouseChildEnabled(bool bEnable = true);

	virtual int FindSelectable(int iIndex, bool bForward = true) const;

	virtual CDuiRect GetClientPos() override;
	virtual CDuiSize EstimateSize(CDuiSize szAvailable) override;
	virtual void SetPos(CDuiRect rc, bool bNeedInvalidate = true) override;
	virtual bool CalcPos(CControlUI *pChildControl, CDuiRect &rcChild) override; //子控件调用, 询问父控件，你将会给我分配多大的rect。
	virtual void Move(CDuiSize szOffset, bool bNeedInvalidate = true) override;
	virtual bool DoPaint(UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl) override;

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;

	virtual void SetManager(CPaintManagerUI* pManager, CControlUI* pParent, bool bInit = true) override;
	virtual CControlUI* FindControl(FINDCONTROLPROC Proc, LPVOID pData, UINT uFlags) override;

	bool SetSubControlText(LPCTSTR pstrSubControlName,LPCTSTR pstrText);
	bool SetSubControlFixedHeight(LPCTSTR pstrSubControlName,int cy);
	bool SetSubControlFixedWidth(LPCTSTR pstrSubControlName,int cx);
	bool SetSubControlUserData(LPCTSTR pstrSubControlName,LPCTSTR pstrText);

	CDuiString GetSubControlText(LPCTSTR pstrSubControlName);
	int GetSubControlFixedHeight(LPCTSTR pstrSubControlName);
	int GetSubControlFixedWdith(LPCTSTR pstrSubControlName);
	const CDuiString GetSubControlUserData(LPCTSTR pstrSubControlName);
	CControlUI* FindSubControl(LPCTSTR pstrSubControlName);

	virtual CDuiSize GetScrollPos() const;
	virtual CDuiSize GetScrollRange() const;
	virtual void SetScrollPos(CDuiSize szPos, bool bMsg = true);
	virtual void SetScrollStepSize(int nSize);	// (逻辑值)
	virtual int GetScrollStepSize() const;		// (像素值)
	virtual void LineUp();
	virtual void LineDown();
	virtual void PageUp();
	virtual void PageDown();
	virtual void HomeUp();
	virtual void EndDown();
	virtual void LineLeft();
	virtual void LineRight();
	virtual void PageLeft();
	virtual void PageRight();
	virtual void HomeLeft();
	virtual void EndRight();
	virtual void EnableScrollBar(bool bEnableVertical = true, bool bEnableHorizontal = false);
	virtual CScrollBarUI* GetVerticalScrollBar() const;
	virtual CScrollBarUI* GetHorizontalScrollBar() const;

protected:
	virtual void SetFloatPos(int iIndex);
	virtual void ProcessScrollBar(CDuiRect rc, int cxRequired, int cyRequired);
protected:
	void SetPosHorizontalLayout(CDuiRect rc, bool bNeedInvalidate = true);
	void SetPosVerticalLayout(CDuiRect rc, bool bNeedInvalidate = true);
	inline CDuiSize GetAvailableMaxSize(CDuiSize szAvailable, const CDuiRect& rcPadding, CControlUI* pControl);
	inline CDuiSize AdjustMaxMinSize(CDuiSize sz, CControlUI* pControl);
protected:
	CStdPtrArray m_items;
	CDuiRect m_rcInset;					//内边距，四边独立标量（逻辑值）
	int m_iChildPadding;				//子控件间距（逻辑值）
	UINT m_iChildAlign;					//子控件水平对齐
	UINT m_iChildVAlign;				//子控件垂直对齐
	bool m_bAutoDestroy;
	bool m_bDelayedDestroy;
	bool m_bMouseChildEnabled;
	int	 m_nScrollStepSize;				//滚动步长（逻辑值）

	CScrollBarUI* m_pVerticalScrollBar;
	CScrollBarUI* m_pHorizontalScrollBar;
	CDuiString	m_sVerticalScrollBarStyle;
	CDuiString	m_sHorizontalScrollBarStyle;

	CControlUI *m_pCalcControl;
	CDuiRect m_rcCalcChild;		//CalcPos 输出（像素值）
	bool m_bCalcResult;
};

} // namespace DuiLib

#endif // __UICONTAINER_H__

