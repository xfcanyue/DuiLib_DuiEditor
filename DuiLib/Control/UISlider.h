#ifndef __UISLIDER_H__
#define __UISLIDER_H__

#pragma once

namespace DuiLib
{
class UILIB_API CSliderUI : public CProgressUI
{
	DECLARE_DUICONTROL(CSliderUI)
public:
	CSliderUI();

	virtual LPCTSTR GetClass() const override;
	virtual UINT GetControlFlags() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	int GetChangeStep();
	void SetChangeStep(int step);
	void SetThumbSize(CDuiSize szXY);
	virtual CDuiRect GetThumbRect(bool bUseNew = false) const override;

	virtual void DoEvent(TEventUI& event) override;
	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;
	virtual void PaintForeImage(UIRender *pRender) override;

	virtual void SetValue(int nValue) override;
	void SetCanSendMove(bool bCanSend);
	bool GetCanSendMove() const;
protected:
	CDuiSize m_szThumb;
	int m_nStep;

	bool	   m_bSendMove;
};
} // namespace DuiLib

#endif // __UISLIDER_H__
