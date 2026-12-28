#ifndef UITreeViewEx_h__
#define UITreeViewEx_h__
#pragma once

namespace DuiLib
{

class UILIB_API CTreeBodyUI : public CVerticalLayoutUI
{
	DECLARE_DUICONTROL( CTreeBodyUI)
public:
	CTreeBodyUI(void);
	virtual ~CTreeBodyUI(void);

	void SetOwner(ITreeUI *pTree) { m_pOwner = pTree; }
	ITreeUI *GetOwner() const { return m_pOwner; }

	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	virtual void SetPos(CDuiRect rc, bool bNeedInvalidate = true) override;

	virtual void LineUp() override;
	virtual void LineDown() override;
	virtual void PageUp() override;
	virtual void PageDown() override;
	virtual void HomeUp() override;
	virtual void EndDown() override;

	void SetCxNeeded(int cxNeeded) { m_nCxNeeded = cxNeeded; }
	int GetCxNeeded() const { return -1;}//m_nCxNeeded; } //先注释掉，需要处理dpi缩放产生的死循环问题。

	void SetCyNeeded(int cyNeeded) { m_nCyNeeded = cyNeeded; }
	int GetCyNeeded() const { return m_nCyNeeded; }
protected:
	ITreeUI *m_pOwner;
	int m_nCxNeeded;
	int m_nCyNeeded;
};

class UILIB_API CTreeUI : public CContainerUI, public ITreeUI
{
	DECLARE_DUICONTROL(CTreeUI)
public:
	CTreeUI(void);
	~CTreeUI(void);

public:
	virtual LPCTSTR GetClass() const override;
	virtual LPVOID	GetInterface(LPCTSTR pstrName) override;
	virtual UINT GetControlFlags() const override;

	virtual void Refresh(bool bNeedUpdate = false) override;
	virtual void SendNotify(LPCTSTR pstrMessage, WPARAM wParam = 0, LPARAM lParam = 0, bool bAsync = false) override;
	virtual void OnDeleteNode(TNodeData *pNodeData) override;
	virtual void OnExpandItem(TNodeData *pNodeData) override;
	virtual void OnCollapseItem(TNodeData *pNodeData) override;

	virtual bool OnPaintItemBkColor(UIRender *pRender, CControlUI *pItem);
	virtual bool OnPaintItemBkImage(UIRender *pRender, CControlUI *pItem);
	virtual bool OnPaintItemStatusImage(UIRender *pRender, CControlUI *pItem);
	virtual bool OnPaintItemForeColor(UIRender *pRender, CControlUI *pItem);
	virtual bool OnPaintItemForeImage(UIRender *pRender, CControlUI *pItem);
	virtual bool OnPaintItemText(UIRender *pRender, CControlUI *pItem);
	virtual bool OnPaintItemBorder(UIRender *pRender, CControlUI *pItem);
public:
	virtual void DoInit() override;
	virtual void DoEvent(TEventUI& event) override;
	virtual void SetPos(CDuiRect rc, bool bNeedInvalidate = true) override;
	void BuildRows(CDuiRect rc, bool bNeedInvalidate = true);
	virtual void SetScrollPos(CDuiSize szPos, bool bMsg = true) override;
	virtual void ProcessScrollBar(CDuiRect rc, int cxRequired, int cyRequired) override;

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;	

protected:
	CTreeBodyUI *m_pBody;
};

} // namespace DuiLib


#endif // UITreeViewEx_h__

