#pragma once

namespace DuiLib
{

class UILIB_API CGridHeaderUI : public CVerticalLayoutUI
{
	DECLARE_DUICONTROL(CGridHeaderUI)
public:
	CGridHeaderUI(void);
	virtual ~CGridHeaderUI(void);

	void SetOwner(CGridUI *pGrid) { m_pOwner = pGrid; }
	CGridUI *GetOwner() const { return m_pOwner; }

	virtual LPCTSTR GetClass() const override;
	virtual UINT GetControlFlags() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	virtual bool Add(CControlUI* pControl) override;
	virtual bool AddAt(CControlUI* pControl, int iIndex) override;

	virtual void DoInit() override;
	virtual void SetPos(CDuiRect rc, bool bNeedInvalidate = true) override;
	virtual CDuiSize EstimateSize(CDuiSize szAvailable) override;
protected:
	CGridUI *m_pOwner;
};

} // namespace DuiLib
