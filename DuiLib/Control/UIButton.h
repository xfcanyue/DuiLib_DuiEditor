#ifndef __UIBUTTON_H__
#define __UIBUTTON_H__

#pragma once

namespace DuiLib
{
template< typename T = CControlUI>
class TemplateButtonUI : public TemplateLabelUI<T>
{
public:
	TemplateButtonUI()
	{
		m_iBindTabIndex = -1;
		this->SetTextStyle(DT_SINGLELINE | DT_VCENTER | DT_CENTER);
	}
	virtual ~TemplateButtonUI() {}

	virtual UINT GetControlFlags() const override
	{
		return (this->IsKeyboardEnabled() ? UIFLAG_TABSTOP : 0) | (this->IsEnabled() ? UIFLAG_SETCURSOR : 0);
	}

	virtual bool Activate() override
	{
		if( !CControlUI::Activate() ) return false;
		if(this->GetManager() != NULL )
		{
			this->GetManager()->SendNotify(this, DUI_MSGTYPE_CLICK);
			BindTriggerTabSel();
			SwitchPaneVisible();
		}
		return true;
	}

	virtual void DoEvent(TEventUI& event) override
	{
		if( !this->IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
			if(this->GetParent() != NULL ) this->GetParent()->DoEvent(event);
			else this->DoEvent(event);
			return;
		}

		if( event.Type == UIEVENT_KEYDOWN )
		{
			if (this->IsKeyboardEnabled()) {
				if( event.chKey == VK_SPACE || event.chKey == VK_RETURN ) {
					Activate();
					return;
				}
			}
		}		
		if( event.Type == UIEVENT_BUTTONDOWN || event.Type == UIEVENT_DBLCLICK)
		{
			if( this->GetPos().PtInRect(event.ptMouse) && this->IsEnabled() )
			{
				this->SetCaptureState(true);
				this->SetPushedState(true);
				this->Invalidate();
			}
			return;
		}	
		if( event.Type == UIEVENT_MOUSEMOVE )
		{
			if(this->IsCaptureState() )
			{
				if( this->GetPos().PtInRect(event.ptMouse) )
					this->SetPushedState(true);
				else 
					this->SetPushedState(false);
				this->Invalidate();
			}
			return;
		}
		if( event.Type == UIEVENT_BUTTONUP )
		{
			if(this->IsCaptureState() )
			{
				this->SetCaptureState(false);
				this->SetPushedState(false);
				this->Invalidate();
				if( this->GetPos().PtInRect(event.ptMouse) ) Activate();			
			}
			return;
		}
		if( event.Type == UIEVENT_CONTEXTMENU )
		{
			if(this->IsContextMenuUsed() && this->GetManager() ) {
				this->GetManager()->SendNotify(this, DUI_MSGTYPE_MENU, event.wParam, event.lParam);
			}
			return;
		}
		if( event.Type == UIEVENT_MOUSEENTER )
		{
			if(this->IsEnabled() ) {
				this->SetHotState(true);
				this->Invalidate();
			}
		}
		if( event.Type == UIEVENT_MOUSELEAVE )
		{
			if(this->IsEnabled() ) {
				this->SetHotState(false);
				this->Invalidate();
			}
		}
		TemplateLabelUI<T>::DoEvent(event);
	}

	virtual void SwitchPaneVisible()
	{
		if(m_sSwitchControlVisible.IsEmpty()) 
			return;

		CControlUI* pControl = this->GetManager()->FindControl(m_sSwitchControlVisible);
		if(!pControl) return;
		pControl->SetPaneVisible(!pControl->IsPaneVisible());
	}

	virtual void SetSwitchPaneVisible(LPCTSTR ControlName)
	{
		m_sSwitchControlVisible = ControlName;
	}

	virtual void BindTabIndex(int _BindTabIndex)
	{
		if( _BindTabIndex >= 0)
			m_iBindTabIndex	= _BindTabIndex;
	}

	virtual void BindTabIndexName(LPCTSTR _BindTabIndexName)
	{
		m_sBindTabIndexName = _BindTabIndexName;
	}

	virtual void BindTabLayoutName(LPCTSTR _TabLayoutName)
	{
		if(_TabLayoutName)
			m_sBindTabLayoutName = _TabLayoutName;
	}

	virtual void BindTriggerTabSel(int _SetSelectIndex = -1)
	{
		CDuiString pstrName = GetBindTabLayoutName();

		if(GetBindTabLayoutIndex() >= 0 || _SetSelectIndex >= 0 )
		{
			CTabLayoutUI* pTabLayout = static_cast<CTabLayoutUI*>(this->GetManager()->FindControl(pstrName));
			if(!pTabLayout) return;
			pTabLayout->SelectItem(_SetSelectIndex >=0?_SetSelectIndex:GetBindTabLayoutIndex());
		}
		else if(!m_sBindTabIndexName.IsEmpty())
		{
			CTabLayoutUI* pTabLayout = dynamic_cast<CTabLayoutUI*>(this->GetManager()->FindControl(pstrName));
			if(!pTabLayout) return;
			CControlUI *pControl = static_cast<CControlUI*>(this->GetManager()->FindControl(m_sBindTabIndexName));
			if(pControl)
				pTabLayout->SelectItem(pControl);
		}
	}

	virtual void RemoveBindTabIndex()
	{
		m_iBindTabIndex	= -1;
		m_sBindTabLayoutName.Empty();
	}

	virtual int	 GetBindTabLayoutIndex()
	{
		return m_iBindTabIndex;
	}

	virtual CDuiString GetBindTabLayoutIndexName()
	{
		return m_sBindTabIndexName;
	}

	virtual CDuiString GetBindTabLayoutName()
	{
		return m_sBindTabLayoutName;
	}

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override
	{
		if( _tcsicmp(pstrName, _T("switchpanevisible")) == 0 ) SetSwitchPaneVisible(pstrValue);
		else if( _tcsicmp(pstrName, _T("bindtabindex")) == 0 ) BindTabIndex(_ttoi(pstrValue));
		else if( _tcsicmp(pstrName, _T("bindtabindexname")) == 0 ) BindTabIndexName(pstrValue);
		else if( _tcsicmp(pstrName, _T("bindtablayoutname")) == 0 ) BindTabLayoutName(pstrValue);	
		else TemplateLabelUI<T>::SetAttribute(pstrName, pstrValue);
	}

protected:
	CDuiString m_sSwitchControlVisible;

	int			m_iBindTabIndex;
	CDuiString	m_sBindTabIndexName;
	CDuiString	m_sBindTabLayoutName;
};

//////////////////////////////////////////////////////////////////////////
class UILIB_API CButtonHLayoutUI : public TemplateButtonUI<CHorizontalLayoutUI>
{
public:
	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	DECLARE_DUICONTROL(CButtonHLayoutUI)
};

//////////////////////////////////////////////////////////////////////////
class UILIB_API CButtonVLayoutUI : public TemplateButtonUI<CVerticalLayoutUI>
{
public:
	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	DECLARE_DUICONTROL(CButtonVLayoutUI)
};

//////////////////////////////////////////////////////////////////////////
class UILIB_API CButtonLayoutUI : public TemplateButtonUI<CDynamicLayoutUI>
{
public:
	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	DECLARE_DUICONTROL(CButtonLayoutUI)
};

//////////////////////////////////////////////////////////////////////////
class UILIB_API CButtonUI : public CLabelUI
{
	DECLARE_DUICONTROL(CButtonUI)

public:
	CButtonUI();
	virtual ~CButtonUI();

	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;
	virtual UINT GetControlFlags() const override;

	virtual bool Activate() override;
	virtual void DoEvent(TEventUI& event) override;
	virtual void SetNormalImage(LPCTSTR pStrImage) override;
	virtual void PaintStatusImage(UIRender *pRender) override;
	virtual void OnAnimationStep(int nTotalFrame, int nCurFrame, int nAnimationID) override;
	void OnTimer(int nTimerID);
	void SetFade(uiBool bFade);
	uiBool GetFade() const;

	virtual void SwitchPaneVisible();
	virtual void SetSwitchPaneVisible(LPCTSTR ControlName);

	virtual void BindTabIndex(int _BindTabIndex);
	virtual void BindTabIndexName(LPCTSTR _BindTabIndexName);
	virtual void BindTabLayoutName(LPCTSTR _TabLayoutName);
	virtual void BindTriggerTabSel(int _SetSelectIndex = -1);
	virtual void RemoveBindTabIndex();
	virtual int	 GetBindTabLayoutIndex();
	virtual CDuiString GetBindTabLayoutIndexName();
	virtual CDuiString GetBindTabLayoutName();

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;

//		virtual void PaintText(UIRender *pRender) override;
protected:
	CDuiString m_sSwitchControlVisible;

	int			m_iBindTabIndex;
	CDuiString	m_sBindTabIndexName;
	CDuiString	m_sBindTabLayoutName;

	uiBool			m_bFade;
	CStdRefPtr<UIImageAttr> m_pLastImage;
	BYTE			m_bFadeAlpha;
	uiBool			m_bMouseHove;
	uiBool			m_bMouseLeave;
	enum {
		FADE_IN_ID			= 8,
		FADE_OUT_ID			= 9,
	#ifdef _DEBUG
		FADE_ELLAPSE		= 15,
	#else
		FADE_ELLAPSE		= 5,
	#endif
		FADE_FRAME_COUNT	= 10,
	};
};

} // namespace DuiLib

#endif // __UIBUTTON_H__
