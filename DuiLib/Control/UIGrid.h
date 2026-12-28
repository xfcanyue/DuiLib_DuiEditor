#pragma once

namespace DuiLib
{

#ifndef WIN32
typedef int (CALLBACK* PFNLVCOMPARE)(LPARAM, LPARAM, LPARAM);
#endif

class UILIB_API CGridUI : public CVerticalLayoutUI
{
	DECLARE_DUICONTROL(CGridUI)

	struct TGridNotify
	{
		CDuiString sNotifyName;
		WPARAM wparam;
		LPARAM lparam;
	};

public:
	CGridUI(void);
	~CGridUI(void);

	//////////////////////////////////////////////////////////////////////////
	//控件基础
	virtual LPCTSTR GetClass() const override;
	virtual UINT GetControlFlags() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;

	virtual bool Add(CControlUI* pControl) override;
	virtual bool AddAt(CControlUI* pControl, int iIndex) override;

	virtual void DoInit() override;
	virtual void DoEvent(TEventUI& event) override;
	virtual void SetPos(CDuiRect rc, bool bNeedInvalidate = true) override;
	virtual bool DoPaint(UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl) override;
	virtual void PaintBorder(UIRender *pRender) override;
	virtual void SetScrollPos(CDuiSize szPos, bool bMsg) override;
	virtual void ProcessScrollBar(CDuiRect rc, int cxRequired, int cyRequired) override;

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue) override;

	//////////////////////////////////////////////////////////////////////////
	//通知与刷新
	virtual void SendGridNotify(LPCTSTR pstrMessage, WPARAM wParam = 0, LPARAM lParam = 0, bool bAsync = false);
	virtual void Refresh(bool bNeedUpdate = false);

	//////////////////////////////////////////////////////////////////////////
	//行与列
	virtual uiBool SetRowCount(int rows);
	virtual int GetRowCount();

	virtual uiBool SetColumnCount(int cols);
	virtual int GetColumnCount();

	virtual uiBool SetFixedRowCount(int rows);
	virtual int GetFixedRowCount();

	virtual void SetFixedColumnCount(int cols)	{ m_nFixedColCount = cols; }
	virtual int GetFixedColumnCount()			{ return m_nFixedColCount; }

	//设置/获取行高、列宽（逻辑单位；bScaleByDPI 为真时返回像素）
	virtual uiBool SetRowHeight(int row, int height);
	virtual int  GetRowHeight(int row, uiBool bScaleByDPI=uiFalse);

	virtual uiBool SetColumnWidth(int col, int width);
	virtual int  GetColumnWidth(int col, uiBool bScaleByDPI=uiFalse);

	//////////////////////////////////////////////////////////////////////////
	//虚表
	virtual void SetVirtualGrid(uiBool bVirtual);
	uiBool IsVirtualGrid()						{ return m_bVirtualGrid; }
	void SetVirtualRowCount(int nRows);

	//////////////////////////////////////////////////////////////////////////
	//默认尺寸与显示选项
	void SetDefRowHeight(int height)			{ m_nDefRowHeight = height; }
	int GetDefRowHeight() const					{ return m_nDefRowHeight; }
	void SetDefColWidth(int width)				{ m_nDefColWidth = width; }
	int GetDefColWidth() const					{ return m_nDefColWidth; }

	void SetViewListNumber(uiBool bView)		{ m_bViewListNo = bView; }
	uiBool IsViewListNumber()					{ return m_bViewListNo; }

	void EnableDrawRowLine(uiBool bEnable)		{ m_bDrawRowLine = bEnable; }
	uiBool IsDrawRowLine()						{ return m_bDrawRowLine; }

	void EnableDrawColumnLine(uiBool bEnable)	{ m_bDrawColumnLine = bEnable; }
	uiBool IsDrawColumnLine()					{ return m_bDrawColumnLine; }

	void SetLineColor(CDuiColor clr)			{ m_dwLineColor = clr; }
	CDuiColor GetLineColor() const				{ return m_dwLineColor; }

	void EnableSizeColumn(uiBool bEnable)		{ m_bEnableSizeColumn = bEnable; }
	uiBool IsEnableSizeColumn()					{ return m_bEnableSizeColumn; }

	void EnableSizeRow(uiBool bEnable)			{ m_bEnableSizeRow = bEnable; }
	uiBool IsEnableSizeRow()					{ return m_bEnableSizeRow; }

	void SetExpandColumnByText(uiBool bExpand)	{ m_bAutoExpandColumnByText = bExpand; }
	uiBool IsExpandColumnByText()				{ return m_bAutoExpandColumnByText; }

	void SetExpandLastColumn(uiBool bExpand)	{ m_bAutoExpandLastColumn = bExpand; }
	uiBool IsExpandLastColumn()					{ return m_bAutoExpandLastColumn; }

	void SetFitColumns(uiBool bFit)				{ m_bAutoFitColumns = bFit; }
	uiBool IsFitColumns()						{ return m_bAutoFitColumns; }

	void SetFitRows(uiBool bFit)				{ m_bAutoFitRows = bFit; }
	uiBool IsFitRows()							{ return m_bAutoFitRows; }

	//////////////////////////////////////////////////////////////////////////
	//交互模式
	void SetListMode(uiBool bList)				{ m_bListMode = bList; }
	uiBool IsListMode()							{ return m_bListMode; }

	void SetSingleRowSelection(uiBool bSingle)	{ m_bSingleRowSelection = bSingle; }
	uiBool IsSingleRowSelection()				{ return m_bSingleRowSelection; }

	//开启后勾选与行选中联动：勾选状态即行选中状态，点击勾选列会选中/取消该行（实表/虚表一致）
	void SetCheckBoxSelection(uiBool bSingle)	{ m_bCheckBoxSelection = bSingle; }
	uiBool IsCheckBoxSelection()				{ return m_bCheckBoxSelection; }

	void SetEditable(uiBool bEditable)			{ m_bEditable = bEditable; }
	uiBool GetEditable() const					{ return m_bEditable; }

	//////////////////////////////////////////////////////////////////////////
	//排序
	void SetHeaderSort(uiBool bSort)			{ m_bHeaderSort = bSort; }
	uiBool IsHeaderSort() const					{ return m_bHeaderSort; }

	void SetSortAscendingImage(LPCTSTR lpszImage);
	UIImageAttr* GetSortAscendingImageAttr()		{ return m_pSortAscendingImage; }
	CDuiString GetSortAscendingImage()				{ return m_pSortAscendingImage != NULL ? m_pSortAscendingImage->GetAttrString() : CDuiString(); }

	void SetSortDescendingImage(LPCTSTR lpszImage);
	UIImageAttr* GetSortDescendingImageAttr()		{ return m_pSortDescendingImage; }
	CDuiString GetSortDescendingImage()				{ return m_pSortDescendingImage != NULL ? m_pSortDescendingImage->GetAttrString() : CDuiString(); }

	void SetSortEnableImage(LPCTSTR lpszImage);
	UIImageAttr* GetSortEnableImageAttr()			{ return m_pSortEnableImage; }
	CDuiString GetSortEnableImage()					{ return m_pSortEnableImage != NULL ? m_pSortEnableImage->GetAttrString() : CDuiString(); }

	void SetSortIconSize(CDuiSize sz)			{ m_szSortIconSize = sz; }
	CDuiSize GetSortIconSize()					{ return m_szSortIconSize; }

	//设置col列是否允许点击表头排序
	void SetColumnSort(int col, uiBool bSort);
	//获取col列是否允许点击表头排序
	uiBool IsColumnSort(int col) const;

	//设置自定义排序算法回调函数，默认按单元格字符串比较，_tcscmp()
	void SetSortCallbackFun(PFNLVCOMPARE pfnCompare);
	//获取排序算法回调函数
	PFNLVCOMPARE GetSortCallbackFun() const;

	//执行按col列进行排序
	void SortItems(int col);
	void SortItems(int col, uiBool bSortAscending); //指定升序还是降序， TRUE=升序，FALSE=降序
	virtual void OnSortItem(int col, uiBool bAscending);

	//获取当前排序的列
	int GetSortColumn() const		{ return m_nSortCol; }
	//TRUE=升序排列，FALSE=降序排列
	uiBool GetSortAscending() const	{ return m_bSortAscending; }

	//////////////////////////////////////////////////////////////////////////
	//单元格样式
	void SetStyleFixedRow(LPCTSTR pstrValue)		{ m_sStyleFixedRow = pstrValue; }
	CDuiString GetStyleFixedRow()					{ return m_sStyleFixedRow; }
	void SetStyleFixedCell(LPCTSTR pstrValue)		{ m_sStyleFixedCell = pstrValue; }
	CDuiString GetStyleFixedCell()					{ return m_sStyleFixedCell; }

	void SetStyleRow(LPCTSTR pstrValue)				{ m_sStyleRow = pstrValue; }
	CDuiString GetStyleRow()						{ return m_sStyleRow; }
	void SetStyleCell(LPCTSTR pstrValue)			{ m_sStyleCell = pstrValue; }
	CDuiString GetStyleCell()						{ return m_sStyleCell; }

	void SetStyleEdit(LPCTSTR pstrValue)			{ m_sStyleEdit = pstrValue; }
	CDuiString GetStyleEdit()						{ return m_sStyleEdit; }
	void SetStyleCheckBox(LPCTSTR pstrValue)		{ m_sStyleCheckBox = pstrValue; }
	CDuiString GetStyleCheckBox()					{ return m_sStyleCheckBox; }
	void SetStyleCombo(LPCTSTR pstrValue)			{ m_sStyleCombo = pstrValue; }
	CDuiString GetStyleCombo()						{ return m_sStyleCombo; }
	void SetStyleDateTime(LPCTSTR pstrValue)		{ m_sStyleDateTime = pstrValue; }
	CDuiString GetStyleDateTime()					{ return m_sStyleDateTime; }
	void SetStyleDate(LPCTSTR pstrValue)			{ m_sStyleDate = pstrValue; }
	CDuiString GetStyleDate()						{ return m_sStyleDate; }
	void SetStyleTime(LPCTSTR pstrValue)			{ m_sStyleTime = pstrValue; }
	CDuiString GetStyleTime()						{ return m_sStyleTime; }
	void SetStylePicture(LPCTSTR pstrValue)			{ m_sStylePicture = pstrValue; }
	CDuiString GetStylePicture()					{ return m_sStylePicture; }

	//////////////////////////////////////////////////////////////////////////
	//数据访问
	TRowData *AllocRowData();
	void FreeRowData(TRowData *pRowData);
	TCellData *AllocCellData();
	void FreeCellData(TCellData *pCellData);

	TRowData *GetRowData(int row);
	TRowData &Row(int row);

	TCellData *GetCellData(int row, int col);
	TCellData *GetCellData(const TCellID &cell);
	TCellData &Cell(int row, int col);
	TCellData &Cell(const TCellID &cell);

	//////////////////////////////////////////////////////////////////////////
	//单元格类型
	//设置/获取整列单元格类型
	void SetCellType(int col, GridCellType cellType);
	GridCellType GetCellType(int col);
	//设置/获取单元格类型（优先于整列类型）
	void SetCellType(int row, int col, GridCellType cellType);
	GridCellType GetCellType(int row, int col);

	//////////////////////////////////////////////////////////////////////////
	//选择
	virtual void ClearSelectedRows();
	virtual void SelectRow(int row, uiBool bSelected=uiTrue, uiBool bTriggerEvent= uiFalse);
	//批量选中/取消选中所有数据行（不含固定行），调用方应处于多选模式
	void SelectAllRows(uiBool bSelected=uiTrue, uiBool bTriggerEvent=uiFalse);
	uiBool IsSelectedRow(int row);

	void ClearSelectedCells();
	void SelectCell(int row, int col, uiBool bSelected=uiTrue, uiBool bTriggerEvent = uiFalse);
	uiBool IsSelectedCell(int row, int col);

	int GetSelectRowCount();
	int GetSelectRow();
	int GetNextSelectRow();

	int GetSelectCellCount();
	TCellID GetSelectCell();
	TCellID GetNextSelectCell();

	virtual void SetFocusCell(int row, int col);
	virtual void SetFocusCell(const TCellID &cellID);
	virtual const TCellID &GetFocusCell() const;

	//////////////////////////////////////////////////////////////////////////
	//合并单元格
	uiBool IsMergedCell(int row, int col);
	TGridMergeRange GetCellMergeRange(int row, int col);
	TGridMergeRange GetCellMergeRangeEx(int row, int col);
	void SetMergeCellsNeedPaint(int row0, int col0, bool bPaint);
	void MergeCells(int nStartRow, int nStartCol, int nEndRow, int nEndCol);

	//////////////////////////////////////////////////////////////////////////
	//行标签
	void SetRowTag(int row, UINT_PTR tag);
	UINT_PTR GetRowTag(int row);
	int FindRowFromRowTag(UINT_PTR tag);

	//////////////////////////////////////////////////////////////////////////
	//行列操作与滚动
	int InsertRow(int nIndex = -1);
	bool DeleteRow(int nIndex);

	int InsertColumn(int nIndex = -1);
	void DeleteColumn(int nIndex);

	void ResetGrid();
	void ResetGridBody();

	void EnsureVisible(int row, int col); //滚动使单元格可见。

	virtual void BuildRows(CDuiRect rc, bool bNeedInvalidate = true);
	virtual void OnDrawItem(int nBeginRow, int nEndRow);

	//////////////////////////////////////////////////////////////////////////
	//控件查询
	CGridCellUI *GetCellUI(int row, int col);
	CGridCellUI *GetCellUI(const TCellID &cellID);
	CGridCellUI *GetCellUI(TCellData *pCellData);
	CGridCellUI *GetCellUIFromPoint(const CDuiPoint &pt);

	CGridRowUI *GetRowUI(int row);

	CGridCellUI *GetHotCell() { return m_pHotCell; }
	CGridRowUI *GetHotRow() { return m_pHotRow; }

	uiBool IsFixedRow(int row);
	uiBool IsFixedCol(int col);

	//////////////////////////////////////////////////////////////////////////
	//事件
	bool OnSizeColumnOrRow(TEventUI& event);

protected:
	uiBool SortItems(PFNLVCOMPARE pfnCompare, int col, uiBool bAscending, LPARAM data, int low, int high);
	static int CALLBACK pfnCellTextCompare(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
	bool OnGridNotify(void *param);

private:
	//删除行前清理选择状态，并同步调整后续行的选择索引
	void RemoveRowSelection(int nIndex);

	//按列排序，并同步重映射按行号索引的数据
	void SortRows(int col, uiBool bAscending, PFNLVCOMPARE pfnCompare, LPARAM data);

	//插入/删除行列时同步合并区域
	void ShiftMergeRangesForInsertRow(int nIndex);
	void ShiftMergeRangesForDeleteRow(int nIndex);
	void ShiftMergeRangesForInsertCol(int nIndex);
	void ShiftMergeRangesForDeleteCol(int nIndex);

	//按需构建“单元格->合并区域”反查表，避免逐格遍历所有合并区
	void EnsureCellMergeIndex();

	//////////////////////////////////////////////////////////////////////////
	//列与视图
	CGridHeaderUI *m_pHeader;
	CGridBodyUI *m_pBody;
	int m_nRowCount;
	int m_nColCount;
	int m_mapColumnWidth[MAX_GRID_COLUMN_COUNT];
	int m_mapColWidthFixed[MAX_GRID_COLUMN_COUNT];
	GridCellType m_mapColumnCellType[MAX_GRID_COLUMN_COUNT];
	uiBool m_mapColumnSort[MAX_GRID_COLUMN_COUNT];

	CDuiRect m_rcTracker; //拖动鼠标进行选择的框框

	//排序
	int m_nSortCol;
	uiBool m_bSortAscending;
	PFNLVCOMPARE m_pfnCompare;

	//鼠标与热区
	CGridCellUI *m_pCellLButtonDown;
	CGridRowUI *m_pHotRow;
	CGridCellUI *m_pHotCell;
	int		m_nSeparatorType; //1=drag width, 2=drag height
	CDuiPoint m_ptSeparatorStartMouse; //开始拖动列宽/行高时的鼠标位置（像素）
	int		m_nSeparatorStartSize; //开始拖动时的列宽/行高（像素）
	int		m_nExpandLastColWidth; //expanded width of the last column (logical), 0=none

	//合并区反查
	std::map<INT64, INT64> m_mapCellMergeIndex;
	bool m_bMergeIndexDirty;

	//////////////////////////////////////////////////////////////////////////
	//数据与状态
	uiBool  m_bVirtualGrid;				//virtual grid

	int   m_nDefRowHeight;				//default row's height
	int   m_nDefColWidth;				//default column's width
	uiBool  m_bViewListNo;				//view list index on leftmost fixed column
	int	  m_nFixedColCount;				//count of the fixed columns on the left side by grid

	uiBool  m_bDrawRowLine;				//enable drawing row's line
	uiBool  m_bDrawColumnLine;			//enable drawing column's line
	CDuiColor m_dwLineColor;				//grid line color

	uiBool  m_bEnableSizeColumn;			//enable drag column size in grid header
	uiBool  m_bEnableSizeRow;			//enable drag row height in grid header

	uiBool  m_bAutoExpandColumnByText;	//enable auto expand the column's with by text
	uiBool  m_bAutoExpandLastColumn;		//enable auto expand the last of column's with  to fit list
	uiBool  m_bAutoFitColumns;			//enable auto expand width of columns  to fit list
	uiBool  m_bAutoFitRows;				//enable auto expand height of rows  to fit list

	uiBool  m_bListMode;					//click to select a full row
	uiBool  m_bSingleRowSelection;		//only single row can be selected, not multi rows selected.
	uiBool  m_bCheckBoxSelection;			//勾选与行选中联动：勾选状态即行选中状态

	uiBool  m_bHeaderSort;				//enable click fixed row to sort column
	CStdRefPtr<UIImageAttr> m_pSortAscendingImage;	//ascending icon
	CStdRefPtr<UIImageAttr> m_pSortDescendingImage;	//descending icon
	CStdRefPtr<UIImageAttr> m_pSortEnableImage;		//enable-sort icon, shown when hover unsorted sortable column
	CDuiSize m_szSortIconSize;

	uiBool m_bEditable;

	CDuiString m_sStyleFixedRow;
	CDuiString m_sStyleFixedCell;
	CDuiString m_sStyleRow;
	CDuiString m_sStyleCell;
	CDuiString m_sStyleEdit;
	CDuiString m_sStyleCheckBox;
	CDuiString m_sStyleCombo;
	CDuiString m_sStyleDateTime;
	CDuiString m_sStyleDate;
	CDuiString m_sStyleTime;
	CDuiString m_sStylePicture;

	CStdPtrArray m_RowData; //保存表格数据

	std::map<INT64, TCellID> m_aSelectedCells; //保存选中的单元格，存储TCellID. key: 高32位保存行号，低32位保存列号
	std::map<INT64, TCellID>::iterator m_iteratorCell;

	std::map<INT, INT> m_aSelectedRows; //保存选中的行，存储行号.  key:行号
	std::map<INT, INT>::iterator m_iteratorRow;

	TCellID m_FocusCell;

	std::map<INT64, GridCellType> m_mapCellType;	//保存单元格类型，对单个格子设置特殊的类型，优先级高于整列设置类型
	std::map<INT64, TGridMergeRange>	m_mapCellMergeRange;	//保存单元格合并区域
};


} // namespace DuiLib
