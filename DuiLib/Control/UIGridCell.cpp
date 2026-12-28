#include "StdAfx.h"

namespace DuiLib
{

//////////////////////////////////////////////////////////////////////////
IMPLEMENT_DUICONTROL(CGridCellUI)

CGridCellUI::CGridCellUI() : m_pOwner(NULL)
{
	SetInset(CDuiRect(1,1,1,1));
	m_iChildAlign = DT_CENTER;
	m_iChildVAlign = DT_VCENTER;

	m_row = -1;
	m_col = -1;
	m_pInnerControl = NULL;
	m_nSeparatorType = 0;

	m_bMergeWithOther = false;
	m_celltype = celltypeText;
}

CGridCellUI::~CGridCellUI(void)
{
}

LPCTSTR CGridCellUI::GetClass() const
{
	GridCellType celltype = GetCellType();

	if(IsFixedRow() || IsFixedCol())
	{
		if(celltype == celltypeCheckBox)
			return DUI_CTR_GRIDFIXEDCELL_CHECKBOX;
		else
			return DUI_CTR_GRIDFIXEDCELL;
	}

	switch (celltype)
	{
	case celltypeEdit:		return DUI_CTR_GRIDCELL_EDIT;
	case celltypeCheckBox:	return DUI_CTR_GRIDCELL_CHECKBOX;
	case celltypeCombo:		return DUI_CTR_GRIDCELL_COMBO;
	case celltypeDateTime:	return DUI_CTR_GRIDCELL_DATETIME;
	case celltypeDate:		return DUI_CTR_GRIDCELL_DATE;
	case celltypeTime:		return DUI_CTR_GRIDCELL_TIME;
	case celltypePicture:	return DUI_CTR_GRIDCELL_PICTURE;
	case celltypeContainer:	return DUI_CTR_GRIDCELL_CONTAINER;
	default:				return DUI_CTR_GRIDCELL;
	}
	return DUI_CTR_GRIDCELL;
}

UINT CGridCellUI::GetControlFlags() const
{
	return UIFLAG_TABSTOP | UIFLAG_SETCURSOR;
}

LPVOID CGridCellUI::GetInterface(LPCTSTR pstrName)
{
	if (_tcsicmp(pstrName, GetClass()) == 0)
		return this;
	//return COptionLayoutUI::GetInterface(pstrName);
	return NULL;
}

CDuiString CGridCellUI::GetText() const
{
	if(!GetOwner()) return COptionLayoutUI::GetText();

	TCellData *pCellData = GetOwner()->GetCellData(m_row, m_col);
	if(pCellData)
	{
		CDuiString sText = pCellData->GetText();
		if(!sText.IsEmpty() && (IsFixedRow() || IsFixedCol()))
		{
			//固定单元格，才需要从语言包读取内容。
			CControlUI* pThis = const_cast<CGridCellUI*>(this);
			CLangPackageUI* pkg = pThis->GetLangPackage();
			if (pkg && GetResourceID() > 0)
			{
				CDuiString s = pkg->GetText(GetResourceID());
				if (!s.IsEmpty()) return s;
			}
			else if (IsResourceText())
			{
				CDuiString s = CLangManagerUI::LoadString(sText);
				if(!s.IsEmpty()) return s;
			}	
		}
		return sText;
	}
	return COptionLayoutUI::GetText();
}

void CGridCellUI::SetText(LPCTSTR pstrText)
{
	if(!GetOwner()) return COptionLayoutUI::SetText(pstrText);

	CGridUI *pGrid = (CGridUI *)GetOwner();
	TCellData *pCellData = pGrid->GetCellData(m_row, m_col);
	if(pCellData)
	{
		pCellData->SetText(pstrText);
		return;
	}

	COptionLayoutUI::SetText(pstrText);
}

CDuiColor CGridCellUI::GetTextColor() const
{
	if(!GetOwner()) return COptionLayoutUI::GetTextColor();

	CGridUI *pGrid = (CGridUI *)GetOwner();
	TCellData *pCellData = pGrid->GetCellData(m_row, m_col);
	if(pCellData)
	{
		return pCellData->GetTextColor();
	}

	return COptionLayoutUI::GetTextColor();
}

void CGridCellUI::SetTextColor(CDuiColor dwColor)
{
	if(!GetOwner()) return COptionLayoutUI::SetTextColor(dwColor);

	CGridUI *pGrid = (CGridUI *)GetOwner();
	TCellData *pCellData = pGrid->GetCellData(m_row, m_col);
	if(pCellData)
	{
		pCellData->SetTextColor(dwColor);
		return;
	}

	COptionLayoutUI::SetTextColor(dwColor);
}

bool CGridCellUI::IsMergedWithOthers()
{
	if(!GetOwner()) return false;
	TCellData *pCellData = GetOwner()->GetCellData(m_row, m_col);
	if(pCellData)
	{
		return pCellData->IsMergedWithOthers();
	}
	return m_bMergeWithOther;
}

void CGridCellUI::SetCellIndex(int row, int col) 
{
	CGridUI *pGrid = (CGridUI *)GetOwner();
	if((m_row != row || m_col != col) && m_pInnerControl && pGrid)
	{
		//当行列发生变化时，删除内置控件。不然好麻烦。
		GridCellType cellType = GetCellType();
		if(cellType == celltypeEdit			||
			cellType == celltypeCombo		||
			cellType == celltypeDateTime	||
			cellType == celltypeDate		||
			cellType == celltypeTime		)
		{
			DeleteInnerControl();
		}
	}

	m_row = row; 
	m_col = col; 
}

void CGridCellUI::InitCell()
{
	if(!GetOwner()) return;
	CGridUI *pGrid = (CGridUI *)GetOwner();

	TCellData *pCellData = pGrid->GetCellData(m_row, m_col);
	if(!pCellData) return;

	pCellData->SetText(m_sText);
	if(m_rcMerge.left != m_rcMerge.right || m_rcMerge.top != m_rcMerge.bottom)
	{
		pGrid->MergeCells(m_rcMerge.left, m_rcMerge.top, m_rcMerge.right, m_rcMerge.bottom);
	}
	pCellData->SetMergedWidthOthers(m_bMergeWithOther);
}

GridCellType CGridCellUI::GetCellType() const
{
	if(!m_pOwner || m_row < 0 || m_col < 0) return m_celltype;
	return m_pOwner->GetCellType(m_row, m_col);
}

uiBool CGridCellUI::IsFixedRow() const 
{ 
	if(!GetOwner()) return false;
	CGridUI *pGrid = (CGridUI *)GetOwner();
	return pGrid->IsFixedRow(m_row);
}

uiBool CGridCellUI::IsFixedCol() const
{
	if(!GetOwner()) return false;
	CGridUI *pGrid = (CGridUI *)GetOwner();
	return pGrid->IsFixedCol(m_col);
}

bool CGridCellUI::IsSelected() const
{
	if(!GetOwner())
		return false;
	if(GetOwner()->IsSelectedCell(m_row, m_col))
		return true;
	return false;
}

void CGridCellUI::Selected(bool bSelected, bool bTriggerEvent)
{
	if(!m_pOwner) return;
	m_pOwner->SelectCell(m_row, m_col, bSelected, bTriggerEvent);
}

bool CGridCellUI::IsFocused() const
{
	if(!GetOwner())
		return false;
	if(GetOwner()->GetFocusCell().row == m_row && GetOwner()->GetFocusCell().col == m_col)
		return true;
	return false;
}

bool CGridCellUI::IsHotState() const
{
	if(!GetOwner()) return false;
	CGridUI *pGrid = (CGridUI *)GetOwner();
	if(pGrid->GetHotCell() == this)
		return true;
	return false;
}

CDuiRect CGridCellUI::GetCellPos()
{
	if(!GetOwner()) return GetPos();
	CGridUI *pGrid = (CGridUI *)GetOwner();

	if(pGrid->IsMergedCell(m_row, m_col))
	{
		TGridMergeRange rcMerge = pGrid->GetCellMergeRange(m_row, m_col);
		CDuiRect rcItem;
		for (int i=rcMerge.begin_row; i<=rcMerge.end_row; i++)
		{
			for (int j=rcMerge.begin_col; j<=rcMerge.end_col; j++)
			{
				CGridCellUI *pCell = pGrid->GetCellUI(i,j);
				if(pCell)
				{
					if(rcItem.IsNull()) rcItem = pCell->GetPos();
					else rcItem.Join(pCell->GetPos());
				}
			}
		}
		return rcItem;
	}
	else if(IsMergedWithOthers())
	{
		//return CDuiRect(0,0,0,0);
		TGridMergeRange rcMerge = pGrid->GetCellMergeRangeEx(m_row, m_col);
		CDuiRect rcItem;
		for (int i=rcMerge.begin_row; i<=rcMerge.end_row; i++)
		{
			for (int j=rcMerge.begin_col; j<=rcMerge.end_col; j++)
			{
				CGridCellUI *pCell = pGrid->GetCellUI(i,j);
				if(pCell)
				{
					if(rcItem.IsNull()) rcItem = pCell->GetPos();
					else rcItem.Join(pCell->GetPos());
				}
			}
		}
		return rcItem;
	}
	return COptionLayoutUI::GetPos();
}

void CGridCellUI::CreateInnerControl()
{
	if(!GetOwner()) return;

	GridCellType cellType = GetCellType();
	//如果类型和已存在的不同，删除重新创建
	if(m_pInnerControl != NULL) 
	{
		if( (cellType == celltypeText)																			||
			(cellType == celltypeEdit		&& m_pInnerControl->GetInterface(DUI_CTR_RICHEDIT)		== NULL)	||
			(cellType == celltypeCombo		&& m_pInnerControl->GetInterface(DUI_CTR_COMBOEX)		== NULL)	||
			(cellType == celltypeDateTime	&& m_pInnerControl->GetInterface(DUI_CTR_DATETIMEEX)	== NULL)	||
			(cellType == celltypeDate		&& m_pInnerControl->GetInterface(DUI_CTR_DATETIMEEX)	== NULL)	||
			(cellType == celltypeTime		&& m_pInnerControl->GetInterface(DUI_CTR_DATETIMEEX)	== NULL)	||
			(cellType == celltypePicture	&& m_pInnerControl->GetInterface(DUI_CTR_PICTURE)		== NULL)	)
		{
			DeleteInnerControl();
		}
	}
	if(m_pInnerControl != NULL) return;

	TCellData *pCellData = GetOwner()->GetCellData(m_row, m_col);
	if(!pCellData) return;

	switch (cellType)
	{
	case celltypeText:
		{
		}
		break;
	case celltypeEdit:
		{
#ifdef DUILIB_WIN32
			CRichEditUI *pControl = new CRichEditUI;
			pControl->OnEvent += MakeDelegate(this, &CGridCellUI::OnEventInnerControl);
			pControl->OnNotify += MakeDelegate(this, &CGridCellUI::OnNotifyInnerControl);
			CThemeManager::Instance().ApplyControls(pControl);
			pControl->ApplyAttributeList(GetOwner()->GetStyleEdit());
			pControl->SetText(pCellData->GetText());
			Add(pControl);
			m_pInnerControl = pControl;

			if(GetOwner())
			{
				CGridUI *pGrid = (CGridUI *)GetOwner();
				if(GetManager()) GetManager()->SendNotify(pGrid, DUI_MSGTYPE_STARTEDIT, m_row, m_col);
			}
#endif //#ifdef DUILIB_WIN32
		}
		break;
	case celltypeCheckBox:
		{
			CThemeManager::Instance().ApplyControls(this);
			ApplyAttributeList(GetOwner()->GetStyleCheckBox());
		}
		break;
	case celltypeCombo:
		{
			CComboExUI *pControl = new CComboExUI;
			pControl->OnEvent += MakeDelegate(this, &CGridCellUI::OnEventInnerControl);
			pControl->OnNotify += MakeDelegate(this, &CGridCellUI::OnNotifyInnerControl);

			CThemeManager::Instance().ApplyControls(pControl);
			pControl->ApplyAttributeList(GetOwner()->GetStyleCombo());
			pControl->SetText(pCellData->GetText());
			Add(pControl);
			m_pInnerControl = pControl;
		}
		break;
	case celltypeDateTime:
		{
			CDateTimeExUI *pControl = new CDateTimeExUI;
			pControl->OnEvent += MakeDelegate(this, &CGridCellUI::OnEventInnerControl);
			
			CThemeManager::Instance().ApplyControls(pControl);
			pControl->ApplyAttributeList(GetOwner()->GetStyleDateTime());
			pControl->SetFormatStyle(UIDTS_DATETIME);
			pControl->SetText(pCellData->GetText());
			Add(pControl);
			m_pInnerControl = pControl;
		}
		break;
	case celltypeDate:
		{
			CDateTimeExUI *pControl = new CDateTimeExUI;
			pControl->OnEvent += MakeDelegate(this, &CGridCellUI::OnEventInnerControl);
			
			CThemeManager::Instance().ApplyControls(pControl);
			pControl->ApplyAttributeList(GetOwner()->GetStyleDate());	
			pControl->SetFormatStyle(UIDTS_DATE);
			pControl->SetText(pCellData->GetText());
			Add(pControl);
			m_pInnerControl = pControl;
		}
		break;
	case celltypeTime:
		{
			CDateTimeExUI *pControl = new CDateTimeExUI;
			pControl->OnEvent += MakeDelegate(this, &CGridCellUI::OnEventInnerControl);
			CThemeManager::Instance().ApplyControls(pControl);
			pControl->ApplyAttributeList(GetOwner()->GetStyleTime());
			pControl->SetFormatStyle(UIDTS_TIME);
			pControl->SetText(pCellData->GetText());
			Add(pControl);
			m_pInnerControl = pControl;
		}
		break;
	case celltypePicture:
		{
			CPictureUI *pControl = new CPictureUI;
			pControl->OnEvent += MakeDelegate(this, &CGridCellUI::OnEventInnerControl);
			pControl->OnNotify += MakeDelegate(this, &CGridCellUI::OnNotifyInnerControl);

			CThemeManager::Instance().ApplyControls(pControl);
			pControl->ApplyAttributeList(GetOwner()->GetStylePicture());
			Add(pControl);
			m_pInnerControl = pControl;
		}
		break;
	case celltypeContainer:
		break;
	}
	Invalidate();
}

void CGridCellUI::DeleteInnerControl()
{
	if(m_pInnerControl)
	{
		CControlUI* pControl = m_pInnerControl;
		m_pInnerControl = NULL;
		Remove(pControl);
	}
}

CControlUI *CGridCellUI::GetInnerControl() const { return m_pInnerControl; }

bool CGridCellUI::OnEventInnerControl(void* param)
{
	TEventUI *pEvent = (TEventUI *)param;

	if( pEvent->Type == UIEVENT_KILLFOCUS ) 
	{
		OnCellKillFocus();
	}
	return true;
}

bool CGridCellUI::OnNotifyInnerControl(void* param)
{
	TNotifyUI *pNotify = (TNotifyUI *)param;
	CGridUI *pGrid = (CGridUI *)GetOwner();
	if(!pGrid) return true;

	GridCellType cellType = GetCellType();
	
	if(cellType == celltypeCombo)
	{
		if(pNotify->sType == DUI_MSGTYPE_PREDROPDOWN)
		{
			if(GetManager()) GetManager()->SendNotify(pGrid, DUI_MSGTYPE_PREDROPDOWN, m_row, m_col);
		}
		else if(pNotify->sType == DUI_MSGTYPE_DROPDOWN)
		{
			if(GetManager()) GetManager()->SendNotify(pGrid, DUI_MSGTYPE_DROPDOWN, m_row, m_col);
		}
		else if(pNotify->sType == DUI_MSGTYPE_ITEMSELECT)
		{
			if(GetManager()) GetManager()->SendNotify(pGrid, DUI_MSGTYPE_ITEMSELECT, m_row, m_col);
			if(GetManager()) GetManager()->SendNotify(pGrid, DUI_MSGTYPE_ENDEDIT, m_row, m_col);
		}
	}

	return true;
}

void CGridCellUI::OnCellSetFocus()
{
	CreateInnerControl();
}

void CGridCellUI::OnCellKillFocus()
{
	CGridUI *pGrid = (CGridUI *)GetOwner();
	if(!pGrid) return;

	if(!m_pInnerControl) return;

	GridCellType celltype = GetCellType();
	if(celltype == celltypeEdit ||
		celltype == celltypeCombo || 
		celltype == celltypeDateTime || 
		celltype == celltypeDate|| 
		celltype == celltypeTime)
	{
		TCellData *pCellData = pGrid->GetCellData(m_row, m_col);
		if(pCellData) pCellData->SetText(m_pInnerControl->GetText());
		DeleteInnerControl();
	}

	if(celltype == celltypeEdit || 
		celltype == celltypeDateTime || 
		celltype == celltypeDate|| 
		celltype == celltypeTime)
	{
		if(GetManager()) GetManager()->SendNotify(pGrid, DUI_MSGTYPE_ENDEDIT, m_row, m_col);
	}	
}

void CGridCellUI::DoInit()
{

}

void CGridCellUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	return COptionLayoutUI::SetPos(rc, bNeedInvalidate);
}

CDuiSize CGridCellUI::EstimateSize(CDuiSize szAvailable)
{
	if(!GetOwner())
		return COptionLayoutUI::EstimateSize(szAvailable);

	CDuiSize sz;
	sz.cx = GetOwner()->GetColumnWidth(m_col, uiTrue);
	if(sz.cx > szAvailable.cx) sz.cx = szAvailable.cx;
	return sz;
}

void CGridCellUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pParent != NULL ) m_pParent->DoEvent(event);
		else CContainerUI::DoEvent(event);
		return;
	}

	if(!GetOwner()) return COptionLayoutUI::DoEvent(event);
	CGridUI *pGrid = (CGridUI *)GetOwner();
	return pGrid->DoEvent(event);

	COptionLayoutUI::DoEvent(event);
}

bool CGridCellUI::DoPaint(UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl)
{
	if(!GetOwner()) 
		return COptionLayoutUI::DoPaint(pRender, rcPaint, pStopControl);
	CGridUI *pGrid = (CGridUI *)GetOwner();
	TCellData *pCellData = pGrid->GetCellData(m_row, m_col);
	m_rcPaint2  = GetCellPos();
	if(pCellData)
	{
		//we must draw merge cells in parent grid
		if(pGrid->IsMergedCell(m_row, m_col) || pCellData->IsMergedWithOthers())
			return true;
	}
	return COptionLayoutUI::DoPaint(pRender, rcPaint, pStopControl);
}

void CGridCellUI::PaintBkColor(UIRender *pRender)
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

	pRender->DrawBackColor(GetCellPos(), CDuiSize(0,0),
		GetAdjustColor(dwBackColor), 
		GetAdjustColor(GetBkColor2()), 
		GetAdjustColor(GetBkColor3()), 
		GetGradient());
}

void CGridCellUI::PaintBkImage(UIRender *pRender)
{
	if (m_pBkImage == NULL) return;
	pRender->DrawImage(m_rcPaint2, m_rcPaint2, m_pBkImage);
}

void CGridCellUI::PaintStatusImage(UIRender *pRender)
{
	if(GetCellType() != celltypeCheckBox) return;

	// 按 IsSelected() 而非 IsSelectedState() 选状态图，
	// 因为 CGridCellUI::Selected() 只更新 Grid 选中表，不设 m_state
	CStdRefPtr<UIImageAttr> pImage;
	if( IsSelected() )
	{
		if( !IsEnabled() )				 pImage = m_pSelectedDisabledImage;
		if( !pImage && IsPushedState() ) pImage = m_pSelectedPushedImage;
		if( !pImage && IsHotState() )	 pImage = m_pSelectedHotImage;
		if( !pImage && IsFocused() )	 pImage = m_pSelectedFocusedImage;
		if( !pImage )					 pImage = m_pSelectedImage;
	}
	else
	{
		if( !IsEnabled() )			pImage = m_pDisabledImage;
		else if( IsPushedState() )	pImage = m_pPushedImage;
		else if( IsHotState() )		pImage = m_pHotImage;
		else if( IsFocused() )		pImage = m_pFocusedImage;
	}
	if( !pImage ) pImage = m_pNormalImage;
	if( !pImage ) return;

	CDuiRect rcCell = m_rcPaint2;
	pRender->DrawImage(rcCell, rcCell, pImage);
}

void CGridCellUI::PaintForeColor(UIRender *pRender)
{

}

void CGridCellUI::PaintForeImage(UIRender *pRender)
{
	CGridUI *pGrid = (CGridUI *)GetOwner();
	if(!pGrid) return;

	if(IsFixedRow() && GetRow() == 0)
	{
		CDuiRect rcItem = GetCellPos();

		CDuiSize szIcon = pGrid->GetSortIconSize();

		rcItem.top++;
		rcItem.bottom--;
		rcItem.right -= 5;
		rcItem.left = rcItem.right - szIcon.cx;

		CDuiRect rcImage(0,0, szIcon.cx, szIcon.cy);
		rcImage.AlignRect(rcItem);

		if(GetCol() == pGrid->GetSortColumn())
		{
			if(pGrid->GetSortAscending())
			{
				UIImageAttr* pAttr = pGrid->GetSortAscendingImageAttr();
				if( pAttr != NULL ) pRender->DrawImage(rcImage, rcImage, pAttr);
			}
			else
			{
				UIImageAttr* pAttr = pGrid->GetSortDescendingImageAttr();
				if( pAttr != NULL ) pRender->DrawImage(rcImage, rcImage, pAttr);
			}
		}
		else if(pGrid->IsHeaderSort() && pGrid->IsColumnSort(GetCol()) && pGrid->GetHotCell() == this)
		{
			//未排序且可排序，鼠标悬停该列时显示"可排序"提示图标
			UIImageAttr* pAttr = pGrid->GetSortEnableImageAttr();
			if( pAttr != NULL ) pRender->DrawImage(rcImage, rcImage, pAttr);
		}
	}
}

void CGridCellUI::PaintText(UIRender *pRender)
{
	if(!GetOwner()) return COptionLayoutUI::PaintText(pRender);
	CGridUI *pGrid = (CGridUI *)GetOwner();

	GridCellType cellType = GetCellType();
	if(m_pInnerControl || cellType == celltypeCheckBox || cellType == celltypeContainer || cellType == celltypePicture) 
		return;

	if( m_dwTextColor.IsTransparent() ) m_dwTextColor = m_pManager->GetDefaultFontColor();
	if( m_dwDisabledTextColor.IsTransparent() ) m_dwDisabledTextColor = m_pManager->GetDefaultDisabledColor();

	CDuiString sText = GetText();

	CDuiRect rcTextPadding = GetTextPadding();
	int nLinks = 0;
	CDuiRect rc = m_rcPaint2;
	rc.SetPadding(rcTextPadding);

	CDuiColor dwColor = IsEnabled() ? GetTextColor() : GetDisabledTextColor();
	if(IsEnabled())
	{
		//如果表格行设置了选中行文本颜色，优先使用。
		CGridRowUI *pRow = dynamic_cast<CGridRowUI*>(GetParent());
		if(pRow && pRow->IsSelected())
		{
			if(!pRow->GetSelectedTextColor().IsTransparent())
				dwColor = pRow->GetSelectedTextColor();
		}

		if((IsSelected() || IsFocused()) && (GetSelectedTextColor() != 0))
		{
			dwColor = GetSelectedTextColor();
		}
		else if( IsPushedState() && (GetPushedTextColor() != 0) )
		{
			dwColor = GetPushedTextColor();
		}
		else if( IsHotState() && (GetHotTextColor() != 0) )
		{
			dwColor = GetHotTextColor();
		}
		else if( IsFocused() && (GetFocusedTextColor() != 0) )
		{
			dwColor = GetFocusedTextColor();
		}
	}

	if(dwColor.IsTransparent())
		dwColor = GetTextColor();

	if(dwColor.IsTransparent() && m_pManager)
		dwColor = m_pManager->GetDefaultFontColor();

	//////////////////////////////////////////////////////////////////////////
	RefUIFont pFont;
	if((IsSelected() || IsFocused()) && m_pSelectedFont )
	{
		pFont = m_pSelectedFont->GetFont(GetManager());
	}
	else if( IsPushedState() && m_pPushedFont )
	{
		pFont = m_pPushedFont->GetFont(GetManager());
	}
	else if( IsHotState() && m_pHotFont )
	{
		pFont = m_pHotFont->GetFont(GetManager());
	}
	else if( IsFocused() && m_pFocusedFont )
	{
		pFont = m_pFocusedFont->GetFont(GetManager());
	}

	if(!pFont && m_pFont)
		pFont = m_pFont->GetFont(GetManager());

// 	if(!pFont && GetManager())
// 		pFont = GetManager()->GetDefaultFont();

	CDuiRect rcText;
	if(IsFixedCol() && !IsFixedRow())
	{
		if(pGrid->GetFixedColumnCount() > 0 && pGrid->IsViewListNumber())
		{
			sText.Format(_T("%d"), m_row - pGrid->GetFixedRowCount() + 1);
			pRender->DrawText(rcText, GetTextPadding(), sText, m_dwTextColor, pFont, DT_CALCRECT | GetTextStyle());
			if(pGrid->GetColumnWidth(m_col, uiTrue) < rcText.GetWidth() + 10)
			{
				pGrid->SetColumnWidth(m_col, PixelToLogical(rcText.GetWidth() + 10));
				pGrid->NeedUpdate();
			}
		}
		else
		{
			pRender->DrawText(rcText, GetTextPadding(), sText, m_dwTextColor, pFont, DT_CALCRECT | GetTextStyle());
		}
	}
	else
	{
		if(pGrid->IsExpandColumnByText())
		{
			pRender->DrawText(rcText, GetTextPadding(), sText, m_dwTextColor, pFont, DT_CALCRECT | GetTextStyle());
			if(pGrid->GetColumnWidth(m_col, uiTrue) < rcText.GetWidth() + 10)
			{
				pGrid->SetColumnWidth(m_col, PixelToLogical(rcText.GetWidth() + 10));
				pGrid->NeedUpdate();
			}
		}
		else
		{
			pRender->DrawText(rcText, GetTextPadding(), sText, m_dwTextColor, pFont, DT_CALCRECT | GetTextStyle());
		}
	}
	if( sText.IsEmpty() ) return;

	UINT uTextStyle = GetTextStyle();
	if(rc.GetWidth() < rcText.GetWidth()) //单元格不够显示文字
	{
		uTextStyle = DT_END_ELLIPSIS | DT_LEFT | DT_VCENTER | DT_SINGLELINE;
		SetToolTip(sText);
	}
	else
	{
		SetToolTip(NULL);
	}

	pRender->DrawText(rc, GetTextPadding(), sText, dwColor, pFont, uTextStyle);
}

void CGridCellUI::PaintBorder(UIRender *pRender)
{
	if(!GetOwner()) return COptionLayoutUI::PaintBorder(pRender);
	CGridUI *pGrid = (CGridUI *)GetOwner();

	CDuiColor dwColor = 0;
	if(IsSelected() || IsFocused())
		dwColor = GetSelectedBorderColor();

	//已选中单元格，或者 焦点单元格
	if(!dwColor.IsTransparent() && 
		( GetBorderSize() > 0 || 
			(GetLeftBorderSize() > 0 && GetTopBorderSize() > 0 && GetRightBorderSize() > 0 && GetBottomBorderSize() > 0)
		))
	{	
		pRender->DrawBorder(m_rcPaint2, GetBorderSize(), GetBorderRound(), GetBorderRectSize(), GetAdjustColor(dwColor), GetBorderStyle());
	}
	else
	{
		CDuiColor dwBorderColor = GetOwner()->GetLineColor();
		if(pGrid->IsDrawRowLine())
		{
			CDuiRect rcBorder = m_rcPaint2;
			rcBorder.bottom -= 1;
			rcBorder.top = rcBorder.bottom;
			pRender->DrawLine(rcBorder, 1, GetAdjustColor(dwBorderColor));
		}

		if(pGrid->IsDrawColumnLine())
		{
			CDuiRect rcBorder	= m_rcPaint2;
			rcBorder.right -= 1;
			rcBorder.left	= rcBorder.right;
			pRender->DrawLine(rcBorder,1,GetAdjustColor(dwBorderColor));
		}
	}
}

void CGridCellUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("celltype")) == 0 )
	{
		if(_tcsicmp(pstrValue, _T("text")) == 0)
			m_celltype = celltypeText;
		else if(_tcsicmp(pstrValue, _T("edit")) == 0)
			m_celltype = celltypeEdit;
		else if(_tcsicmp(pstrValue, _T("check")) == 0)
			m_celltype = celltypeCheckBox;
		else if(_tcsicmp(pstrValue, _T("combo")) == 0)
			m_celltype = celltypeCombo;
		else if(_tcsicmp(pstrValue, _T("datetime")) == 0)
			m_celltype = celltypeDateTime;
		else if(_tcsicmp(pstrValue, _T("date")) == 0)
			m_celltype = celltypeDate;
		else if(_tcsicmp(pstrValue, _T("time")) == 0)
			m_celltype = celltypeTime;
		else if(_tcsicmp(pstrValue, _T("picture")) == 0)
			m_celltype = celltypePicture;
		else if(_tcsicmp(pstrValue, _T("container")) == 0)
			m_celltype = celltypeContainer;
	}
	else if( _tcsicmp(pstrName, _T("merge")) == 0 )
	{
		m_rcMerge = pstrValue;
	}
	else if( _tcsicmp(pstrName, _T("mergedwithothers")) == 0 )
	{
		m_bMergeWithOther = _tcsicmp(pstrValue, _T("true")) == 0;
	}
	else 
		COptionLayoutUI::SetAttribute(pstrName, pstrValue);
}

void CGridCellUI::SetFixedWidth(int cx)
{
	//表头单元格的 width 直接映射为所在列的列宽：cell -> row -> header -> grid
	if(GetExtraParent() && GetExtraParent()->GetInterface(DUI_CTR_GRIDROW))
	{
		CGridRowUI *pRow = (CGridRowUI *)GetExtraParent();
		if(pRow->GetExtraParent() && pRow->GetExtraParent()->GetInterface(DUI_CTR_GRIDHEADER))
		{
			CGridHeaderUI *pHeader = (CGridHeaderUI *)pRow->GetExtraParent();
			if(pHeader->GetExtraParent() && pHeader->GetExtraParent()->GetInterface(DUI_CTR_GRID))
			{
				CGridUI *pGrid = (CGridUI *)pHeader->GetExtraParent();
				pGrid->SetColumnWidth(pRow->GetItemIndex(this), cx);
				return;
			}
		}
	}

	COptionLayoutUI::SetFixedWidth(cx);
}

} // namespace DuiLib

