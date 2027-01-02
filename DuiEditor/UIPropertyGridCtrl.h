#pragma once


class CUIPropertyGridStringProperty : public CMFCPropertyGridProperty
{
	DECLARE_DYNAMIC(CUIPropertyGridStringProperty)

public:
	CUIPropertyGridStringProperty(const CString& strName, const CString &strValue, LPCTSTR lpszDescr = NULL, DWORD_PTR dwData = 0);

public:
	virtual void OnClickButton(CPoint point);
};

class CUIPropertyGridColorProperty : public CMFCPropertyGridColorProperty
{
public:
	CUIPropertyGridColorProperty(const CString& strName,const COLORREF& color,CPalette* pPalette=NULL,LPCTSTR lpszDescr=NULL,DWORD_PTR dwData=0);

public:
	virtual void OnDrawValue(CDC* pDC, CRect rect);
	virtual BOOL OnUpdateValue();
	void SetUIColor(LPCTSTR szColor);
	void SetUIColorOriginal(LPCTSTR szColor);
	CString GetUIColor();

protected:
	UINT m_uiTransparent;
};

class CUIPropertyGridImageProperty : public CMFCPropertyGridProperty
{
	DECLARE_DYNAMIC(CUIPropertyGridImageProperty)

public:
	CUIPropertyGridImageProperty(const CString& strName, const CString &strValue, LPCTSTR lpszDescr = NULL, DWORD_PTR dwData = 0);

public:
	virtual void OnClickButton(CPoint point);
};

class CUIPropertyGridAttributeListProperty : public CMFCPropertyGridProperty
{
	DECLARE_DYNAMIC(CUIPropertyGridAttributeListProperty)

public:
	CUIPropertyGridAttributeListProperty(const CString& strName, const CString &strValue, LPCTSTR lpszDescr = NULL, DWORD_PTR dwData = 0);

	CString m_strClassName;
public:
	virtual void OnClickButton(CPoint point);
};

class CUIPropertyGridFontProperty : public CMFCPropertyGridFontProperty
{
	DECLARE_DYNAMIC(CUIPropertyGridFontProperty)

public:
	CUIPropertyGridFontProperty(const CString& strName, LOGFONT& lf, DWORD dwFontDialogFlags = CF_EFFECTS | CF_SCREENFONTS, 
		LPCTSTR lpszDescr = NULL, DWORD_PTR dwData = 0, COLORREF color = (COLORREF)-1);
public:
	virtual void OnClickButton(CPoint point);
	virtual CString FormatProperty();

	void SetFontName(LPCTSTR lfFaceName);
	LPCTSTR GetFontName();

	void SetFontSize(int size);
	int GetFontSize();

	void SetBold(BOOL bTrue);
	BOOL GetBold();

	void SetUnderline(BOOL bTrue);
	BOOL GetUnderline();

	void SetItalic(BOOL bTrue);
	BOOL GetItalic();

	BOOL m_bOpenDialog;
};

class CDockPropertyWnd;
// CUIPropertyGridCtrl
class CUIPropertyGridCtrl : public CMFCPropertyGridCtrl
{
	DECLARE_DYNAMIC(CUIPropertyGridCtrl)

	friend class CDockPropertyWnd;
public:
	CUIPropertyGridCtrl();
	virtual ~CUIPropertyGridCtrl();

	void SetPropListFont();

	CString m_strFilter;
	void InitProp(CDuiXmlNode TreeNode);

	void InsertDuiLibProperty(CDuiXmlNode TreeNode, CDuiXmlNode node, CMFCPropertyGridProperty* pGroupParent);
	void OnOpenFontDialog(CUIPropertyGridFontProperty *pfntProp);

	virtual void OnPropertyChanged(CMFCPropertyGridProperty* pProp) const;
	void OnPropertyFontChangedFromFontDialog(CUIPropertyGridFontProperty* pProp) const;

	BOOL IsRepeatName(CDuiXmlNode nodeDoc, LPCTSTR lpszName) const;
	BOOL IsRepeatResourceID(CDuiXmlNode nodeDoc, int resID) const;
	//获取相关属性的那个格子
	CMFCPropertyGridProperty *GetAttributeCell(LPCTSTR attrName);

	CDuiXmlNode GetXmlNode() const { return m_TreeNode; }
	CDuiXmlNode m_TreeNode;

	void SetModifyPropertyFlag(CMFCPropertyGridProperty *pProp);
	BOOL IsSetModifyPropertyFlag() { return m_bSetModifyPropertyFlag; }
protected:
	CDockPropertyWnd *m_pPropertyWnd;
	CFont m_fntPropList;
public:
	CDuiEditorViewDesign *GetView() const;
	CUIManager *GetUIManager() const { return m_pUIManager; }
	void SetUIManager(CUIManager *pManager) { m_pUIManager = pManager; }
private:
	CUIManager *m_pUIManager;
	BOOL m_bSetModifyPropertyFlag;
protected:
	void _initProp(CDuiXmlNode nodeProperty);
	BOOL _isRepeatProperty(LPCTSTR propName);
private:
	CMFCPropertyGridProperty *m_pPropFocused;
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnContextMenu(CWnd* /*pWnd*/, CPoint /*point*/);
	afx_msg void OnGridpropertyCopyValue();
	afx_msg void OnUpdateGridpropertyCopyValue(CCmdUI *pCmdUI);
	afx_msg void OnGridpropertyCopyValueEx();
	afx_msg void OnUpdateGridpropertyCopyValueEx(CCmdUI *pCmdUI);
	afx_msg void OnGridpropertySetDefaultValue();
	afx_msg void OnUpdateGridpropertySetDefaultValue(CCmdUI *pCmdUI);
};


