#include "StdAfx.h"
#include "UITileLayout.h"

namespace DuiLib
{
IMPLEMENT_DUICONTROL(CTileLayoutUI)

CTileLayoutUI::CTileLayoutUI() : m_nColumns(1), m_nRows(0), m_nColumnsFixed(0), m_iChildVPadding(0),
	m_bIgnoreItemPadding(true)
{
	m_szItem.SetSize(80, 80);
}

LPCTSTR CTileLayoutUI::GetClass() const
{
	return _T("TileLayout");
}

LPVOID CTileLayoutUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcscmp(pstrName, DUI_CTR_TILELAYOUT) == 0 ) return static_cast<CTileLayoutUI*>(this);
	return CContainerUI::GetInterface(pstrName);
}

int CTileLayoutUI::GetFixedColumns() const
{
	return m_nColumnsFixed;
}

void CTileLayoutUI::SetFixedColumns(int iColums)
{
	if( iColums < 0 ) return;
	m_nColumnsFixed = iColums;
	NeedUpdate();
}

int CTileLayoutUI::GetChildVPadding() const
{
	return LogicalToPixel(m_iChildVPadding);
}

void CTileLayoutUI::SetChildVPadding(int iPadding)
{
	m_iChildVPadding = iPadding;
	if (m_iChildVPadding < 0) m_iChildVPadding = 0;
	NeedUpdate();
}

CDuiSize CTileLayoutUI::GetItemSize() const
{
	return m_szItem;
}

void CTileLayoutUI::SetItemSize(CDuiSize szSize)
{
	if( m_szItem.cx != szSize.cx || m_szItem.cy != szSize.cy ) {
		m_szItem = szSize;
		NeedUpdate();
	}
}

int CTileLayoutUI::GetColumns() const
{
	return m_nColumns;
}

int CTileLayoutUI::GetRows() const
{
	return m_nRows;
}

void CTileLayoutUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcscmp(pstrName, _T("itemsize")) == 0 ) SetItemSize(pstrValue);
	else if( _tcscmp(pstrName, _T("columns")) == 0 ) SetFixedColumns(_ttoi(pstrValue));
	else if( _tcscmp(pstrName, _T("childvpadding")) == 0 ) SetChildVPadding(_ttoi(pstrValue));
	else CContainerUI::SetAttribute(pstrName, pstrValue);
}

void CTileLayoutUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	CControlUI::SetPos(rc, bNeedInvalidate);
	rc = m_rcItem;

	// Adjust for inset
	CDuiRect rcInset = GetInset();
	rc.SetInset(rcInset);
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) rc.right -= m_pVerticalScrollBar->GetFixedWidth();
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) rc.bottom -= m_pHorizontalScrollBar->GetFixedHeight();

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

	int nEstimateNum = 0;
	CStdPtrArray arrItems;
	for( int it = 0; it < m_items.GetSize(); it++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(m_items[it]);
		if( !pControl->IsVisible() ) continue;
		if( pControl->IsFloat() ) continue;
		nEstimateNum++;
		arrItems.Add(pControl);
	}

	CDuiSize szItem = GetItemSize();
	szItem = LogicalToPixel(szItem);

	int cxNeeded = 0;
	int cyNeeded = 0;
	// 子控件间距为逻辑值，布局计算统一使用像素值
	int iChildPadding = GetChildPadding();
	const int iChildVPadding = GetChildVPadding();
	if (m_nColumnsFixed == 0) { 
		if (rc.GetWidth() >= szItem.cx)
		{
			if(szItem.cx <= 0)
				m_nColumns = 1;
			else
				m_nColumns = (rc.GetWidth() - szItem.cx) / (iChildPadding + szItem.cx) + 1;
			cxNeeded = rc.GetWidth();
			if (m_nColumns > 1) {
				if (iChildPadding <= 0) {
					iChildPadding = (cxNeeded-m_nColumns*szItem.cx)/(m_nColumns-1);
				}
				if (iChildPadding < 0) iChildPadding = 0;
			}
			else {
				iChildPadding = 0;
			}
		}
		else {
			m_nColumns = 1;
			cxNeeded = szItem.cx;
		}

		m_nRows = (nEstimateNum-1)/m_nColumns+1;
		cyNeeded = m_nRows*szItem.cy + (m_nRows-1)*iChildVPadding;
	}
	else {
		m_nColumns = m_nColumnsFixed;
		if (m_nColumns > 1) {
			if (iChildPadding <= 0) {
				if (m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() && rc.GetWidth() >= m_nColumns*szItem.cx) {
					iChildPadding = (rc.GetWidth()-m_nColumns*szItem.cx)/(m_nColumns-1);
				}
				else {
					iChildPadding = (szAvailable.cx-m_nColumns*szItem.cx)/(m_nColumns-1);
				}
			}
			if (iChildPadding < 0) iChildPadding = 0;
		}
		else iChildPadding = 0;

		if (nEstimateNum >= m_nColumns) cxNeeded = m_nColumns*szItem.cx + (m_nColumns-1)*iChildPadding;
		else cxNeeded = nEstimateNum*szItem.cx + (nEstimateNum-1)*iChildPadding;
		m_nRows = (nEstimateNum-1)/m_nColumns+1;
		cyNeeded = m_nRows*szItem.cy + (m_nRows-1)*iChildVPadding;
	}

	for( int it1 = 0; it1 < arrItems.GetSize(); it1++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(arrItems[it1]);
		if( !pControl->IsVisible() ) continue;
		if( pControl->IsFloat() ) {
			SetFloatPos(it1);
			continue;
		}

		CDuiRect rcPadding = pControl->GetPadding();
		CDuiSize sz = szItem;
		sz.Deflate(rcPadding.left + rcPadding.right, rcPadding.top + rcPadding.bottom);
		if( sz.cx > pControl->GetMaxWidth() ) sz.cx = pControl->GetMaxWidth();
		if( sz.cy > pControl->GetMaxHeight() ) sz.cy = pControl->GetMaxHeight();
		if( sz.cx < 0) sz.cx = 0;
		if( sz.cy < 0) sz.cy = 0;

		UINT iChildAlign = GetChildAlign(); 
		UINT iChildVAlign = GetChildVAlign();
		int iColumnIndex = it1/m_nColumns;
		int iRowIndex = it1%m_nColumns;
		int iPosX = rc.left + iRowIndex*(szItem.cx+iChildPadding);
		if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) {
			iPosX -= m_pHorizontalScrollBar->GetScrollPos();
		}
		int iPosY = rc.top + iColumnIndex*(szItem.cy+iChildVPadding);
		if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) {
			iPosY -= m_pVerticalScrollBar->GetScrollPos();
		}
		if (iChildAlign == DT_CENTER) {
			if (iChildVAlign == DT_VCENTER) {
				CDuiRect rcCtrl( iPosX + (szItem.cx-sz.cx)/2+rcPadding.left, iPosY + (szItem.cy-sz.cy)/2+rcPadding.top, iPosX + (szItem.cx-sz.cx)/2 + sz.cx-rcPadding.right, iPosY + (szItem.cy-sz.cy)/2 + sz.cy-rcPadding.bottom );
				pControl->SetPos(rcCtrl, false);
			}
			else if (iChildVAlign == DT_BOTTOM) {
				CDuiRect rcCtrl( iPosX + (szItem.cx-sz.cx)/2+rcPadding.left, iPosY + szItem.cy - sz.cy+rcPadding.top, iPosX + (szItem.cx-sz.cx)/2 + sz.cx-rcPadding.right, iPosY + szItem.cy-rcPadding.bottom );
				pControl->SetPos(rcCtrl, false);
			}
			else {
				CDuiRect rcCtrl( iPosX + (szItem.cx-sz.cx)/2+rcPadding.left, iPosY+rcPadding.top, iPosX + (szItem.cx-sz.cx)/2 + sz.cx-rcPadding.right, iPosY + sz.cy-rcPadding.bottom );
				pControl->SetPos(rcCtrl, false);
			}
		}
		else if (iChildAlign == DT_RIGHT) {
			if (iChildVAlign == DT_VCENTER) {
				CDuiRect rcCtrl( iPosX + szItem.cx - sz.cx+rcPadding.left, iPosY + (szItem.cy-sz.cy)/2+rcPadding.top, iPosX + szItem.cx-rcPadding.right, iPosY + (szItem.cy-sz.cy)/2 + sz.cy-rcPadding.bottom );
				pControl->SetPos(rcCtrl, false);
			}
			else if (iChildVAlign == DT_BOTTOM) {
				CDuiRect rcCtrl( iPosX + szItem.cx - sz.cx+rcPadding.left, iPosY + szItem.cy - sz.cy+rcPadding.top, iPosX + szItem.cx-rcPadding.right, iPosY + szItem.cy-rcPadding.bottom );
				pControl->SetPos(rcCtrl, false);
			}
			else {
				CDuiRect rcCtrl( iPosX + szItem.cx - sz.cx+rcPadding.left, iPosY+rcPadding.top, iPosX + szItem.cx-rcPadding.right, iPosY + sz.cy-rcPadding.bottom );
				pControl->SetPos(rcCtrl, false);
			}
		}
		else {
			if (iChildVAlign == DT_VCENTER) {
				CDuiRect rcCtrl( iPosX+rcPadding.left, iPosY + (szItem.cy-sz.cy)/2+rcPadding.top, iPosX + sz.cx-rcPadding.right, iPosY + (szItem.cy-sz.cy)/2 + sz.cy-rcPadding.bottom );
				pControl->SetPos(rcCtrl, false);
			}
			else if (iChildVAlign == DT_BOTTOM) {
				CDuiRect rcCtrl( iPosX+rcPadding.left, iPosY + szItem.cy - sz.cy+rcPadding.top, iPosX + sz.cx-rcPadding.right, iPosY + szItem.cy-rcPadding.bottom );
				pControl->SetPos(rcCtrl, false);
			}
			else {
				CDuiRect rcCtrl( iPosX+rcPadding.left, iPosY+rcPadding.top, iPosX + sz.cx-rcPadding.right, iPosY + sz.cy-rcPadding.bottom );
				pControl->SetPos(rcCtrl, false);
			}
		}
	}

	// Process the scrollbar
	ProcessScrollBar(rc, cxNeeded, cyNeeded);
}
} // namespace DuiLib

