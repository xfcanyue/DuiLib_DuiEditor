#pragma once


namespace DuiLib
{

#define MAX_GRID_COLUMN_COUNT	64


typedef enum emGridCellType
{
	celltypeText			= 0,
	celltypeEdit			= 1,
	celltypeCheckBox		= 2,
	celltypeCombo			= 3,
	celltypeDateTime		= 4,
	celltypeDate			= 5,
	celltypeTime			= 6,
	celltypePicture			= 7,
	celltypeContainer		= 8
}GridCellType;

struct TCellID
{
	int row;
	int col;
	bool IsValid() { return row >= 0 && col >= 0 && col < MAX_GRID_COLUMN_COUNT; }
};

struct TGridMergeRange
{
	int begin_row;
	int end_row;
	int begin_col;
	int end_col;
};

class CGridUI;

//单元格数据, 扩展这个类，注意综合考虑 内存占用 和 运行速度。
class UILIB_API TCellData : public ILinkedList
{
	friend class CGridUI;
public:
	TCellData();

protected:
	void Select(uiBool bSelected=uiTrue);

public:
	uiBool IsSelected() const;

	void SetMergedWidthOthers(bool bMerged);
	bool IsMergedWithOthers() const;

	void SetNeedPaint(bool bNeedPaint);
	bool IsNeedPaint() const;

	CDuiString GetText() const;
	int GetTextN() const;

	void SetText(LPCTSTR pstrText);
	void SetTextN(int n);
	void SetTextV(LPCTSTR lpszFormat, ...);

	void SetTag(UINT_PTR tag);
	UINT_PTR GetTag() const;

	CDuiString GetUserData(); 
	void SetUserData(LPCTSTR pstrText);

	void SetTextColor(CDuiColor dwColor);
	CDuiColor GetTextColor() const;
protected:
	CDuiString m_sText;
	UINT_PTR m_tag;
	CDuiString m_sUserData;

	//bt0 = 单元格是否选中
	//bt1 = ....
	//bt2 = IsMergedWidthOthers 是否被合并
	//bt3 = 是否需要绘制
	BYTE m_state;

	CDuiColor m_dwTextColor;
};

//表格行数据
struct UILIB_API TRowData : public ILinkedList
{
	TRowData();

	void SetHeight(int n);
	int  GetHeight() const;

	void Selected(uiBool bSelected=uiTrue);
	uiBool IsSelected() const;

	void SetTag(UINT_PTR tag);
	UINT_PTR GetTag() const;

	CDuiString GetUserData(); 
	void SetUserData(LPCTSTR pstrText);

	TCellData *GetCell(int col);

	short m_nHeight;
	uiBool m_bSelected;
	UINT_PTR m_tag;
	CDuiString m_sUserData;
	CStdPtrArray m_cells;
};


} // namespace DuiLib
