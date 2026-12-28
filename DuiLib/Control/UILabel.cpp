#include "StdAfx.h"
#include "UILabel.h"

//#include <atlconv.h>
namespace DuiLib
{
//////////////////////////////////////////////////////////////////////////
IMPLEMENT_DUICONTROL(CLabelHLayoutUI)

LPCTSTR CLabelHLayoutUI::GetClass() const
{
	return _T("LabelHLayout");
}

LPVOID CLabelHLayoutUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_LABEL_HLAYOUT) == 0 ) return static_cast<CLabelHLayoutUI*>(this);
	return CHorizontalLayoutUI::GetInterface(pstrName);
}

//////////////////////////////////////////////////////////////////////////
IMPLEMENT_DUICONTROL(CLabelVLayoutUI)

LPCTSTR CLabelVLayoutUI::GetClass() const
{
	return _T("LabelVLayout");
}

LPVOID CLabelVLayoutUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_LABEL_VLAYOUT) == 0 ) return static_cast<CLabelVLayoutUI*>(this);
	return CVerticalLayoutUI::GetInterface(pstrName);
}

//////////////////////////////////////////////////////////////////////////
IMPLEMENT_DUICONTROL(CLabelLayoutUI)

LPCTSTR CLabelLayoutUI::GetClass() const
{
	return _T("LabelLayout");
}

LPVOID CLabelLayoutUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_LABEL_LAYOUT) == 0 ) return static_cast<CLabelLayoutUI*>(this);
	return CDynamicLayoutUI::GetInterface(pstrName);
}

//////////////////////////////////////////////////////////////////////////

IMPLEMENT_DUICONTROL(CLabelUI)

CLabelUI::CLabelUI()
{
	m_uTextStyle = DT_VCENTER | DT_SINGLELINE;
}

CLabelUI::~CLabelUI()
{
}

LPCTSTR CLabelUI::GetClass() const
{
	return _T("Label");
}

LPVOID CLabelUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_LABEL) == 0 ) return static_cast<CLabelUI*>(this);
	return CControlUI::GetInterface(pstrName);
}

UINT CLabelUI::GetControlFlags() const
{
	return IsEnabled() ? UIFLAG_SETCURSOR : 0;
}

CDuiSize CLabelUI::EstimateSize(CDuiSize szAvailable)
{
	if (IsAutoCalcWidth() || IsAutoCalcHeight()) 
	{
		CDuiSize szFact = szAvailable;

		if(IsAutoCalcWidth())
		{
			CDuiRect rcText = szAvailable;
			GetManager()->Render()->DrawText(rcText, GetTextPadding(), GetText(), m_dwTextColor, GetRuntimeFont(), DT_CALCRECT | m_uTextStyle);
			szFact.cx = rcText.GetWidth();
		}
	
		if(IsAutoCalcHeight())
		{
			int h = GetFontHeight();
			CDuiRect rcTextPadding = GetTextPadding();
			szFact.cy = rcTextPadding.top + rcTextPadding.bottom + h + LogicalToPixel(4);
		}
		
		return szFact;
	}

	//注释掉了，不需要自动计算高度，modify by liqs99
	return CControlUI::EstimateSize(szAvailable);
}

void CLabelUI::DoEvent(TEventUI& event)
{
	if( event.Type == UIEVENT_SETFOCUS ) 
	{
		SetFocusState(true);
		return;
	}
	if( event.Type == UIEVENT_KILLFOCUS ) 
	{
		SetFocusState(false);
		return;
	}
	CControlUI::DoEvent(event);
}

void CLabelUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	CControlUI::SetAttribute(pstrName, pstrValue);
}

void CLabelUI::PaintText(UIRender *pRender)
{
	CDuiString sText = GetText();
	if(sText.IsEmpty()) return;

	CDuiRect rcText = m_rcItem;
	CDuiColor dwColor = GetRuntimeTextColor();
	RefUIFont pFont = GetRuntimeFont();
	CDuiRect rcTextPadding = GetTextPadding();

	if(IsPushedState())
	{
		CDuiRect rc = GetPushedTextPadding();
		if(!rc.IsNull()) rcTextPadding = rc;
	}


	pRender->DrawText(rcText, rcTextPadding, sText, dwColor, pFont, GetTextStyle());
}
} // namespace DuiLib

