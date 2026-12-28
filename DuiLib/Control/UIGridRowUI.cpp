#include "StdAfx.h"

namespace DuiLib
{

IMPLEMENT_DUICONTROL(CGridRowUI)

CGridRowUI::CGridRowUI(void) : m_pOwner(NULL)
{
// 	SetInset(CDuiRect(1,1,1,1));
// 	SetBorderSize(1);
// 	SetBkColor(UIRGB(255,0,0));
	m_row = -1;
}

CGridRowUI::~CGridRowUI(void)
{
}

LPCTSTR CGridRowUI::GetClass() const
{
	if(m_pOwner && m_pOwner->IsFixedRow(m_row))
		return DUI_CTR_GRIDFIXEDROW;

	return DUI_CTR_GRIDROW;
}

UINT CGridRowUI::GetControlFlags() const
{
	return UIFLAG_TABSTOP | UIFLAG_SETCURSOR;
}

LPVOID CGridRowUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_GRIDROW) == 0 ) return static_cast<CGridRowUI*>(this);
	return COptionLayoutUI::GetInterface(pstrName);
}

void CGridRowUI::SetRowIndex(int nIndex)
{
	m_row = nIndex;
}

int CGridRowUI::GetRow()
{
	return m_row;
}

bool CGridRowUI::IsSelected() const
{
	if(GetOwner() && GetOwner()->IsSelectedRow(m_row))
		return true;
	return false;
}

void CGridRowUI::Selected(bool bSelected, bool bTriggerEvent)
{

}

bool CGridRowUI::IsHotState() const
{
	if(!GetOwner() || !GetOwner()->IsListMode()) return false;
	CGridUI *pGrid = (CGridUI *)GetOwner();
	if(pGrid->GetHotRow() == this)
		return true;
	return false;
}

bool CGridRowUI::Add(CControlUI* pControl)
{
	if(!pControl->GetInterface(DUI_CTR_GRIDCELL))
		return false;

	CGridCellUI *pCell = static_cast<CGridCellUI *>(pControl);
	pCell->SetOwner(GetOwner());

	return COptionLayoutUI::Add(pControl); 
}

bool CGridRowUI::AddAt(CControlUI* pControl, int iIndex)
{
	if(!pControl->GetInterface(DUI_CTR_GRIDCELL))
		return false;

	CGridCellUI *pCell = static_cast<CGridCellUI *>(pControl);
	pCell->SetOwner(GetOwner());

	return COptionLayoutUI::AddAt(pControl, iIndex);
}

void CGridRowUI::DoInit()
{
	
}

void CGridRowUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	COptionLayoutUI::SetPos(rc, bNeedInvalidate);
}

CDuiSize CGridRowUI::EstimateSize(CDuiSize szAvailable)
{
	CDuiSize sz;
	if(GetOwner())
	{
		CGridUI *pGrid = (CGridUI *)GetOwner();
		sz.cy = pGrid->GetRowHeight(m_row, uiTrue);
		return sz;
	}
	return COptionLayoutUI::EstimateSize(szAvailable);
}

void CGridRowUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pParent != NULL ) m_pParent->DoEvent(event);
		else COptionLayoutUI::DoEvent(event);
		return;
	}

	COptionLayoutUI::DoEvent(event);
}

void CGridRowUI::PaintBkColor(UIRender *pRender)
{
	CDuiColor dwBackColor = 0;

	if(dwBackColor.IsTransparent() && !IsEnabled() && !GetDisabledBkColor().IsTransparent()) 
		dwBackColor = GetDisabledBkColor();

	if(dwBackColor.IsTransparent() && (IsSelected() || IsFocused()) && !GetSelectBkColor().IsTransparent())
		dwBackColor = GetSelectBkColor();

	if(dwBackColor.IsTransparent() && IsPushedState() && !GetPushedBkColor().IsTransparent())
		dwBackColor = GetPushedBkColor();

	if(dwBackColor.IsTransparent() && IsHotState() && !GetHotBkColor().IsTransparent())
		dwBackColor = m_dwHotBkColor;

	if(dwBackColor.IsTransparent())
		dwBackColor = GetBkColor();

	if(dwBackColor.IsTransparent()) return;

	pRender->DrawBackColor(m_rcItem, CDuiSize(0,0), 
		GetAdjustColor(dwBackColor), 
		GetAdjustColor(GetBkColor2()), 
		GetAdjustColor(GetBkColor3()), 
		GetGradient());
}

} // namespace DuiLib

