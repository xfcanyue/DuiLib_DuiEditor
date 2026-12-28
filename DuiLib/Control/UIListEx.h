#ifndef __UILISTEX_H__
#define __UILISTEX_H__

#pragma once

#include "Layout/UIVerticalLayout.h"
#include "Layout/UIHorizontalLayout.h"

namespace DuiLib {

class IListComboCallbackUI
{
public:
	virtual void GetItemComboTextArray(CControlUI* pCtrl, int iItem, int iSubItem) = 0;
};

//class CEditUI;
//class CComboUI;
class UILIB_API CListExUI : public CListUI, public INotifyUI
{
	DECLARE_DUICONTROL(CListExUI)

public:
	CListExUI();

	virtual LPCTSTR GetClass() const override;
	virtual UINT GetControlFlags() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

public: 
	virtual void DoEvent(TEventUI& event) override;

public:
	void InitListCtrl();

protected:
	CEditUI*		m_pEditUI;
	CComboUI*	m_pComboBoxUI;

public:
	virtual uiBool CheckColumEditable(int nColum) override;
	virtual CEditUI* GetEditUI() override;

	virtual uiBool CheckColumComboBoxable(int nColum) override;
	virtual CComboUI* GetComboBoxUI() override;

	virtual uiBool CheckColumCheckBoxable(int nColum);

public:
	virtual void Notify(TNotifyUI& msg) override;
	uiBool	m_bAddMessageFilter;
	int		m_nRow,m_nColum;
	void	SetEditRowAndColum(int nRow,int nColum) { m_nRow = nRow; m_nColum = nColum; };

public:
	IListComboCallbackUI* m_pXCallback;
	virtual IListComboCallbackUI* GetTextArrayCallback() const;
	virtual void SetTextArrayCallback(IListComboCallbackUI* pCallback);

public:
	void OnListItemClicked(int nIndex, int nColum, CDuiRect* lpRCColum, LPCTSTR lpstrText);
	void OnListItemChecked(int nIndex, int nColum, uiBool bChecked);

public:
	void SetColumItemColor(int nIndex, int nColum, CDuiColor iBKColor);
	uiBool GetColumItemColor(int nIndex, int nColum, CDuiColor& iBKColor);

private:
	void HideEditAndComboCtrl();
};

/////////////////////////////////////////////////////////////////////////////////////
//
class UILIB_API CListContainerHeaderItemUI : public CHorizontalLayoutUI
{
	DECLARE_DUICONTROL(CListContainerHeaderItemUI)

public:
	CListContainerHeaderItemUI();

	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;
	virtual UINT GetControlFlags() const override;

	bool IsHeaderDragEnable() const;
	void SetHeaderDragEnable(bool bDragable);

	CDuiString GetSepImage() const;
	void SetSepImage(LPCTSTR pStrImage);

	virtual void DoEvent(TEventUI& event) override;
	virtual CDuiSize EstimateSize(CDuiSize szAvailable) override;
	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;
	virtual CDuiRect GetThumbRect(bool bUseNew = false) const override;

	virtual void PaintText(UIRender *pRender) override;
	virtual void PaintStatusImage(UIRender *pRender) override;

protected:
	bool m_bDragable;
	CStdRefPtr<UIImageAttr> m_pSepImage;

	//支持编辑
	uiBool m_bEditable;

	//支持组合框
	uiBool m_bComboable;

	//支持复选框
	uiBool m_bCheckBoxable;

public:
	uiBool GetColumeEditable();
	void SetColumeEditable(uiBool bEnable);

	uiBool GetColumeComboable();
	void SetColumeComboable(uiBool bEnable);

	uiBool GetColumeCheckable();
	void SetColumeCheckable(uiBool bEnable);

public:
	void SetCheck(uiBool bCheck);
	uiBool GetCheck();

private:
	TButtonState	m_uCheckBoxState;
	uiBool			m_bChecked;

	CStdRefPtr<UIImageAttr> m_pCheckBoxNormalImage;
	CStdRefPtr<UIImageAttr> m_pCheckBoxHotImage;
	CStdRefPtr<UIImageAttr> m_pCheckBoxPushedImage;
	CStdRefPtr<UIImageAttr> m_pCheckBoxFocusedImage;
	CStdRefPtr<UIImageAttr> m_pCheckBoxDisabledImage;

	CStdRefPtr<UIImageAttr> m_pCheckBoxSelectedImage;
	CStdRefPtr<UIImageAttr> m_pCheckBoxForeImage;

	CDuiSize m_cxyCheckBox;

public:
	uiBool DrawCheckBoxImage(UIRender *pRender, UIImageAttr* pAttr);
	CDuiString GetCheckBoxNormalImage();
	void SetCheckBoxNormalImage(LPCTSTR pStrImage);
	CDuiString GetCheckBoxHotImage();
	void SetCheckBoxHotImage(LPCTSTR pStrImage);
	CDuiString GetCheckBoxPushedImage();
	void SetCheckBoxPushedImage(LPCTSTR pStrImage);
	CDuiString GetCheckBoxFocusedImage();
	void SetCheckBoxFocusedImage(LPCTSTR pStrImage);
	CDuiString GetCheckBoxDisabledImage();
	void SetCheckBoxDisabledImage(LPCTSTR pStrImage);

	CDuiString GetCheckBoxSelectedImage();
	void SetCheckBoxSelectedImage(LPCTSTR pStrImage);
	CDuiString GetCheckBoxForeImage();
	void SetCheckBoxForeImage(LPCTSTR pStrImage);

	void GetCheckBoxRect(CDuiRect &rc);	

	int GetCheckBoxWidth() const;       // 实际大小位置使用GetPos获取，这里得到的是预设的参考值
	void SetCheckBoxWidth(int cx);      // 预设的参考值
	int GetCheckBoxHeight() const;      // 实际大小位置使用GetPos获取，这里得到的是预设的参考值
	void SetCheckBoxHeight(int cy);     // 预设的参考值


public:
	CContainerUI* m_pOwner;
	void SetOwner(CContainerUI* pOwner);
	CContainerUI* GetOwner();



};
 
/////////////////////////////////////////////////////////////////////////////////////
//

class UILIB_API CListTextExtElementUI : public CListLabelElementUI
{
	DECLARE_DUICONTROL(CListTextExtElementUI)

public:
	CListTextExtElementUI();
	~CListTextExtElementUI();

	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;
	virtual UINT GetControlFlags() const override;

	CDuiString GetText(int iIndex) const;
	void SetText(int iIndex, LPCTSTR pstrText);

	virtual void SetOwner(CControlUI* pOwner) override;
	CDuiString* GetLinkContent(int iIndex);

	virtual void DoEvent(TEventUI& event) override;
	virtual CDuiSize EstimateSize(CDuiSize szAvailable) override;

	virtual void DrawItemText(UIRender *pRender, const CDuiRect& rcItem) override;

protected:
	enum { MAX_LINK = 8 };
	int m_nLinks;
	CDuiRect m_rcLinks[MAX_LINK];
	CDuiString m_sLinks[MAX_LINK];
	int m_nHoverLink;
	CListUI* m_pOwner;
	CStdPtrArray m_aTexts;

private:
	UINT	m_uCheckBoxState;
	uiBool	m_bChecked;

	CStdRefPtr<UIImageAttr> m_pCheckBoxNormalImage;
	CStdRefPtr<UIImageAttr> m_pCheckBoxHotImage;
	CStdRefPtr<UIImageAttr> m_pCheckBoxPushedImage;
	CStdRefPtr<UIImageAttr> m_pCheckBoxFocusedImage;
	CStdRefPtr<UIImageAttr> m_pCheckBoxDisabledImage;

	CStdRefPtr<UIImageAttr> m_pCheckBoxSelectedImage;
	CStdRefPtr<UIImageAttr> m_pCheckBoxForeImage;

	CDuiSize m_cxyCheckBox;

public:
	virtual bool DoPaint(UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl) override;
	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;
	virtual void PaintStatusImage(UIRender *pRender) override;
	uiBool DrawCheckBoxImage(UIRender *pRender, UIImageAttr* pAttr, CDuiRect& rcCheckBox);
	CDuiString GetCheckBoxNormalImage();
	void SetCheckBoxNormalImage(LPCTSTR pStrImage);
	CDuiString GetCheckBoxHotImage();
	void SetCheckBoxHotImage(LPCTSTR pStrImage);
	CDuiString GetCheckBoxPushedImage();
	void SetCheckBoxPushedImage(LPCTSTR pStrImage);
	CDuiString GetCheckBoxFocusedImage();
	void SetCheckBoxFocusedImage(LPCTSTR pStrImage);
	CDuiString GetCheckBoxDisabledImage();
	void SetCheckBoxDisabledImage(LPCTSTR pStrImage);

	CDuiString GetCheckBoxSelectedImage();
	void SetCheckBoxSelectedImage(LPCTSTR pStrImage);
	CDuiString GetCheckBoxForeImage();
	void SetCheckBoxForeImage(LPCTSTR pStrImage);

	void GetCheckBoxRect(int nIndex, CDuiRect &rc);	
	void GetColumRect(int nColum, CDuiRect &rc);

	int GetCheckBoxWidth() const;       // 实际大小位置使用GetPos获取，这里得到的是预设的参考值
	void SetCheckBoxWidth(int cx);      // 预设的参考值
	int GetCheckBoxHeight() const;      // 实际大小位置使用GetPos获取，这里得到的是预设的参考值
	void SetCheckBoxHeight(int cy);     // 预设的参考值

	void SetCheck(uiBool bCheck);
	uiBool GetCheck() const;

public:
	int HitTestColum(CDuiPoint ptMouse);
	uiBool CheckColumEditable(int nColum);

private:
	typedef struct tagColumColorNode
	{
		uiBool  bEnable;
		CDuiColor iTextColor;
		CDuiColor iBKColor;
	}COLUMCOLORNODE;

	COLUMCOLORNODE ColumCorlorArray[UILIST_MAX_COLUMNS];

public:
	void SetColumItemColor(int nColum, CDuiColor iBKColor);
	uiBool GetColumItemColor(int nColum, CDuiColor& iBKColor);

};
} // namespace DuiLib

#endif // __UILISTEX_H__

