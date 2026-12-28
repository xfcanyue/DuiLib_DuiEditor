#include "StdAfx.h"
#include "UIIconButton.h"


namespace DuiLib
{

IMPLEMENT_DUICONTROL(CIconButtonUI)

CIconButtonUI::CIconButtonUI(void) : m_szIcon(16,16)
{
	SetChildVAlign(DT_VCENTER);
	Add(m_pIconUI = new CButtonUI);
	m_pIconUI->SetFixedWidth(m_szIcon.cx);
	m_pIconUI->SetFixedHeight(m_szIcon.cy);
	m_pIconUI->SetMouseEnabled(false);
}


CIconButtonUI::~CIconButtonUI(void)
{
}

LPCTSTR CIconButtonUI::GetClass() const
{
	return _T("IconButton");
}

LPVOID CIconButtonUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcscmp(pstrName, DUI_CTR_ICONBUTTON) == 0 ) return static_cast<CIconButtonUI*>(this);
	return CButtonLayoutUI::GetInterface(pstrName);
}

void CIconButtonUI::DoInit()
{
	m_pIconUI->SetFixedWidth(m_szIcon.cx);
	m_pIconUI->SetFixedHeight(m_szIcon.cy);
}

CDuiSize CIconButtonUI::EstimateSize(CDuiSize szAvailable)
{
	if (IsAutoCalcWidth() || IsAutoCalcHeight()) 
	{
		CDuiString sText = GetText();

		CDuiRect rcText(0, 0, szAvailable.cx, szAvailable.cy);

		GetManager()->Render()->DrawText(rcText, GetTextPadding(), sText, m_dwTextColor, GetRuntimeFont(), DT_CALCRECT | m_uTextStyle);

		CDuiRect rcInset = GetInset();
		CDuiSize szIcon = LogicalToPixel(m_szIcon);
		CDuiSize szFact = szAvailable;

		if(IsAutoCalcWidth())
		{	
			szFact.cx = rcText.GetWidth() + rcInset.left + rcInset.right + szIcon.cx;
		}

		if(IsAutoCalcHeight())
		{
			szFact.cy = rcText.GetHeight() + rcInset.top + rcInset.bottom + szIcon.cy;
		}

		return szFact;
	}

	return CButtonLayoutUI::EstimateSize(szAvailable);
}

void CIconButtonUI::PaintText(UIRender *pRender)
{
	CDuiString sText = GetText();
	if(sText.IsEmpty()) return;

	CDuiRect rcText = m_rcItem;
	CDuiColor dwColor = GetRuntimeTextColor();
	RefUIFont pFont = GetRuntimeFont();

	//////////////////////////////////////////////////////////////////////////
	CDuiRect rcInset = GetInset();
	rcText.SetInset(rcInset);

	rcText.left += m_szIcon.cx;

	pRender->DrawText(rcText, GetTextPadding(), sText, dwColor, pFont, GetTextStyle());
}

void CIconButtonUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("iconsize")) == 0 )
	{
		CDuiSize cx(pstrValue);
		m_szIcon = cx;
		m_pIconUI->SetFixedWidth(m_szIcon.cx);
		m_pIconUI->SetFixedHeight(m_szIcon.cy);
	}
	else if( _tcsicmp(pstrName, _T("iconnormalimage")) == 0 ) SetIconNormalImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("iconhotimage")) == 0 ) SetIconHotImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("iconpushedimage")) == 0 ) SetIconPushedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("iconfocusedimage")) == 0 ) SetIconFocusedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("icondisabledimage")) == 0 ) SetIconDisabledImage(pstrValue);
	else CButtonLayoutUI::SetAttribute(pstrName, pstrValue);
}

CDuiString CIconButtonUI::GetIconNormalImage() const
{
	return m_pIconUI->GetNormalImage();
}

void CIconButtonUI::SetIconNormalImage(LPCTSTR pStrImage)
{
	m_pIconUI->SetNormalImage(pStrImage);
}

CDuiString CIconButtonUI::GetIconHotImage() const
{
	return m_pIconUI->GetHotImage();
}

void CIconButtonUI::SetIconHotImage(LPCTSTR pStrImage)
{
	m_pIconUI->SetHotImage(pStrImage);
}

CDuiString CIconButtonUI::GetIconPushedImage() const
{
	return m_pIconUI->GetPushedImage();
}

void CIconButtonUI::SetIconPushedImage(LPCTSTR pStrImage)
{
	m_pIconUI->SetPushedImage(pStrImage);
}

CDuiString CIconButtonUI::GetIconFocusedImage() const
{
	return m_pIconUI->GetFocusedImage();
}

void CIconButtonUI::SetIconFocusedImage(LPCTSTR pStrImage)
{
	m_pIconUI->SetFocusedImage(pStrImage);
}

CDuiString CIconButtonUI::GetIconDisabledImage() const
{
	return m_pIconUI->GetDisabledImage();
}

void CIconButtonUI::SetIconDisabledImage(LPCTSTR pStrImage)
{
	m_pIconUI->SetDisabledImage(pStrImage);
}

} // namespace DuiLib

