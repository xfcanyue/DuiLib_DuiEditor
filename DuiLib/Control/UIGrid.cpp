#include "StdAfx.h"
#include <algorithm>
#include <vector>

namespace DuiLib
{

static CStdControlPool<TCellData> poolcell;
static CStdControlPool<TRowData> poolrow;

IMPLEMENT_DUICONTROL(CGridUI)

CGridUI::CGridUI(void)
{
	m_bVirtualGrid = uiFalse;

	m_nDefRowHeight = 30;
	m_nDefColWidth = 80;
	m_nFixedColCount = 1;
	m_bViewListNo = uiTrue;

	m_bDrawRowLine = uiTrue;
	m_bDrawColumnLine = uiTrue;
	m_dwLineColor = 0xff808080;

	m_bEnableSizeColumn = uiTrue;
	m_bEnableSizeRow = uiTrue;

	m_bAutoExpandLastColumn = uiFalse;
	m_bAutoExpandColumnByText = uiFalse;
	m_bAutoFitColumns = uiTrue;
	m_bAutoFitRows = uiFalse;

	m_bListMode = uiTrue;
	m_bSingleRowSelection = uiTrue;
	m_bCheckBoxSelection = uiFalse;

	m_bHeaderSort = uiTrue;
	m_szSortIconSize.SetSize(16, 16);

	m_bEditable = uiTrue;

	m_FocusCell.row = -1;
	m_FocusCell.col = -1;

	m_iteratorRow = m_aSelectedRows.end();
	m_iteratorCell = m_aSelectedCells.end();

	for (int i=0; i<MAX_GRID_COLUMN_COUNT; i++)
	{
		m_mapColumnWidth[i] = 0;
		m_mapColWidthFixed[i] = 0;
		m_mapColumnCellType[i] = celltypeText;
		m_mapColumnSort[i] = uiTrue;
	}

	m_nColCount = 0;
	m_nRowCount = 0;
	SetInset(CDuiRect(1,1,1,1));
	Add(m_pHeader = new CGridHeaderUI);
	Add(m_pBody = new CGridBodyUI);
	m_pHeader->SetOwner(this);
	m_pHeader->SetAutoCalcHeight(true);
	m_pBody->SetOwner(this);

	CThemeManager::Instance().ApplyControls(m_pHeader);
	CThemeManager::Instance().ApplyControls(m_pBody);

	m_nSortCol = -1;
	m_bSortAscending = uiTrue;
	m_pfnCompare = CGridUI::pfnCellTextCompare;

	m_pCellLButtonDown = NULL;
	m_pHotRow = NULL;
	m_pHotCell = NULL;
	m_nSeparatorType = 0;
	m_ptSeparatorStartMouse.SetPoint(0, 0);
	m_nSeparatorStartSize = 0;
	m_nExpandLastColWidth = 0;
	m_bMergeIndexDirty = false;
}


CGridUI::~CGridUI(void)
{
	ClearSelectedRows();
	ClearSelectedCells();

	//释放所有行数据
	for (int i=0; i<m_RowData.GetSize(); i++)
	{
		TRowData *pRowData = (TRowData *)m_RowData.GetAt(i);
		if(pRowData) FreeRowData(pRowData);
	}
	m_RowData.Empty();
}

LPCTSTR CGridUI::GetClass() const
{
	return _T("Grid");
}

UINT CGridUI::GetControlFlags() const
{
	return UIFLAG_TABSTOP;
}

LPVOID CGridUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_GRID) == 0 ) return static_cast<CGridUI*>(this);
	return CVerticalLayoutUI::GetInterface(pstrName);
}

void CGridUI::SendGridNotify(LPCTSTR pstrMessage, WPARAM wParam, LPARAM lParam, bool bAsync)
{
	if (GetManager()) GetManager()->SendNotify(this, pstrMessage, wParam, lParam, bAsync);
}

void CGridUI::Refresh(bool bNeedUpdate)
{
	if(bNeedUpdate) NeedUpdate();
	else Invalidate();
}

bool CGridUI::Add(CControlUI* pControl)
{
	if(pControl->GetInterface(DUI_CTR_GRIDHEADER))
	{
		if(m_pHeader != pControl && m_pHeader->GetCount() == 0)
		{
			CVerticalLayoutUI::Remove(m_pHeader);
		}
		m_pHeader = static_cast<CGridHeaderUI*>(pControl);
		m_pHeader->SetOwner(this);
		m_pHeader->SetAutoCalcHeight(true);
		return CVerticalLayoutUI::AddAt(pControl, 0);
	}

	if(pControl->GetInterface(DUI_CTR_GRIDBODY))
	{
		if(m_pBody != pControl && m_pBody->GetCount() == 0)
		{
			CVerticalLayoutUI::Remove(m_pBody);
		}
		m_pBody = static_cast<CGridBodyUI*>(pControl);
		m_pBody->SetOwner(this);
		return CVerticalLayoutUI::AddAt(pControl, 1);
	}

	if(pControl->GetInterface(DUI_CTR_GRIDROW))
	{
		// 		CGridRowUI *pRow = (CGridRowUI *)pControl;
		// 		int row = InsertRow();
		// 		for (int i=0; i<pRow->GetCount(); i++)
		// 		{
		// 			CControlUI *p = (CControlUI *)pRow->GetItemAt(i);
		// 			if(p->GetInterface(DUI_CTR_GRIDCELL))
		// 			{
		// 				CGridCellUI *pCell = (CGridCellUI *)p;
		// 				TCellData *pData = GetCellData(row,i);
		// 				if(pData)
		// 				{
		// 					pData->SetText(pCell->GetText());
		// 				}
		// 			}
		// 
		// 		}
		return false;
	}

	return false;
	// 	return CVerticalLayoutUI::Add(pControl);
}

bool CGridUI::AddAt(CControlUI* pControl, int iIndex)
{
	if(pControl->GetInterface(DUI_CTR_GRIDHEADER))
	{
		if(m_pHeader != pControl && m_pHeader->GetCount() == 0)
		{
			CVerticalLayoutUI::Remove(m_pHeader);
		}
		m_pHeader = static_cast<CGridHeaderUI*>(pControl);
		m_pHeader->SetOwner(this);
		m_pHeader->SetAutoCalcHeight(true);
		return CVerticalLayoutUI::AddAt(pControl, 0);
	}

	if(pControl->GetInterface(DUI_CTR_GRIDBODY))
	{
		if(m_pBody != pControl && m_pBody->GetCount() == 0)
		{
			CVerticalLayoutUI::Remove(m_pBody);
		}
		m_pBody = static_cast<CGridBodyUI*>(pControl);
		m_pBody->SetOwner(this);
		return CVerticalLayoutUI::AddAt(pControl, 1);
	}
	return false;
	// 	if(pControl->GetInterface(DUI_CTR_GRIDROW))
	// 	{
	// 		CGridRowUI *pRow = static_cast<CGridRowUI *>(pControl);
	// 		return m_pBody->AddAt(pControl, iIndex);
	// 	}
	// 
	// 	return CVerticalLayoutUI::AddAt(pControl, iIndex);
}

int CGridUI::InsertRow(int nIndex)
{
	//插入位置超出当前行数时按末尾插入处理
	if(nIndex > GetRowCount()) nIndex = GetRowCount();

	//虚表模式不分配行数据，只调整行数
	if(IsVirtualGrid() && (nIndex < 0 || nIndex >= GetFixedRowCount()))
	{
		m_nRowCount++;
		return (nIndex < 0) ? m_nRowCount-1 : nIndex;
	}

	//固定行需要插入实际控件
	if(nIndex >=0 && nIndex < GetFixedRowCount())
	{
		ShiftMergeRangesForInsertRow(nIndex);

		CGridRowUI *pRow = new CGridRowUI();
		pRow->SetOwner(this);
		pRow->SetRowIndex(nIndex);
		CThemeManager::Instance().ApplyControls(pRow);
		pRow->ApplyAttributeList(GetStyleFixedRow());
		m_pHeader->AddAt(pRow, nIndex);

		//先插入行数据，保证单元格InitCell时能取到对应数据
		m_RowData.InsertAt(nIndex, AllocRowData());
		m_nRowCount++;

		TRowData *pRowData = GetRowData(nIndex);
		if(pRowData) pRowData->SetHeight(PixelToLogical(pRow->GetFixedHeight()));

		for (int i=0; i<GetColumnCount(); i++)
		{
			CGridCellUI *pCell = new CGridCellUI;
			pCell->SetOwner(this);
			pCell->SetCellIndex(nIndex, i);
			pRow->Add(pCell);
			CThemeManager::Instance().ApplyControls(pCell);
			pCell->ApplyAttributeList(GetStyleFixedCell());
			pCell->InitCell();
			pCell->CreateInnerControl();
		}

		//插入固定行后，同步后续表头行的行列索引
		for (int i=nIndex+1; i<m_pHeader->GetCount(); i++)
		{
			CGridRowUI *pRowUI = (CGridRowUI *)m_pHeader->GetItemAt(i);
			if(pRowUI == NULL) continue;
			pRowUI->SetRowIndex(i);
			for (int j=0; j<pRowUI->GetCount(); j++)
			{
				CGridCellUI *pCellUI = (CGridCellUI *)pRowUI->GetItemAt(j);
				if(pCellUI) pCellUI->SetCellIndex(i, j);
			}
		}

		Refresh(true);
		return nIndex;	
	}

	if(nIndex >= 0)
	{
		ShiftMergeRangesForInsertRow(nIndex);

		m_RowData.InsertAt(nIndex, AllocRowData());
		m_nRowCount++;
		Refresh(true);
		return nIndex;
	}
	else
	{
		m_RowData.Add(AllocRowData());
		m_nRowCount++;
		Refresh(true);
		return m_RowData.GetSize()-1;
	}	
}

void CGridUI::RemoveRowSelection(int nIndex)
{
	if(m_FocusCell.row == nIndex)
	{
		SetFocusCell(-1, -1);
	}
	else if(m_FocusCell.row > nIndex)
	{
		m_FocusCell.row--;
	}

	int nRowCount = GetRowCount();
	std::map<INT, INT> selectedRows;
	std::map<INT, INT>::iterator itRow;
	for (itRow=m_aSelectedRows.begin(); itRow!=m_aSelectedRows.end(); itRow++)
	{
		int row = itRow->first;
		if(row < 0 || row >= nRowCount || row == nIndex) continue;
		if(row > nIndex) row--;
		selectedRows[row] = row;
	}
	m_aSelectedRows.swap(selectedRows);
	m_iteratorRow = m_aSelectedRows.end();

	std::map<INT64, TCellID> selectedCells;
	std::map<INT64, TCellID>::iterator itCell;
	for (itCell=m_aSelectedCells.begin(); itCell!=m_aSelectedCells.end(); itCell++)
	{
		TCellID cell = itCell->second;
		if(cell.row < 0 || cell.row >= nRowCount || cell.row == nIndex) continue;
		if(cell.col < 0 || cell.col >= GetColumnCount()) continue;
		if(cell.row > nIndex) cell.row--;
		INT64 key = (((INT64)cell.row) << 32) + cell.col;
		selectedCells[key] = cell;
	}
	m_aSelectedCells.swap(selectedCells);
	m_iteratorCell = m_aSelectedCells.end();
}

bool CGridUI::DeleteRow(int nIndex)
{
	if(nIndex < 0 || nIndex >= GetRowCount()) return false;

	TRowData *pRowData = GetRowData(nIndex);
	if(!IsVirtualGrid() && pRowData == NULL) return false;

	RemoveRowSelection(nIndex);
	ShiftMergeRangesForDeleteRow(nIndex);

	if(nIndex < GetFixedRowCount())
	{
		//删除固定行前，先失效可能指向该行的缓存指针
		if(m_pHotCell && m_pHotCell->GetRow() == nIndex)
			m_pHotCell = NULL;
		if(m_pHotRow && m_pHotRow->GetRow() == nIndex)
			m_pHotRow = NULL;
		if(m_pCellLButtonDown && m_pCellLButtonDown->GetRow() == nIndex)
		{
			m_pCellLButtonDown = NULL;
			m_nSeparatorType = 0;
		}

		m_pHeader->RemoveAt(nIndex);

		//删除固定行后，同步后续表头行的行列索引
		for (int i=nIndex; i<m_pHeader->GetCount(); i++)
		{
			CGridRowUI *pRowUI = (CGridRowUI *)m_pHeader->GetItemAt(i);
			if(pRowUI == NULL) continue;
			pRowUI->SetRowIndex(i);
			for (int j=0; j<pRowUI->GetCount(); j++)
			{
				CGridCellUI *pCellUI = (CGridCellUI *)pRowUI->GetItemAt(j);
				if(pCellUI) pCellUI->SetCellIndex(i, j);
			}
		}
	}

	if(pRowData)
	{
		m_RowData.Remove(nIndex);
		FreeRowData(pRowData);
	}
	m_nRowCount--;
	Refresh(true);
	return true;
}

int CGridUI::InsertColumn(int nIndex)
{
	//插入位置超出当前列数时按末尾插入处理
	if(nIndex > m_nColCount) nIndex = m_nColCount;

	if(nIndex >= 0)
	{
		ShiftMergeRangesForInsertCol(nIndex);

		//中间插入列时，已存在的单元格类型、选中项与焦点列索引需要右移
		std::map<INT64, GridCellType> cellTypes;
		std::map<INT64, GridCellType>::iterator itType;
		for (itType=m_mapCellType.begin(); itType!=m_mapCellType.end(); itType++)
		{
			int row = (int)(itType->first >> 32);
			int col = (int)(itType->first & 0xFFFFFFFF);
			if(col >= nIndex) col++;
			cellTypes[(((INT64)row) << 32) + col] = itType->second;
		}
		m_mapCellType.swap(cellTypes);

		std::map<INT64, TCellID> selectedCells;
		std::map<INT64, TCellID>::iterator itCell;
		for (itCell=m_aSelectedCells.begin(); itCell!=m_aSelectedCells.end(); itCell++)
		{
			TCellID cell = itCell->second;
			if(cell.col >= nIndex) cell.col++;
			selectedCells[(((INT64)cell.row) << 32) + cell.col] = cell;
		}
		m_aSelectedCells.swap(selectedCells);
		m_iteratorCell = m_aSelectedCells.end();

		if(m_FocusCell.col >= nIndex) m_FocusCell.col++;
	}

	m_nColCount++;

	//先插入列数据，保证单元格InitCell时能取到对应数据
	for (int i=0; i<m_RowData.GetSize(); i++)
	{
		TRowData *pRowData = (TRowData *)m_RowData.GetAt(i);
		if(pRowData == NULL) continue;
		if(nIndex >= 0)
			pRowData->m_cells.InsertAt(nIndex, AllocCellData());
		else
			pRowData->m_cells.Add(AllocCellData());
	}

	for (int i=0; i<m_pHeader->GetCount(); i++)
	{
		CGridRowUI *pRow = (CGridRowUI *)m_pHeader->GetItemAt(i);
		CGridCellUI *pCellUI = new CGridCellUI();

		if(nIndex >= 0)
			pRow->AddAt(pCellUI, nIndex);
		else
			pRow->Add(pCellUI);

		pCellUI->SetOwner(this);
		if(nIndex >= 0)
			pCellUI->SetCellIndex(i, nIndex);
		else
			pCellUI->SetCellIndex(i, m_nColCount-1);

		CThemeManager::Instance().ApplyControls(pCellUI);
		pCellUI->ApplyAttributeList(GetStyleFixedCell());
		pCellUI->InitCell();
		pCellUI->CreateInnerControl();

		//中间插入列时，同步后续列的索引
		if(nIndex >= 0)
		{
			for (int j=nIndex+1; j<pRow->GetCount(); j++)
			{
				CGridCellUI *pNextCell = (CGridCellUI *)pRow->GetItemAt(j);
				if(pNextCell) pNextCell->SetCellIndex(i, j);
			}
		}
	}

	for (int i=0; i<m_pBody->GetCount(); i++)
	{
		CGridRowUI *pRow = (CGridRowUI *)m_pBody->GetItemAt(i);
		CGridCellUI *pCellUI = new CGridCellUI();

		if(nIndex >= 0)
			pRow->AddAt(pCellUI, nIndex);
		else
			pRow->Add(pCellUI);

		pCellUI->SetOwner(this);
		if(nIndex >= 0)
			pCellUI->SetCellIndex(pRow->GetRow(), nIndex);
		else
			pCellUI->SetCellIndex(pRow->GetRow(), m_nColCount-1);
		CThemeManager::Instance().ApplyControls(pCellUI);
		pCellUI->ApplyAttributeList(GetStyleCell());
		pCellUI->InitCell();
		pCellUI->CreateInnerControl();

		//中间插入列时，同步后续列的索引
		if(nIndex >= 0)
		{
			for (int j=nIndex+1; j<pRow->GetCount(); j++)
			{
				CGridCellUI *pNextCell = (CGridCellUI *)pRow->GetItemAt(j);
				if(pNextCell) pNextCell->SetCellIndex(pRow->GetRow(), j);
			}
		}
	}

	if(nIndex >= 0) { Refresh(true); return nIndex; }	
	Refresh(true);
	return m_nColCount;
}

void CGridUI::DeleteColumn(int nIndex)
{
	if(nIndex < 0 || nIndex >= GetColumnCount()) return;

	int nOldColCount = m_nColCount;

	for (int i=0; i<m_pHeader->GetCount(); i++)
	{
		CGridRowUI *pRow = (CGridRowUI *)m_pHeader->GetItemAt(i);
		pRow->RemoveAt(nIndex);
		for (int j=nIndex; j<pRow->GetCount(); j++)
		{
			CGridCellUI *pCellUI = (CGridCellUI *)pRow->GetItemAt(j);
			if(pCellUI) pCellUI->SetCellIndex(i, j);
		}
	}

	for (int i=0; i<m_pBody->GetCount(); i++)
	{
		CGridRowUI *pRow = (CGridRowUI *)m_pBody->GetItemAt(i);
		pRow->RemoveAt(nIndex);
		for (int j=nIndex; j<pRow->GetCount(); j++)
		{
			CGridCellUI *pCellUI = (CGridCellUI *)pRow->GetItemAt(j);
			if(pCellUI) pCellUI->SetCellIndex(pRow->GetRow(), j);
		}
	}

	for (int i=0; i<m_RowData.GetSize(); i++)
	{
		TRowData *pRowData = (TRowData *)m_RowData.GetAt(i);
		if(pRowData == NULL) continue;
		TCellData *pCellData = (TCellData *)pRowData->m_cells.GetAt(nIndex);

		pRowData->m_cells.Remove(nIndex);
		if(pCellData) FreeCellData(pCellData);
	}
	m_nColCount--;

	ShiftMergeRangesForDeleteCol(nIndex);

	//同步单元格类型的列索引
	std::map<INT64, GridCellType> cellTypes;
	std::map<INT64, GridCellType>::iterator itType;
	for (itType=m_mapCellType.begin(); itType!=m_mapCellType.end(); itType++)
	{
		int row = (int)(itType->first >> 32);
		int col = (int)(itType->first & 0xFFFFFFFF);
		if(col == nIndex) continue;
		if(col > nIndex) col--;
		cellTypes[(((INT64)row) << 32) + col] = itType->second;
	}
	m_mapCellType.swap(cellTypes);

	//同步焦点与单元格选择的列索引
	if(m_FocusCell.col == nIndex)
		SetFocusCell(-1, -1);
	else if(m_FocusCell.col > nIndex)
		m_FocusCell.col--;

	std::map<INT64, TCellID> selectedCells;
	std::map<INT64, TCellID>::iterator itCell;
	for (itCell=m_aSelectedCells.begin(); itCell!=m_aSelectedCells.end(); itCell++)
	{
		TCellID cell = itCell->second;
		if(cell.row < 0 || cell.row >= GetRowCount()) continue;
		if(cell.col < 0 || cell.col >= nOldColCount || cell.col == nIndex) continue;
		if(cell.col > nIndex) cell.col--;
		INT64 key = (((INT64)cell.row) << 32) + cell.col;
		selectedCells[key] = cell;
	}
	m_aSelectedCells.swap(selectedCells);
	m_iteratorCell = m_aSelectedCells.end();

	Refresh(true);
}

void CGridUI::ResetGrid()
{
	m_pHeader->RemoveAll();
	m_pBody->RemoveAll();

	//释放行数据并重置索引、选择与合并等状态
	for (int i=0; i<m_RowData.GetSize(); i++)
	{
		TRowData *pRowData = (TRowData *)m_RowData.GetAt(i);
		if(pRowData) FreeRowData(pRowData);
	}
	m_RowData.Empty();

	m_nRowCount = 0;
	m_nColCount = 0;

	m_aSelectedRows.clear();
	m_aSelectedCells.clear();
	m_iteratorRow = m_aSelectedRows.end();
	m_iteratorCell = m_aSelectedCells.end();

	m_FocusCell.row = -1;
	m_FocusCell.col = -1;

	m_mapCellType.clear();
	m_mapCellMergeRange.clear();
	m_mapCellMergeIndex.clear();
	m_bMergeIndexDirty = false;

	m_pHotCell = NULL;
	m_pHotRow = NULL;
	m_pCellLButtonDown = NULL;
	m_nSeparatorType = 0;

	Refresh(true);
}

void CGridUI::ResetGridBody()
{
	//虚表模式没有数据行，只释放初始化阶段可能分配的演示行数据，避免按行循环
	if(IsVirtualGrid())
	{
		while(m_RowData.GetSize() > GetFixedRowCount())
		{
			int nLast = m_RowData.GetSize()-1;
			TRowData *pRowData = (TRowData *)m_RowData.GetAt(nLast);
			m_RowData.Remove(nLast);
			if(pRowData) FreeRowData(pRowData);
		}

		m_nRowCount = GetFixedRowCount();
		NeedUpdate();
		return;
	}

	while (GetRowCount() > GetFixedRowCount())
	{
		DeleteRow(GetRowCount()-1);
	}
}

void CGridUI::EnsureVisible(int row, int col)
{
	if(GetManager() == NULL) return;

	TGridNotify* pNotify = new TGridNotify;
	pNotify->sNotifyName = _T("CGridUI::EnsureVisible");
	pNotify->wparam = row;
	pNotify->lparam = col;
	GetManager()->PostMessage(UIMSG_GRID_NOTIFY, (WPARAM)this, (LPARAM)pNotify);

	/*
	if (IsVirtualGrid()) return;

	CGridCellUI* pCell = GetCellUI(row, col);
	if (!pCell) return;
	CDuiRect rc = pCell->GetPos();
	CDuiRect rcBody = m_pBody->GetPos();
	if (GetVerticalScrollBar())
	{
	int range = GetVerticalScrollBar()->GetScrollRange();
	int pos = rc.top;
	//尝试居中显示
	if (rc.top > rcBody.top)
	{
	pos += (rc.top - rcBody.top) / 2;
	}
	GetVerticalScrollBar()->SetScrollPos(pos);
	}
	*/
}

uiBool CGridUI::SetRowCount(int rows)
{
	uiBool bResult = uiTrue;
	ASSERT(rows >= 0);
	if(rows < 0) rows = 0;

	//虚表模式不创建行数据，直接调整行数
	if(IsVirtualGrid())
	{
		//固定行始终存在，行数不能小于固定行数
		if(rows < GetFixedRowCount()) rows = GetFixedRowCount();

		if(m_nRowCount != rows)
		{
			m_nRowCount = rows;

			//行数收缩时清理越界的选中行与选中单元格，避免取选中行时返回不存在的行
			m_aSelectedRows.erase(m_aSelectedRows.lower_bound(rows), m_aSelectedRows.end());
			m_iteratorRow = m_aSelectedRows.end();
			m_aSelectedCells.erase(m_aSelectedCells.lower_bound(((INT64)rows) << 32), m_aSelectedCells.end());
			m_iteratorCell = m_aSelectedCells.end();

			if(m_FocusCell.row >= rows)
			{
				m_FocusCell.row = -1;
				m_FocusCell.col = -1;
			}

			Refresh(true);
		}
		return bResult;
	}

	if (rows == GetRowCount())
		return bResult;

	int addedRows = rows - GetRowCount();
	if(addedRows > 0)
	{
		while(GetRowCount() < rows) 
			InsertRow();
	}
	else
	{
		while(GetRowCount() > 0 && GetRowCount() > rows) 
			if(!DeleteRow(GetRowCount()-1)) 
				break;
	}
	return bResult;
}

int CGridUI::GetRowCount()
{
	if(IsVirtualGrid()) return m_nRowCount;
	return m_RowData.GetSize();
}


uiBool CGridUI::SetColumnCount(int cols)
{
	uiBool bResult = uiTrue;
	if(cols <= 0) return uiFalse;
	if (cols == GetColumnCount())
		return bResult;

	int addedCols = cols - GetColumnCount();
	if(addedCols > 0)
	{
		while(GetColumnCount() < cols) 
		{
			InsertColumn();
		}
	}
	else
	{
		while(GetColumnCount() > 0 && GetColumnCount() > cols) 
		{
			DeleteColumn(GetColumnCount()-1);
		}
	}

	return bResult;
}

int CGridUI::GetColumnCount()
{
	return m_nColCount;
}

uiBool CGridUI::SetFixedRowCount(int rows)
{
	uiBool bResult = uiTrue;
	ASSERT(rows >= 0);
	if (rows == m_pHeader->GetCount())
		return bResult;

	int addedRows = rows - m_pHeader->GetCount();
	if(addedRows > 0)
	{
		while(m_pHeader->GetCount() < rows) 
		{
			CGridRowUI *pRow = new CGridRowUI();
			pRow->SetOwner(this);
			pRow->SetRowIndex(m_pHeader->GetCount());
			CThemeManager::Instance().ApplyControls(pRow);
			pRow->ApplyAttributeList(GetStyleFixedRow());
			if(m_pHeader->Add(pRow))
			{
				int nRow = m_pHeader->GetCount()-1;
				m_RowData.InsertAt(nRow, AllocRowData());
				m_nRowCount++;

				TRowData *pRowData = GetRowData(nRow);
				if(pRowData) pRowData->SetHeight(PixelToLogical(pRow->GetFixedHeight()));

				for (int i=0; i<GetColumnCount(); i++)
				{
					CGridCellUI *pCellUI = new CGridCellUI;
					pCellUI->SetOwner(this);
					pCellUI->SetCellIndex(nRow, i);
					pRow->Add(pCellUI);
					CThemeManager::Instance().ApplyControls(pCellUI);
					pCellUI->ApplyAttributeList(GetStyleFixedCell());
					pCellUI->InitCell();
					pCellUI->CreateInnerControl();
				}
			}
		}
	}
	else
	{
		while(m_pHeader->GetCount() > rows) 
		{
			int nDeleteRow = m_pHeader->GetCount()-1;
			TRowData *pRowData = (TRowData *)m_RowData.GetAt(nDeleteRow);
			if(!pRowData) return false;

			if(m_pHotCell && m_pHotCell->GetRow() == nDeleteRow)
				m_pHotCell = NULL;
			if(m_pHotRow && m_pHotRow->GetRow() == nDeleteRow)
				m_pHotRow = NULL;
			if(m_pCellLButtonDown && m_pCellLButtonDown->GetRow() == nDeleteRow)
			{
				m_pCellLButtonDown = NULL;
				m_nSeparatorType = 0;
			}

			RemoveRowSelection(nDeleteRow);
			ShiftMergeRangesForDeleteRow(nDeleteRow);
			m_RowData.Remove(nDeleteRow);
			FreeRowData(pRowData);
			m_nRowCount--;

			m_pHeader->RemoveAt(m_pHeader->GetCount()-1);

		}
	}

	return bResult;
}

int CGridUI::GetFixedRowCount()
{
	return m_pHeader->GetCount();
}

uiBool CGridUI::SetRowHeight(int row, int height)
{
	TRowData *pRowData = GetRowData(row);
	if(!pRowData) return uiFalse;

	pRowData->SetHeight(height);
	return uiTrue;
}

int CGridUI::GetRowHeight(int row, uiBool bScaleByDPI)
{
	TRowData *pRowData = GetRowData(row);

	int height = 0;
	if(!pRowData) 
	{
		height = GetDefRowHeight();
	}
	else
	{
		if(pRowData->GetHeight() <= 0) 
			height = GetDefRowHeight();
		else 
			height = pRowData->GetHeight();
	}

	if(GetManager() && bScaleByDPI)
	{
		height = LogicalToPixel(height);
	}
	return height;
}

uiBool CGridUI::SetColumnWidth(int col, int width)
{
	if(col<0 || col >= MAX_GRID_COLUMN_COUNT) return uiFalse;
	m_mapColWidthFixed[col] = width;
	return uiTrue;
}

int CGridUI::GetColumnWidth(int col, uiBool bScaleByDPI)
{
	if(col<0 || col >= MAX_GRID_COLUMN_COUNT) return 0;

	int width = 0;
	if(col == GetColumnCount()-1 && m_nExpandLastColWidth > 0)
	{
		//自动铺满时最后一列的扩展宽度单独保存，避免覆盖用户设置的列宽
		width = m_nExpandLastColWidth;
	}
	else if(m_mapColWidthFixed[col] > 0) 
	{
		width = m_mapColWidthFixed[col];
	}
	else if(m_mapColumnWidth[col] > 0) 
		width = m_mapColumnWidth[col];
	else 
	{
		width = GetDefColWidth();
	}

	if(GetManager() && bScaleByDPI)
	{
		width = LogicalToPixel(width);
	}
	return width;
}

void CGridUI::SetCellType(int col, GridCellType cellType)
{
	if(col >= 0 && col < MAX_GRID_COLUMN_COUNT)
	{
		m_mapColumnCellType[col] = cellType;
	}
}

GridCellType CGridUI::GetCellType(int col)
{
	if(col >= 0 && col < MAX_GRID_COLUMN_COUNT)
	{
		return m_mapColumnCellType[col];
	}
	return celltypeText;
}

void CGridUI::SetCellType(int row, int col, GridCellType cellType)
{
	INT64 key = (((INT64)row) << 32) + col;
	m_mapCellType[key] = cellType;

	CGridCellUI *pCellUI = GetCellUI(row,col);
	if(pCellUI)
	{
		if(cellType == celltypeCheckBox || cellType == celltypePicture)
			pCellUI->CreateInnerControl();
	}
}

GridCellType CGridUI::GetCellType(int row, int col)
{
	INT64 key = (((INT64)row) << 32) + col;
	std::map<INT64, GridCellType>::iterator it = m_mapCellType.find(key);
	if(it != m_mapCellType.end())
		return it->second;

	return GetCellType(col);
}

void CGridUI::ClearSelectedRows()
{
	if(IsCheckBoxSelection())
	{
		std::map<INT, INT>::iterator it;
		for (it=m_aSelectedRows.begin(); it!=m_aSelectedRows.end(); it++) 
		{
			if(!IsVirtualGrid())
			{
				int row = it->second;

				for (int col=0; col<GetColumnCount(); col++)
				{
					if(IsFixedCol(col))
						continue;

					if(GetCellType(row,col) != celltypeCheckBox)
						continue;

					CGridCellUI *pCellUI = GetCellUI(row, col);
					if(pCellUI) pCellUI->Selected(uiFalse, uiFalse);
					break;
				}
			}
		}		
	}

	std::map<INT, INT>::iterator it;
	for (it=m_aSelectedRows.begin(); it!=m_aSelectedRows.end(); it++) 
	{
		if(!IsVirtualGrid())
		{
			TRowData *pRowData = GetRowData(it->second);
			if(pRowData) pRowData->Selected(uiFalse);
		}
	}
	m_aSelectedRows.clear();
	m_iteratorRow = m_aSelectedRows.end();
	SetFocusCell(-1,-1);
}

void CGridUI::SelectRow(int row, uiBool bSelected, uiBool bTriggerEvent)
{
	if(row < 0 || row >= GetRowCount()) return;

	if(IsSingleRowSelection()) //只允许单行选中时
	{
		if(IsSelectedRow(row) == bSelected)
			return;

		if(bSelected)
			ClearSelectedRows();
	}

	if(!IsVirtualGrid())
	{
		TRowData *pRowData = GetRowData(row);
		if(!pRowData) return;
		pRowData->Selected(bSelected);
	}

	if(bSelected)
	{
		m_aSelectedRows[row] = row;
	}
	else
	{
		std::map<INT, INT>::iterator it = m_aSelectedRows.find(row);
		if(it != m_aSelectedRows.end()) {
			m_aSelectedRows.erase(it);
			m_iteratorRow = m_aSelectedRows.end();
		}
	}

	if (bTriggerEvent)
	{
		SendGridNotify(DUI_MSGTYPE_CLICK, row, 0);
	}

	if(IsCheckBoxSelection())
	{
		for (int col=0; col<GetColumnCount(); col++)
		{
			if(IsFixedCol(col))
				continue;

			if(GetCellType(row,col) != celltypeCheckBox)
				continue;

			CGridCellUI *pCellUI = GetCellUI(row, col);
			if(pCellUI) pCellUI->Selected(bSelected, uiFalse);
			break;
		}
	}

	Refresh();
}

void CGridUI::SetVirtualGrid(uiBool bVirtual)
{
	if(m_bVirtualGrid == bVirtual) return;
	ResetGridBody();
	m_bVirtualGrid = bVirtual;
	m_nRowCount = GetFixedRowCount();

	//切换模式后行号含义发生变化，旧的选中/勾选记录必须清空
	m_aSelectedRows.clear();
	m_aSelectedCells.clear();
	m_iteratorRow = m_aSelectedRows.end();
	m_iteratorCell = m_aSelectedCells.end();
	m_FocusCell.row = -1;
	m_FocusCell.col = -1;

	NeedUpdate();
}

void CGridUI::SetVirtualRowCount(int nRows)
{
	SetRowCount(nRows + GetFixedRowCount());
}

void CGridUI::SetRowTag(int row, UINT_PTR tag)
{
	TRowData *pRowData = GetRowData(row);
	if(pRowData)
	{
		pRowData->SetTag(tag);
	}
}

UINT_PTR CGridUI::GetRowTag(int row)
{
	TRowData *pRowData = GetRowData(row);
	if(pRowData)
	{
		return pRowData->GetTag();
	}
	return 0;
}

int CGridUI::FindRowFromRowTag(UINT_PTR tag)
{
	for (int i=0; i<m_RowData.GetSize(); i++)
	{
		TRowData *pRowData = (TRowData *)m_RowData.GetAt(i);
		if(pRowData->GetTag() == tag)
			return i;
	}
	return -1;
}

uiBool CGridUI::IsMergedCell(int row, int col)
{
	if(row == 0 && col == 0)
	{
		int x = 0; x++;
	}
	INT64 key = (((INT64)row) << 32) + col;
	std::map<INT64, TGridMergeRange>::iterator it = m_mapCellMergeRange.find(key);
	if(it != m_mapCellMergeRange.end())
		return uiTrue;

	return uiFalse;
}

TGridMergeRange CGridUI::GetCellMergeRange(int row, int col)
{
	TGridMergeRange rc = {0};
	INT64 key = (((INT64)row) << 32) + col;
	std::map<INT64, TGridMergeRange>::iterator it = m_mapCellMergeRange.find(key);
	if(it != m_mapCellMergeRange.end())
		return it->second;
	return rc;
}

void CGridUI::EnsureCellMergeIndex()
{
	if(!m_bMergeIndexDirty) return;
	m_bMergeIndexDirty = false;

	m_mapCellMergeIndex.clear();
	std::map<INT64, TGridMergeRange>::iterator it;
	for (it=m_mapCellMergeRange.begin(); it!=m_mapCellMergeRange.end(); it++)
	{
		INT64 nRangeKey = it->first;
		for (int row=it->second.begin_row; row<=it->second.end_row; row++)
		{
			for (int col=it->second.begin_col; col<=it->second.end_col; col++)
			{
				m_mapCellMergeIndex[(((INT64)row) << 32) + col] = nRangeKey;
			}
		}
	}
}

TGridMergeRange CGridUI::GetCellMergeRangeEx(int row0, int col0)
{
	TGridMergeRange rc = {0};
	if(m_mapCellMergeRange.empty()) return rc;

	EnsureCellMergeIndex();

	INT64 key = (((INT64)row0) << 32) + col0;
	std::map<INT64, INT64>::iterator itIndex = m_mapCellMergeIndex.find(key);
	if(itIndex == m_mapCellMergeIndex.end()) return rc;

	std::map<INT64, TGridMergeRange>::iterator it = m_mapCellMergeRange.find(itIndex->second);
	if(it == m_mapCellMergeRange.end()) return rc;

	return it->second;
}

void CGridUI::SetMergeCellsNeedPaint(int row0, int col0, bool bPaint)
{
	if(row0 < 0 || col0 < 0) //重置所有
	{
		std::map<INT64, TGridMergeRange>::iterator it;
		for (it=m_mapCellMergeRange.begin(); it!=m_mapCellMergeRange.end(); it++)
		{
			for (int row=it->second.begin_row; row<=it->second.end_row; row++)
			{
				for (int col=it->second.begin_col; col<=it->second.end_col; col++)
				{
					TCellData *pCellData = GetCellData(row, col);
					if(pCellData)
					{
						pCellData->SetNeedPaint(bPaint);
					}
				}
			}
		}
	}
	else
	{
		if(m_mapCellMergeRange.empty()) return;

		EnsureCellMergeIndex();

		INT64 key = (((INT64)row0) << 32) + col0;
		std::map<INT64, INT64>::iterator itIndex = m_mapCellMergeIndex.find(key);
		if(itIndex == m_mapCellMergeIndex.end()) return;

		std::map<INT64, TGridMergeRange>::iterator it = m_mapCellMergeRange.find(itIndex->second);
		if(it == m_mapCellMergeRange.end()) return;

		for (int row1=it->second.begin_row; row1<=it->second.end_row; row1++)
		{
			for (int col1=it->second.begin_col; col1<=it->second.end_col; col1++)
			{
				TCellData *pCellData = GetCellData(row1, col1);
				if(pCellData)
				{
					pCellData->SetNeedPaint(bPaint);
				}
			}
		}
	}
}

void CGridUI::MergeCells(int nStartRow, int nStartCol, int nEndRow, int nEndCol)
{
	INT64 key = (((INT64)nStartRow) << 32) + nStartCol;

	//同一个格子，删除合并
	if(nStartRow == nEndRow && nStartCol == nEndCol)
	{
		TGridMergeRange rcRange = {0};
		std::map<INT64, TGridMergeRange>::iterator it = m_mapCellMergeRange.find(key);
		if(it != m_mapCellMergeRange.end())
		{
			rcRange = it->second;
			m_mapCellMergeRange.erase(it);

			for (int i=rcRange.begin_row; i<=rcRange.end_row; i++)
			{
				for (int j=rcRange.begin_col; j<=rcRange.end_col; j++)
				{
					if(i==rcRange.begin_row && j==rcRange.begin_col)
						continue;

					TCellData *pCellMerged = GetCellData(i, j);
					if(pCellMerged)
						pCellMerged->SetMergedWidthOthers(false);
				}
			}
		}
	}
	else
	{
		TGridMergeRange range;
		range.begin_row = nStartRow;
		range.end_row = nEndRow;
		range.begin_col = nStartCol;
		range.end_col = nEndCol;
		m_mapCellMergeRange[key] = range;	

		for (int i=nStartRow; i<=nEndRow; i++)
		{
			for (int j=nStartCol; j<=nEndCol; j++)
			{
				if(i==nStartRow && j==nStartCol)
					continue;

				TCellData *pCellMerged = GetCellData(i, j);
				if(pCellMerged)
					pCellMerged->SetMergedWidthOthers(true);
			}
		}
	}
	m_bMergeIndexDirty = true;
	NeedUpdate();
}


CGridCellUI *CGridUI::GetCellUI(int row, int col)
{
	if(row < 0 || col < 0) return NULL;

	//快速路径一：表头行号与存储顺序一致，可直接按下标定位
	if(row < GetFixedRowCount())
	{
		CGridRowUI *pRowUI = (CGridRowUI *)m_pHeader->GetItemAt(row);
		if(pRowUI && pRowUI->GetRow() == row && col < pRowUI->GetCount())
		{
			CGridCellUI *pCellUI = (CGridCellUI *)pRowUI->GetItemAt(col);
			if(pCellUI && pCellUI->GetCol() == col) return pCellUI;
		}
	}
	//快速路径二：body中只保留可见行，且行号从首行开始连续递增
	else if(m_pBody->GetCount() > 0)
	{
		CGridRowUI *pFirstRow = (CGridRowUI *)m_pBody->GetItemAt(0);
		if(pFirstRow)
		{
			int nIndex = row - pFirstRow->GetRow();
			if(nIndex >= 0 && nIndex < m_pBody->GetCount())
			{
				CGridRowUI *pRowUI = (CGridRowUI *)m_pBody->GetItemAt(nIndex);
				if(pRowUI && pRowUI->GetRow() == row && col < pRowUI->GetCount())
				{
					CGridCellUI *pCellUI = (CGridCellUI *)pRowUI->GetItemAt(col);
					if(pCellUI && pCellUI->GetCol() == col) return pCellUI;
				}
			}
		}
	}

	//兜底：状态过渡期未命中快速路径时，保持原有查找方式
	for (int i=0; i<m_pHeader->GetCount(); i++)
	{
		CGridRowUI *pRowUI = (CGridRowUI *)m_pHeader->GetItemAt(i);
		if (pRowUI && pRowUI->GetRow() == row)
		{
			for (int j = 0; j < pRowUI->GetCount(); j++)
			{
				CGridCellUI* pCellUI = (CGridCellUI*)pRowUI->GetItemAt(j);
				if (pCellUI->GetCol() == col)
					return pCellUI;
			}
		}
	}

	for (int i=0; i<m_pBody->GetCount(); i++)
	{
		CGridRowUI *pRowUI = (CGridRowUI *)m_pBody->GetItemAt(i);
		if (pRowUI && pRowUI->GetRow() == row)
		{
			for (int j = 0; j < pRowUI->GetCount(); j++)
			{
				CGridCellUI* pCellUI = (CGridCellUI*)pRowUI->GetItemAt(j);
				if (pCellUI->GetCol() == col)
					return pCellUI;
			}
		}
	}

	return NULL;
}

CGridCellUI *CGridUI::GetCellUI(const TCellID &cellID)
{
	return GetCellUI(cellID.row, cellID.col);
}

CGridCellUI *CGridUI::GetCellUI(TCellData *pCellData)
{
	CGridCellUI *pCell = NULL;

	for (int i=0; i<m_pHeader->GetCount(); i++)
	{
		CGridRowUI *pRowUI = (CGridRowUI *)m_pHeader->GetItemAt(i);
		for (int j=0; j<pRowUI->GetCount(); j++)
		{
			CGridCellUI *pCellUI = (CGridCellUI *)pRowUI->GetItemAt(j);
			if(GetCellData(pCellUI->GetRow(), pCellUI->GetCol()) == pCellData)
				return pCellUI;
		}
	}

	for (int i=0; i<m_pBody->GetCount(); i++)
	{
		CGridRowUI *pRowUI = (CGridRowUI *)m_pBody->GetItemAt(i);
		for (int j=0; j<pRowUI->GetCount(); j++)
		{
			CGridCellUI *pCellUI = (CGridCellUI *)pRowUI->GetItemAt(j);
			if(GetCellData(pCellUI->GetRow(), pCellUI->GetCol()) == pCellData)
				return pCellUI;
		}
	}

	return pCell;
}

CGridCellUI *CGridUI::GetCellUIFromPoint(const CDuiPoint &pt)
{
	CGridCellUI *pCellUI = NULL;

	for (int i=0; i<m_pHeader->GetCount(); i++)
	{
		CGridRowUI *pRow = (CGridRowUI *)m_pHeader->GetItemAt(i);
		if(pRow->GetPos().PtInRect(pt))
		{
			for (int j=0; j<pRow->GetCount(); j++)
			{
				CGridCellUI *pCell = (CGridCellUI *)pRow->GetItemAt(j);
				if(pCell->GetPos().PtInRect(pt)) 
				{
					pCellUI = pCell;
					goto OUT_FOR;
				}
			}
		}
	}

	for (int i=0; i<m_pBody->GetCount(); i++)
	{
		CGridRowUI *pRow = (CGridRowUI *)m_pBody->GetItemAt(i);
		if(pRow->GetPos().PtInRect(pt))
		{
			for (int j=0; j<pRow->GetCount(); j++)
			{
				CGridCellUI *pCell = (CGridCellUI *)pRow->GetItemAt(j);
				if(pCell->GetPos().PtInRect(pt))
				{
					pCellUI = pCell;
					goto OUT_FOR;
				}
			}
		}
	}

	return NULL;

OUT_FOR:
	//谁把我合并了？

	//实表模式下，单元格会保存是否被合并的信息，没有被合并直接返回当前格子
	TCellData *pCellData = GetCellData(pCellUI->GetRow(), pCellUI->GetCol());
	if(pCellData)
	{
		if(!pCellData->IsMergedWithOthers())
			return pCellUI;
	}

	TCellID cellID = {pCellUI->GetRow(), pCellUI->GetCol()};
	std::map<INT64, TGridMergeRange>::iterator it;
	for (it=m_mapCellMergeRange.begin(); it!=m_mapCellMergeRange.end(); it++)
	{
		if((cellID.row >= it->second.begin_row && cellID.row <= it->second.end_row)		&&
			(cellID.col >= it->second.begin_col && cellID.col <= it->second.end_col)	)
		{
			pCellUI = GetCellUI(it->second.begin_row, it->second.begin_col);
			break;
		}
	}

	return pCellUI;
}

CGridRowUI *CGridUI::GetRowUI(int row)
{
	CGridRowUI *pRowUI = NULL;

	for (int i=0; i<m_pHeader->GetCount(); i++)
	{
		pRowUI = (CGridRowUI *)m_pHeader->GetItemAt(i);
		if(pRowUI->GetRow() == row)
			return pRowUI;
	}

	for (int i=0; i<m_pBody->GetCount(); i++)
	{
		pRowUI = (CGridRowUI *)m_pBody->GetItemAt(i);
		if(pRowUI->GetRow() == row)
			return pRowUI;
	}

	return NULL;
}

uiBool CGridUI::IsFixedRow(int row)
{
	if(row >= 0 && row < GetFixedRowCount())
		return uiTrue;
	return uiFalse;
}

uiBool CGridUI::IsFixedCol(int col)
{
	if(col >= 0 && col < GetFixedColumnCount())
		return uiTrue;
	return uiFalse;
}

void CGridUI::SetFocusCell(int row, int col) 
{ 
	if(m_FocusCell.IsValid()) 
	{
		CGridCellUI *pCellUI = GetCellUI(m_FocusCell);
		if(pCellUI)
			pCellUI->OnCellKillFocus();
	}

	m_FocusCell.row = row;
	m_FocusCell.col = col;

	if(m_FocusCell.IsValid()) 
	{
		CGridCellUI *pCellUI = GetCellUI(m_FocusCell);
		if(pCellUI)
			pCellUI->OnCellSetFocus();
	}
}

void CGridUI::SetFocusCell(const TCellID &cellID)
{
	//与(int,int)版本保持一致，触发旧单元格失焦与新单元格获焦事件
	SetFocusCell(cellID.row, cellID.col);
}

const TCellID &CGridUI::GetFocusCell() const { return m_FocusCell; }

void CGridUI::SetColumnSort(int col, uiBool bSort)
{
	if(col >= 0 && col < MAX_GRID_COLUMN_COUNT)
	{
		m_mapColumnSort[col] = bSort;
	}
}

uiBool CGridUI::IsColumnSort(int col) const
{
	if(col >= 0 && col < MAX_GRID_COLUMN_COUNT)
	{
		return m_mapColumnSort[col];
	}
	return uiFalse;
}

void CGridUI::SetSortCallbackFun(PFNLVCOMPARE pfnCompare) { m_pfnCompare = pfnCompare; }
PFNLVCOMPARE CGridUI::GetSortCallbackFun() const { return m_pfnCompare; }

void CGridUI::SortItems(int col)
{
	if(!IsHeaderSort() || !IsColumnSort(col)) return;

	ClearSelectedRows();
	ClearSelectedCells();

	uiBool bAscending = !m_bSortAscending;
	if(!IsVirtualGrid())
	{
		if(m_nSortCol != col) bAscending = uiTrue;
		SortRows(col, bAscending, m_pfnCompare, 0);
	}
	m_nSortCol = col;
	m_bSortAscending = bAscending;

	OnSortItem(col, bAscending);
	Refresh(true);
}

void CGridUI::SortItems(int col, uiBool bSortAscending)
{
	if (!IsHeaderSort() || !IsColumnSort(col)) return;

	ClearSelectedRows();
	ClearSelectedCells();

	uiBool bAscending = bSortAscending;
	if (!IsVirtualGrid())
	{
		SortRows(col, bAscending, m_pfnCompare, 0);
	}
	m_nSortCol = col;
	m_bSortAscending = bAscending;

	OnSortItem(col, bAscending);
	Refresh(true);
}

void CGridUI::OnSortItem(int col, uiBool bAscending)
{
	SendGridNotify(DUI_MSGTYPE_SORTITEM, (WPARAM)col, (LPARAM)bAscending);
}

uiBool CGridUI::SortItems(PFNLVCOMPARE pfnCompare, int col, uiBool bAscending, LPARAM data, int low, int high)
{
	if (col >= GetColumnCount())
		return uiFalse;

	if (high == -1)
		high = GetRowCount() - 1;

	int lo = low;
	int hi = high;

	if (hi <= lo)
		return uiFalse;

	//LPARAM midItem = GetItemData((lo + hi)/2, col);
	LPARAM pMidCell = (LPARAM) GetCellData((lo + hi)/2, col);

	// loop through the list until indices cross
	while (lo <= hi)
	{
		// Find the first element that is greater than or equal to the partition 
		// element starting from the left Index.
		if (bAscending)
			while (lo < high  && pfnCompare( (LPARAM)GetCellData(lo, col), (LPARAM) pMidCell, bAscending) < 0)
				++lo;
		else
			while (lo < high && pfnCompare((LPARAM)GetCellData(lo, col), pMidCell, bAscending) > 0)
				++lo;

		// Find an element that is smaller than or equal to  the partition 
		// element starting from the right Index.
		if (bAscending)
			while (hi > low && pfnCompare((LPARAM)GetCellData(hi, col), pMidCell, bAscending) > 0)
				--hi;
		else
			while (hi > low && pfnCompare((LPARAM)GetCellData(hi, col), pMidCell, bAscending) < 0)
				--hi;

		// If the indexes have not crossed, swap if the items are not equal	
		if (lo <= hi)
		{
			if (pfnCompare((LPARAM)GetCellData(lo, col), (LPARAM)GetCellData(hi, col), bAscending) != 0)
			{
				TRowData *pRow1 = GetRowData(lo);
				TRowData *pRow2 = GetRowData(hi);
				m_RowData.SetAt(lo, pRow2);
				m_RowData.SetAt(hi, pRow1);
			}

			++lo;
			--hi;
		}
	}

	// If the right index has not reached the left side of array
	// must now sort the left partition.
	if (low < hi)
		SortItems(pfnCompare, col, bAscending, data, low, hi);

	// If the left index has not reached the right side of array
	// must now sort the right partition.
	if (lo < high)
		SortItems(pfnCompare, col, bAscending, data, lo, high);

	return uiTrue;
}

namespace
{
	struct CGridSortRowLess
	{
		CGridUI *pGrid;
		int nCol;
		PFNLVCOMPARE pfnCompare;
		LPARAM lParamSort;
		bool bAscending;

		bool operator()(int nRow1, int nRow2) const
		{
			TCellData *pCell1 = pGrid->GetCellData(nRow1, nCol);
			TCellData *pCell2 = pGrid->GetCellData(nRow2, nCol);
			int nRet = pfnCompare((LPARAM)pCell1, (LPARAM)pCell2, lParamSort);
			return bAscending ? (nRet < 0) : (nRet > 0);
		}
	};
}

void CGridUI::SortRows(int col, uiBool bAscending, PFNLVCOMPARE pfnCompare, LPARAM data)
{
	if(pfnCompare == NULL) return;

	int nRowCount = GetRowCount();
	int nFixedRows = GetFixedRowCount();
	if(nRowCount <= nFixedRows) return;

	//固定行不参与排序
	std::vector<int> order;
	order.reserve(nRowCount - nFixedRows);
	for (int i=nFixedRows; i<nRowCount; i++)
		order.push_back(i);

	CGridSortRowLess less;
	less.pGrid = this;
	less.nCol = col;
	less.pfnCompare = pfnCompare;
	less.lParamSort = data;
	less.bAscending = (bAscending != 0);
	std::sort(order.begin(), order.end(), less);

	//newPos[旧行号] = 新行号
	std::vector<int> newPos;
	newPos.resize(nRowCount);
	for (int i=0; i<nRowCount; i++) newPos[i] = i;
	for (int i=0; i<(int)order.size(); i++) newPos[order[i]] = nFixedRows + i;

	//按排序结果重排行数据
	std::vector<TRowData *> rows;
	rows.reserve(nRowCount);
	for (int i=0; i<nFixedRows; i++) rows.push_back(GetRowData(i));
	for (int i=0; i<(int)order.size(); i++) rows.push_back(GetRowData(order[i]));
	for (int i=0; i<nRowCount; i++) m_RowData.SetAt(i, rows[i]);

	//重映射按行号索引的单元格类型
	std::map<INT64, GridCellType> cellTypes;
	std::map<INT64, GridCellType>::iterator itType;
	for (itType=m_mapCellType.begin(); itType!=m_mapCellType.end(); itType++)
	{
		int row = (int)(itType->first >> 32);
		int c = (int)(itType->first & 0xFFFFFFFF);
		if(row < 0 || row >= nRowCount) continue;
		cellTypes[(((INT64)newPos[row]) << 32) + c] = itType->second;
	}
	m_mapCellType.swap(cellTypes);

	//重映射合并区域
	std::map<INT64, TGridMergeRange> mergeRanges;
	std::map<INT64, TGridMergeRange>::iterator itMerge;
	for (itMerge=m_mapCellMergeRange.begin(); itMerge!=m_mapCellMergeRange.end(); itMerge++)
	{
		TGridMergeRange range = itMerge->second;
		if(range.begin_row < 0 || range.begin_row >= nRowCount) continue;
		if(range.end_row < 0 || range.end_row >= nRowCount) continue;
		range.begin_row = newPos[range.begin_row];
		range.end_row = newPos[range.end_row];
		if(range.end_row < range.begin_row)
		{
			int nTemp = range.begin_row;
			range.begin_row = range.end_row;
			range.end_row = nTemp;
		}
		mergeRanges[(((INT64)range.begin_row) << 32) + range.begin_col] = range;
	}
	m_mapCellMergeRange.swap(mergeRanges);
	m_bMergeIndexDirty = true;
}

void CGridUI::ShiftMergeRangesForInsertRow(int nIndex)
{
	if(nIndex < 0) return;

	std::map<INT64, TGridMergeRange> mergeRanges;
	std::map<INT64, TGridMergeRange>::iterator it;
	for (it=m_mapCellMergeRange.begin(); it!=m_mapCellMergeRange.end(); it++)
	{
		TGridMergeRange range = it->second;
		if(range.begin_row < 0 || range.begin_col < 0) continue;
		if(range.begin_row >= nIndex)
		{
			range.begin_row++;
			range.end_row++;
		}
		else if(range.end_row >= nIndex)
		{
			range.end_row++;
		}
		mergeRanges[(((INT64)range.begin_row) << 32) + range.begin_col] = range;
	}
	m_mapCellMergeRange.swap(mergeRanges);
	m_bMergeIndexDirty = true;
}

void CGridUI::ShiftMergeRangesForDeleteRow(int nIndex)
{
	if(nIndex < 0) return;

	std::map<INT64, TGridMergeRange> mergeRanges;
	std::map<INT64, TGridMergeRange>::iterator it;
	for (it=m_mapCellMergeRange.begin(); it!=m_mapCellMergeRange.end(); it++)
	{
		TGridMergeRange range = it->second;
		if(range.begin_row < 0 || range.begin_col < 0) continue;
		if(range.begin_row > nIndex)
		{
			range.begin_row--;
			range.end_row--;
		}
		else if(range.end_row >= nIndex)
		{
			range.end_row--;
		}
		if(range.end_row < range.begin_row) continue;
		mergeRanges[(((INT64)range.begin_row) << 32) + range.begin_col] = range;
	}
	m_mapCellMergeRange.swap(mergeRanges);
	m_bMergeIndexDirty = true;
}

void CGridUI::ShiftMergeRangesForInsertCol(int nIndex)
{
	if(nIndex < 0) return;

	std::map<INT64, TGridMergeRange> mergeRanges;
	std::map<INT64, TGridMergeRange>::iterator it;
	for (it=m_mapCellMergeRange.begin(); it!=m_mapCellMergeRange.end(); it++)
	{
		TGridMergeRange range = it->second;
		if(range.begin_row < 0 || range.begin_col < 0) continue;
		if(range.begin_col >= nIndex)
		{
			range.begin_col++;
			range.end_col++;
		}
		else if(range.end_col >= nIndex)
		{
			range.end_col++;
		}
		mergeRanges[(((INT64)range.begin_row) << 32) + range.begin_col] = range;
	}
	m_mapCellMergeRange.swap(mergeRanges);
	m_bMergeIndexDirty = true;
}

void CGridUI::ShiftMergeRangesForDeleteCol(int nIndex)
{
	if(nIndex < 0) return;

	std::map<INT64, TGridMergeRange> mergeRanges;
	std::map<INT64, TGridMergeRange>::iterator it;
	for (it=m_mapCellMergeRange.begin(); it!=m_mapCellMergeRange.end(); it++)
	{
		TGridMergeRange range = it->second;
		if(range.begin_row < 0 || range.begin_col < 0) continue;
		if(range.begin_col > nIndex)
		{
			range.begin_col--;
			range.end_col--;
		}
		else if(range.end_col >= nIndex)
		{
			range.end_col--;
		}
		if(range.end_col < range.begin_col) continue;
		mergeRanges[(((INT64)range.begin_row) << 32) + range.begin_col] = range;
	}
	m_mapCellMergeRange.swap(mergeRanges);
	m_bMergeIndexDirty = true;
}

int CALLBACK CGridUI::pfnCellTextCompare(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
	TCellData* pCell1 = (TCellData*) lParam1;
	TCellData* pCell2 = (TCellData*) lParam2;
	if (!pCell1 || !pCell2) return 0;

	//BOOL bAscending = (BOOL)lParamSort;
	CDuiString text1 = pCell1->GetText();
	CDuiString text2 = pCell2->GetText();
	return _tcscmp(text1, text2);
}

bool CGridUI::OnGridNotify(void* param)
{
	TNotifyUI* pMsg = (TNotifyUI*)param;
	if (pMsg == NULL) return false;

	//只有本控件的异步通知才持有TGridNotify的所有权
	if (_tcsicmp(pMsg->sType, _T("CGridUI::OnGridNotify")) != 0)
		return false;

	TGridNotify* pNotify = (TGridNotify*)pMsg->lParam;
	CGridUI* pControl = (CGridUI*)pMsg->wParam;
	if (pControl != this)
	{
		delete pNotify;
		return false;
	}

	if (pNotify == NULL) return true;

	if(pNotify->sNotifyName == _T("CGridUI::EnsureVisible") && !IsVirtualGrid())
	{
		int row = static_cast<int>(pNotify->wparam);
		int col = static_cast<int>(pNotify->lparam);

		if (GetCellData(row, col) != NULL)
		{
			int ypos = 0;
			for (int i=0; i<=row-1; i++)
			{
				ypos += GetRowHeight(i, uiTrue);
			}

			CDuiRect rcBody = m_pBody->GetPos();
			if (GetVerticalScrollBar())
			{
				//int range = GetVerticalScrollBar()->GetScrollRange();
				int pos = ypos - rcBody.GetHeight();
				//尝试居中显示
				if (ypos > rcBody.top)
				{
					pos += (ypos - rcBody.top) / 2;
				}
				GetVerticalScrollBar()->SetScrollPos(pos);
			}
		}
	}

	delete pNotify;
	return true;
}
//////////////////////////////////////////////////////////////////////////
void CGridUI::DoInit()
{
	OnNotify += MakeDelegate(this, &CGridUI::OnGridNotify);

	EnableScrollBar(true, true);
	m_pHorizontalScrollBar->SetScrollRange(0);

	//左侧第一列是否固定宽度
	if(GetFixedColumnCount() > 0 && IsViewListNumber())
	{
		m_mapColWidthFixed[0] = 30;
	}

	//初始化数据行
	int nRows = m_pHeader->GetCount() + m_pBody->GetCount();

	m_nColCount = 0;
	//根据标题栏第一行判断有几列
	CGridRowUI *pHeaderRow = (CGridRowUI *)m_pHeader->GetItemAt(0);
	if(pHeaderRow) m_nColCount = pHeaderRow->GetCount();

	//初始化数据
	for (int i=0; i<nRows; i++)
	{
		TRowData *pRowData = AllocRowData();
		m_RowData.Add(pRowData);
		m_nRowCount++;
	}

	//初始化表格头里面的控件
	for (int i=0; i<m_pHeader->GetCount(); i++)
	{
		CGridRowUI *pHeaderRow = (CGridRowUI *)m_pHeader->GetItemAt(i);
		pHeaderRow->SetOwner(this);
		pHeaderRow->SetRowIndex(i);
		CThemeManager::Instance().ApplyControls(pHeaderRow);
		pHeaderRow->ApplyAttributeList(GetStyleFixedRow());
		Row(i).SetHeight(PixelToLogical(pHeaderRow->GetFixedHeight()));
		for (int j=0; j<pHeaderRow->GetCount(); j++)
		{
			CGridCellUI *pCellUI = (CGridCellUI *)pHeaderRow->GetItemAt(j);
			pCellUI->SetOwner(this);
			SetCellType(i,j,pCellUI->GetCellType()); //可能是从xml配置读取的
			pCellUI->SetCellIndex(i, j);
			CThemeManager::Instance().ApplyControls(pCellUI);
			pCellUI->ApplyAttributeList(GetStyleFixedCell());
			pCellUI->InitCell();
			pCellUI->CreateInnerControl();
		}
	}

	ResetGridBody();
}

void CGridUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pParent != NULL ) m_pParent->DoEvent(event);
		else CContainerUI::DoEvent(event);
		return;
	}

	if( event.Type == UIEVENT_SETFOCUS ) 
	{
		Invalidate();
	}
	else if( event.Type == UIEVENT_KILLFOCUS ) 
	{
		Invalidate();
	}
	else if( event.Type == UIEVENT_BUTTONDOWN )
	{
		m_pCellLButtonDown = GetCellUIFromPoint(event.ptMouse);
		if(m_pCellLButtonDown == NULL)
		{
			ClearSelectedCells();
			ClearSelectedRows();
		}

		SetCaptureState(true);

		if(OnSizeColumnOrRow(event))
			return;

		//checkbox列的单元格点击统一在BUTTONUP中处理，
		//避免BUTTONDOWN先选中行、BUTTONUP再反推出相反的勾选状态
		if(m_pCellLButtonDown != NULL)
		{
			int nRow = m_pCellLButtonDown->GetRow();
			int nCol = m_pCellLButtonDown->GetCol();
			if(GetCellType(nRow, nCol) == celltypeCheckBox)
			{
				//固定行（表头）checkbox始终拦截，body行checkbox仅联动模式下拦截
				if(IsFixedRow(nRow) || IsCheckBoxSelection())
				{
					if(!IsFixedRow(nRow))
						SetFocusCell(nRow, nCol);
					return;
				}
			}
		}


		//列表模式允许多行选择时，或者非列表模式时，可以进行拖选
		if((IsListMode() && !IsSingleRowSelection()) || !IsListMode())
		{
			m_rcTracker.SetRect(event.ptMouse, event.ptMouse);

			SendGridNotify(DUI_MSGTYPE_STARTSELCHANGE, 0, 0);
		}

		if(m_pCellLButtonDown == NULL)
			return;

		int row = m_pCellLButtonDown->GetRow();
		int col = m_pCellLButtonDown->GetCol();
		if(IsFixedRow(row))
		{
			if(!IsFixedCol(col)) //排序
			{
				SortItems(col);
			}
		}
		else
		{
			if(IsListMode())
			{
				if(IsSingleRowSelection())  
				{	
					if(!IsSelectedRow(row))
						SelectRow(row);
					SetFocusCell(row, col);
				}
				else
				{
					//Ctrl键按下
					if(GetManager()->IsCtrlKeyDown())
					{
						//当多行选中时，若是按住Ctrl键，点击已选中行时，取消选择
						if(IsSelectedRow(row))
						{
							SelectRow(row, uiFalse);
							SetFocusCell(-1,-1);
						}
						else
						{
							SelectRow(row);
							SetFocusCell(row, col);
						}

					}
					else
					{
						//Ctrl键没有按下，首先清理选中行
						ClearSelectedRows();
						SelectRow(row);
						SetFocusCell(row, col);
					}
				}
			}
			else //单元格多选模式
			{
				if(IsFixedCol(col) && !IsFixedRow(row)) //点击左边固定列时，选中整行
				{
					if(GetManager()->IsCtrlKeyDown()) //Ctrl键没有按下，先清理选择
						ClearSelectedCells();

					//选中整行，不包含固定列
					CGridRowUI *pRowUI = (CGridRowUI *)m_pCellLButtonDown->GetParent();
					if(pRowUI)
					{
						for (int i=1; i<pRowUI->GetCount(); i++)
						{
							CGridCellUI *pCellUI = (CGridCellUI *)pRowUI->GetItemAt(i);
							SelectCell(pCellUI->GetRow(), pCellUI->GetCol());
						}
					}
				}
				else
				{
					//Ctrl键按下
					if(GetManager()->IsCtrlKeyDown())
					{
						//当多行选中时，若是按住Ctrl键，点击已选中单元格时，取消选择之
						if(IsSelectedCell(row, col))
							SelectCell(row, col, uiFalse);
						else
							SelectCell(row, col);

					}
					else
					{
						//Ctrl键没有按下，首先清理选中单元格
						ClearSelectedCells();
						SelectCell(row, col);
					}
				}		
			}

		}

		Invalidate();
		return;
	}

	else if( event.Type == UIEVENT_BUTTONUP )
	{
		if( IsCaptureState() ) 
			SetCaptureState(false);

		if(!m_rcTracker.IsNull())
		{
			m_rcTracker.Normalize();

			//如果拖动框选在一个格子中，忽略掉。 rect is in a single cell, ignore it
			CGridCellUI *pCell1 = GetCellUIFromPoint(CDuiPoint(m_rcTracker.left, m_rcTracker.top));
			CGridCellUI *pCell2 = GetCellUIFromPoint(CDuiPoint(m_rcTracker.right, m_rcTracker.bottom));
			if(pCell1 && pCell2 && pCell1 != pCell2)
			{
				if(GetManager()->IsCtrlKeyDown()) {
					ClearSelectedRows();
					ClearSelectedCells();
				}
			}

			CDuiRect rcIntersect;
			for (int i=0; i<m_pBody->GetCount(); i++)
			{
				CGridRowUI *pRowUI = (CGridRowUI *)m_pBody->GetItemAt(i);
				if(IsListMode())
				{
					if (rcIntersect.Intersect(m_rcTracker, pRowUI->GetPos()))
						SelectRow(pRowUI->GetRow());
				}
				else
				{
					for (int j=GetFixedColumnCount(); j<pRowUI->GetCount(); j++)
					{
						CGridCellUI *pCellUI = (CGridCellUI *)pRowUI->GetItemAt(j);
						if(rcIntersect.Intersect(m_rcTracker, pCellUI->GetPos()))
							SelectCell(pRowUI->GetRow(), j);
					}
				}
			}
		}

		CGridCellUI *pCellUI = GetCellUIFromPoint(event.ptMouse);

		if(pCellUI && pCellUI == m_pCellLButtonDown)
		{
			if(GetCellType(pCellUI->GetRow(), pCellUI->GetCol()) == celltypeCheckBox)
			{
				int nRow = pCellUI->GetRow();
				int nCol = pCellUI->GetCol();

				if(IsFixedRow(nRow))
				{
					//固定行（表头）checkbox：始终直接切换整列勾选，与 IsCheckBoxSelection 开关无关
					//不触发行选中（SelectRow/SelectAllRows），仅操作勾选状态
					int nCheckCol = nCol;
					uiBool bAllChecked = uiTrue;
					int nBegin = GetFixedRowCount();
					int nEnd = GetRowCount();
					for(int r = nBegin; r < nEnd; ++r)
					{
						CGridCellUI *pCell = GetCellUI(r, nCheckCol);
						if(pCell && !pCell->IsSelected()) { bAllChecked = uiFalse; break; }
					}
					uiBool bNew = !bAllChecked;
					for(int r = 0; r < nEnd; ++r)
					{
						CGridCellUI *pCell = GetCellUI(r, nCheckCol);
						if(pCell) pCell->Selected(bNew, uiFalse);
					}
					Refresh();
				}
				else if(IsCheckBoxSelection())
				{
					//勾选即行选中模式
					SelectRow(nRow, !IsSelectedRow(nRow), uiFalse);
					if(GetManager())
						GetManager()->SendNotify(this, DUI_MSGTYPE_SELECTCHANGED, nRow, nCol);
				}
				else
				{
					//独立勾选模式
					if(pCellUI->IsMouseEnabled() && pCellUI->IsEnabled())
						pCellUI->Selected(!pCellUI->IsSelected(), uiTrue);
				}
			}
		}

		if( m_rcItem.PtInRect(event.ptMouse) ) 
		{
			SendGridNotify(DUI_MSGTYPE_CLICK);
		}

		SendGridNotify(DUI_MSGTYPE_ENDSELCHANGE, 0, 0);

		m_rcTracker.Empty();
		m_pCellLButtonDown = NULL;
		Invalidate();
		return;
	}

	else if( event.Type == UIEVENT_MOUSELEAVE )
	{
		//仅在真正离开表格时清除热点，单元格之间切换由MOUSEMOVE更新
		if(!m_rcItem.PtInRect(event.ptMouse) && (m_pHotCell != NULL || m_pHotRow != NULL))
		{
			m_pHotCell = NULL;
			m_pHotRow = NULL;
			Invalidate();
		}
	}

	else if( event.Type == UIEVENT_MOUSEMOVE )
	{
		CGridRowUI *pOldHotRow = m_pHotRow;
		CGridCellUI *pOldHotCell = m_pHotCell;

		m_pHotCell = GetCellUIFromPoint(event.ptMouse);
		if(m_pHotCell)
		{
			m_pHotRow = GetRowUI(m_pHotCell->GetRow());
		}
		else
		{
			m_pHotRow = NULL;
		}

		//热点行/单元格变化时重绘，否则热点背景色不会刷新
		if(pOldHotRow != m_pHotRow || pOldHotCell != m_pHotCell)
			Invalidate();

		if( IsCaptureState() )
		{
			if(m_nSeparatorType == 1 && m_pCellLButtonDown)
			{
				//以按下时的鼠标位置和列宽为基准计算，避免每次增量都做像素/逻辑换算而累积取整误差
				int col = m_pCellLButtonDown->GetCol();
				int width = m_nSeparatorStartSize + (event.ptMouse.x - m_ptSeparatorStartMouse.x);
				if( width < 1 ) width = 1;
				int nLogicalWidth = PixelToLogical(width);
				if( nLogicalWidth < 1 ) nLogicalWidth = 1;
				if( m_mapColWidthFixed[col] != nLogicalWidth )
				{
					SetColumnWidth(col, nLogicalWidth);
					NeedUpdate();
				}
				m_ptLastMouse = event.ptMouse;
				return;
			}

			if(m_nSeparatorType == 2 && m_pCellLButtonDown)
			{
				int row = m_pCellLButtonDown->GetRow();
				int height = m_nSeparatorStartSize + (event.ptMouse.y - m_ptSeparatorStartMouse.y);
				if( height < 1 ) height = 1;
				int nLogicalHeight = PixelToLogical(height);
				if( nLogicalHeight < 1 ) nLogicalHeight = 1;
				SetRowHeight(row, nLogicalHeight);
				m_ptLastMouse = event.ptMouse;
				NeedUpdate();
				return;
			}

			if((IsListMode() && !IsSingleRowSelection()) || !IsListMode())
			{
				m_rcTracker.right = event.ptMouse.x;
				m_rcTracker.bottom = event.ptMouse.y;
				Invalidate();
				return;
			}
		}
	}

	else if( event.Type == UIEVENT_RBUTTONDOWN )
	{
		CGridCellUI *pCellUI = GetCellUIFromPoint(event.ptMouse);
		if(pCellUI == NULL)
		{
			ClearSelectedCells();
			ClearSelectedRows();
			Refresh();
			return;
		}

		int row = pCellUI->GetRow();
		int col = pCellUI->GetCol();
		if(!IsFixedRow(row))
		{
			if(IsListMode())
			{
				if(!IsSelectedRow(row))
				{
					ClearSelectedRows();
					SelectRow(row);
				}
				SetFocusCell(row, col);
			}
			else
			{
				if(!IsSelectedCell(row, col))
				{
					ClearSelectedCells();
					SelectCell(row, col);
				}
			}
		}
	}

	else if(event.Type == UIEVENT_RBUTTONUP)
	{	
		CGridCellUI *pCellUI = GetCellUIFromPoint(event.ptMouse);
		if(pCellUI == NULL)
		{
			ClearSelectedCells();
			ClearSelectedRows();
			Refresh();
			SendGridNotify(DUI_MSGTYPE_ITEMRCLICK, -1, -1);
			return;
		}

		int row = pCellUI->GetRow();
		int col = pCellUI->GetCol();

		SendGridNotify(DUI_MSGTYPE_ITEMRCLICK, row, col);
		return;
	}

	else if( event.Type == UIEVENT_SETCURSOR )
	{
		CGridCellUI *pCellUI = GetCellUIFromPoint(event.ptMouse);
		if(pCellUI)
		{
			CDuiRect rcSeparatorWidth = pCellUI->GetCellPos();
			rcSeparatorWidth.left = rcSeparatorWidth.right - 8;

			CDuiRect rcSeparatorHeight = pCellUI->GetCellPos();
			rcSeparatorHeight.top = rcSeparatorHeight.bottom - 4;

			if(IsEnableSizeColumn() && IsFixedRow(pCellUI->GetRow()) && rcSeparatorWidth.PtInRect(event.ptMouse))
			{
				GetManager()->SetCursor(DUI_SIZEWE);
				return;
			}
			else if(IsEnableSizeRow() && (IsFixedCol(pCellUI->GetCol()) || IsFixedRow(pCellUI->GetRow())) && rcSeparatorHeight.PtInRect(event.ptMouse))
			{
				GetManager()->SetCursor(DUI_SIZENS);
				return;
			}
		}
	}

	else if(event.Type == UIEVENT_DBLCLICK)
	{
		if( m_rcItem.PtInRect(event.ptMouse) ) 
		{
			//InsertMsgUI(_T("grid dbclick"));
			SendGridNotify(DUI_MSGTYPE_DBCLICK, 0, 0, true);
		}
		return;
	}

	CVerticalLayoutUI::DoEvent(event);
}

bool CGridUI::OnSizeColumnOrRow(TEventUI& event)
{
	if(m_pCellLButtonDown == NULL) return false;

	CDuiRect rcSeparatorWidth = m_pCellLButtonDown->GetCellPos();
	rcSeparatorWidth.left = rcSeparatorWidth.right - 8;

	CDuiRect rcSeparatorHeight = m_pCellLButtonDown->GetCellPos();
	rcSeparatorHeight.top = rcSeparatorHeight.bottom - 4;

	if( rcSeparatorWidth.PtInRect(event.ptMouse) && IsFixedRow(m_pCellLButtonDown->GetRow()) && IsEnableSizeColumn()) 
	{
		m_nSeparatorType = 1;
		m_ptLastMouse = event.ptMouse;
		m_ptSeparatorStartMouse = event.ptMouse;
		m_nSeparatorStartSize = GetColumnWidth(m_pCellLButtonDown->GetCol(), uiTrue);
		return true;
	}
	else if( IsEnabled() && IsEnableSizeRow() && (IsFixedCol(m_pCellLButtonDown->GetCol()) || IsFixedRow(m_pCellLButtonDown->GetRow())) && rcSeparatorHeight.PtInRect(event.ptMouse) ) 
	{
		m_nSeparatorType = 2;
		m_ptLastMouse = event.ptMouse;
		m_ptSeparatorStartMouse = event.ptMouse;
		m_nSeparatorStartSize = GetRowHeight(m_pCellLButtonDown->GetRow(), uiTrue);
		return true;
	}

	m_nSeparatorType = 0;
	return false;
}

void CGridUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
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

	CDuiSize szAvailable = rc;
	int iPosX = rc.left;
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible())// && !IsFitColumns()) 
	{
		szAvailable.Inflate(m_pHorizontalScrollBar->GetScrollRange(), 0);
		iPosX -= m_pHorizontalScrollBar->GetScrollPos();
	}

	//先计算表头高度，FitRows需要按数据区高度平均分配行高
	CDuiSize szHeader = m_pHeader->EstimateSize(szAvailable);

	if(IsFitRows() && !IsVirtualGrid() && GetRowCount() > GetFixedRowCount())
	{
		int rowCount = GetRowCount() - GetFixedRowCount();
		int nBodyHeight = rc.GetHeight() - szHeader.cy;
		if(nBodyHeight < 0) nBodyHeight = 0;

		int nAverage = (nBodyHeight - 1) / rowCount;
		if(nAverage < 1) nAverage = 1;
		int nLogicalAverage = PixelToLogical(nAverage);
		if(nLogicalAverage < 1) nLogicalAverage = 1;
		for (int i=GetFixedRowCount(); i<GetRowCount(); i++)
		{
			SetRowHeight(i, nLogicalAverage);
		}
	}

	//每轮布局重新计算最后一列的自动扩展宽度
	m_nExpandLastColWidth = 0;

	//自动调整表格最后一列，使铺满表格
	if(IsExpandLastColumn() && GetColumnCount() > 0 && GetColumnCount() < MAX_GRID_COLUMN_COUNT)
	{
		int cxFixed = 0;
		int colCount = GetColumnCount();
		for (int i=0; i<colCount-1; i++)
		{
			cxFixed += GetColumnWidth(i, uiTrue);
		}

		//最后一列大于默认列宽才能扩展；扩展宽度单独保存，不覆盖固定列宽
		int nLastWidth = rc.GetWidth() - cxFixed - 1;
		if(nLastWidth > LogicalToPixel(GetDefColWidth()))
		{
			m_nExpandLastColWidth = PixelToLogical(nLastWidth);
			if(m_nExpandLastColWidth < 1) m_nExpandLastColWidth = 1;
		}
		else
			m_nExpandLastColWidth = 0;
	}
	//自动调整表格所有列，使铺满表格
	else if(IsFitColumns() && GetColumnCount() > 0 && GetColumnCount() < MAX_GRID_COLUMN_COUNT)
	{
		int cxFixed = 0;
		int nFixedCount = 0;
		for (int i=0; i<GetColumnCount(); i++)
		{
			if(m_mapColWidthFixed[i] > 0)
			{
				cxFixed += GetColumnWidth(i, uiTrue);
				nFixedCount++;
			}
		}
		int nNoFixedCols = GetColumnCount() - nFixedCount;
		if(nNoFixedCols > 0)
		{
			int nAvailable = szAvailable.cx - cxFixed;
			int nAverage = nAvailable / nNoFixedCols;
			if(nAverage < 1) nAverage = 1;
			for (int i=0; i<GetColumnCount(); i++)
			{
				if(m_mapColWidthFixed[i] == 0)
				{
					if(i == GetColumnCount() - 1)
						m_mapColumnWidth[i] = PixelToLogical(nAvailable - nAverage * (nNoFixedCols - 1));
					else
						m_mapColumnWidth[i] = PixelToLogical(nAverage);
				}
			}
		}
	}

	int nGridWidth = 0;
	for (int i=0; i<GetColumnCount(); i++)
	{
		nGridWidth += GetColumnWidth(i, uiTrue);
	}

	CDuiRect rcCtrl(iPosX, rc.top, iPosX + nGridWidth, rc.top + szHeader.cy);
	m_pHeader->SetPos(rcCtrl);

	szAvailable.Deflate(0, szHeader.cy);
	CDuiRect rcCtrl2(iPosX, rc.top+szHeader.cy, iPosX + nGridWidth, rc.bottom);
	m_pBody->SetPos(rcCtrl2);

	// cxNeeded 用完整 nGridWidth（截断前），保证 ProcessScrollBar 正确判断是否需要横向滚动条
	//-1用于容忍逻辑值与像素值换算产生的取整误差
	int cxNeeded = nGridWidth - 1;
	int cyNeeded = m_pBody->GetCyNeeded();
	ProcessScrollBar(rc, cxNeeded, cyNeeded);
}

void CGridUI::BuildRows(CDuiRect rc, bool bNeedInvalidate)
{
	CDuiRect rcItem = rc;

	int iPosY = rc.top;
	if(GetVerticalScrollBar() && GetVerticalScrollBar()->IsVisible() && !IsFitRows())
	{
		iPosY -= GetVerticalScrollBar()->GetScrollPos();
	}

	//显示的第一行是哪个？
	int cyNeeded = 0;
	int nBeginRow = GetFixedRowCount();
	int nRows = GetRowCount();
	uiBool bFindBeginRow = uiFalse;
	for (int i=nBeginRow; i<nRows; i++)
	{
		int nHeight = GetRowHeight(i, uiTrue);
		if(!bFindBeginRow)
		{
			if(iPosY + nHeight > rc.top)
			{
				nBeginRow = i;
				bFindBeginRow = uiTrue;
			}
			else
			{
				iPosY += nHeight;
			}
		}
		cyNeeded += nHeight;
	}
	m_pBody->SetCyNeeded(cyNeeded);

	//可以显示几行？
	int nNeedRows = 0;
	int nTempRow = nBeginRow;
	int iTempPosY = iPosY;
	while (iTempPosY < rcItem.bottom && nTempRow < GetRowCount())
	{
		iTempPosY += GetRowHeight(nTempRow, uiTrue);
		nNeedRows++;
		nTempRow++;
	}

	//创建实际的GridRowUI
	int addedRows = nNeedRows - m_pBody->GetCount();
	if(addedRows > 0)
	{
		while(m_pBody->GetCount() < nNeedRows) 
		{
			CGridRowUI *pRow = new CGridRowUI();
			pRow->SetOwner(this);
			m_pBody->Add(pRow);
			CThemeManager::Instance().ApplyControls(pRow);
			pRow->ApplyAttributeList(GetStyleRow());
			for (int i=0; i<GetColumnCount(); i++)
			{
				CGridCellUI *pCell = new CGridCellUI;
				pRow->Add(pCell);
				CThemeManager::Instance().ApplyControls(pCell);
				if(i < GetFixedColumnCount())
					pCell->ApplyAttributeList(GetStyleFixedCell());
				else
					pCell->ApplyAttributeList(GetStyleCell());
			}	
		}
	}
	else
	{
		//删除多余行前，先失效可能指向这些行的缓存指针
		if(m_pHotCell && m_pHotCell->GetRow() >= GetFixedRowCount())
			m_pHotCell = NULL;
		if(m_pHotRow && m_pHotRow->GetRow() >= GetFixedRowCount())
			m_pHotRow = NULL;
		if(m_pCellLButtonDown && m_pCellLButtonDown->GetRow() >= GetFixedRowCount())
		{
			m_pCellLButtonDown = NULL;
			m_nSeparatorType = 0;
		}

		while(m_pBody->GetCount() > 0 && m_pBody->GetCount() > nNeedRows) 
		{
			m_pBody->RemoveAt(m_pBody->GetCount()-1);
		}
	}

	//GridRowUI SetPos，初始化数据
	int nCurrentRow = nBeginRow;
	for (int i=0; i<m_pBody->GetCount(); i++)
	{
		CGridRowUI *pRowUI = (CGridRowUI *)m_pBody->GetItemAt(i);
		CDuiRect rcRow(rcItem.left, iPosY, rcItem.right, iPosY + GetRowHeight(nCurrentRow, uiTrue) );
		pRowUI->SetPos(rcRow, bNeedInvalidate);

		if(pRowUI->GetRow() != nCurrentRow)
		{
			pRowUI->SetRowIndex(nCurrentRow);
			for (int j=0; j<pRowUI->GetCount(); j++)
			{
				CGridCellUI *pCellUI = (CGridCellUI *)pRowUI->GetItemAt(j);
				pCellUI->SetCellIndex(nCurrentRow, j);

				GridCellType cellType = GetCellType(pCellUI->GetRow(), pCellUI->GetCol());
				if(cellType == celltypeCheckBox)
					pCellUI->CreateInnerControl();
				else if(cellType == celltypePicture)
				{
					pCellUI->CreateInnerControl();
					CControlUI *pInnerControl = pCellUI->GetInnerControl();
					if(pInnerControl && pInnerControl->GetInterface(DUI_CTR_PICTURE))
					{
						CPictureUI *pic = (CPictureUI *)pInnerControl;
						CDuiString sText = pCellUI->GetText();
						pic->LoadFile(sText);
					}
				}
				else if(cellType == celltypeContainer)
				{
					//celltypeContainer类型时，发送消息出去，可以在消息响应中插入自定义控件
					if(pCellUI->GetCount() == 0)
						SendGridNotify(DUI_MSGTYPE_INITCELL, nCurrentRow, j);
				}
			}
			SendGridNotify(DUI_MSGTYPE_INITROWDATA, nCurrentRow, 0);
		}

		iPosY += GetRowHeight(nCurrentRow, uiTrue);
		nCurrentRow++;
	}

	//虚表模式时，发送消息出去，让调用方填充CGridCellUI的数据
	if(IsVirtualGrid())
	{
		OnDrawItem(nBeginRow, nBeginRow+m_pBody->GetCount()-1);
	}
}

void CGridUI::OnDrawItem(int nBeginRow, int nEndRow)
{
	SendGridNotify(DUI_MSGTYPE_DRAWITEM, nBeginRow, nEndRow);
}

void CGridUI::SetScrollPos(CDuiSize szPos, bool bMsg)
{
	int cx = 0;
	int cy = 0;

	//just scroll body's VerticalScrollBar
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) 
	{
		int iLastScrollPos = m_pVerticalScrollBar->GetScrollPos();
		m_pVerticalScrollBar->SetScrollPos(szPos.cy);
		cy = m_pVerticalScrollBar->GetScrollPos() - iLastScrollPos;
	}

	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) {
		int iLastScrollPos = m_pHorizontalScrollBar->GetScrollPos();
		m_pHorizontalScrollBar->SetScrollPos(szPos.cx);
		cx = m_pHorizontalScrollBar->GetScrollPos() - iLastScrollPos;
	}

	if( cx == 0 && cy == 0 ) return;

	CDuiRect rcPos;
	for( int it2 = 0; it2 < m_items.GetSize(); it2++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(m_items[it2]);
		if( !pControl->IsVisible() ) continue;
		if( pControl->IsFloat() ) continue;

		rcPos = pControl->GetPos();
		rcPos.Offset(-cx, 0);
		pControl->SetPos(rcPos);
	}

	Invalidate();

	if(m_pVerticalScrollBar)
	{
		// 发送滚动消息
		if( m_pManager != NULL && bMsg ) {
			int nPage = (m_pVerticalScrollBar->GetScrollPos() + m_pVerticalScrollBar->GetLineSize()) / m_pVerticalScrollBar->GetLineSize();
			SendGridNotify(DUI_MSGTYPE_SCROLL, (WPARAM)nPage);
		}
	}
}

void CGridUI::ProcessScrollBar(CDuiRect rc, int cxRequired, int cyRequired)
{
	while (m_pHorizontalScrollBar)
	{
		// Scroll needed
		// 还是因为dpi误差
		int cxScroll = cxRequired - rc.GetWidth();
		if (cxScroll > 1 && !m_pHorizontalScrollBar->IsVisible())
		{
			m_pHorizontalScrollBar->SetVisible(true);
			m_pHorizontalScrollBar->SetScrollRange(cxRequired - rc.GetWidth());
			m_pHorizontalScrollBar->SetScrollPos(0);
			SetPos(m_rcItem);
			break;
		}

		// No scrollbar required
		if (!m_pHorizontalScrollBar->IsVisible()) break;

		// Scroll not needed anymore?
		if (cxScroll <= 0)
		{
			m_pHorizontalScrollBar->SetVisible(false);
			m_pHorizontalScrollBar->SetScrollPos(0);
			m_pHorizontalScrollBar->SetScrollRange(0);
			SetPos(m_rcItem);
		}
		else
		{
			CDuiRect rcScrollBarPos( rc.left, rc.bottom, rc.right, rc.bottom + m_pHorizontalScrollBar->GetFixedHeight() );
			m_pHorizontalScrollBar->SetPos(rcScrollBarPos);

			if (m_pHorizontalScrollBar->GetScrollRange() != cxScroll) 
			{
				int iScrollPos = m_pHorizontalScrollBar->GetScrollPos();
				m_pHorizontalScrollBar->SetScrollRange(::abs(cxScroll)); // if scrollpos>range then scrollpos=range
				if(iScrollPos > m_pHorizontalScrollBar->GetScrollPos()) 
				{
					SetPos(m_rcItem);
				}
			}
		}
		break;
	}

	CDuiRect rcBody = m_pBody->GetPos();
	int nBodyHeight = rcBody.GetHeight();
	while (m_pVerticalScrollBar)
	{
		// Scroll needed
		if (cyRequired > nBodyHeight && !m_pVerticalScrollBar->IsVisible()) 
		{
			m_pVerticalScrollBar->SetVisible(true);
			m_pVerticalScrollBar->SetScrollRange(cyRequired - nBodyHeight);
			m_pVerticalScrollBar->SetScrollPos(0);
			SetPos(m_rcItem);
			break;
		}

		// No scrollbar required
		if (!m_pVerticalScrollBar->IsVisible()) break;

		// Scroll not needed anymore?
		int cyScroll = cyRequired - nBodyHeight;
		if (cyScroll <= 0) 
		{
			m_pVerticalScrollBar->SetVisible(false);
			m_pVerticalScrollBar->SetScrollPos(0);
			m_pVerticalScrollBar->SetScrollRange(0);
			SetPos(m_rcItem);
			break;
		}

		CDuiRect rcScrollBarPos( rc.right, m_rcItem.top, rc.right + m_pVerticalScrollBar->GetFixedWidth(), m_rcItem.bottom );
		m_pVerticalScrollBar->SetPos(rcScrollBarPos);

		if (m_pVerticalScrollBar->GetScrollRange() != cyScroll)
		{
			int iScrollPos = m_pVerticalScrollBar->GetScrollPos();
			m_pVerticalScrollBar->SetScrollRange(::abs(cyScroll)); // if scrollpos>range then scrollpos=range
			if(iScrollPos > m_pVerticalScrollBar->GetScrollPos()) 
			{
				SetPos(m_rcItem);
			}
		}
		break;
	}
}

bool CGridUI::DoPaint(UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl)
{
	SetMergeCellsNeedPaint(-1, -1, true);

	bool bPaint = CVerticalLayoutUI::DoPaint(pRender, rcPaint, pStopControl);
	if(!bPaint) return false;

	//paint merge cells here
	for (int i=0; i<m_pHeader->GetCount(); i++)
	{
		CGridRowUI *pRow = (CGridRowUI *)m_pHeader->GetItemAt(i);
		for (int j=0; j<pRow->GetCount(); j++)
		{
			CGridCellUI *pCell = (CGridCellUI *)pRow->GetItemAt(j);
			if(IsMergedCell(pCell->GetRow(), pCell->GetCol()))
			{
				pCell->PaintBkColor(pRender);
				pCell->PaintBkImage(pRender);
				pCell->PaintStatusImage(pRender);
				pCell->PaintForeColor(pRender);
				pCell->PaintForeImage(pRender);
				pCell->PaintText(pRender);
				pCell->PaintBorder(pRender);

				if(pCell->GetInnerControl())
				{
					CDuiRect rcCell = pCell->GetCellPos();
					CDuiRect rcItem = pCell->GetInnerControl()->GetPos();

					CDuiPoint ptCenter = rcCell.CenterPoint();
					CDuiRect rcItemNew;
					rcItemNew.SetRect(
						ptCenter.x - rcItem.GetWidth() / 2,
						ptCenter.y - rcItem.GetHeight() / 2,
						ptCenter.x + rcItem.GetWidth() / 2,
						ptCenter.y + rcItem.GetHeight() / 2);

					if(rcItem.left == rcItemNew.left && 
						rcItem.right == rcItemNew.right && 
						rcItem.top == rcItemNew.top && 
						rcItem.bottom == rcItemNew.bottom )
					{
						pCell->GetInnerControl()->Paint(pRender, rcCell, pStopControl);
					}
					else
					{
						pCell->GetInnerControl()->SetPos(rcItemNew,false);
						pCell->GetInnerControl()->Paint(pRender, rcCell, pStopControl);
					}			
				}
			}
		}
	}

	for (int i=0; i<m_pBody->GetCount(); i++)
	{
		CGridRowUI *pRow = (CGridRowUI *)m_pBody->GetItemAt(i);

		for (int j=0; j<pRow->GetCount(); j++)
		{
			CGridCellUI *pCellUI = (CGridCellUI *)pRow->GetItemAt(j);
			TCellData *pCellData = GetCellData(pCellUI->GetRow(), pCellUI->GetCol());
			if(pCellData == NULL) continue;
			if(IsMergedCell(pCellUI->GetRow(), pCellUI->GetCol()))
			{
				if(pCellData->IsNeedPaint())
				{
					pCellUI->PaintBkColor(pRender);
					pCellUI->PaintBkImage(pRender);
					pCellUI->PaintStatusImage(pRender);
					pCellUI->PaintForeColor(pRender);
					pCellUI->PaintForeImage(pRender);
					pCellUI->PaintText(pRender);
					pCellUI->PaintBorder(pRender);

					SetMergeCellsNeedPaint(pCellUI->GetRow(), pCellUI->GetCol(), false);
				}
			}
			else if(pCellUI->IsMergedWithOthers())
			{
				if(pCellData->IsNeedPaint())
				{
					//当主格不可见时，会走到这里。
					//被合并的格子显然需要绘制主格的内容，所以这里会有bug，暂时搁置。
					pCellUI->PaintBkColor(pRender);
					pCellUI->PaintBkImage(pRender);
					pCellUI->PaintStatusImage(pRender);
					pCellUI->PaintForeColor(pRender);
					pCellUI->PaintForeImage(pRender);
					pCellUI->PaintText(pRender);
					pCellUI->PaintBorder(pRender);

					SetMergeCellsNeedPaint(pCellUI->GetRow(), pCellUI->GetCol(), false);
				}
			}
		}
	}	

	if(!m_rcTracker.IsNull())
	{
		CDuiRect rcRect = m_rcTracker;
		rcRect.Normalize();
		pRender->DrawRect(rcRect, 1, GetAdjustColor(GetLineColor()), PS_SOLID);
	}

// 		CDuiRect rcTemp;
// 		if( m_pVerticalScrollBar != NULL && m_pVerticalScrollBar->IsVisible() ) {
// 			if( m_pVerticalScrollBar == pStopControl ) return false;
// 			if( rcTemp.Intersect(rcPaint, m_pVerticalScrollBar->GetPos()) ) {
// 				if( !m_pVerticalScrollBar->Paint(pRender, rcPaint, pStopControl) ) return false;
// 			}
// 		}
	PaintBorder(pRender);
	return bPaint;
}

void CGridUI::PaintBorder(UIRender *pRender)
{
	if(GetLineColor() != 0)
	{
		pRender->DrawRect(m_rcItem, 1, GetAdjustColor(GetLineColor()), PS_SOLID);
	}
}

void CGridUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("rowheight")) == 0 )
	{
		SetDefRowHeight(_ttoi(pstrValue));
	}
	else if( _tcsicmp(pstrName, _T("columnwith")) == 0 )
	{
		SetDefColWidth(_ttoi(pstrValue));
	}
	else if( _tcsicmp(pstrName, _T("fixedcolumncount")) == 0 )
	{
		SetFixedColumnCount(_ttoi(pstrValue));
	}
	else if( _tcsicmp(pstrName, _T("viewlistnumber")) == 0 )
	{
		SetViewListNumber(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcsicmp(pstrName, _T("rowline")) == 0 )
	{
		EnableDrawRowLine(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcsicmp(pstrName, _T("columnline")) == 0 )
	{
		EnableDrawColumnLine(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcsicmp(pstrName, _T("linecolor")) == 0 )
	{
		SetLineColor(pstrValue);
	}	
	else if( _tcsicmp(pstrName, _T("sizecolumn")) == 0 )	
	{
		EnableSizeColumn(_tcsicmp(pstrValue, _T("true")) == 0);
	}	
	else if( _tcsicmp(pstrName, _T("sizerow")) == 0 )
	{
		EnableSizeRow(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcsicmp(pstrName, _T("fitcolumnbytext")) == 0 )	
	{
		SetExpandColumnByText(_tcsicmp(pstrValue, _T("true")) == 0);
	}	
	else if( _tcsicmp(pstrName, _T("fitlastcolumn")) == 0 )	
	{
		SetExpandLastColumn(_tcsicmp(pstrValue, _T("true")) == 0);
	}	
	else if( _tcsicmp(pstrName, _T("fitcolumns")) == 0 )	
	{
		SetFitColumns(_tcsicmp(pstrValue, _T("true")) == 0);
	}	
	else if( _tcsicmp(pstrName, _T("fitrows")) == 0 )
	{
		SetFitRows(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcsicmp(pstrName, _T("listmode")) == 0 )
	{
		SetListMode(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcsicmp(pstrName, _T("singlerowselection")) == 0 )
	{
		SetSingleRowSelection(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcsicmp(pstrName, _T("checkboxselection")) == 0 )
	{
		SetCheckBoxSelection(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	//////////////////////////////////////////////////////////////////////////
	else if( _tcsicmp(pstrName, _T("sortheader")) == 0 )
	{
		SetHeaderSort(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcsicmp(pstrName, _T("ascendingimage")) == 0 ) SetSortAscendingImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("descendingimage")) == 0 ) SetSortDescendingImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("sortenableimage")) == 0 ) SetSortEnableImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("sorticonsize")) == 0 ) SetSortIconSize(pstrValue);
	//////////////////////////////////////////////////////////////////////////
	else if( _tcsicmp(pstrName, _T("fixedrow")) == 0 )
	{
		SetStyleFixedRow(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("fixedcell")) == 0 )
	{
		SetStyleFixedCell(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("row")) == 0 )
	{
		SetStyleRow(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("cell")) == 0 )
	{
		SetStyleCell(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("edit")) == 0 )
	{
		SetStyleEdit(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("checkbox")) == 0 )
	{
		SetStyleCheckBox(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("combo")) == 0 )
	{
		SetStyleCombo(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("datetime")) == 0 )
	{
		SetStyleDateTime(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("date")) == 0 )
	{
		SetStyleDate(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("time")) == 0 )
	{
		SetStyleTime(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("picture")) == 0 )
	{
		SetStylePicture(pstrValue);
	}
	else 
		CVerticalLayoutUI::SetAttribute(pstrName, pstrValue);
}

//////////////////////////////////////////////////////////////////////////
//
// 单元格与行数据
//
TCellData::TCellData()
{
	m_state = 0;
	m_tag = 0;
}

void TCellData::Select(uiBool bSelected) 
{   
	if(bSelected) m_state |= 0x01;
	else m_state &= static_cast<BYTE>(~0x01);
}

uiBool TCellData::IsSelected() const { return (m_state & 0x01) == 0x01; }

void TCellData::SetMergedWidthOthers(bool bMerged) 
{
	if(bMerged) m_state |= 0x04;
	else m_state &= static_cast<BYTE>(~0x04);
}
bool TCellData::IsMergedWithOthers() const { return (m_state & 0x04) == 0x04; }

void TCellData::SetNeedPaint(bool bNeedPaint)
{
	if(bNeedPaint) m_state |= 0x08;
	else m_state &= static_cast<BYTE>(~0x08);
}
bool TCellData::IsNeedPaint() const { return (m_state & 0x08) == 0x08; }

CDuiString TCellData::GetText() const { return m_sText; }
int TCellData::GetTextN() const { return _ttoi(m_sText); }

void TCellData::SetText(LPCTSTR pstrText) { m_sText = pstrText; }
void TCellData::SetTextN(int n) { m_sText.Format(_T("%d"), n); }
void TCellData::SetTextV(LPCTSTR lpszFormat, ...)
{
	va_list argList;
	va_start(argList, lpszFormat);
	CDuiString s;
	s.InnerFormat(lpszFormat, argList);
	SetText(s);
	va_end(argList);
}

void TCellData::SetTag(UINT_PTR tag) { m_tag = tag; }
UINT_PTR TCellData::GetTag() const { return m_tag; }

CDuiString TCellData::GetUserData(){ return m_sUserData; }
void TCellData::SetUserData(LPCTSTR pstrText){ m_sUserData = pstrText; }

void TCellData::SetTextColor(CDuiColor dwColor) { m_dwTextColor = dwColor; }
CDuiColor TCellData::GetTextColor() const { return m_dwTextColor; }

TRowData::TRowData()
{
	m_nHeight = 0;
	m_bSelected = uiFalse;
	m_tag = 0;
}

void TRowData::SetHeight(int n) { m_nHeight = static_cast<short>(n); }
int  TRowData::GetHeight() const { return m_nHeight; }

void TRowData::Selected(uiBool bSelected) { m_bSelected = bSelected; }
uiBool TRowData::IsSelected() const { return m_bSelected; }

void TRowData::SetTag(UINT_PTR tag) { m_tag = tag; }
UINT_PTR TRowData::GetTag() const { return m_tag; }

CDuiString TRowData::GetUserData(){ return m_sUserData; }
void TRowData::SetUserData(LPCTSTR pstrText){ m_sUserData = pstrText; }

TCellData *TRowData::GetCell(int col) { return (TCellData *)m_cells.GetAt(col); }

//////////////////////////////////////////////////////////////////////////
//
// 数据访问
//
TRowData *CGridUI::AllocRowData()
{
	TRowData *pRowData = poolrow.Alloc();
	pRowData->m_nHeight = 0;
	pRowData->m_bSelected = uiFalse;

	for (int i=0; i<GetColumnCount(); i++)
	{
		pRowData->m_cells.Add(AllocCellData());
	}

	return pRowData;
}

void CGridUI::FreeRowData(TRowData *pRowData)
{
	for (int j=0; j<pRowData->m_cells.GetSize(); j++)
	{
		FreeCellData((TCellData *)pRowData->m_cells[j]);
	}
	pRowData->m_cells.Empty();
	poolrow.Free(pRowData);
}

TCellData *CGridUI::AllocCellData()
{
	TCellData *pCellData = poolcell.Alloc();
	return pCellData;
}

void CGridUI::FreeCellData(TCellData *pCellData)
{
	poolcell.Free(pCellData);
}

TRowData *CGridUI::GetRowData(int row)
{
	return (TRowData *)m_RowData.GetAt(row);
}

TRowData &CGridUI::Row(int row)
{
	//虚表模式下没有非固定行的数据，按行号访问是非法的
	ASSERT(!IsVirtualGrid());
	TRowData *pRowData = GetRowData(row);
	return *pRowData;
}

TCellData *CGridUI::GetCellData(int row, int col)
{
	TRowData *pRowData = (TRowData *)m_RowData.GetAt(row);
	if(!pRowData) return NULL;

	return (TCellData *)pRowData->m_cells.GetAt(col);
}

TCellData *CGridUI::GetCellData(const TCellID &cell)
{
	return GetCellData(cell.row, cell.col);
}

TCellData &CGridUI::Cell(int row, int col)
{
	//虚表模式下没有非固定行的数据，按行列访问是非法的
	ASSERT(!IsVirtualGrid());
	TCellData *pCellData = GetCellData(row, col);
	return *pCellData;
}

TCellData &CGridUI::Cell(const TCellID &cell)
{
	return Cell(cell.row, cell.col);
}

//////////////////////////////////////////////////////////////////////////
//
// 选择
//
void CGridUI::SelectAllRows(uiBool bSelected, uiBool bTriggerEvent)
{
	//固定行不参与行选中，只处理数据行；虚表下与行选中联动即"全选勾选"
	int nBegin = GetFixedRowCount();
	int nEnd = GetRowCount();

	if(bTriggerEvent)
		SendGridNotify(DUI_MSGTYPE_STARTSELCHANGE, 0, 0);

	for(int row = nBegin; row < nEnd; ++row)
	{
		if(!IsVirtualGrid())
		{
			TRowData *pRowData = GetRowData(row);
			if(pRowData) pRowData->Selected(bSelected);
		}

		if(bSelected)
		{
			m_aSelectedRows[row] = row;
		}
		else
		{
			m_aSelectedRows.erase(row);
		}
	}

	if(!bSelected)
		m_iteratorRow = m_aSelectedRows.end();

	if(!IsVirtualGrid() && IsCheckBoxSelection())
	{
		int nCheckCol = -1;
		for(int col=0; col<GetColumnCount(); ++col)
		{
			if(GetCellType(col) == celltypeCheckBox) { nCheckCol = col; break; }
		}
		if(nCheckCol >= 0)
		{
			for(int row = 0; row < nEnd; ++row)
			{
				CGridCellUI *pCellUI = GetCellUI(row, nCheckCol);
				if(pCellUI) pCellUI->Selected(bSelected, uiFalse);
			}
		}
	}

	if(bTriggerEvent)
		SendGridNotify(DUI_MSGTYPE_ENDSELCHANGE, 0, 0);

	Refresh();
}

uiBool CGridUI::IsSelectedRow(int row)
{
	if(row < 0 || row >= GetRowCount()) return uiFalse;

	if(!IsVirtualGrid())
	{
		TRowData *pRowData = GetRowData(row);
		return pRowData ? pRowData->IsSelected() : uiFalse;
	}

	std::map<INT, INT>::iterator it = m_aSelectedRows.find(row);
	if(it != m_aSelectedRows.end()) {
		return uiTrue;
	}
	return uiFalse;
}

void CGridUI::ClearSelectedCells()
{
	std::map<INT64, TCellID>::iterator it;
	for (it=m_aSelectedCells.begin(); it!=m_aSelectedCells.end(); it++) 
	{
		if(!IsVirtualGrid())
		{
			TCellData *pCellData = GetCellData(it->second);
			if(pCellData) pCellData->Select(uiFalse);
		}
	}
	m_aSelectedCells.clear();
	m_iteratorCell = m_aSelectedCells.end();
	SetFocusCell(-1,-1);
}

void CGridUI::SelectCell(int row, int col, uiBool bSelected, uiBool bTriggerEvent)
{
	if(row < 0 || row >= GetRowCount() || col < 0 || col >= GetColumnCount()) return;

	if(IsSelectedCell(row,col) == bSelected)
		return;

	if(!IsVirtualGrid())
	{
		TCellData *pCellData = GetCellData(row, col);
		if(!pCellData) return;
		pCellData->Select(bSelected);
	}

	INT64 key = (((INT64)row) << 32) + col;
	if(bSelected)
	{
		TCellID cellID = {row, col};
		m_aSelectedCells[key] = cellID;
		SetFocusCell(row, col);
	}
	else
	{
		std::map<INT64, TCellID>::iterator it = m_aSelectedCells.find(key);
		if(it != m_aSelectedCells.end()){
			m_aSelectedCells.erase(it);
			m_iteratorCell = m_aSelectedCells.end();
		}
		SetFocusCell(-1,-1);
	}	

	if (bTriggerEvent)
	{
		SendGridNotify(DUI_MSGTYPE_CLICK, row, col);
	}

	Refresh();
}

uiBool CGridUI::IsSelectedCell(int row, int col)
{
	if(row < 0 || row >= GetRowCount() || col < 0 || col >= GetColumnCount()) return uiFalse;

	if(!IsVirtualGrid())
	{
		TCellData *pCellData = GetCellData(row, col);
		return pCellData ? pCellData->IsSelected() : uiFalse;
	}

	INT64 key = (((INT64)row) << 32) + col;
	std::map<INT64, TCellID>::iterator it = m_aSelectedCells.find(key);
	if(it != m_aSelectedCells.end()){
		return uiTrue;
	}
	return uiFalse;
}

int CGridUI::GetSelectRowCount()
{
	return (int)m_aSelectedRows.size();
}

int CGridUI::GetSelectRow()
{
	m_iteratorRow = m_aSelectedRows.begin();
	if(m_iteratorRow == m_aSelectedRows.end())
		return -1;
	return m_iteratorRow->second;
}

int CGridUI::GetNextSelectRow()
{
	//迭代器已到末尾时不能再自增
	if(m_iteratorRow == m_aSelectedRows.end())
		return -1;

	m_iteratorRow++;
	if(m_iteratorRow == m_aSelectedRows.end())
		return -1;
	return m_iteratorRow->second;
}

int CGridUI::GetSelectCellCount()
{
	return (int)m_aSelectedCells.size();
}

TCellID CGridUI::GetSelectCell()
{
	TCellID cellID = {-1,-1};
	m_iteratorCell = m_aSelectedCells.begin();
	if(m_iteratorCell == m_aSelectedCells.end())
		return cellID;

	return m_iteratorCell->second;
}

TCellID CGridUI::GetNextSelectCell()
{
	TCellID cellID = {-1,-1};
	//迭代器已到末尾时不能再自增
	if(m_iteratorCell == m_aSelectedCells.end())
		return cellID;

	m_iteratorCell++;
	if(m_iteratorCell == m_aSelectedCells.end())
		return cellID;

	return m_iteratorCell->second;
}

//////////////////////////////////////////////////////////////////////////
//
// 排序图标
//
void CGridUI::SetSortAscendingImage(LPCTSTR lpszImage)
{
	if( m_pSortAscendingImage == NULL ) m_pSortAscendingImage = MakeRefPtr<UIImageAttr>(new UIImageAttr());
	m_pSortAscendingImage->SetAttrString(lpszImage, GetManager());
}

void CGridUI::SetSortDescendingImage(LPCTSTR lpszImage)
{
	if( m_pSortDescendingImage == NULL ) m_pSortDescendingImage = MakeRefPtr<UIImageAttr>(new UIImageAttr());
	m_pSortDescendingImage->SetAttrString(lpszImage, GetManager());
}

void CGridUI::SetSortEnableImage(LPCTSTR lpszImage)
{
	if( m_pSortEnableImage == NULL ) m_pSortEnableImage = MakeRefPtr<UIImageAttr>(new UIImageAttr());
	m_pSortEnableImage->SetAttrString(lpszImage, GetManager());
}

} // namespace DuiLib

