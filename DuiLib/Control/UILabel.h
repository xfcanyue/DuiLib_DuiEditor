#ifndef __UILABEL_H__
#define __UILABEL_H__

#pragma once

namespace DuiLib
{
template< typename T = CControlUI>
class TemplateLabelUI : public T
//class TemplateLabelUI : public CContainerUI
{
public:
	TemplateLabelUI() {}
	virtual ~TemplateLabelUI() {}

	virtual UINT GetControlFlags() const override
	{
		return this->IsEnabled() ? UIFLAG_SETCURSOR : 0;
	}

	virtual CDuiSize EstimateSize(CDuiSize szAvailable) override
	{
		if (this->IsAutoCalcWidth() || this->IsAutoCalcHeight())
		{			
			CDuiSize szFact = szAvailable;

			if(this->IsAutoCalcWidth())
			{
				CDuiRect rcText = szAvailable;
				CDuiRect rcTextPadding = this->GetTextPadding();
				this->GetManager()->Render()->DrawText(rcText, rcTextPadding, this->GetText(), this->GetTextColor(), this->GetRuntimeFont(), DT_CALCRECT | this->GetTextStyle());

				szFact.cx = rcText.GetWidth();
			}

			if(this->IsAutoCalcHeight())
			{
				int h = this->GetFontHeight();
				CDuiRect rcTextPadding = this->GetTextPadding();
				szFact.cy = rcTextPadding.top + rcTextPadding.bottom + h + this->LogicalToPixel(4);
			}

			return szFact;
		}

		return CControlUI::EstimateSize(szAvailable);
	}

	virtual void DoEvent(TEventUI& event) override
	{
		if( event.Type == UIEVENT_SETFOCUS ) 
		{
			this->SetFocusState(true);
			return;
		}
		if( event.Type == UIEVENT_KILLFOCUS ) 
		{
			this->SetFocusState(false);
			return;
		}
		CControlUI::DoEvent(event);
	}

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override
	{
		T::SetAttribute(pstrName, pstrValue);
	}

	virtual void PaintText(UIRender *pRender) override
	{
		CDuiString sText = this->GetText();
		if(sText.IsEmpty()) return;

		CDuiRect rcText = this->GetPos();
		CDuiColor dwColor = this->GetRuntimeTextColor();
		RefUIFont pFont = this->GetRuntimeFont();

		pRender->DrawText(rcText, this->GetTextPadding(), sText, dwColor, pFont, this->GetTextStyle());
	}
};

//////////////////////////////////////////////////////////////////////////
class UILIB_API CLabelHLayoutUI : public TemplateLabelUI<CHorizontalLayoutUI>
{
public:
	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	DECLARE_DUICONTROL(CLabelHLayoutUI)
};

//////////////////////////////////////////////////////////////////////////
class UILIB_API CLabelVLayoutUI : public TemplateLabelUI<CVerticalLayoutUI>
{
public:
	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	DECLARE_DUICONTROL(CLabelVLayoutUI)
};

//////////////////////////////////////////////////////////////////////////
class UILIB_API CLabelLayoutUI : public TemplateLabelUI<CDynamicLayoutUI>
{
public:
	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	DECLARE_DUICONTROL(CLabelLayoutUI)
};

//////////////////////////////////////////////////////////////////////////
class UILIB_API CLabelUI : public CControlUI
{
	DECLARE_DUICONTROL(CLabelUI)
public:
	CLabelUI();
	~CLabelUI();

	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;
	virtual UINT GetControlFlags() const override;

	virtual CDuiSize EstimateSize(CDuiSize szAvailable) override;
	virtual void DoEvent(TEventUI& event) override;
	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;

	virtual void PaintText(UIRender *pRender) override;
};
} // namespace DuiLib

#endif // __UILABEL_H__
