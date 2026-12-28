#ifndef __UIDATETIME_H__
#define __UIDATETIME_H__

#pragma once

namespace DuiLib
{
class CDateTimeWnd;

/// 时间选择控件
class UILIB_API CDateTimeUI : public CLabelUI
{
	DECLARE_DUICONTROL(CDateTimeUI)
	friend class CDateTimeWnd;
public:
	CDateTimeUI();
	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	virtual void DoInit() override;

	SYSTEMTIME& GetTime();
	void SetTime(SYSTEMTIME* pst);

	void SetFormatStyle(UINT uStyle);
	UINT GetFormatStyle();

	virtual void SetText(LPCTSTR pstrText) override;
	virtual CDuiString GetText() const override;

	virtual void SetPos(CDuiRect rc, bool bNeedInvalidate = true) override;
	virtual void Move(CDuiSize szOffset, bool bNeedInvalidate = true) override;
	virtual void SetVisible(bool bVisible = true) override;
	virtual void SetInternVisible(bool bVisible = true) override;
	virtual void DoEvent(TEventUI& event) override;
	virtual void PaintText(UIRender* pRender) override;

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;

protected:
	SYSTEMTIME m_sysTime;
	int        m_uFormatStyle; //0=date, 1=time, 2=datetime  add by liqs99

	CDateTimeWnd* m_pWindowDate;
	CDateTimeWnd* m_pWindowTime;
};

//////////////////////////////////////////////////////////////////////////
class UILIB_API CDateTimeWnd
{
public:
	CDateTimeWnd(CDateTimeUI* pOwner)
		: m_pOwner(pOwner), m_uFormatStyle(0)
	{
		memset(&m_oldSysTime, 0, sizeof(m_oldSysTime));
	}
	virtual ~CDateTimeWnd() 
	{ 
		if (m_uFormatStyle == DTS_SHORTDATEFORMAT)
			m_pOwner->m_pWindowDate = NULL;
		else if (m_uFormatStyle == DTS_TIMEFORMAT)
			m_pOwner->m_pWindowTime = NULL;
	}

	virtual void Init(CDuiRect rcBase, UINT uFormatStyle) = 0;
	virtual UIWND GetHWND() = 0;
	virtual void ShowWindow(bool bShow = true, bool bTakeFocus = true) = 0;
	virtual void Close(UINT nRet = IDOK) = 0;
	virtual uiBool SetWindowPos(int x, int y, int cx, int cy, UINT uFlags) = 0;

	CDuiRect CalPos(CDuiRect rcBase);

	// 是否有另一个 DateTime 子窗口正在显示（组合框场景 date/time 共存）
	bool HasSiblingWindow() const;
protected:
	CDateTimeUI* m_pOwner;
	UINT         m_uFormatStyle;    // DTS_SHORTDATEFORMAT / DTS_TIMEFORMAT
	SYSTEMTIME   m_oldSysTime;      // ESC 恢复用
};

} // namespace DuiLib
#endif // __UIDATETIME_H__
