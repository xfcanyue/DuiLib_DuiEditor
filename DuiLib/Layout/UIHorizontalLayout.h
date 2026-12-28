#ifndef __UIHORIZONTALLAYOUT_H__
#define __UIHORIZONTALLAYOUT_H__

#pragma once

namespace DuiLib
{
class UILIB_API CHorizontalLayoutUI : public CContainerUI
{
	DECLARE_DUICONTROL(CHorizontalLayoutUI)
public:
	CHorizontalLayoutUI();

	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;
	virtual UINT GetControlFlags() const override;

	void SetSepWidth(int iWidth);
	int GetSepWidth() const;
	void SetSepImmMode(bool bImmediately);
	bool IsSepImmMode() const;

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;
	virtual void DoEvent(TEventUI& event) override;

	virtual CDuiSize EstimateSize(CDuiSize szAvailable) override;
	virtual void SetPos(CDuiRect rc, bool bNeedInvalidate = true) override;
	virtual bool CalcPos(CControlUI *pChildControl, CDuiRect &rcChild) override;
	virtual void DoPostPaint(UIRender *pRender, const CDuiRect& rcPaint) override;

	virtual CDuiRect GetThumbRect(bool bUseNew = false) const;

protected:
	int m_iSepWidth;
	CDuiRect m_rcNewPos;
	bool m_bImmMode;
};
} // namespace DuiLib
#endif // __UIHORIZONTALLAYOUT_H__

