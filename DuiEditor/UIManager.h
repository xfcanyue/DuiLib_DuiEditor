#pragma once
#include "UIBuilder.h"
#include "UIWindowDesignView.h"
#include "UIView.h"
#include "DuiEditorDoc.h"
#include "DuiEditorViewDesign.h"
#include "DuiEditorViewCode.h"
#include "UITrackerMuliti.h"
#include "DockControlTreeCtrl.h"
#include "UIPropertyGridCtrl.h"

#define FORM_DEFAULT_SIZEX	600
#define FORM_DEFAULT_SIZEY	450

#define SPLIT_DESIGN		0
#define SPLIT_CODE			1
#define SPLIT_UPDOWN		2
#define SPLIT_LEFTRIGHT		3
class CUIManager
{
public:
	CUIManager(void);
	virtual ~CUIManager(void);

	BOOL IsUiWindow(CDuiXmlNode node);
	CDuiXmlNode FindContainer(CDuiXmlNode node); //获取控件对应的容器

	BOOL SelectItem(CDuiXmlNode node);
	BOOL SelectItem(CControlUI *pControl);

	void EnsureVisible(CDuiXmlNode node);
	void EnsureVisible(CControlUI *pControl);

	CDuiRect GetRectFromXml(CDuiXmlNode node);

	BOOL UpdateControlPos(CDuiXmlNode node, CRect rect, BOOL bUpdateWithHeight=TRUE);
	BOOL UpdateControlWidth(CDuiXmlNode node, int width);
	BOOL UpdateControlHeight(CDuiXmlNode node, int height);
	BOOL UpdateControlUI(CDuiXmlNode node);
	BOOL UpdateControlUI(CDuiXmlNode node, CDuiXmlAttribute attr);

	BOOL DeleteControl(CDuiXmlNode node);
	BOOL IsNeedDeleteLangText(CDuiXmlNode node);
	void DeleteLangText(CDuiXmlNode node);

	void SetScrollSize();
	void SetZoom(int zoom);

	void SetSplitterMode(int nMode);
	int  GetSplitterMode() const;

	void SetUIFormWindowSize(int cx, int cy);

	BOOL UpdateControlUI(CControlUI *pControl);

private:
	int m_nSplitterMode;

//////////////////////////////////////////////////////////////////////////

public: //统一管理各种指针
	CDuiEditorDoc *GetDocument() { return m_pDoc; }
	CDuiEditorViewDesign *GetDesignView() { return m_pDesignView; }
	CDuiEditorViewCode *GetCodeView() { return m_pCodeView; }
	CPaintManagerUI *GetManager() { return m_pManager; }
	CUIWindow *GetUiWindow() { return m_pUiWindow; }
	CUIFormView *GetUiFrom()	{ return (CUIFormView *)GetManager()->GetRoot(); }
	CUITrackerMuliti *GetUiTracker() { return m_pUiTracker; }
	CDockControlTreeCtrl *GetTreeView() { return m_pTreeView; }
	CUIPropertyGridCtrl *GetPropList() { return m_pPropList; }

public:
	void _setDocument(CDuiEditorDoc *pDoc) { m_pDoc = pDoc; }
	void _setDesignView(CDuiEditorViewDesign *pView) { m_pDesignView = pView; }
	void _setDesignCode(CDuiEditorViewCode *pView) { m_pCodeView = pView; }
	void _setManager(CPaintManagerUI *paintManager) { m_pManager = paintManager; }
	void _setUIWindow(CUIWindow *pUIWindow) { m_pUiWindow = pUIWindow; }
	void _setUITrackerMuliti(CUITrackerMuliti *pTrack) { m_pUiTracker = pTrack; }
	void _setControllTree(CDockControlTreeCtrl *pTree) { m_pTreeView = pTree; }
	void _setPorpList(CUIPropertyGridCtrl *pPropList) { m_pPropList = pPropList; }

private:
	CDuiEditorDoc *m_pDoc;
	CDuiEditorViewDesign *m_pDesignView;
	CDuiEditorViewCode *m_pCodeView;
	CPaintManagerUI *m_pManager;
	CUIWindow *m_pUiWindow;
	CUITrackerMuliti *m_pUiTracker;
	CDockControlTreeCtrl *m_pTreeView;
	CUIPropertyGridCtrl *m_pPropList;
};

