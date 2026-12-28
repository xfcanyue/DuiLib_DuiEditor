#include "StdAfx.h"
#include "UIProgress.h"

namespace DuiLib
{
IMPLEMENT_DUICONTROL(CProgressUI)

CProgressUI::CProgressUI() : m_bShowText(false), m_bHorizontal(true), m_nMin(0), m_nMax(100), m_nValue(0), m_bStretchForeImage(true)
{
	m_uTextStyle = DT_SINGLELINE | DT_VCENTER;
	//SetFixedHeight(12);
}

LPCTSTR CProgressUI::GetClass() const
{
	return _T("Progress");
}

LPVOID CProgressUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_PROGRESS) == 0 ) return static_cast<CProgressUI*>(this);
	return CLabelLayoutUI::GetInterface(pstrName);
}

bool CProgressUI::IsShowText()
{
	return m_bShowText;
}

void CProgressUI::SetShowText(bool bShowText)
{
	if( m_bShowText == bShowText ) return;
	m_bShowText = bShowText;
	if(!m_bShowText) SetText(_T(""));
}

bool CProgressUI::IsHorizontal()
{
	return m_bHorizontal;
}

void CProgressUI::SetHorizontal(bool bHorizontal)
{
	if( m_bHorizontal == bHorizontal ) return;

	m_bHorizontal = bHorizontal;
	Invalidate();
}

int CProgressUI::GetMinValue() const
{
	return m_nMin;
}

void CProgressUI::SetMinValue(int nMin)
{
	m_nMin = nMin;
	Invalidate();
}

int CProgressUI::GetMaxValue() const
{
	return m_nMax;
}

void CProgressUI::SetMaxValue(int nMax)
{
	m_nMax = nMax;
	Invalidate();
}

int CProgressUI::GetValue() const
{
	return m_nValue;
}

void CProgressUI::SetValue(int nValue)
{
	if(nValue == m_nValue || nValue<m_nMin || nValue > m_nMax) {
		return;
	}
	m_nValue = nValue;
	Invalidate();
	UpdateText();
}

void CProgressUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("hor")) == 0 ) SetHorizontal(_tcsicmp(pstrValue, _T("true")) == 0);
	else if( _tcsicmp(pstrName, _T("min")) == 0 ) SetMinValue(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("max")) == 0 ) SetMaxValue(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("value")) == 0 ) SetValue(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("isstretchfore"))==0) SetStretchForeImage(_tcsicmp(pstrValue, _T("true")) == 0? true : false);
	else CLabelLayoutUI::SetAttribute(pstrName, pstrValue);
}

void CProgressUI::PaintForeColor(UIRender *pRender)
{
	if(m_dwForeColor.IsTransparent()) return;

	if( m_nMax <= m_nMin ) m_nMax = m_nMin + 1;
	if( m_nValue > m_nMax ) m_nValue = m_nMax;
	if( m_nValue < m_nMin ) m_nValue = m_nMin;

	CDuiRect rc = m_rcItem;
	if( m_bHorizontal ) {
		rc.right = m_rcItem.left + (m_nValue - m_nMin) * m_rcItem.GetWidth() / (m_nMax - m_nMin);
	}
	else {
		rc.top = m_rcItem.top + m_rcItem.GetHeight() * (m_nMax - m_nValue) / (m_nMax - m_nMin);
	}
	
	pRender->DrawColor(rc, GetBorderRound(), GetAdjustColor(m_dwForeColor));
}

void CProgressUI::PaintForeImage(UIRender *pRender)
{
	if( m_nMax <= m_nMin ) m_nMax = m_nMin + 1;
	if( m_nValue > m_nMax ) m_nValue = m_nMax;
	if( m_nValue < m_nMin ) m_nValue = m_nMin;

	CDuiRect rc;
	if( m_bHorizontal ) {
		int width = (m_nValue - m_nMin) * m_rcItem.GetWidth() / (m_nMax - m_nMin);
		rc.SetRect(0, 0, width, m_rcItem.GetHeight());
	}
	else {
		int top = m_rcItem.GetHeight() * (m_nMax - m_nValue) / (m_nMax - m_nMin);
		rc.SetRect(0, top, m_rcItem.GetWidth(), m_rcItem.GetHeight());
	}

	if( m_pForeImage != NULL ) 
	{
		if (m_bStretchForeImage) 
		{
			m_pForeImage->SetDest(rc);
		}
		else 
		{
			m_pForeImage->SetDest(rc);
			m_pForeImage->SetSource(rc);
		}
		DrawImage(pRender, m_pForeImage);
	}
}

bool CProgressUI::IsStretchForeImage()
{
	return m_bStretchForeImage;
}

void CProgressUI::SetStretchForeImage( bool bStretchForeImage /*= true*/ )
{
	if (m_bStretchForeImage==bStretchForeImage)		return;
	m_bStretchForeImage=bStretchForeImage;
	Invalidate();
}

void CProgressUI::UpdateText()
{
	if(m_bShowText) {
		CDuiString sText;
		sText.Format(_T("%.0f%%"), (m_nValue - m_nMin) * 100.0f / (m_nMax - m_nMin));
		SetText(sText);
	}
}
} // namespace DuiLib


