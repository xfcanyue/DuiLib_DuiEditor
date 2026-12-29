#ifndef __UISCROLLBAR_H__
#define __UISCROLLBAR_H__

#pragma once

namespace DuiLib
{
class UILIB_API CScrollBarUI : public CControlUI
{
	DECLARE_DUICONTROL(CScrollBarUI)
public:
	CScrollBarUI();

	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	CContainerUI* GetOwner() const;
	void SetOwner(CContainerUI* pOwner);

	virtual void SetVisible(bool bVisible = true) override;
	virtual void SetEnabled(bool bEnable = true) override;
	virtual void SetFocus() override;

	void SetInternVisible(bool bVisible = true) override;
	void SetMouseEnabled(bool bEnable = true) override;
	void CancelInteraction();
	void SetSlimThumb(bool enabled);

	bool IsHorizontal();
	void SetHorizontal(bool bHorizontal = true);
	int GetScrollRange() const;
	void SetScrollRange(int nRange);
	int GetScrollPos() const;
	void SetScrollPos(int nPos);
	int GetLineSize() const;
	void SetLineSize(int nSize);

	bool GetShowButton1();
	void SetShowButton1(bool bShow);
	CDuiString GetButton1NormalImage();
	void SetButton1NormalImage(LPCTSTR pStrImage);
	CDuiString GetButton1HotImage();
	void SetButton1HotImage(LPCTSTR pStrImage);
	CDuiString GetButton1PushedImage();
	void SetButton1PushedImage(LPCTSTR pStrImage);
	CDuiString GetButton1DisabledImage();
	void SetButton1DisabledImage(LPCTSTR pStrImage);

	bool GetShowButton2();
	void SetShowButton2(bool bShow);
	CDuiString GetButton2NormalImage();
	void SetButton2NormalImage(LPCTSTR pStrImage);
	CDuiString GetButton2HotImage();
	void SetButton2HotImage(LPCTSTR pStrImage);
	CDuiString GetButton2PushedImage();
	void SetButton2PushedImage(LPCTSTR pStrImage);
	CDuiString GetButton2DisabledImage();
	void SetButton2DisabledImage(LPCTSTR pStrImage);

	CDuiString GetThumbNormalImage();
	void SetThumbNormalImage(LPCTSTR pStrImage);
	CDuiString GetThumbHotImage();
	void SetThumbHotImage(LPCTSTR pStrImage);
	CDuiString GetThumbPushedImage();
	void SetThumbPushedImage(LPCTSTR pStrImage);
	CDuiString GetThumbDisabledImage();
	void SetThumbDisabledImage(LPCTSTR pStrImage);

	CDuiString GetRailNormalImage();
	void SetRailNormalImage(LPCTSTR pStrImage);
	CDuiString GetRailHotImage();
	void SetRailHotImage(LPCTSTR pStrImage);
	CDuiString GetRailPushedImage();
	void SetRailPushedImage(LPCTSTR pStrImage);
	CDuiString GetRailDisabledImage();
	void SetRailDisabledImage(LPCTSTR pStrImage);

	CDuiString GetBkNormalImage();
	void SetBkNormalImage(LPCTSTR pStrImage);
	CDuiString GetBkHotImage();
	void SetBkHotImage(LPCTSTR pStrImage);
	CDuiString GetBkPushedImage();
	void SetBkPushedImage(LPCTSTR pStrImage);
	CDuiString GetBkDisabledImage();
	void SetBkDisabledImage(LPCTSTR pStrImage);

	virtual void SetPos(CDuiRect rc, bool bNeedInvalidate = true) override;
	virtual void DoEvent(TEventUI& event) override;
	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;

	virtual bool DoPaint(UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl) override;

	void PaintBk(UIRender *pRender);
	void PaintButton1(UIRender *pRender);
	void PaintButton2(UIRender *pRender);
	void PaintThumb(UIRender *pRender);
	void PaintRail(UIRender *pRender);

protected:

	enum
	{ 
		DEFAULT_SCROLLBAR_SIZE = 16,
		DEFAULT_TIMERID = 10,
	};

	bool UpdateThumbDrag(const CDuiPoint& point);

	bool m_bSlimThumb;
	bool m_bSavedButton1;
	bool m_bSavedButton2;
	bool m_bSavedHorizontal;
	CDuiSize m_cxySavedFixed;
	int m_nDragThumbStart;
	bool m_bHorizontal;
	int m_nRange;
	int m_nScrollPos;
	int m_nLineSize;
	CContainerUI* m_pOwner;
	int m_nLastScrollPos;
	// Negative when idle; ignore timer messages queued before a cancellation.
	int m_nScrollRepeatDelay;

	CStdRefPtr<UIImageAttr> m_pBkNormalImage;
	CStdRefPtr<UIImageAttr> m_pBkHotImage;
	CStdRefPtr<UIImageAttr> m_pBkPushedImage;
	CStdRefPtr<UIImageAttr> m_pBkDisabledImage;

	bool m_bShowButton1;
	CDuiRect m_rcButton1;
	UINT m_uButton1State;
	CStdRefPtr<UIImageAttr> m_pButton1NormalImage;
	CStdRefPtr<UIImageAttr> m_pButton1HotImage;
	CStdRefPtr<UIImageAttr> m_pButton1PushedImage;
	CStdRefPtr<UIImageAttr> m_pButton1DisabledImage;

	bool m_bShowButton2;
	CDuiRect m_rcButton2;
	UINT m_uButton2State;
	CStdRefPtr<UIImageAttr> m_pButton2NormalImage;
	CStdRefPtr<UIImageAttr> m_pButton2HotImage;
	CStdRefPtr<UIImageAttr> m_pButton2PushedImage;
	CStdRefPtr<UIImageAttr> m_pButton2DisabledImage;

	CDuiRect m_rcThumb;
	UINT m_uThumbState;
	CStdRefPtr<UIImageAttr> m_pThumbNormalImage;
	CStdRefPtr<UIImageAttr> m_pThumbHotImage;
	CStdRefPtr<UIImageAttr> m_pThumbPushedImage;
	CStdRefPtr<UIImageAttr> m_pThumbDisabledImage;

	CStdRefPtr<UIImageAttr> m_pRailNormalImage;
	CStdRefPtr<UIImageAttr> m_pRailHotImage;
	CStdRefPtr<UIImageAttr> m_pRailPushedImage;
	CStdRefPtr<UIImageAttr> m_pRailDisabledImage;

};
} // namespace DuiLib

#endif // __UISCROLLBAR_H__
