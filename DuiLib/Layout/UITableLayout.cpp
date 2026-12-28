#include "StdAfx.h"
#include "UITableLayout.h"

namespace DuiLib
{
IMPLEMENT_DUICONTROL(CTableLayoutUI)
CTableLayoutUI::CTableLayoutUI()
{
	m_nDefRowHeight = 30;
	m_bAutoCalcHeight = true;
	for (int i=0; i<MAX_TABLE_COLUMN_COUNT; i++)
	{
		m_aColWidth[i] = 0;
		m_aColMinWidth[i] = 0;
		m_aColMaxWidth[i] = 9999;
		m_aColAutoCalcWidth[i] = false;
		m_aColInset[i] = CDuiRect(0,0,0,0);
		m_aColTextPadding[i] = CDuiRect(0,0,0,0);
	}
}

LPCTSTR CTableLayoutUI::GetClass() const
{
	return _T("TableLayout");
}

LPVOID CTableLayoutUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_TABLELAYOUT) == 0 ) return static_cast<CTableLayoutUI*>(this);
	return CVerticalLayoutUI::GetInterface(pstrName);
}

void CTableLayoutUI::SetColWidth(int col, int nWidth)
{
	if(col < 0 || col >= MAX_TABLE_COLUMN_COUNT) return;
	m_aColWidth[col] = nWidth;
}

int CTableLayoutUI::GetColWidth(int col) const
{
	if(col < 0 || col >= MAX_TABLE_COLUMN_COUNT) return 0;
	return m_aColWidth[col];
}

void CTableLayoutUI::SetColMinWidth(int col, int nWidth)
{
	if(col < 0 || col >= MAX_TABLE_COLUMN_COUNT) return;
	m_aColMinWidth[col] = nWidth;
}

int CTableLayoutUI::GetColMinWidth(int col) const
{
	if(col < 0 || col >= MAX_TABLE_COLUMN_COUNT) return 0;
	return m_aColMinWidth[col];
}

void CTableLayoutUI::SetColMaxWidth(int col, int nWidth)
{
	if(col < 0 || col >= MAX_TABLE_COLUMN_COUNT) return;
	m_aColMaxWidth[col] = nWidth;
}

int CTableLayoutUI::GetColMaxWidth(int col) const
{
	if(col < 0 || col >= MAX_TABLE_COLUMN_COUNT) return 0;
	return m_aColMaxWidth[col];
}

bool CTableLayoutUI::IsColAutoCalcWidth(int col) const
{
	if(col < 0 || col >= MAX_TABLE_COLUMN_COUNT) return 0;
	return m_aColAutoCalcWidth[col];
}

void CTableLayoutUI::SetColAutoCalcWidth(int col, bool bAutoCalcWidth)
{
	if(col < 0 || col >= MAX_TABLE_COLUMN_COUNT) return;
	m_aColAutoCalcWidth[col] = bAutoCalcWidth;
}

CDuiRect CTableLayoutUI::GetColInset(int col) const
{
	if(col < 0 || col >= MAX_TABLE_COLUMN_COUNT) return CDuiRect(0,0,0,0);
	return m_aColInset[col];
}

void CTableLayoutUI::SetColInset(int col, CDuiRect rcInset)
{
	if(col < 0 || col >= MAX_TABLE_COLUMN_COUNT) return;
	m_aColInset[col] = rcInset;
}

CDuiRect CTableLayoutUI::GetColTextPadding(int col) const
{
	if(col < 0 || col >= MAX_TABLE_COLUMN_COUNT) return CDuiRect(0,0,0,0);
	return m_aColTextPadding[col];
}

void CTableLayoutUI::SetColTextPadding(int col, CDuiRect rc)
{
	if(col < 0 || col >= MAX_TABLE_COLUMN_COUNT) return;
	m_aColTextPadding[col] = rc;
}

void CTableLayoutUI::SetDefRowHeight(int height)			
{ 
	m_nDefRowHeight = height; 
}

int CTableLayoutUI::GetDefRowHeight() const					
{ 
	return LogicalToPixel(m_nDefRowHeight);
}

void CTableLayoutUI::DoInit()
{

}

void CTableLayoutUI::DoEvent(TEventUI& event)
{
	CVerticalLayoutUI::DoEvent(event);
}

void CTableLayoutUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	CControlUI::SetPos(rc, bNeedInvalidate);
	rc = m_rcItem;

	// Adjust for inset
	rc.SetInset(GetInset());
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) rc.Deflate(0, 0, m_pVerticalScrollBar->GetFixedWidth(), 0);
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) rc.Deflate(0, 0, 0, m_pHorizontalScrollBar->GetFixedHeight());

	if( m_items.GetSize() == 0) {
		ProcessScrollBar(rc, 0, 0);
		return;
	}

	// Determine the minimum size
	CDuiSize szAvailable = rc;
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) 
		szAvailable.Inflate(m_pHorizontalScrollBar->GetScrollRange(), 0);
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) 
		szAvailable.Inflate(0, m_pVerticalScrollBar->GetScrollRange());

	int cxNeeded = 0;
	int nAdjustables = 0;
	int cyFixed = 0;
	int nEstimateNum = 0;
	CDuiSize szControlAvailable;
	int iControlMaxWidth = 0;
	int iControlMaxHeight = 0;
	// 子控件间距为逻辑值，布局计算统一使用像素值
	const int iChildPadding = GetChildPadding();
	for( int it1 = 0; it1 < m_items.GetSize(); it1++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(m_items[it1]);
		if( !pControl->IsVisible() ) continue;
		if( pControl->IsFloat() ) continue;
		szControlAvailable = szAvailable;
		CDuiRect rcPadding = pControl->GetPadding();
		szControlAvailable.Deflate(rcPadding.left + rcPadding.right, 0);
		iControlMaxWidth = pControl->GetFixedWidth();
		iControlMaxHeight = pControl->GetFixedHeight();
		if (iControlMaxWidth <= 0) iControlMaxWidth = pControl->GetMaxWidth(); 
		if (iControlMaxHeight <= 0) iControlMaxHeight = pControl->GetMaxHeight();
		if (szControlAvailable.cx > iControlMaxWidth) szControlAvailable.cx = iControlMaxWidth;
		if (szControlAvailable.cy > iControlMaxHeight) szControlAvailable.cy = iControlMaxHeight;
		CDuiSize sz = pControl->EstimateSize(szControlAvailable);
		if( sz.cy == 0 ) {
			nAdjustables++;
		}
		else {
			if( sz.cy < pControl->GetMinHeight() ) sz.cy = pControl->GetMinHeight();
			if( sz.cy > pControl->GetMaxHeight() ) sz.cy = pControl->GetMaxHeight();
		}
		cyFixed += sz.cy + pControl->GetPadding().top + pControl->GetPadding().bottom;

		sz.cx = MAX(sz.cx, 0);
		if( sz.cx < pControl->GetMinWidth() ) sz.cx = pControl->GetMinWidth();
		if( sz.cx > pControl->GetMaxWidth() ) sz.cx = pControl->GetMaxWidth();
		cxNeeded = MAX(cxNeeded, sz.cx + rcPadding.left + rcPadding.right);
		nEstimateNum++;
	}
	cyFixed += (nEstimateNum - 1) * iChildPadding;

	// Place elements
	int cyNeeded = 0;
	int cyExpand = 0;
	if( nAdjustables > 0 ) cyExpand = MAX(0, (szAvailable.cy - cyFixed) / nAdjustables);
	// Position the elements
	CDuiSize szRemaining = szAvailable;
	int iPosY = rc.top;
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) {
		iPosY -= m_pVerticalScrollBar->GetScrollPos();
	}
	else {
		// 子控件垂直对其方式
		if(nAdjustables <= 0) {
			UINT iChildAlign = GetChildVAlign(); 
			if (iChildAlign == DT_VCENTER) {
				iPosY += (szAvailable.cy -cyFixed) / 2;
			}
			else if (iChildAlign == DT_BOTTOM) {
				iPosY += (szAvailable.cy - cyFixed);
			}
		}
	}
	int iEstimate = 0;
	int iAdjustable = 0;
	int cyFixedRemaining = cyFixed;
	for( int it2 = 0; it2 < m_items.GetSize(); it2++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(m_items[it2]);
		if( !pControl->IsVisible() ) continue;
		if( pControl->IsFloat() ) {
			SetFloatPos(it2);
			continue;
		}

		iEstimate += 1;
		CDuiRect rcPadding = pControl->GetPadding();
		szRemaining.Deflate(0, rcPadding.top);

		szControlAvailable = szRemaining;
		szControlAvailable.Deflate(rcPadding.left + rcPadding.right, 0);
		iControlMaxWidth = pControl->GetFixedWidth();
		iControlMaxHeight = pControl->GetFixedHeight();
		if (iControlMaxWidth <= 0) iControlMaxWidth = pControl->GetMaxWidth(); 
		if (iControlMaxHeight <= 0) iControlMaxHeight = pControl->GetMaxHeight();
		if (szControlAvailable.cx > iControlMaxWidth) szControlAvailable.cx = iControlMaxWidth;
		if (szControlAvailable.cy > iControlMaxHeight) szControlAvailable.cy = iControlMaxHeight;
		cyFixedRemaining = cyFixedRemaining - (rcPadding.top + rcPadding.bottom);
		if (iEstimate > 1) cyFixedRemaining = cyFixedRemaining - iChildPadding;
		CDuiSize sz = pControl->EstimateSize(szControlAvailable);
		if( sz.cy == 0 ) {
			iAdjustable++;
			sz.cy = cyExpand;
			// Distribute remaining to last element (usually round-off left-overs)
			if( iAdjustable == nAdjustables ) {
				sz.cy = MAX(0, szRemaining.cy - rcPadding.bottom - cyFixedRemaining);
			} 
			if( sz.cy < pControl->GetMinHeight() ) sz.cy = pControl->GetMinHeight();
			if( sz.cy > pControl->GetMaxHeight() ) sz.cy = pControl->GetMaxHeight();
		}
		else {
			if( sz.cy < pControl->GetMinHeight() ) sz.cy = pControl->GetMinHeight();
			if( sz.cy > pControl->GetMaxHeight() ) sz.cy = pControl->GetMaxHeight();
			cyFixedRemaining -= sz.cy;
		}

		sz.cx = MAX(sz.cx, 0);
		if( sz.cx == 0 ) sz.cx = szAvailable.cx - rcPadding.left - rcPadding.right;
		if( sz.cx > szControlAvailable.cx ) sz.cx = szControlAvailable.cx;
		if( sz.cx < pControl->GetMinWidth() ) sz.cx = pControl->GetMinWidth();

		UINT iChildAlign = GetChildAlign(); 
		if (iChildAlign == DT_CENTER) {
			int iPosX = rc.CenterPoint().x;
			if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) {
				iPosX += m_pHorizontalScrollBar->GetScrollRange() / 2;
				iPosX -= m_pHorizontalScrollBar->GetScrollPos();
			}
			CDuiRect rcCtrl(iPosX - sz.cx/2, iPosY + rcPadding.top, iPosX + sz.cx - sz.cx/2, iPosY + sz.cy + rcPadding.top);
			pControl->SetPos(rcCtrl, false);
		}
		else if (iChildAlign == DT_RIGHT) {
			int iPosX = rc.right;
			if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) {
				iPosX += m_pHorizontalScrollBar->GetScrollRange();
				iPosX -= m_pHorizontalScrollBar->GetScrollPos();
			}
			CDuiRect rcCtrl(iPosX - rcPadding.right - sz.cx, iPosY + rcPadding.top, iPosX - rcPadding.right, iPosY + sz.cy + rcPadding.top );
			pControl->SetPos(rcCtrl, false);
		}
		else {
			int iPosX = rc.left;
			if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) {
				iPosX -= m_pHorizontalScrollBar->GetScrollPos();
			}
			CDuiRect rcCtrl( iPosX + rcPadding.left, iPosY + rcPadding.top, iPosX + rcPadding.left + sz.cx, iPosY + sz.cy + rcPadding.top );
			pControl->SetPos(rcCtrl, false);
		}

		iPosY += sz.cy + iChildPadding + rcPadding.top + rcPadding.bottom;
		cyNeeded += sz.cy + rcPadding.top + rcPadding.bottom;
		szRemaining.Deflate(0, sz.cy + iChildPadding + rcPadding.bottom);
	}
	cyNeeded += (nEstimateNum - 1) * iChildPadding;

	// Process the scrollbar
	ProcessScrollBar(rc, cxNeeded, cyNeeded);
}

void CTableLayoutUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("rowheight")) == 0 )
	{
		SetDefRowHeight(_ttoi(pstrValue));
	}
	else
		CVerticalLayoutUI::SetAttribute(pstrName, pstrValue);
}

//////////////////////////////////////////////////////////////////////////
IMPLEMENT_DUICONTROL(CTRUI)
CTRUI::CTRUI()
{
}

LPCTSTR CTRUI::GetClass() const
{
	return _T("TR");
}

LPVOID CTRUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_TABLEROW) == 0 ) return static_cast<CTRUI*>(this);
	return COptionLayoutUI::GetInterface(pstrName);
}

UINT CTRUI::GetControlFlags() const
{
	return 0;
}


CTableLayoutUI *CTRUI::GetTable() const
{
	CTableLayoutUI *pTable = NULL;

	if(GetParent() && GetParent()->GetInterface(DUI_CTR_TABLELAYOUT))
	{
		pTable = static_cast<CTableLayoutUI *>(GetParent());
	}
	else if(GetExtraParent() && GetExtraParent()->GetInterface(DUI_CTR_TABLELAYOUT))
	{
		pTable = static_cast<CTableLayoutUI *>(GetExtraParent());
	}

	return pTable;
}

bool CTRUI::Add(CControlUI* pControl)
{
	if(!pControl->GetInterface(DUI_CTR_TABLECOL))
		return false;

	return COptionLayoutUI::Add(pControl);
}

bool CTRUI::AddAt(CControlUI* pControl, int iIndex)
{
	if(!pControl->GetInterface(DUI_CTR_TABLECOL))
		return false;

	return COptionLayoutUI::AddAt(pControl, iIndex);
}

void CTRUI::DoInit()
{

}

CDuiSize CTRUI::EstimateSize(CDuiSize szAvailable)
{
	if(GetFixedHeight() == 0 && GetParent() && GetParent()->GetInterface(DUI_CTR_TABLELAYOUT))
	{
		CDuiSize sz;
		CTableLayoutUI *pTable = (CTableLayoutUI *)GetParent();
		sz.cy = pTable->GetDefRowHeight();

		if(IsAutoCalcWidth())
		{
			for (int it=0; it<GetCount(); it++)
			{
				CDuiSize szControl;
				CControlUI *pControl = GetItemAt(it);
				if(!pControl->IsVisible()) continue;
				szControl = pControl->EstimateSize(szAvailable);
				CDuiRect padding = pControl->GetPadding();
				sz.Inflate(szControl.cx + padding.left + padding.right, 0);
			}
		}

		return sz;
	}
	return COptionLayoutUI::EstimateSize(szAvailable);
}

void CTRUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	COptionLayoutUI::SetAttribute(pstrName, pstrValue);
}

//////////////////////////////////////////////////////////////////////////
IMPLEMENT_DUICONTROL(CTDUI)
CTDUI::CTDUI()
{
	SetTextStyle(DT_LEFT|DT_VCENTER|DT_SINGLELINE);
}

LPCTSTR CTDUI::GetClass() const
{
	return _T("TD");
}

LPVOID CTDUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_TABLECOL) == 0 ) return static_cast<CTDUI*>(this);
	return COptionLayoutUI::GetInterface(pstrName);
}

UINT CTDUI::GetControlFlags() const
{
	return 0;
}

CTRUI *CTDUI::GetRow() const
{
	CTRUI *pRow = NULL;
	if(GetParent() && GetParent()->GetInterface(DUI_CTR_TABLEROW))
	{
		pRow = static_cast<CTRUI *>(GetParent());
	}
	else if(GetExtraParent() && GetExtraParent()->GetInterface(DUI_CTR_TABLEROW))
	{
		pRow = static_cast<CTRUI *>(GetExtraParent());
	}
	return pRow;
}

CTableLayoutUI *CTDUI::GetTable() const
{
	CTableLayoutUI *pTable = NULL;
	CTRUI *pRow = GetRow();
	if(!pRow) return NULL;

	if(pRow->GetParent() && pRow->GetParent()->GetInterface(DUI_CTR_TABLELAYOUT))
	{
		pTable = static_cast<CTableLayoutUI *>(GetParent()->GetParent());
	}
	else if(pRow->GetExtraParent() && pRow->GetExtraParent()->GetInterface(DUI_CTR_TABLELAYOUT))
	{
		pTable = static_cast<CTableLayoutUI *>(pRow->GetExtraParent());
	}

	return pTable;
}

void CTDUI::SetFixedWidth(int nWidth)
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable) return;

	pTable->SetColWidth(pRow->GetItemIndex(this), nWidth);
	if(GetParent() && GetParent()->GetParent())
		pTable->NeedUpdate();
}

int CTDUI::GetFixedWidth() const
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable) return 0;

	return pTable->GetColWidth(pRow->GetItemIndex((CTDUI *)this));
}

void CTDUI::SetMinWidth(int nWidth)
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable) return;

	pTable->SetColMinWidth(pRow->GetItemIndex(this), nWidth);

	if(GetParent() && GetParent()->GetParent())
		pTable->NeedUpdate();
}

int CTDUI::GetMinWidth() const
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable) return 0;

	return pTable->GetColMinWidth(pRow->GetItemIndex((CTDUI *)this));
}

void CTDUI::SetMaxWidth(int nWidth)
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable) return;

	pTable->SetColMaxWidth(pRow->GetItemIndex(this), nWidth);

	if(GetParent() && GetParent()->GetParent())
		pTable->NeedUpdate();
}

int CTDUI::GetMaxWidth() const
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable) return 0;

	return pTable->GetColMaxWidth(pRow->GetItemIndex((CTDUI *)this));
}

bool CTDUI::IsAutoCalcWidth() const
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable) return 0;

	return pTable->IsColAutoCalcWidth(pRow->GetItemIndex((CTDUI *)this));
}

void CTDUI::SetAutoCalcWidth(bool bAutoCalcWidth)
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable) return;

	pTable->SetColAutoCalcWidth(pRow->GetItemIndex(this), bAutoCalcWidth);

	if(GetParent() && GetParent()->GetParent())
		pTable->NeedUpdate();
}

CDuiRect CTDUI::GetInset() const
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable) return CDuiRect(0,0,0,0);

	return LogicalToPixelThickness(pTable->GetColInset(pRow->GetItemIndex((CTDUI *)this)));
}

void CTDUI::SetInset(CDuiRect rcInset)
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable) return;

	pTable->SetColInset(pRow->GetItemIndex(this), rcInset);

	if(GetParent() && GetParent()->GetParent())
		pTable->NeedUpdate();
}

CDuiRect CTDUI::GetTextPadding() const
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable) return CDuiRect(0,0,0,0);

	return LogicalToPixelThickness(pTable->GetColTextPadding(pRow->GetItemIndex((CTDUI *)this)));
}

void CTDUI::SetTextPadding(CDuiRect rc)
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable) return;

	pTable->SetColTextPadding(pRow->GetItemIndex(this), rc);

	if(GetParent() && GetParent()->GetParent())
		pTable->NeedUpdate();
}

void CTDUI::SetTextStyle(UINT uStyle)
{
	CTRUI *pRow = GetRow();
	CTableLayoutUI *pTable = GetTable();
	if(!pRow || !pTable)
	{
		return COptionLayoutUI::SetTextStyle(uStyle);
	}

	int row = pTable->GetItemIndex(pRow);
	if(row == 0)
	{
		int col = pRow->GetItemIndex(this);
		for (int i=1; i<pTable->GetCount(); i++)
		{
			CTRUI *pRow2 = static_cast<CTRUI*>(pTable->GetItemAt(i));
			if(!pRow2) continue;
			CTDUI *pCol = static_cast<CTDUI*>(pRow2->GetItemAt(col));
			if(!pCol) continue;
			pCol->SetTextStyle(uStyle);
		}
	}

	COptionLayoutUI::SetTextStyle(uStyle);
	if(GetParent() && GetParent()->GetParent())
		pTable->NeedUpdate();
}

void CTDUI::DoInit()
{

}

CDuiSize CTDUI::EstimateSize(CDuiSize szAvailable)
{
	//return COptionLayoutUI::EstimateSize(szAvailable);
	if(IsAutoCalcWidth())
	{
		int needWidth = 0;

		if(GetCount() > 0)
		{
			for (int it=0; it<GetCount(); it++)
			{
				CControlUI *pControl = GetItemAt(it);
				if(!pControl->IsVisible()) continue;
				needWidth += pControl->EstimateSize(szAvailable).cx;
			}
		}
		else
		{
			CDuiString sText = GetText();
			CDuiRect rcTextPadding = GetTextPadding();
			CDuiRect rcText = szAvailable;
			GetManager()->Render()->DrawText(rcText, rcTextPadding, sText, m_dwTextColor, GetRuntimeFont(), DT_CALCRECT | m_uTextStyle);
			needWidth = rcText.GetWidth();
		}

		CDuiRect rcInset = GetInset();
		needWidth += rcInset.left + rcInset.right;
		if(needWidth > GetFixedWidth())
		{
			return CDuiSize(needWidth, szAvailable.cy);
		}
	}

	return CDuiSize(GetFixedWidth(), szAvailable.cy);
}

void CTDUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("width")) == 0 ) SetFixedWidth(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("minwidth")) == 0 ) SetMinWidth(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("maxwidth")) == 0 ) SetMaxWidth(_ttoi(pstrValue));
	else COptionLayoutUI::SetAttribute(pstrName, pstrValue);
}
} // namespace DuiLib

