#pragma once

namespace DuiLib
{

class UILIB_EXP_API CGridCtrlUI : public CContainerUI
{
	DECLARE_DUICONTROL(CGridCtrlUI)
public:
	CGridCtrlUI(void);
	virtual ~CGridCtrlUI(void);

	LPCTSTR GetClass() const;
	LPVOID GetInterface(LPCTSTR pstrName);

	CGridCtrl *GetGrid();
	CGridCell *GetCell(int nRow, int nCol);

	CGridCtrl &Grid();
	CGridCell &Cell(int nRow, int nCol);				//返回普通单元格引用
	CGridCellCombo &ComboBox(int nRow, int nCol);		//返回ComboBox单元格引用	
	CGridCellCheck &CheckBox(int nRow, int nCol);		//返回CheckBox单元格引用	
	CGridCellDateTime &DateTime(int nRow, int nCol);	//返回DateTime单元格引用
	
	CGridDefaultCell &CellDef();			//返回默认单元格引用
	CGridDefaultCell &CellFixedRowDef();	//返回默认单元格引用
	CGridDefaultCell &CellFixedColDef();	//返回默认单元格引用
	CGridDefaultCell &CellFixedRowColDef();	//返回默认单元格引用
	

	virtual void DoInit();
	virtual void DoEvent(TEventUI& event);
	virtual LRESULT MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, bool& bHandled);

	void SetPos(CDuiRect rc, bool bNeedInvalidate  = true);
	void SetInternVisible(bool bVisible);

	void OnGridNotify(UINT uMsg, WPARAM wParam, LPARAM lParam);
public:
	//////////////////////////////////////////////////////////////////////////
	//属性
	//////////////////////////////////////////////////////////////////////////
	void SetRowHeight(int nHeight);
	int GetRowHeight();

	bool SetRowCount(int count);
	int GetRowCount();

	bool SetColumnCount(int count);
	int GetColumnCount();

	bool SetFixedRowCount(int count);
	int GetFixedRowCount();

	bool SetFixedColumnCount(int count);
	int GetFixedColumnCount();


	void SetEditable(bool bEditable);
	bool GetEditable();

	void SetSingleRowSelection(bool bSingleRow);
	bool GetSingleRowSelection();

	void SetListMode(bool bListMode);
	bool GetListMode();

	void SetViewListNumber(bool bView);
	bool GetViewListNumber();

	virtual void SetFont(LPCTSTR index) override;

	void SetVirtualGrid(bool bVirtual);
	bool GetVirtualGrid();

	void  SetGridBkColor(CDuiColor clrColor);
	CDuiColor GetGridBkColor();

	void  SetGridLineColor(CDuiColor clrColor);
	CDuiColor GetGridLineColor();

	void SetEnableHighLightBkColor(bool bValue);
	bool GetEnableHighLightBkColor();

	void SetHighLightBkColor(CDuiColor clrColor);
	CDuiColor GetHighLightBkColor();

	void SetEnableHighLightTextClr(bool bValue);
	bool GetEnableHighLightTextClr();

	void SetHighLightTextClr(CDuiColor clrColor);
	CDuiColor GetHighLightTextClr();

	void SetFocusCellBorder(bool bBorder);
	bool GetFocusCellBorder();

	void SetFocusCellBorderColor(CDuiColor clrColor);
	CDuiColor GetFocusCellBorderColor();

//////////////////////////////////////////////////////////////////////////
//操作
//////////////////////////////////////////////////////////////////////////
public:
	void Refresh();
	void SetAutoRedraw(bool bAuto);
	void ExpandColumnsToFit(BOOL bExpandFixed = TRUE);
	int  InsertRow(int rowPosition=-1);
	void SetHeaderTexts(LPCTSTR pstrValue);

public:
	void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);

public:
	CWindowWnd *m_pWindow;


private:
	bool m_bVirtualGrid;

	int m_nRowCount;
	int m_nColumnCount;
	int m_nFixedRowCount;
	int m_nFixedColumnCount;

	int m_nDefaultRowHeight;

	bool m_bEditable;
	bool m_bSingleRowSelection;
	bool m_bListMode;
	bool m_bViewListNo;

	CDuiColor m_dwGridBkColor;
	CDuiColor m_dwGridLineColor;


	CDuiColor m_crHighLightBkColor;
	bool m_bHighLightBkColor;
	CDuiColor m_crHighLightTextClr;
	bool m_bHighLightTextClr;

	bool m_bFocusCellBorder;
	CDuiColor m_dwFocusCellBorderColor;

	CStdPtrArray m_arrHeaderText;
};

}
