#pragma once

namespace DuiLib
{

class UILIB_API CGridRowUI : public COptionLayoutUI
{
	DECLARE_DUICONTROL(CGridRowUI)
public:
	CGridRowUI(void);
	~CGridRowUI(void);

	void SetOwner(CGridUI *pGrid) { m_pOwner = pGrid; }
	CGridUI *GetOwner() const { return m_pOwner; }

	virtual LPCTSTR GetClass() const override;
	virtual UINT GetControlFlags() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	void SetRowIndex(int nIndex);
	int GetRow();

	virtual bool IsSelected() const override;
	virtual void Selected(bool bSelected, bool bTriggerEvent=true) override;

	virtual bool IsHotState() const override;

	virtual bool Add(CControlUI* pControl) override;
	virtual bool AddAt(CControlUI* pControl, int iIndex) override;

	virtual void DoInit() override;
	virtual void SetPos(CDuiRect rc, bool bNeedInvalidate = true) override;
	virtual CDuiSize EstimateSize(CDuiSize szAvailable) override;

	virtual void DoEvent(TEventUI& event) override;
	virtual void PaintBkColor(UIRender *pRender) override;
protected:
	CGridUI *m_pOwner;
	int m_row;
};


} // namespace DuiLib
