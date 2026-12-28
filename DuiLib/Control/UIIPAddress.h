#ifndef __UIIPADDRESS_H__
#define __UIIPADDRESS_H__

#pragma once

namespace DuiLib
{

class CIPAddressWnd;

/// IP控件
class UILIB_API CIPAddressUI : public CLabelUI
{
	DECLARE_DUICONTROL(CIPAddressUI)

	friend class CIPAddressWnd;
public:
	CIPAddressUI();
	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	virtual void DoInit() override;
	DWORD GetIP();
	void SetIP(DWORD dwIP);

	virtual void SetText(LPCTSTR pstrText) override;
	virtual CDuiString GetText() const override;

	virtual int  GetTextN() override;
	virtual void SetTextN(int n) override;

	virtual void SetPos(CDuiRect rc, bool bNeedInvalidate = true) override;
	virtual void Move(CDuiSize szOffset, bool bNeedInvalidate = true) override;
	virtual void SetVisible(bool bVisible = true) override;
	virtual void SetInternVisible(bool bVisible = true) override;
	virtual void DoEvent(TEventUI& event) override;

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;

protected:
	DWORD	m_dwIP;

	CIPAddressWnd* m_pWindow;
};

class UILIB_API CIPAddressWnd
{
public:
	CIPAddressWnd(CIPAddressUI* pOwner) : m_pOwner(pOwner) {}
	virtual ~CIPAddressWnd() { if(m_pOwner) m_pOwner->m_pWindow = NULL; }

	virtual void Init() = 0;
	virtual UIWND GetHWND() = 0;
	virtual void ShowWindow(bool bShow = true, bool bTakeFocus = true) = 0;
	virtual void Close(UINT nRet = IDOK) = 0;
	virtual uiBool SetWindowPos(int x, int y, int cx, int cy, UINT uFlags) = 0;

	CDuiRect CalPos();

protected:
	CIPAddressUI* m_pOwner;
};

} // namespace DuiLib
#endif // __UIIPADDRESS_H__

