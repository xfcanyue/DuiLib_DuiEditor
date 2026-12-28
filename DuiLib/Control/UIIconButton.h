#pragma once

namespace DuiLib
{

class UILIB_API CIconButtonUI : public CButtonLayoutUI
{
	DECLARE_DUICONTROL(CIconButtonUI)
public:
	CIconButtonUI(void);
	virtual ~CIconButtonUI(void);

	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	virtual void DoInit() override;
	virtual CDuiSize EstimateSize(CDuiSize szAvailable) override;

	virtual void PaintText(UIRender *pRender) override;

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;

	CDuiString GetIconNormalImage() const;
	void SetIconNormalImage(LPCTSTR pStrImage);
	CDuiString GetIconHotImage() const;
	void SetIconHotImage(LPCTSTR pStrImage);
	CDuiString GetIconPushedImage() const;
	void SetIconPushedImage(LPCTSTR pStrImage);
	CDuiString GetIconFocusedImage() const;
	void SetIconFocusedImage(LPCTSTR pStrImage);
	CDuiString GetIconDisabledImage() const;
	void SetIconDisabledImage(LPCTSTR pStrImage);

	CButtonUI *m_pIconUI;
	CDuiSize m_szIcon;
};

} // namespace DuiLib


