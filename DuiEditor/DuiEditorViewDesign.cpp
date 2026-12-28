
// DuiEditorView.cpp : CDuiEditorView ���ʵ��
//

#include "stdafx.h"
// SHARED_HANDLERS ������ʵ��Ԥ��������ͼ������ɸѡ�������
// ATL ��Ŀ�н��ж��壬�����������Ŀ�����ĵ����롣
#ifndef SHARED_HANDLERS
#include "DuiEditor.h"
#endif

#include "MainFrm.h"
#include "DuiEditorDoc.h"
#include "DuiEditorViewDesign.h"
#include "UITrackerMuliti.h"

#include "DockControlTreeWnd.h"

#include "UIManager.h"

#include "DlgTemplateSave.h"
#include "UIDlgLangTextEdit.h"
#include "DlgCreateStyleString.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CDuiEditorView

IMPLEMENT_DYNCREATE(CDuiEditorViewDesign, CScrollView)

BEGIN_MESSAGE_MAP(CDuiEditorViewDesign, CScrollView)
	// ��׼��ӡ����
	ON_WM_CONTEXTMENU()
	ON_WM_ERASEBKGND()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDOWN()
	ON_COMMAND(ID_EDIT_CUT, &CDuiEditorViewDesign::OnEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, &CDuiEditorViewDesign::OnUpdateEditCut)
	ON_COMMAND(ID_EDIT_COPY, &CDuiEditorViewDesign::OnEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, &CDuiEditorViewDesign::OnUpdateEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, &CDuiEditorViewDesign::OnEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, &CDuiEditorViewDesign::OnUpdateEditPaste)
	ON_COMMAND(ID_EDIT_CLEAR, &CDuiEditorViewDesign::OnEditClear)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CLEAR, &CDuiEditorViewDesign::OnUpdateEditClear)

	ON_COMMAND(ID_EDIT_COPY_NAME, &CDuiEditorViewDesign::OnEditCopyName)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY_NAME, &CDuiEditorViewDesign::OnUpdateEditCopyName)
	ON_COMMAND(ID_EDIT_COPY_NAME_EX, &CDuiEditorViewDesign::OnEditCopyNameEx)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY_NAME_EX, &CDuiEditorViewDesign::OnUpdateEditCopyNameEx)

	ON_COMMAND(ID_EDIT_GENERATE_FINDCONTROL, &CDuiEditorViewDesign::OnEditGenerateCode_FindControl)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_FINDCONTROL, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_FindControl)
	ON_COMMAND(ID_EDIT_GENERATE_MEMBERS, &CDuiEditorViewDesign::OnEditGenerateCode_Members)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_MEMBERS, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_Members)
	ON_COMMAND(ID_EDIT_GENERATE_BINDCONTROL, &CDuiEditorViewDesign::OnEditGenerateCode_BindControl)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_BINDCONTROL, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_BindControl)
	ON_COMMAND(ID_EDIT_GENERATE_BINDSUBCONTROL, &CDuiEditorViewDesign::OnEditGenerateCode_BindSubControl)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_BINDSUBCONTROL, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_BindSubControl)
	ON_COMMAND(ID_EDIT_GENERATE_DECLARE_COMMAND, &CDuiEditorViewDesign::OnEditGenerateCode_DeclareCommand)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_DECLARE_COMMAND, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_DeclareCommand)
	ON_COMMAND(ID_EDIT_GENERATE_UICOMMAND, &CDuiEditorViewDesign::OnEditGenerateCode_UiCommand)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_UICOMMAND, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_UiCommand)

	ON_COMMAND(ID_EDIT_GENERATE_DDXTEXT, &CDuiEditorViewDesign::OnEditGenerateCode_ddxText)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_DDXTEXT, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_ddxText)
	ON_COMMAND(ID_EDIT_GENERATE_DDXCHECKBOX, &CDuiEditorViewDesign::OnEditGenerateCode_ddxCheckBox)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_DDXCHECKBOX, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_ddxCheckBox)
	ON_COMMAND(ID_EDIT_GENERATE_DDXCOMBO, &CDuiEditorViewDesign::OnEditGenerateCode_ddxCombo)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_DDXCOMBO, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_ddxCombo)
	ON_COMMAND(ID_EDIT_GENERATE_DDXCOMBOITEMDATA, &CDuiEditorViewDesign::OnEditGenerateCode_ddxComboItemData)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_DDXCOMBOITEMDATA, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_ddxComboItemData)

	ON_COMMAND(ID_EDIT_GENERATE_ISCONTROL, &CDuiEditorViewDesign::OnEditGenerateCode_IsControl)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_ISCONTROL, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_IsControl)
	ON_COMMAND(ID_EDIT_GENERATE_ISMENUCOMMAND, &CDuiEditorViewDesign::OnEditGenerateCode_IsMenuCommand)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_ISMENUCOMMAND, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_IsMenuCommand)

	ON_COMMAND(ID_EDIT_GENERATE_SAVE_CONTROL, &CDuiEditorViewDesign::OnEditGenerateCode_SaveControl)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_SAVE_CONTROL, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_SaveControl)
	ON_COMMAND(ID_EDIT_GENERATE_LOAD_CONTROL, &CDuiEditorViewDesign::OnEditGenerateCode_LoadControl)
	ON_UPDATE_COMMAND_UI(ID_EDIT_GENERATE_LOAD_CONTROL, &CDuiEditorViewDesign::OnUpdateEditGenerateCode_LoadControl)

	ON_COMMAND(ID_EDIT_CREATE_STYLE_STRING, &CDuiEditorViewDesign::OnEditCreateStyleString)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CREATE_STYLE_STRING, &CDuiEditorViewDesign::OnUpdateEditCreateStyleString)


	ON_COMMAND_RANGE(ID_TABLAYOUT_SETSEL_00, ID_TABLAYOUT_SETSEL_19, &CDuiEditorViewDesign::OnCommandTabLayoutSetSel)
	ON_COMMAND(ID_FORMAT_ALIGN_LEFT, &CDuiEditorViewDesign::OnFormatAlignLeft)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_ALIGN_LEFT, &CDuiEditorViewDesign::OnUpdateFormatAlignLeft)
	ON_COMMAND(ID_FORMAT_ALIGN_RIGHT, &CDuiEditorViewDesign::OnFormatAlignRight)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_ALIGN_RIGHT, &CDuiEditorViewDesign::OnUpdateFormatAlignRight)
	ON_COMMAND(ID_FORMAT_ALIGN_TOP, &CDuiEditorViewDesign::OnFormatAlignTop)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_ALIGN_TOP, &CDuiEditorViewDesign::OnUpdateFormatAlignTop)
	ON_COMMAND(ID_FORMAT_ALIGN_BOTTOM, &CDuiEditorViewDesign::OnFormatAlignBottom)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_ALIGN_BOTTOM, &CDuiEditorViewDesign::OnUpdateFormatAlignBottom)
	ON_COMMAND(ID_FORMAT_ALIGN_VERT, &CDuiEditorViewDesign::OnFormatAlignSameSpaceVert)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_ALIGN_VERT, &CDuiEditorViewDesign::OnUpdateFormatAlignSameSpaceVert)
	ON_COMMAND(ID_FORMAT_ALIGN_HORI, &CDuiEditorViewDesign::OnFormatAlignSameSpaceHori)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_ALIGN_HORI, &CDuiEditorViewDesign::OnUpdateFormatAlignSameSpaceHori)
	ON_COMMAND(ID_FORMAT_ALIGN_CENTER_VERT, &CDuiEditorViewDesign::OnFormatAlignCenterVert)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_ALIGN_CENTER_VERT, &CDuiEditorViewDesign::OnUpdateFormatAlignCenterVert)
	ON_COMMAND(ID_FORMAT_ALIGN_CENTER_HORI, &CDuiEditorViewDesign::OnFormatAlignCenterHori)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_ALIGN_CENTER_HORI, &CDuiEditorViewDesign::OnUpdateFormatAlignCenterHori)
	ON_COMMAND(ID_FORMAT_SAME_WIDTH, &CDuiEditorViewDesign::OnFormatSameWidth)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_SAME_WIDTH, &CDuiEditorViewDesign::OnUpdateFormatSameWidth)
	ON_COMMAND(ID_FORMAT_SAME_HEIGHT, &CDuiEditorViewDesign::OnFormatSameHeight)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_SAME_HEIGHT, &CDuiEditorViewDesign::OnUpdateFormatSameHeight)
	ON_COMMAND(ID_FORMAT_SAME_SIZE, &CDuiEditorViewDesign::OnFormatSameSize)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_SAME_SIZE, &CDuiEditorViewDesign::OnUpdateFormatSameSize)
	ON_COMMAND(ID_EDIT_ZOOM_IN, &CDuiEditorViewDesign::OnEditZoomIn)
	ON_UPDATE_COMMAND_UI(ID_EDIT_ZOOM_IN, &CDuiEditorViewDesign::OnUpdateEditZoomIn)
	ON_COMMAND(ID_EDIT_ZOOM_OUT, &CDuiEditorViewDesign::OnEditZoomOut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_ZOOM_OUT, &CDuiEditorViewDesign::OnUpdateEditZoomOut)
	ON_COMMAND(ID_EDIT_ZOOM_FULL, &CDuiEditorViewDesign::OnEditZoomFull)
	ON_UPDATE_COMMAND_UI(ID_EDIT_ZOOM_FULL, &CDuiEditorViewDesign::OnUpdateEditZoomFull)
	ON_WM_SIZE()
	ON_COMMAND(ID_FORMAT_INSERT_NORMAL_CONTROL, &CDuiEditorViewDesign::OnFormatInsertNormalControl)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_INSERT_NORMAL_CONTROL, &CDuiEditorViewDesign::OnUpdateFormatInsertNormalControl)
	ON_COMMAND(ID_FORMAT_INSERT_FLOAT_CONTROL, &CDuiEditorViewDesign::OnFormatInsertFloatControl)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_INSERT_FLOAT_CONTROL, &CDuiEditorViewDesign::OnUpdateFormatInsertFloatControl)
	ON_COMMAND(ID_FORMAT_SHOW_RULERBAR, &CDuiEditorViewDesign::OnFormatShowRulerbar)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_SHOW_RULERBAR, &CDuiEditorViewDesign::OnUpdateFormatShowRulerbar)
	ON_COMMAND(ID_FORMAT_SHOW_GRID, &CDuiEditorViewDesign::OnFormatShowGrid)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_SHOW_GRID, &CDuiEditorViewDesign::OnUpdateFormatShowGrid)
	ON_COMMAND(ID_FORMAT_SHOW_MOUSE, &CDuiEditorViewDesign::OnFormatShowMouse)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_SHOW_MOUSE, &CDuiEditorViewDesign::OnUpdateFormatShowMouse)
	ON_COMMAND(ID_FORMAT_SHOW_UI_PREVIEW, &CDuiEditorViewDesign::OnFormatShowUiPreview)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_SHOW_UI_PREVIEW, &CDuiEditorViewDesign::OnUpdateFormatShowUiPreview)
	//ON_COMMAND_RANGE(ID_EDIT_DPI, ID_EDIT_DPI_200, OnSetDPI)
	//ON_UPDATE_COMMAND_UI_RANGE(ID_EDIT_DPI, ID_EDIT_DPI_200, OnUpdateSetDPI)

	ON_COMMAND(ID_EDIT_DPI_100, &CDuiEditorViewDesign::OnSetDPI_100)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DPI_100, &CDuiEditorViewDesign::OnUpdateSetDPI_100)
	ON_COMMAND(ID_EDIT_DPI_125, &CDuiEditorViewDesign::OnSetDPI_125)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DPI_125, &CDuiEditorViewDesign::OnUpdateSetDPI_125)
	ON_COMMAND(ID_EDIT_DPI_150, &CDuiEditorViewDesign::OnSetDPI_150)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DPI_150, &CDuiEditorViewDesign::OnUpdateSetDPI_150)
	ON_COMMAND(ID_EDIT_DPI_175, &CDuiEditorViewDesign::OnSetDPI_175)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DPI_175, &CDuiEditorViewDesign::OnUpdateSetDPI_175)
	ON_COMMAND(ID_EDIT_DPI_200, &CDuiEditorViewDesign::OnSetDPI_200)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DPI_200, &CDuiEditorViewDesign::OnUpdateSetDPI_200)
	ON_COMMAND(ID_EDIT_DPI_225, &CDuiEditorViewDesign::OnSetDPI_225)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DPI_225, &CDuiEditorViewDesign::OnUpdateSetDPI_225)
	ON_COMMAND(ID_EDIT_DPI_250, &CDuiEditorViewDesign::OnSetDPI_250)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DPI_250, &CDuiEditorViewDesign::OnUpdateSetDPI_250)
	ON_COMMAND(ID_EDIT_DPI_300, &CDuiEditorViewDesign::OnSetDPI_300)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DPI_300, &CDuiEditorViewDesign::OnUpdateSetDPI_300)
	ON_COMMAND(ID_EDIT_DPI_CUSTOM, &CDuiEditorViewDesign::OnSetDPI_Custom)
	ON_UPDATE_COMMAND_UI(ID_EDIT_DPI_CUSTOM, &CDuiEditorViewDesign::OnUpdateSetDPI_Custom)

	ON_COMMAND(ID_FILE_SAVE_TEMPLATE, &CDuiEditorViewDesign::OnFileSaveTemplate)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_TEMPLATE, &CDuiEditorViewDesign::OnUpdateFileSaveTemplate)
	ON_WM_CREATE()
	ON_WM_MOUSEMOVE()
	ON_WM_SETFOCUS()
	ON_COMMAND(ID_EDIT_CREATE_RESOURCE_ID, &CDuiEditorViewDesign::OnEditCreateResourceId)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CREATE_RESOURCE_ID, &CDuiEditorViewDesign::OnUpdateEditCreateResourceId)

	ON_COMMAND(ID_EDIT_CLEAR_RESOURCE_ID, &CDuiEditorViewDesign::OnEditClearResourceId)

	ON_COMMAND(ID_EDIT_CREATE_RESOURCEID_AUTO, &CDuiEditorViewDesign::OnEditCreateResourceidAuto)
	ON_COMMAND(ID_EDIT_LANG_TEXT, &CDuiEditorViewDesign::OnEditLangText)
	ON_UPDATE_COMMAND_UI(ID_EDIT_LANG_TEXT, &CDuiEditorViewDesign::OnUpdateEditLangText)

	ON_UPDATE_COMMAND_UI(ID_EDIT_SET_STYLE_PROPERTY, &CDuiEditorViewDesign::OnUpdateStyleList)
	ON_COMMAND_EX_RANGE(ID_STYLE_LIST1, ID_STYLE_LIST32, &CDuiEditorViewDesign::OnStyleListRange)
	ON_UPDATE_COMMAND_UI_RANGE(ID_STYLE_LIST1, ID_STYLE_LIST32, &CDuiEditorViewDesign::OnUpdateStyleListRange)

	ON_UPDATE_COMMAND_UI(ID_EDIT_SET_THEME_PROPERTY, &CDuiEditorViewDesign::OnUpdateThemeList)
	ON_COMMAND_EX_RANGE(ID_THEME_LIST1, ID_THEME_LIST64, &CDuiEditorViewDesign::OnThemeListRange)
	ON_UPDATE_COMMAND_UI_RANGE(ID_THEME_LIST1, ID_THEME_LIST64, &CDuiEditorViewDesign::OnUpdateThemeListRange)

	ON_UPDATE_COMMAND_UI(ID_EDIT_SET_FONT_PROPERTY, &CDuiEditorViewDesign::OnUpdateFontList)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SET_HOTFONT_PROPERTY, &CDuiEditorViewDesign::OnUpdateHotFontList)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SET_PUSHEDFONT_PROPERTY, &CDuiEditorViewDesign::OnUpdatePushedFontList)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SET_FOCUSEDFONT_PROPERTY, &CDuiEditorViewDesign::OnUpdateFocusedFontList)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SET_SELECTEDFONT_PROPERTY, &CDuiEditorViewDesign::OnUpdateSelectedFontList)
	ON_UPDATE_COMMAND_UI(ID_EDIT_SET_ITEMFONT_PROPERTY, &CDuiEditorViewDesign::OnUpdateItemFontList)
	ON_COMMAND_EX_RANGE(ID_FONT_LIST1, ID_FONT_LIST192, &CDuiEditorViewDesign::OnFontListRange)
	ON_UPDATE_COMMAND_UI_RANGE(ID_FONT_LIST1, ID_FONT_LIST192, &CDuiEditorViewDesign::OnUpdateFontListRange)
	ON_COMMAND(ID_FORMAT_MOVE_UP, &CDuiEditorViewDesign::OnFormatMoveUp)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_MOVE_UP, &CDuiEditorViewDesign::OnUpdateFormatMoveUp)
	ON_COMMAND(ID_FORMAT_MOVE_DOWN, &CDuiEditorViewDesign::OnFormatMoveDown)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_MOVE_DOWN, &CDuiEditorViewDesign::OnUpdateFormatMoveDown)
	ON_COMMAND(ID_FORMAT_MOVE_LEFT, &CDuiEditorViewDesign::OnFormatMoveLeft)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_MOVE_LEFT, &CDuiEditorViewDesign::OnUpdateFormatMoveLeft)
	ON_COMMAND(ID_FORMAT_MOVE_RIGHT, &CDuiEditorViewDesign::OnFormatMoveRight)
	ON_UPDATE_COMMAND_UI(ID_FORMAT_MOVE_RIGHT, &CDuiEditorViewDesign::OnUpdateFormatMoveRight)
	END_MESSAGE_MAP()

// CDuiEditorView ����/����

CDuiEditorViewDesign::CDuiEditorViewDesign()
{
	m_pUIManager = NULL;
	m_zoom = 100;

	m_nFormatInsert = 0;
	m_bShowUiPreview = FALSE;		//�Ƿ��ڱ༭������ʾUIЧ��
	m_bViewRuleBar	= TRUE;			//�Ƿ���ʾ���
	m_bViewGrid		= FALSE;		//�Ƿ���ʾ����
	m_bViewMouse	= FALSE;		//�Ƿ���ʾ�����

	ZeroMemory( &m_piProcInfo, sizeof(PROCESS_INFORMATION) );
	ZeroMemory( &m_siStartInfo, sizeof(STARTUPINFO) );
	_nMaxResourceID = 0;
}

CDuiEditorViewDesign::~CDuiEditorViewDesign()
{
}

// CDuiEditorView ����

void CDuiEditorViewDesign::OnDraw(CDC* pDrawDC)
{
}


int CDuiEditorViewDesign::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CScrollView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  �ڴ������ר�õĴ�������
	SetUIManager(GetDocument()->GetUIManager());
	GetUIManager()->_setDesignView(this);

	CUIWindow *pUiWindow = new CUIWindowDesignView;
	pUiWindow->SetUIManager(GetUIManager());
	pUiWindow->CreateUiWindow(this->m_hWnd, _T("ViewDesign"), UI_WNDSTYLE_CHILD, 0);

	CRect rc;
	pUiWindow->GetWindowRect(rc);
	if(m_bViewRuleBar)
		pUiWindow->MoveWindow(RULEBAR_SIZE_X, RULEBAR_SIZE_Y, rc.Width(), rc.Height(), TRUE);
	else
		pUiWindow->MoveWindow(0, 0, rc.Width(), rc.Height(), TRUE);

	GetUIManager()->_setUIWindow(pUiWindow);
	GetUIManager()->_setManager(pUiWindow->GetManager());

	GetUIManager()->SetScrollSize();

	if(!g_cfg.bDesignerShowShadow)
	{
		GetUIManager()->GetManager()->GetShadow()->DisableShadow(true);
	}
	return 0;
}

void CDuiEditorViewDesign::OnInitialUpdate()
{
	CScrollView::OnInitialUpdate();

	CSize sizeTotal;
	// TODO: �������ͼ�ĺϼƴ�С
	sizeTotal.cx = sizeTotal.cy = 100;
	SetScrollSizes(MM_TEXT, sizeTotal);	
	
	InitView();
}

void CDuiEditorViewDesign::InitView()
{	
	if(GetUIManager()->GetUiTracker())
		GetUIManager()->GetUiTracker()->RemoveAll();
	GetUIManager()->GetUiFrom()->RemoveAll();

	CDuiEditorDoc *pDoc = GetUIManager()->GetDocument();
	//GetUIManager()->GetManager()->SetResourcePath(pDoc->GetSkinPath());

	CUIBuilder builder;
	CControlUI* pRoot = builder.Create(pDoc->m_doc, NULL, GetUIManager()->GetManager());
	if (pRoot==NULL)
	{
		//::MessageBox(m_hWnd, _T("Loading resource files error."), _T("Duilib"), MB_OK|MB_ICONERROR);
		//return 0;
	}

	xml_node nodeWindow = pDoc->m_doc.child(XTEXT("Window"));
	GetUIManager()->GetUiFrom()->SetTag((UINT_PTR)nodeWindow.internal_object());
	nodeWindow.set_tag((UINT_PTR)GetUIManager()->GetUiFrom());
	GetUIManager()->GetUiFrom()->Add(pRoot);

	CSize sz = GetUIManager()->GetManager()->GetInitSize();
	GetUIManager()->GetUiFrom()->SetInitSize(sz.cx, sz.cy);
	GetUIManager()->SetScrollSize();

	GetUIManager()->GetTreeView()->InitTreeContent();

	//���ö�ʱ����ˢ��һ��duilib���ڣ���Ȼduilib��������
	//SetTimer(1, 100, NULL);

	int dpi = GetUIManager()->GetManager()->GetDPIObj()->GetMainMonitorDPI();
	GetUIManager()->SetZoom(dpi);
}

void CDuiEditorViewDesign::OnDestroy()
{
	CScrollView::OnDestroy();

	if(GetUIManager()->GetUiWindow())
	{
		GetUIManager()->GetUiWindow()->DestroyUiWindow();
		delete GetUIManager()->GetUiWindow();
		GetUIManager()->_setUIWindow(NULL);
		GetUIManager()->_setManager(NULL);
	}
}

void CDuiEditorViewDesign::OnContextMenu(CWnd* /* pWnd */, CPoint point)
{
//	InsertMsg(_T("CDuiEditorViewDesign::OnContextMenu"));
	if(!g_pToolBox->IsDefaultPoint())
	{
		CUIWindowDesignView *pUIWindow = (CUIWindowDesignView *)GetUIManager()->GetUiWindow();
		if(!pUIWindow->m_rcHot.IsRectEmpty())
		{
			pUIWindow->m_rcHot.SetRectEmpty();
			pUIWindow->InvalidateEx();
		}
		g_pToolBox->SetDefaultPoint();
		::SetCursor(::LoadCursor(NULL, IDC_ARROW));
		return;
	}

	CPaintManagerUI *ppm = GetUIManager()->GetManager();
	xml_node root = GetUIManager()->GetDocument()->m_doc.child(XTEXT("Window"));
	if(!root) return;
	
	_nMaxResourceID = 0;
	GetMaxResourceID(root, _nMaxResourceID);

	CMenu popmenu;
	popmenu.LoadMenu(IDR_POPUP_EDIT);
	theApp.GetContextMenuManager()->ShowPopupMenu(popmenu.GetSubMenu(0)->m_hMenu, point.x, point.y, this, FALSE);
	return;
}

#ifdef _DEBUG
CDuiEditorDoc* CDuiEditorViewDesign::GetDocument() const // �ǵ��԰汾��������
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CDuiEditorDoc)));
	return (CDuiEditorDoc*)m_pDocument;
}
#endif //_DEBUG


// CDuiEditorView ��Ϣ�������
BOOL CDuiEditorViewDesign::OnEraseBkgnd(CDC* pDC)
{
	//ˢ�±�ߺͿհ�����
	CRect rectClient;
	GetClientRect(rectClient);
	CPoint point=GetScrollPosition();
	rectClient.OffsetRect(point);

	CRect rcUiWnd;
	if(GetUIManager()->GetUiWindow())
		GetUIManager()->GetUiWindow()->GetWindowRect(rcUiWnd);
	if(rectClient.Width() - rcUiWnd.Width() > 0) //ˢ��UI�����ұߵĿհ�����
	{
		CRect rc;
		if(m_bViewRuleBar)
			rc.SetRect(RULEBAR_SIZE_X+rcUiWnd.Width(), 0, rectClient.Width(), rectClient.Height());
		else
			rc.SetRect(rcUiWnd.Width(), 0, rectClient.Width(), rectClient.Height());


		pDC->FillSolidRect(rc, g_cfg.crDesignerBkColor);
	}

	if(rectClient.Height() - rcUiWnd.Height())	//ˢ��UI�����±ߵĿհ�����
	{
		CRect rc;
		if(m_bViewRuleBar)
			rc.SetRect(0, RULEBAR_SIZE_Y+rcUiWnd.Height(), rectClient.Width(), rectClient.Height());
		else
			rc.SetRect(0, rcUiWnd.Height(), rectClient.Width(), rectClient.Height());

		pDC->FillSolidRect(rc, g_cfg.crDesignerBkColor);
	}

	if(m_bViewRuleBar)
	{
		CRect rc1(0,0, rectClient.Width(), RULEBAR_SIZE_Y);
		pDC->FillSolidRect(rc1,g_cfg.crDesignerBkColor);

		CRect rc2(0,0, RULEBAR_SIZE_Y, rectClient.Height());
		pDC->FillSolidRect(rc2,g_cfg.crDesignerBkColor);

		int space = GetUIManager()->GetManager()->GetDPIObj()->ScaleInt(10);
		DUITRACE(_T("space=%d"), space);
		for (int i=0; i<=200; i++)
		{
			pDC->MoveTo(RULEBAR_SIZE_X + i*space, 0);
			if(i*10%100 == 0)
				pDC->LineTo(RULEBAR_SIZE_X + i*space, 15);
			else
				pDC->LineTo(RULEBAR_SIZE_X + i*space, 5);

			pDC->MoveTo(0, RULEBAR_SIZE_Y + i*space);
			if(i*10%100 == 0)
				pDC->LineTo(15, RULEBAR_SIZE_Y + i*space);
			else
				pDC->LineTo(5, RULEBAR_SIZE_Y + i*space);
		}
	}

	return TRUE;
	return CScrollView::OnEraseBkgnd(pDC);
}

void CDuiEditorViewDesign::ShowShadowUI(CDuiEditorViewDesign *pView, BOOL bShow)
{
// 	CString temp;
// 	temp.Format(_T("%s, show=%s"), pView->GetDocument()->GetSkinFileName(), bShow?_T("��"):_T("��"));
// 	InsertMsg(temp);

// 	if(pView->m_Manager.m_pUiWindow && m_Manager.m_pUiWindow->GetSafeHwnd())
// 	{
// 		CShadowUI *pShadowUI = pView->m_Manager.GetManager()->GetShadow();
// 		if(bShow)
// 		{
// 			if(pShadowUI->IsShowShadow() && pShadowUI->IsDisableShadow() )
// 			{
// 				pShadowUI->DisableShadow(false);
// 			}
// 		}
// 		else
// 		{
// 			if(pShadowUI->IsShowShadow() && !pShadowUI->IsDisableShadow() )
// 			{
// 				pShadowUI->DisableShadow(true);
// 			}
// 		}
// 	}
}

void CDuiEditorViewDesign::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	//if(bActivate) InsertMsg(_T("CDuiEditorViewDesign::OnActivateView"));
	/*
	CMainFrame *pMain = (CMainFrame *)AfxGetMainWnd();

	if(bActivate && pActivateView==this && pDeactiveView!=this)
	{
		pMain->m_wndControl.SetActiveTreeView(GetUIManager()->GetTreeView());
		pMain->m_wndProperty.SetActivePropList(GetUIManager()->GetPropList());
		pMain->ShowAllPane();

		//��Ҫ��Ϊ�˸���DuiLib�Ĵ�����Ӱ
		if(GetUIManager()->GetUiWindow() && GetUIManager()->GetUiWindow()->GetSafeHwnd())
		{
			::PostMessage(GetUIManager()->GetUiWindow()->GetSafeHwnd(), WM_SHOWWINDOW, bActivate, 0);
		}
	}
	*/
// 	CString temp;
// 	temp.Format(_T("%s, show=%s"), GetDocument()->GetSkinFileName(), bActivate?_T("��"):_T("��"));
// 	InsertMsg(temp);

// 	CDuiEditorViewDesign *pView = DYNAMIC_DOWNCAST(CDuiEditorViewDesign, pActivateView);
// 	if(!pView) return;
// 	ShowShadowUI(pView, bActivate);

	CScrollView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}

void CDuiEditorViewDesign::OnLButtonDown(UINT nFlags, CPoint pt)
{
	xml_node node((xml_node_struct *)GetUIManager()->GetUiFrom()->GetTag());

	GetUIManager()->GetPropList()->InitProp(node);
	GetUIManager()->SelectItem(node);
	GetUIManager()->GetTreeView()->SelectXmlNode(node);
	GetUIManager()->GetCodeView()->SelectXmlNode(node);

	//�л���߿ؼ���
	CMainFrame *pMain = (CMainFrame *)AfxGetMainWnd();
	if(!pMain->m_wndControl.IsPaneVisible())
	{
		pMain->m_wndControl.ShowPane(TRUE, TRUE, TRUE);
	}
}

void CDuiEditorViewDesign::OnEditCut()
{
	// TODO: �ڴ���������������
}

void CDuiEditorViewDesign::OnUpdateEditCut(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(FALSE);
}

void CDuiEditorViewDesign::OnEditCopy()
{
	// TODO: �ڴ���������������
}

void CDuiEditorViewDesign::OnUpdateEditCopy(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(FALSE);
}

void CDuiEditorViewDesign::OnEditPaste()
{
	// TODO: �ڴ���������������
}

void CDuiEditorViewDesign::OnUpdateEditPaste(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(FALSE);
}

void CDuiEditorViewDesign::OnEditClear()
{
	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	CUITrackerMuliti *pTracker = GetUIManager()->GetUiTracker();
	if(!pTracker) return;

	// Only delete top-most selected nodes. Deleting a container also
	// destroys its child controls, so deleting a selected descendant later
	// would touch a dangling control / xml node.
	CArray<xml_node, xml_node> arrDeleteNodes;
	for (int i=0; i<pTracker->m_arrTracker.GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = pTracker->m_arrTracker[i];
		if(!pTrackElem || !pTrackElem->m_node) continue;

		BOOL bHasSelectedParent = FALSE;
		for (xml_node parent=pTrackElem->m_node.parent(); parent; parent=parent.parent())
		{
			if(pTracker->IsSelected(parent))
			{
				bHasSelectedParent = TRUE;
				break;
			}
		}
		if(!bHasSelectedParent)
			arrDeleteNodes.Add(pTrackElem->m_node);
	}

	pTracker->RemoveAll();

	for (int i=0; i<arrDeleteNodes.GetSize(); i++)
	{
		xml_node node = arrDeleteNodes[i];
		if(node && node.parent())
			GetUIManager()->DeleteControl(node);
	}
	//GetDocument()->SetModifiedFlag(TRUE);
}

void CDuiEditorViewDesign::OnUpdateEditClear(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::CopyToClipboard(LPCTSTR strText)
{
	if(OpenClipboard())
	{
		EmptyClipboard();

		HGLOBAL clipbuffer = GlobalAlloc(GMEM_DDESHARE,   (_tcslen(strText)+1) * sizeof(TCHAR));
		TCHAR *buffer = (TCHAR *)GlobalLock(clipbuffer);
		_tcscpy(buffer, strText);
		GlobalUnlock(clipbuffer);
#ifdef _UNICODE
		SetClipboardData(CF_UNICODETEXT, clipbuffer);
#else
		SetClipboardData(CF_TEXT, clipbuffer);
#endif
		CloseClipboard();
	}
}

void CDuiEditorViewDesign::OnEditCopyName()
{
	for (int i=0; i<GetUIManager()->GetUiTracker()->m_arrTracker.GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		CString strText = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CopyToClipboard(strText);
		break;	//ֻ���Ƶ�һ��control
	}
}

void CDuiEditorViewDesign::OnUpdateEditCopyName(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditCopyNameEx()
{
	for (int i=0; i<GetUIManager()->GetUiTracker()->m_arrTracker.GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		CString strText = _T("_T(\"");
		strText += pTrackElem->m_node.attribute(XTEXT("name")).as_string();
		strText += _T("\")");

		CopyToClipboard(strText);
		break;	//ֻ���Ƶ�һ��control
	}
}

void CDuiEditorViewDesign::OnUpdateEditCopyNameEx(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_FindControl()
{
	//���������ĳ������
	//statc_cast<CControlUI *>(GetManager()->FindControl(_T("..."))

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];

		CString sClassName = _T("C");
		sClassName += XML2T(pTrackElem->m_node.name());
		sClassName += _T("UI");

		CString sVarName = _T("*p_");
		sVarName += XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString sControlName = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("%s %s = static_cast<%s *>(GetManager()->FindControl(_T(\"%s\")));"), sClassName, sVarName, sClassName, sControlName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_FindControl(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_Members()
{
	//���������ĳ������
	//ControlUI *m_xxxxxxx;

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];

		CString sClassName = _T("C");
		sClassName += XML2T(pTrackElem->m_node.name());
		sClassName += _T("UI");

		CString sVarName = _T("*m_");
		sVarName += XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString sControlName = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("%s %s;"), sClassName, sVarName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_Members(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_BindControl()
{
	//���������ĳ������
	//UI_BINDCONTROL(CComboExUI, m_pControl, _T("control_name"));

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];

		CString sClassName = _T("C");
		sClassName += XML2T(pTrackElem->m_node.name());
		sClassName += _T("UI");

		CString sControlName = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString sVarName = _T("m_");
		sVarName += XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("UI_BINDCONTROL(%s, %s, _T(\"%s\"));"), sClassName, sVarName, sControlName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_BindControl(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_BindSubControl()
{
	//���������ĳ������
	//UI_BINDSUBCONTROL(GetRoot(), CComboExUI, m_pControl, _T("control_name"));

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];

		CString sClassName = _T("C");
		sClassName += XML2T(pTrackElem->m_node.name());
		sClassName += _T("UI");

		CString sControlName = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString sVarName = _T("m_");
		sVarName += XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("UI_BINDSUBCONTROL(GetRoot(), %s, %s, _T(\"%s\"));"), sClassName, sVarName, sControlName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_BindSubControl(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_DeclareCommand()
{
	//���������ĳ������
	//����Ϣ�������
	//On...fun();

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];

		CString sControlName = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("void on_%s();"), sControlName, sControlName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_DeclareCommand(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_UiCommand()
{
	//���������ĳ������
	//����Ϣ�������
	//UI_COMMAND(_T("control_name"), On...fun);

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];

		CString sControlName = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("UI_COMMAND(_T(\"%s\"), on_%s);"), sControlName, sControlName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_UiCommand(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_ddxText()
{
	//���������ĳ������
	//ddxText(_T("..."), var);

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];

		CString sControlName = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("ddxText(_T(\"%s\"), m_);"), sControlName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_ddxText(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_ddxCheckBox()
{
	//���������ĳ������
	//ddxCheckBox(_T("..."), var);

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];

		CString sControlName = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("ddxCheckBox(_T(\"%s\"), m_);"), sControlName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_ddxCheckBox(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_ddxCombo()
{
	//���������ĳ������
	//ddxCombo(_T("..."), var);

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];

		CString sControlName = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("ddxCombo(_T(\"%s\"), m_);"), sControlName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_ddxCombo(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_ddxComboItemData()
{
	//���������ĳ������
	//ddxComboItemData(_T("..."), var);

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];

		CString sControlName = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("ddxComboItemData(_T(\"%s\"), m_);"), sControlName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_ddxComboItemData(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_IsControl()
{
	//���������ĳ������
	//IsControl(msg, _T("..."));

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		if(i > 0) strMuiltiText += _T("\r\n\r\n");

		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		CString sControlName = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("if(IsControl(msg, _T(\"%s\")))\r\n{\r\n\treturn;\r\n}"), sControlName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_IsControl(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_IsMenuCommand()
{
	//���������ĳ������
	//IsMenuCommand(cmd, _T("..."));

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		if(i > 0) strMuiltiText += _T("\r\n\r\n");

		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		CString sControlName = XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("if(IsMenuCommand(cmd, _T(\"%s\")))\r\n{\r\n\treturn true;\r\n}"), sControlName);
		strMuiltiText += strText;
	}	

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_IsMenuCommand(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_SaveControl()
{
	//���������ĳ������
	//UIGetApp()->Config.SaveControl(root, m_p...);

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];

		CString sVarName = _T("m_");
		sVarName += XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("UIGetApp()->Config.SaveControl(root, %s);"), sVarName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_SaveControl(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditGenerateCode_LoadControl()
{
	//���������ĳ������
	//UIGetApp()->Config.LoadControl(root, m_p...);

	CString strMuiltiText;

	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	for (int i=0; i<count; i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[i];

		CString sVarName = _T("m_");
		sVarName += XML2T(pTrackElem->m_node.attribute(XTEXT("name")).as_string());

		CString strText;
		strText.Format(_T("UIGetApp()->Config.LoadControl(root, %s);"), sVarName);
		strMuiltiText += _T("\r\n");
		strMuiltiText += strText;
	}

	CopyToClipboard(strMuiltiText);
}

void CDuiEditorViewDesign::OnUpdateEditGenerateCode_LoadControl(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize()>0);
}

void CDuiEditorViewDesign::OnEditCreateStyleString()
{
	int count = GetUIManager()->GetUiTracker()->m_arrTracker.GetSize();
	if(count != 1) return;

	CDlgCreateStyleString dlg;
	CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[0];
	dlg.m_node = pTrackElem->m_node;
	dlg.DoModal();
}

void CDuiEditorViewDesign::OnUpdateEditCreateStyleString(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize() == 1);
}

void CDuiEditorViewDesign::OnCommandTabLayoutSetSel(UINT nID)
{
	int nSel = nID - ID_TABLAYOUT_SETSEL_00;

	HTREEITEM hItem = GetUIManager()->GetTreeView()->GetSelectedItem();
	if(hItem)
	{
		xml_node node((xml_node_struct *)GetUIManager()->GetTreeView()->GetItemData(hItem));
		if(node)
		{
			CTabLayoutUI *pTab = (CTabLayoutUI *)node.get_tag();
			if(pTab->GetInterface(DUI_CTR_TABLAYOUT))
			{
				g_duiProp.AddAttribute(node,  _T("selectedid"), nSel,	GetUIManager());
				GetUIManager()->UpdateControlUI(node, node.attribute(XTEXT("selectedid")));
			}
		}
	}
}


void CDuiEditorViewDesign::OnFormatAlignLeft()
{
	CUITrackerMuliti *pTracker = GetUIManager()->GetUiTracker();
	if(!pTracker || !pTracker->m_pFocused || !pTracker->m_pFocused->m_pControl) return;
	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	CRect rcFocus = pTracker->m_pFocused->m_pControl->GetPos();

	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(elem != GetUIManager()->GetUiTracker()->m_pFocused)
		{
			CRect rcElem = elem->m_pControl->GetPos();

			CRect rc;
			rc.left		= rcFocus.left;
			rc.right	= rc.left + rcElem.Width();
			rc.top		= rcElem.top;
			rc.bottom	= rcElem.bottom;
			elem->m_pControl->GetManager()->GetDPIObj()->ScaleRectBack(rc);
			xml_attribute attr = g_duiProp.AddAttribute(elem->m_node, _T("pos"), RectToString(&rc),	GetUIManager());
			GetUIManager()->UpdateControlUI(elem->m_node,  attr);
		}
	}
	GetUIManager()->GetUiTracker()->RefreshRect();
}


void CDuiEditorViewDesign::OnUpdateFormatAlignLeft(CCmdUI *pCmdUI)
{
	if(GetUIManager()->GetUiTracker()->GetSize() <= 1)
	{
		pCmdUI->Enable(FALSE);
		return;
	}
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(!elem->m_pControl->IsFloat())
		{
			pCmdUI->Enable(FALSE);
			return;
		}
	}
	pCmdUI->Enable(TRUE);
}


void CDuiEditorViewDesign::OnFormatAlignRight()
{
	CUITrackerMuliti *pTracker = GetUIManager()->GetUiTracker();
	if(!pTracker || !pTracker->m_pFocused || !pTracker->m_pFocused->m_pControl) return;
	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	CRect rcFocus = pTracker->m_pFocused->m_pControl->GetPos();

	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem =GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(elem != GetUIManager()->GetUiTracker()->m_pFocused)
		{
			CRect rcElem = elem->m_pControl->GetPos();

			CRect rc;
			rc.left		= rcFocus.right - rcElem.Width();
			rc.right	= rcFocus.right;
			rc.top		= rcElem.top;
			rc.bottom	= rcElem.bottom;
			elem->m_pControl->GetManager()->GetDPIObj()->ScaleRectBack(rc);
			xml_attribute attr = g_duiProp.AddAttribute(elem->m_node, _T("pos"), RectToString(&rc),	GetUIManager());
			GetUIManager()->UpdateControlUI(elem->m_node,  attr);
		}
	}
	GetUIManager()->GetUiTracker()->RefreshRect();
}


void CDuiEditorViewDesign::OnUpdateFormatAlignRight(CCmdUI *pCmdUI)
{
	if(GetUIManager()->GetUiTracker()->GetSize() <= 1)
	{
		pCmdUI->Enable(FALSE);
		return;
	}
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(!elem->m_pControl->IsFloat())
		{
			pCmdUI->Enable(FALSE);
			return;
		}
	}
	pCmdUI->Enable(TRUE);
}


void CDuiEditorViewDesign::OnFormatAlignTop()
{
	CUITrackerMuliti *pTracker = GetUIManager()->GetUiTracker();
	if(!pTracker || !pTracker->m_pFocused || !pTracker->m_pFocused->m_pControl) return;
	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	CRect rcFocus = pTracker->m_pFocused->m_pControl->GetPos();

	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(elem != GetUIManager()->GetUiTracker()->m_pFocused)
		{
			CRect rcElem = elem->m_pControl->GetPos();

			CRect rc;
			rc.left		= rcElem.left;
			rc.right	= rcElem.right;
			rc.top		= rcFocus.top;
			rc.bottom	= rcFocus.top + rcElem.Height();
			elem->m_pControl->GetManager()->GetDPIObj()->ScaleRectBack(rc);
			xml_attribute attr = g_duiProp.AddAttribute(elem->m_node, _T("pos"), RectToString(&rc),	GetUIManager());
			GetUIManager()->UpdateControlUI(elem->m_node,  attr);
		}
	}
	GetUIManager()->GetUiTracker()->RefreshRect();
}


void CDuiEditorViewDesign::OnUpdateFormatAlignTop(CCmdUI *pCmdUI)
{
	if(GetUIManager()->GetUiTracker()->GetSize() <= 1)
	{
		pCmdUI->Enable(FALSE);
		return;
	}
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(!elem->m_pControl->IsFloat())
		{
			pCmdUI->Enable(FALSE);
			return;
		}
	}
	pCmdUI->Enable(TRUE);
}


void CDuiEditorViewDesign::OnFormatAlignBottom()
{
	CUITrackerMuliti *pTracker = GetUIManager()->GetUiTracker();
	if(!pTracker || !pTracker->m_pFocused || !pTracker->m_pFocused->m_pControl) return;
	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	CRect rcFocus = pTracker->m_pFocused->m_pControl->GetPos();

	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(elem != GetUIManager()->GetUiTracker()->m_pFocused)
		{
			CRect rcElem = elem->m_pControl->GetPos();

			CRect rc;
			rc.left		= rcElem.left;
			rc.right	= rcElem.right;
			rc.top		= rcFocus.bottom - rcElem.Height();
			rc.bottom	= rcFocus.bottom;
			elem->m_pControl->GetManager()->GetDPIObj()->ScaleRectBack(rc);
			xml_attribute attr = g_duiProp.AddAttribute(elem->m_node, _T("pos"), RectToString(&rc),	GetUIManager());
			GetUIManager()->UpdateControlUI(elem->m_node,  attr);
		}
	}
	GetUIManager()->GetUiTracker()->RefreshRect();
}


void CDuiEditorViewDesign::OnUpdateFormatAlignBottom(CCmdUI *pCmdUI)
{
	if(GetUIManager()->GetUiTracker()->GetSize() <= 1)
	{
		pCmdUI->Enable(FALSE);
		return;
	}
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(!elem->m_pControl->IsFloat())
		{
			pCmdUI->Enable(FALSE);
			return;
		}
	}
	pCmdUI->Enable(TRUE);
}

void CDuiEditorViewDesign::OnFormatAlignCenterVert()
{
	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());

	int top = 0;
	int bottom = 0;
	int total_height = 0;
	CControlUI *pParent = NULL;
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		CRect rcElem = elem->m_pControl->GetPos();
		if(i == 0)
		{
			top = rcElem.top;
			pParent = elem->m_pControl->GetParent();
			if(!pParent) return;
		}
		else
		{
			//ȷ��ӵ��ͬһ�����ؼ�
			if(elem->m_pControl->GetParent() == NULL || elem->m_pControl->GetParent() != pParent) 
				return;
		}
		bottom = rcElem.bottom;
	}

	total_height = bottom - top;
	CRect rcParent = pParent->GetPos();
	int offset = (rcParent.Height() - total_height)/2 - top;

	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		CRect rcElem = elem->m_pControl->GetPos();

		CRect rc;
		rc.left		= rcElem.left;
		rc.right	= rc.left + rcElem.Width();
		rc.top		= rcElem.top + offset;
		rc.bottom	= rc.top + rcElem.Height();
		elem->m_pControl->GetManager()->GetDPIObj()->ScaleRectBack(rc);
		xml_attribute attr = g_duiProp.AddAttribute(elem->m_node, _T("pos"), RectToString(&rc),	GetUIManager());
		GetUIManager()->UpdateControlUI(elem->m_node, attr);
	}
	GetUIManager()->GetUiTracker()->RefreshRect();
}


void CDuiEditorViewDesign::OnUpdateFormatAlignCenterVert(CCmdUI *pCmdUI)
{
	if(GetUIManager()->GetUiTracker()->GetSize() < 1)
	{
		pCmdUI->Enable(FALSE);
		return;
	}
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(!elem->m_pControl->IsFloat())
		{
			pCmdUI->Enable(FALSE);
			return;
		}
	}
	pCmdUI->Enable(TRUE);
}


void CDuiEditorViewDesign::OnFormatAlignCenterHori()
{
	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	
	int left = 0;
	int right = 0;
	int total_width = 0;
	CControlUI *pParent = NULL;
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		CRect rcElem = elem->m_pControl->GetPos();
		if(i == 0)
		{
			left = rcElem.left;
			pParent = elem->m_pControl->GetParent();
			if(!pParent) return;
		}
		else
		{
			//ȷ��ӵ��ͬһ�����ؼ�
			if(elem->m_pControl->GetParent() == NULL || elem->m_pControl->GetParent() != pParent) 
				return;
		}
		right = rcElem.right;
	}

	total_width += right - left;
	CRect rcParent = pParent->GetPos();
	int offset = (rcParent.Width() - total_width)/2 - left;

	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		CRect rcElem = elem->m_pControl->GetPos();

		CControlUI *pParent = elem->m_pControl->GetParent();
		if(!pParent) continue;
		CRect rcParent = pParent->GetPos();

		CRect rc;
		rc.left		= rcElem.left + offset;
		rc.right	= rc.left + rcElem.Width();
		rc.top		= rcElem.top;
		rc.bottom	= rcElem.bottom;
		elem->m_pControl->GetManager()->GetDPIObj()->ScaleRectBack(rc);
		xml_attribute attr = g_duiProp.AddAttribute(elem->m_node, _T("pos"), RectToString(&rc),	GetUIManager());
		GetUIManager()->UpdateControlUI(elem->m_node,  attr);
	}
	GetUIManager()->GetUiTracker()->RefreshRect();
}


void CDuiEditorViewDesign::OnUpdateFormatAlignCenterHori(CCmdUI *pCmdUI)
{
	if(GetUIManager()->GetUiTracker()->GetSize() < 1)
	{
		pCmdUI->Enable(FALSE);
		return;
	}
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(!elem->m_pControl->IsFloat())
		{
			pCmdUI->Enable(FALSE);
			return;
		}
	}
	pCmdUI->Enable(TRUE);
}

void CDuiEditorViewDesign::OnFormatAlignSameSpaceVert()
{
	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	if(GetUIManager()->GetUiTracker()->GetSize() <= 2)	return;

	//����һ�����ϵ��µ�����
	CArray<CUITrackerMuliti::CTrackerElement*, CUITrackerMuliti::CTrackerElement*> arrTracker;
	arrTracker.Copy(GetUIManager()->GetUiTracker()->m_arrTracker);
	for (int i=0; i<arrTracker.GetSize(); i++)
	{
		for (int j=i+1; j<arrTracker.GetSize(); j++)
		{
			CRect rc1 = arrTracker[i]->m_pControl->GetPos();
			CRect rc2 = arrTracker[j]->m_pControl->GetPos();

			if(rc1.top > rc2.top)
			{
				CUITrackerMuliti::CTrackerElement *elem = arrTracker[i];
				arrTracker[i] = arrTracker[j];
				arrTracker[j] = elem;
			}
		}
	}


	//ȡ�õ�һ�������һ���ؼ���λ��
	CUITrackerMuliti::CTrackerElement *pFirstElem = arrTracker[0];
	CRect rcElemFirst = pFirstElem->m_pControl->GetPos();

	CUITrackerMuliti::CTrackerElement *pLastElem = arrTracker[arrTracker.GetSize()-1];
	CRect rcElemLast = pLastElem->m_pControl->GetPos();

	//����ؼ�ռ�õĿռ�
	int nHeightAll = 0;
	for (int i=0; i<arrTracker.GetSize(); i++)
	{
		CRect rcElem = arrTracker[i]->m_pControl->GetPos();
		nHeightAll += rcElem.Height();
	}

	//�ؼ��ļ��
	int nSpace = (rcElemLast.bottom - rcElemFirst.top - nHeightAll) / (arrTracker.GetSize()-1);

	//�����м�ؼ���λ��, ���һ���ؼ�ҲҪ����λ�ã���Ϊ�ؼ�������������⡣
	for (int i=1; i<arrTracker.GetSize(); i++)
	{
		CControlUI *pControlParent = arrTracker[i-1]->m_pControl;
		CRect rcPre = arrTracker[i-1]->m_pControl->GetPos();

		CUITrackerMuliti::CTrackerElement *elem = arrTracker[i]; 
		CRect rcElem = elem->m_pControl->GetPos();

		CRect rc;
		rc.left = rcElem.left;
		rc.right = rcElem.right;
		rc.top	 = rcPre.bottom + nSpace;
		rc.bottom = rc.top + rcElem.Height();
		elem->m_pControl->GetManager()->GetDPIObj()->ScaleRectBack(rc);
		xml_attribute attr = g_duiProp.AddAttribute(elem->m_node, _T("pos"), RectToString(&rc),	GetUIManager());
		GetUIManager()->UpdateControlUI(elem->m_node,  attr);
	}
	GetUIManager()->GetUiTracker()->RefreshRect();
}


void CDuiEditorViewDesign::OnUpdateFormatAlignSameSpaceVert(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize() >= 2);
}


void CDuiEditorViewDesign::OnFormatAlignSameSpaceHori()
{
	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	if(GetUIManager()->GetUiTracker()->GetSize() <= 2)	return;

	//����һ�������ҵ�����
	CArray<CUITrackerMuliti::CTrackerElement*, CUITrackerMuliti::CTrackerElement*> arrTracker;
	arrTracker.Copy(GetUIManager()->GetUiTracker()->m_arrTracker);
	for (int i=0; i<arrTracker.GetSize(); i++)
	{
		for (int j=i+1; j<arrTracker.GetSize(); j++)
		{
			CRect rc1 = arrTracker[i]->m_pControl->GetPos();
			CRect rc2 = arrTracker[j]->m_pControl->GetPos();

			if(rc1.left > rc2.left)
			{
				CUITrackerMuliti::CTrackerElement *elem = arrTracker[i];
				arrTracker[i] = arrTracker[j];
				arrTracker[j] = elem;
			}
		}
	}

	//ȡ�õ�һ�������һ���ؼ���λ��
	CUITrackerMuliti::CTrackerElement *pFirstElem = arrTracker[0];
	CRect rcElemFirst = pFirstElem->m_pControl->GetPos();

	CUITrackerMuliti::CTrackerElement *pLastElem = arrTracker[arrTracker.GetSize()-1];
	CRect rcElemLast = pLastElem->m_pControl->GetPos();

	//����ؼ�ռ�õĿռ�
	int nWidthAll = 0;
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = arrTracker[i];
		CRect rcElem = elem->m_pControl->GetPos();
		nWidthAll += rcElem.Width();
	}

	//�ؼ��ļ��
	int nSpace = (rcElemLast.right - rcElemFirst.left - nWidthAll) / (arrTracker.GetSize()-1);

	//�����м�ؼ���λ��
	for (int i=1; i<GetUIManager()->GetUiTracker()->GetSize()-1; i++)
	{
		CRect rcPre = ((CControlUI *)arrTracker[i-1]->m_node.get_tag())->GetPos();

		CUITrackerMuliti::CTrackerElement *elem = arrTracker[i];
		CRect rcElem = elem->m_pControl->GetPos();

		CRect rc;
		rc.left = rcPre.right + nSpace;
		rc.right = rc.left + rcElem.Width();
		rc.top	 = rcElem.top;
		rc.bottom = rcElem.bottom;
		elem->m_pControl->GetManager()->GetDPIObj()->ScaleRectBack(rc);
		xml_attribute attr = g_duiProp.AddAttribute(elem->m_node, _T("pos"), RectToString(&rc),	GetUIManager());
		GetUIManager()->UpdateControlUI(elem->m_node,  attr);
	}
	GetUIManager()->GetUiTracker()->RefreshRect();
}


void CDuiEditorViewDesign::OnUpdateFormatAlignSameSpaceHori(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize() > 2);
}

void CDuiEditorViewDesign::OnFormatSameWidth()
{
	CUITrackerMuliti *pTracker = GetUIManager()->GetUiTracker();
	if(!pTracker || !pTracker->m_pFocused || !pTracker->m_pFocused->m_pControl) return;
	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	CRect rcFocus = pTracker->m_pFocused->m_pControl->GetPos();

	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(elem != GetUIManager()->GetUiTracker()->m_pFocused)
		{
			CRect rcElem = elem->m_pControl->GetPos();

			CRect rc;
			rc.left		= rcElem.left;
			rc.right	= rc.left + rcFocus.Width();
			rc.top		= rcElem.top;
			rc.bottom	= rcElem.bottom;
			elem->m_pControl->GetManager()->GetDPIObj()->ScaleRectBack(rc);
			xml_attribute attr = g_duiProp.AddAttribute(elem->m_node, _T("pos"), RectToString(&rc),	GetUIManager());
			GetUIManager()->UpdateControlUI(elem->m_node,  attr);
		}
	}
	GetUIManager()->GetUiTracker()->RefreshRect();
}


void CDuiEditorViewDesign::OnUpdateFormatSameWidth(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize() > 1);
}


void CDuiEditorViewDesign::OnFormatSameHeight()
{
	CUITrackerMuliti *pTracker = GetUIManager()->GetUiTracker();
	if(!pTracker || !pTracker->m_pFocused || !pTracker->m_pFocused->m_pControl) return;
	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	CRect rcFocus = pTracker->m_pFocused->m_pControl->GetPos();

	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(elem != GetUIManager()->GetUiTracker()->m_pFocused)
		{
			CRect rcElem = elem->m_pControl->GetPos();

			CRect rc;
			rc.left		= rcElem.left;
			rc.right	= rcElem.right;
			rc.top		= rcElem.top;
			rc.bottom	= rc.top + rcFocus.Height();
			elem->m_pControl->GetManager()->GetDPIObj()->ScaleRectBack(rc);
			xml_attribute attr = g_duiProp.AddAttribute(elem->m_node, _T("pos"), RectToString(&rc),	GetUIManager());
			GetUIManager()->UpdateControlUI(elem->m_node,  attr);
		}
	}
	GetUIManager()->GetUiTracker()->RefreshRect();
}


void CDuiEditorViewDesign::OnUpdateFormatSameHeight(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize() > 1);
}


void CDuiEditorViewDesign::OnFormatSameSize()
{
	CUITrackerMuliti *pTracker = GetUIManager()->GetUiTracker();
	if(!pTracker || !pTracker->m_pFocused || !pTracker->m_pFocused->m_pControl) return;
	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	CRect rcFocus = pTracker->m_pFocused->m_pControl->GetPos();

	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(elem != GetUIManager()->GetUiTracker()->m_pFocused)
		{
			CRect rcElem = elem->m_pControl->GetPos();

			CRect rc;
			rc.left		= rcElem.left;
			rc.right	= rc.left + rcFocus.Width();
			rc.top		= rcElem.top;
			rc.bottom	= rc.top + rcFocus.Height();
			elem->m_pControl->GetManager()->GetDPIObj()->ScaleRectBack(rc);
			xml_attribute attr = g_duiProp.AddAttribute(elem->m_node, _T("pos"), RectToString(&rc),	GetUIManager());
			GetUIManager()->UpdateControlUI(elem->m_node,  attr);
		}
	}
	GetUIManager()->GetUiTracker()->RefreshRect();
}


void CDuiEditorViewDesign::OnUpdateFormatSameSize(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(GetUIManager()->GetUiTracker()->GetSize() > 1);
}


void CDuiEditorViewDesign::OnEditZoomIn()
{
	if(m_zoom >= 400)	return;
	m_zoom += 20;

	CLockWindowUpdate lock(this);
	int dpi = MulDiv(96, m_zoom, 100);
	GetUIManager()->SetZoom(dpi);
}


void CDuiEditorViewDesign::OnUpdateEditZoomIn(CCmdUI *pCmdUI)
{
	// TODO: �ڴ������������û����洦��������
}


void CDuiEditorViewDesign::OnEditZoomOut()
{
	if(m_zoom <= 20)	return;
	m_zoom -= 20;

	CLockWindowUpdate lock(this);
	int dpi = MulDiv(96, m_zoom, 100);
	GetUIManager()->SetZoom(dpi);
}


void CDuiEditorViewDesign::OnUpdateEditZoomOut(CCmdUI *pCmdUI)
{
	// TODO: �ڴ������������û����洦��������
}


void CDuiEditorViewDesign::OnEditZoomFull()
{
	m_zoom = 100;

	CLockWindowUpdate lock(this);
	int dpi = 96;
	GetUIManager()->SetZoom(dpi);
}


void CDuiEditorViewDesign::OnUpdateEditZoomFull(CCmdUI *pCmdUI)
{
	// TODO: �ڴ������������û����洦��������
}


void CDuiEditorViewDesign::OnSize(UINT nType, int cx, int cy)
{
	CScrollView::OnSize(nType, cx, cy);

	// TODO: �ڴ˴������Ϣ����������
	if(!GetUIManager()) return;
	if(!GetUIManager()->GetUiFrom()) return;
	if(cx == 0 || cy == 0) 
		return;

	CString strSize = XML2T(GetUIManager()->GetDocument()->m_doc.child(XTEXT("Window")).attribute(XTEXT("size")).value());
	CDuiSize szForm(strSize);
	if(szForm.cx <= 0 || szForm.cy <= 0)
	{
		GetUIManager()->SetUIFormWindowSize(szForm.cx, szForm.cy);
	}
}


LRESULT CDuiEditorViewDesign::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	//��Ҫ��Ϊ�˸���DuiLib�Ĵ�����Ӱ
	if(message == WM_SIZE)
	{
		//InsertMsg(_T("WM_SIZE"));
		if(GetUIManager()->GetUiWindow() && GetUIManager()->GetUiWindow()->GetSafeHwnd())
		{
			::PostMessage(GetUIManager()->GetUiWindow()->GetSafeHwnd(), message, wParam, lParam);
		}
	}

	//��Ҫ��Ϊ�˸���DuiLib�Ĵ�����Ӱ
	if(message == WM_WINDOWPOSCHANGED)
	{
		//InsertMsg(_T("WM_WINDOWPOSCHANGED"));
		if(GetUIManager()->GetUiWindow() && GetUIManager()->GetUiWindow()->GetSafeHwnd())
		{
			::PostMessage(GetUIManager()->GetUiWindow()->GetSafeHwnd(), message, wParam, lParam);
		}
	}

	//��Ҫ��Ϊ�˸���DuiLib�Ĵ�����Ӱ
	if(message == WM_SHOWWINDOW)
	{
		//InsertMsg(_T("WM_SHOWWINDOW"));
		if(GetUIManager()->GetUiWindow() && GetUIManager()->GetUiWindow()->GetSafeHwnd())
		{
			::PostMessage(GetUIManager()->GetUiWindow()->GetSafeHwnd(), message, wParam, lParam);
		}
	}
	return CScrollView::WindowProc(message, wParam, lParam);
}


BOOL CDuiEditorViewDesign::OnScroll(UINT nScrollCode, UINT nPos, BOOL bDoScroll)
{
	// TODO: �ڴ����ר�ô����/����û���
	Invalidate();
	return CScrollView::OnScroll(nScrollCode, nPos, bDoScroll);
}


void CDuiEditorViewDesign::OnFormatInsertNormalControl()
{
	m_nFormatInsert = 0;
}


void CDuiEditorViewDesign::OnUpdateFormatInsertNormalControl(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_nFormatInsert==0);
}


void CDuiEditorViewDesign::OnFormatInsertFloatControl()
{
	m_nFormatInsert = 1;
}


void CDuiEditorViewDesign::OnUpdateFormatInsertFloatControl(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_nFormatInsert==1);
}


void CDuiEditorViewDesign::OnFormatShowRulerbar()
{
	m_bViewRuleBar = !m_bViewRuleBar;
 	GetUIManager()->SetZoom(m_zoom);
// 	CRect rc;
// 	GetUIManager()->GetUiWindow()->GetWindowRect(rc);
// 	CPoint point = GetDesignView()->GetScrollPosition();
// 
// 	if(m_bViewRuleBar)
// 		GetUIManager()->GetUiWindow()->MoveWindow(RULEBAR_SIZE_X, RULEBAR_SIZE_Y, rc.Width(), rc.Height(), TRUE);
// 	else
// 		GetUIManager()->GetUiWindow()->MoveWindow(0, 0, rc.Width(), rc.Height(), TRUE);
// 
// 	GetUIManager()->SetScrollSize();
// 	Invalidate();
}


void CDuiEditorViewDesign::OnUpdateFormatShowRulerbar(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_bViewRuleBar);
}


void CDuiEditorViewDesign::OnFormatShowGrid()
{
	m_bViewGrid = !m_bViewGrid;
	Invalidate();
}


void CDuiEditorViewDesign::OnUpdateFormatShowGrid(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_bViewGrid);
}


void CDuiEditorViewDesign::OnFormatShowMouse()
{
	m_bViewMouse = !m_bViewMouse;
}


void CDuiEditorViewDesign::OnUpdateFormatShowMouse(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_bViewMouse);
}


void CDuiEditorViewDesign::OnFormatShowUiPreview()
{
	if(GetDocument()->m_bMenuWnd) //�˵�������Ԥ��
	{
		m_bShowUiPreview = FALSE;
		return;
	}

	m_bShowUiPreview = !m_bShowUiPreview;
	if(m_bShowUiPreview)
	{
		GetUIManager()->GetUiTracker()->RemoveAll();
		Invalidate();
	}
}


void CDuiEditorViewDesign::OnUpdateFormatShowUiPreview(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_bShowUiPreview);
}

/*
void CDuiEditorViewDesign::OnSetDPI(UINT id)
{
	CLockWindowUpdate lock(this);
	switch (id)
	{
	case ID_EDIT_DPI_100:
		GetUIManager()->SetZoom(96);
		break;
	case ID_EDIT_DPI_125:
		GetUIManager()->SetZoom(120);
		break;
	case ID_EDIT_DPI_150:
		GetUIManager()->SetZoom(144);
		break;
	case ID_EDIT_DPI_175:
		GetUIManager()->SetZoom(168);
		break;
	case ID_EDIT_DPI_200:
		GetUIManager()->SetZoom(192);
		break;
	}
}

void CDuiEditorViewDesign::OnUpdateSetDPI(CCmdUI *pCmdUI)
{

}
*/

void CDuiEditorViewDesign::OnSetDPI_100()
{
	GetUIManager()->SetZoom(96);
}

void CDuiEditorViewDesign::OnSetDPI_125()
{
	GetUIManager()->SetZoom(120);
}

void CDuiEditorViewDesign::OnSetDPI_150()
{
	GetUIManager()->SetZoom(144);
}

void CDuiEditorViewDesign::OnSetDPI_175()
{
	GetUIManager()->SetZoom(168);
}

void CDuiEditorViewDesign::OnSetDPI_200()
{
	GetUIManager()->SetZoom(192);
}

void CDuiEditorViewDesign::OnSetDPI_225()
{
	GetUIManager()->SetZoom(216);
}

void CDuiEditorViewDesign::OnSetDPI_250()
{
	GetUIManager()->SetZoom(240);
}

void CDuiEditorViewDesign::OnSetDPI_300()
{
	GetUIManager()->SetZoom(270);
}

void CDuiEditorViewDesign::OnSetDPI_Custom()
{

}

void CDuiEditorViewDesign::OnUpdateSetDPI_100(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(GetUIManager()->GetManager()->GetDPIObj()->GetDPI() == 96);
}

void CDuiEditorViewDesign::OnUpdateSetDPI_125(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(GetUIManager()->GetManager()->GetDPIObj()->GetDPI() == 120);
}

void CDuiEditorViewDesign::OnUpdateSetDPI_150(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(GetUIManager()->GetManager()->GetDPIObj()->GetDPI() == 144);
}

void CDuiEditorViewDesign::OnUpdateSetDPI_175(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(GetUIManager()->GetManager()->GetDPIObj()->GetDPI() == 168);
}

void CDuiEditorViewDesign::OnUpdateSetDPI_200(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(GetUIManager()->GetManager()->GetDPIObj()->GetDPI() == 192);
}

void CDuiEditorViewDesign::OnUpdateSetDPI_225(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(GetUIManager()->GetManager()->GetDPIObj()->GetDPI() == 216);
}

void CDuiEditorViewDesign::OnUpdateSetDPI_250(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(GetUIManager()->GetManager()->GetDPIObj()->GetDPI() == 240);
}

void CDuiEditorViewDesign::OnUpdateSetDPI_300(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(GetUIManager()->GetManager()->GetDPIObj()->GetDPI() == 270);
}

void CDuiEditorViewDesign::OnUpdateSetDPI_Custom(CCmdUI *pCmdUI)
{
	int dpi = GetUIManager()->GetManager()->GetDPIObj()->GetDPI();
	if(dpi == 96 || dpi == 120 || dpi == 144 || dpi == 168 || 
		dpi == 192 || dpi == 216 || dpi == 240 || dpi == 270)
	{
		pCmdUI->SetCheck(FALSE);
		return;
	}
	pCmdUI->SetCheck(TRUE);
}

void CDuiEditorViewDesign::OnFileSaveTemplate()
{
	CStdRefPtr<UIRender> pRender = MakeRefPtr<UIRender>(UIGlobal::CreateRenderTarget());
	pRender->Init(GetUIManager()->GetManager());
	CControlUI *pRoot = GetUIManager()->GetManager()->GetRoot();
	CSize szForm = GetUIManager()->GetManager()->GetInitSize();
	pRender->Resize(szForm.cx, szForm.cy);

	CRect rcPaint(0,0,szForm.cx,szForm.cy);
	pRoot->Paint(pRender, rcPaint, NULL);

	CDlgTemplateSave dlg;
	dlg.m_pDoc = GetUIManager()->GetDocument();

	dlg.m_img.Create(rcPaint.Width(), rcPaint.Height(), 32);
	::BitBlt(dlg.m_img.GetDC(), 0, 0, rcPaint.Width(), rcPaint.Height(), pRender->GetDC(), 0, 0, SRCCOPY);
	dlg.m_img.ReleaseDC();

	dlg.DoModal();
}


void CDuiEditorViewDesign::OnUpdateFileSaveTemplate(CCmdUI *pCmdUI)
{
	// TODO: �ڴ������������û����洦��������
}



void CDuiEditorViewDesign::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: �ڴ������Ϣ�����������/�����Ĭ��ֵ
	CPoint pt;
	::GetCursorPos(&pt);
	::ScreenToClient(GetUIManager()->GetUiWindow()->GetSafeHwnd(), &pt);

	CMainFrame *pMain = (CMainFrame *)AfxGetMainWnd();
	CString temp;
	temp.Format(_T("����: %d, %d"), pt.x, pt.y);
	pMain->m_wndStatusBar.SetPaneTextByID(ID_INDICATOR_CURSOR_POS, temp);

	CScrollView::OnMouseMove(nFlags, point);
}


void CDuiEditorViewDesign::OnSetFocus(CWnd* pOldWnd)
{
	CScrollView::OnSetFocus(pOldWnd);

	// TODO: �ڴ˴������Ϣ����������
	//InsertMsg(_T("CDuiEditorViewDesign::OnSetFocus"));
}


BOOL CDuiEditorViewDesign::GetMaxResourceID(xml_node root, int &nMaxResourceID)
{
	int resourceid = root.attribute(XTEXT("resourceid")).as_int();
	if(resourceid > nMaxResourceID)
	{
		nMaxResourceID = resourceid;
	}

	for (xml_node node=root.first_child(); node; node=node.next_sibling())
	{
		GetMaxResourceID(node, nMaxResourceID);
	}
	
	return TRUE;
}

void CDuiEditorViewDesign::OnEditCreateResourceId()
{
	_nMaxResourceID++;
	CString strMaxID; 
	strMaxID.Format(_T("%d"), _nMaxResourceID);

	CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[0];
	g_duiProp.AddAttribute(pTrackElem->m_node, _T("resourceid"), strMaxID, GetUIManager());
	pTrackElem->m_pControl->SetAttribute(_T("resourceid"), strMaxID);
}


void CDuiEditorViewDesign::OnUpdateEditCreateResourceId(CCmdUI *pCmdUI)
{
	if(GetUIManager())
	{
		if(GetUIManager()->GetUiTracker()->m_arrTracker.GetSize() != 1)
		{
			pCmdUI->SetText(_T("����ResourceID ��ѡ�񵥸��ؼ�"));
			pCmdUI->Enable(FALSE);
			return;
		}
		
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker[0];
		int resourceid = pTrackElem->m_node.attribute(XTEXT("resourceid")).as_int();
		if(resourceid > 0)
		{
			CString temp;
			temp.Format(_T("����ResourceID : �����õ�ǰID=%d"), resourceid);
			pCmdUI->SetText(temp);
			pCmdUI->Enable(FALSE);
			return;
		}

		CString temp;
		temp.Format(_T("����ResourceID : ���ֵID=%d"), pTrackElem->m_pControl->GetResourceID());
		pCmdUI->Enable(TRUE);
		return;
	}	
	pCmdUI->Enable(FALSE);
}


void CDuiEditorViewDesign::OnEditClearResourceId()
{
	xml_node root = GetUIManager()->GetDocument()->m_doc.child(XTEXT("Window"));
	if(!root)
	{
		root = GetUIManager()->GetDocument()->m_doc.child(XTEXT("Menu"));
		if(!root)
		{
			AfxMessageBox(_T("ֻ�и��ڵ�ΪWindow��Menu�����������԰���"));
			return;
		}
	}
	if(AfxMessageBox(_T("�������ResourceId���ԣ������������\r\n\r\nȷ�������"), MB_OKCANCEL) != IDOK)
		return;
	_ClearResourceIDAuto(root);
}

void CDuiEditorViewDesign::_ClearResourceIDAuto(xml_node root)
{
	xml_attribute attr = root.attribute("resourceid");
	if(attr)
	{
		//ʵʱ���µ�XMLҳ��
		GetUIManager()->GetCodeView()->DeleteAttribute(root, attr);

		root.remove_attribute(attr);
	}

	for (xml_node node = root.first_child(); node; node=node.next_sibling())
	{
		_ClearResourceIDAuto(node);
	}	
}


void CDuiEditorViewDesign::OnEditCreateResourceidAuto()
{
	xml_node root = GetUIManager()->GetDocument()->m_doc.child(XTEXT("Window"));
	if(!root)
	{
		root = GetUIManager()->GetDocument()->m_doc.child(XTEXT("Menu"));
		if(!root)
		{
			AfxMessageBox(_T("ֻ�и��ڵ�ΪWindow��Menu�����������԰���"));
			return;
		}
	}
	_CreateResourceIDAuto(root);
}

void CDuiEditorViewDesign::_CreateResourceIDAuto(xml_node root)
{
	xml_attribute attrText = root.attribute(XTEXT("text"));
	xml_attribute attrTooltip = root.attribute(XTEXT("tooltip"));
	xml_attribute attrTipvalue = root.attribute(XTEXT("tipvalue"));

	int resourceid = root.attribute(XTEXT("resourceid")).as_int();
	//����3�����ԣ����һ�û�ж���resourceid��
	if((attrText || attrTooltip || attrTipvalue) && resourceid==0)
	{
		const char *pvalue = attrText.value();
		const char *ptoolvalue = attrTooltip.value();
		const char *ptipvalue = attrTipvalue.value();
		//����Ϊ�յ�Ҳ������
		if((pvalue && *pvalue!='\0') || (ptoolvalue && *ptoolvalue!='\0') || (ptipvalue && *ptipvalue!='\0') )
		{
			_nMaxResourceID++;
			CString strMaxID; 
			strMaxID.Format(_T("%d"), _nMaxResourceID);
			g_duiProp.AddAttribute(root, _T("resourceid"), strMaxID, GetUIManager());
		}
	}

	for (xml_node node = root.first_child(); node; node=node.next_sibling())
	{
		_CreateResourceIDAuto(node);
	}	
}


void CDuiEditorViewDesign::OnEditLangText()
{
	CDlgLangTextEditUI dlg;
	dlg.SetUIManager(GetUIManager());
	dlg.DoModal();
}


void CDuiEditorViewDesign::OnUpdateEditLangText(CCmdUI *pCmdUI)
{
	if(GetUIManager()->GetUiTracker()->m_pFocused && GetUIManager()->GetUiTracker()->m_pFocused->m_pControl)
		pCmdUI->Enable(GetUIManager()->GetUiTracker()->m_pFocused->m_pControl->GetResourceID() > 0);
	else
		pCmdUI->Enable(FALSE);
}


void CDuiEditorViewDesign::OnUpdateStyleList(CCmdUI *pCmdUI)
{
	if(!GetUIManager()) return;
	CPaintManagerUI *pManager = GetUIManager()->GetManager();

	int nStyle = pManager->GetStyles(false).GetSize();
	int nStyleShared = pManager->GetStyles(true).GetSize();
	if(nStyle == 0 && nStyleShared == 0)
	{
		pCmdUI->Enable(FALSE);
		return;
	}

	if (pCmdUI->m_pSubMenu == NULL)
		return;
	CMenu* pMenu = pCmdUI->m_pSubMenu;
	pMenu->DeleteMenu(ID_EDIT_SET_STYLE_PROPERTY, MF_BYCOMMAND);
	for (UINT id=ID_STYLE_LIST1; id<=ID_STYLE_LIST32; id++)
	{
		pMenu->DeleteMenu(id, MF_BYCOMMAND);
	}
	m_arrTempStyles.RemoveAll();

	int nID = ID_STYLE_LIST1;
	for (int i=0; i<nStyle; i++)
	{
		pMenu->InsertMenu(nID, MF_STRING|MF_BYCOMMAND, nID, pManager->GetStyles(false).GetAt(i));
		m_arrTempStyles.Add(pManager->GetStyles(false).GetAt(i));

		nID++;
		if(nID > ID_STYLE_LIST32) return;
	}

	for (int i=0; i<nStyleShared; i++)
	{
		pMenu->InsertMenu(nID, MF_STRING|MF_BYCOMMAND, nID, pManager->GetStyles(true).GetAt(i));
		m_arrTempStyles.Add(pManager->GetStyles(true).GetAt(i));

		nID++;
		if(nID > ID_STYLE_LIST32) return;
	}
}

BOOL CDuiEditorViewDesign::OnStyleListRange(UINT uID)
{
	int n = uID - ID_STYLE_LIST1;
	if(n < m_arrTempStyles.GetSize())
	{
		CString styleName = m_arrTempStyles.GetAt(n);

		CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
		for (int i=0; i<GetUIManager()->GetUiTracker()->m_arrTracker.GetSize(); i++)
		{
			CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker.GetAt(i);
			if(pTrackElem)
			{
				g_duiProp.AddAttribute(pTrackElem->m_node, _T("style"), styleName, GetUIManager());
				pTrackElem->m_pControl->SetAttribute(_T("style"), styleName);
			}
		}
	}
	return TRUE;
}

void CDuiEditorViewDesign::OnUpdateStyleListRange(CCmdUI *pCmdUI)
{
	int n = pCmdUI->m_nID - ID_STYLE_LIST1;
	if(n < m_arrTempStyles.GetSize())
	{
		CString styleName = m_arrTempStyles.GetAt(n);

		CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
		for (int i=0; i<GetUIManager()->GetUiTracker()->m_arrTracker.GetSize(); i++)
		{
			CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker.GetAt(i);
			if(pTrackElem)
			{
				if(CompareString(XML2T(pTrackElem->m_node.attribute(XTEXT("style")).as_string()), styleName))
				{
					pCmdUI->SetCheck(TRUE);
				}
			}
		}
	}
}

void CDuiEditorViewDesign::OnUpdateThemeList(CCmdUI *pCmdUI)
{
	if(!GetUIManager()) return;
	CThemeBase* pTheme = CThemeManager::Instance().GetCurrentTheme();
	if(pTheme == NULL)
	{
		pCmdUI->Enable(FALSE);
		return;
	}
	CDuiStringArray arrThemes;
	pTheme->GetLocalThemeList(arrThemes);
	if(arrThemes.GetSize() == 0)
	{
		pCmdUI->Enable(FALSE);
		return;
	}

	if (pCmdUI->m_pSubMenu == NULL)
		return;
	CMenu* pMenu = pCmdUI->m_pSubMenu;
	pMenu->DeleteMenu(ID_EDIT_SET_THEME_PROPERTY, MF_BYCOMMAND);
	for (UINT id=ID_THEME_LIST1; id<=ID_THEME_LIST64; id++)
	{
		pMenu->DeleteMenu(id, MF_BYCOMMAND);
	}
	m_arrTempThemes.RemoveAll();

	int nID = ID_THEME_LIST1;
	for (int i=0; i<arrThemes.GetSize(); i++)
	{
		CString themeName = arrThemes.GetAt(i).GetData();
		pMenu->InsertMenu(nID, MF_STRING|MF_BYCOMMAND, nID, themeName);
		m_arrTempThemes.Add(themeName);

		nID++;
		if(nID > ID_THEME_LIST64) return;
	}
}

BOOL CDuiEditorViewDesign::OnThemeListRange(UINT uID)
{
	int n = uID - ID_THEME_LIST1;
	if(n < 0 || n >= m_arrTempThemes.GetSize())
		return TRUE;
	if(!GetUIManager())
		return TRUE;

	CString themeName = m_arrTempThemes.GetAt(n);

	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	for (int i=0; i<GetUIManager()->GetUiTracker()->m_arrTracker.GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker.GetAt(i);
		if(pTrackElem)
		{
			g_duiProp.AddAttribute(pTrackElem->m_node, _T("theme"), themeName, GetUIManager());
			pTrackElem->m_pControl->SetAttribute(_T("theme"), themeName);
		}
	}
	return TRUE;
}

void CDuiEditorViewDesign::OnUpdateThemeListRange(CCmdUI *pCmdUI)
{
	int n = pCmdUI->m_nID - ID_THEME_LIST1;
	if(n < 0 || n >= m_arrTempThemes.GetSize())
		return;
	if(!GetUIManager())
		return;

	CString themeName = m_arrTempThemes.GetAt(n);

	for (int i=0; i<GetUIManager()->GetUiTracker()->m_arrTracker.GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker.GetAt(i);
		if(pTrackElem)
		{
			if(CompareString(XML2T(pTrackElem->m_node.attribute(XTEXT("theme")).as_string()), themeName))
			{
				pCmdUI->SetCheck(TRUE);
			}
		}
	}
}

CString CDuiEditorViewDesign::GetFontAttributeName(UINT uFontType)
{
	switch (uFontType)
	{
	case ID_EDIT_SET_FONT_PROPERTY:
		return _T("font");
	case ID_EDIT_SET_HOTFONT_PROPERTY:
		return _T("hotfont");
	case ID_EDIT_SET_PUSHEDFONT_PROPERTY:
		return _T("pushedfont");
	case ID_EDIT_SET_FOCUSEDFONT_PROPERTY:
		return _T("focuedfont");
	case ID_EDIT_SET_SELECTEDFONT_PROPERTY:
		return _T("selectedfont");
	case ID_EDIT_SET_ITEMFONT_PROPERTY:
		return _T("itemfont");
	}
	return _T("font");
}

void CDuiEditorViewDesign::UpdateFontPropertyMenu(CCmdUI *pCmdUI, UINT uFontType)
{
	if(!GetUIManager()) return;
	CPaintManagerUI *pManager = GetUIManager()->GetManager();

	int nFont = pManager->GetCustomFontCount(false);
	int nFontShared = pManager->GetCustomFontCount(true);
	if(nFont == 0 && nFontShared == 0 && pManager->GetDefaultFontInfo() == NULL)
	{
		pCmdUI->Enable(FALSE);
		return;
	}

	if (pCmdUI->m_pSubMenu == NULL)
		return;

	//resource.h�����˺ܶ�˵��� -_-!�����ݲ˵����ͼ���ÿ���˵���Ӧ��ID�����32����
	UINT id_font_begin	= ID_EDIT_SET_FONT_PROPERTY + 6 + (uFontType - ID_EDIT_SET_FONT_PROPERTY) * 32;
	UINT id_font_end	= id_font_end = id_font_begin + 31;
	//InsertMsgV(_T("%d - %d"), id_font_begin, id_font_end);

	CMenu* pMenu = pCmdUI->m_pSubMenu;
	pMenu->DeleteMenu(uFontType, MF_BYCOMMAND);
	for (UINT id=id_font_begin; id<=id_font_end; id++)
	{
		pMenu->DeleteMenu(id, MF_BYCOMMAND);
	}

	//�����DuiLib.xml�ļ���û�ж�Ӧ��ص�font���ԣ��򲻼��ز˵�����
	CString attrName = GetFontAttributeName(uFontType);
	CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker.GetAt(0);
	if(!pTrackElem)	return;
	if(!pTrackElem->m_node) return;
	xml_node nodeAttr = g_duiProp.FindAttribute(XML2T(pTrackElem->m_node.name()), attrName);
	if(!nodeAttr) return;

	UINT nID = id_font_begin;
	const TFontInfo *pDefaultFont = pManager->GetDefaultFontInfo();
	if(pDefaultFont)
	{
		CString sMenuFontName;
		sMenuFontName.Format(_T("默认 %s size=%d "), pDefaultFont->sFontName.GetData(), pDefaultFont->iSize);
		if(pDefaultFont->bBold) sMenuFontName += _T("Bold ");
		if(pDefaultFont->bUnderline) sMenuFontName += _T("Underline ");
		if(pDefaultFont->bItalic) sMenuFontName += _T("Italic ");

		pMenu->InsertMenu(nID, MF_STRING|MF_BYCOMMAND, nID, sMenuFontName);

		tagFontMenu *p = new tagFontMenu;
		p->cmdID = nID;
		p->attrName = GetFontAttributeName(uFontType);
		p->pFontInfo = pDefaultFont;
		p->bDefault = true;
		m_mapFontMenu[nID] = p;

		nID++;
		if(nID > id_font_end) return;
	}

	for (int i=0; i<nFont; i++)
	{
		const TFontInfo *pFontInfo = pManager->GetFontInfo(i, false);
		if(!pFontInfo) continue;
		CString sMenuFontName;
		sMenuFontName.Format(_T("id=%s %s size=%d "), pFontInfo->id.GetData(), pFontInfo->sFontName.GetData(), pFontInfo->iSize);
		if(pFontInfo->bBold) sMenuFontName += _T("Bold ");
		if(pFontInfo->bUnderline) sMenuFontName += _T("Underline ");
		if(pFontInfo->bItalic) sMenuFontName += _T("Italic ");

		pMenu->InsertMenu(nID, MF_STRING|MF_BYCOMMAND, nID, sMenuFontName);

		tagFontMenu *p = new tagFontMenu;
		p->cmdID = nID;
		p->attrName = GetFontAttributeName(uFontType);
		p->pFontInfo = pFontInfo;
		p->bDefault = false;
		m_mapFontMenu[nID] = p;

		nID++;
		if(nID > id_font_end) return;
	}

	for (int i=0; i<nFontShared; i++)
	{
		const TFontInfo *pFontInfo = pManager->GetFontInfo(i, true);
		if(!pFontInfo) continue;
		CString sMenuFontName;
		sMenuFontName.Format(_T("id=%s %s size=%d "), pFontInfo->id.GetData(), pFontInfo->sFontName.GetData(), pFontInfo->iSize);
		if(pFontInfo->bBold) sMenuFontName += _T("Bold ");
		if(pFontInfo->bUnderline) sMenuFontName += _T("Underline ");
		if(pFontInfo->bItalic) sMenuFontName += _T("Italic ");
		sMenuFontName += _T("Shared");

		pMenu->InsertMenu(nID, MF_STRING|MF_BYCOMMAND, nID, sMenuFontName);

		tagFontMenu *p = new tagFontMenu;
		p->cmdID = nID;
		p->attrName = GetFontAttributeName(uFontType);
		p->pFontInfo = pFontInfo;
		p->bDefault = false;
		m_mapFontMenu[nID] = p;

		nID++;
		if(nID > id_font_end) return;
	}
}

void CDuiEditorViewDesign::OnUpdateFontList(CCmdUI *pCmdUI)
{
	UpdateFontPropertyMenu(pCmdUI, ID_EDIT_SET_FONT_PROPERTY);
}

void CDuiEditorViewDesign::OnUpdateHotFontList(CCmdUI *pCmdUI)
{
	UpdateFontPropertyMenu(pCmdUI, ID_EDIT_SET_HOTFONT_PROPERTY);
}

void CDuiEditorViewDesign::OnUpdatePushedFontList(CCmdUI *pCmdUI)
{
	UpdateFontPropertyMenu(pCmdUI, ID_EDIT_SET_PUSHEDFONT_PROPERTY);
}

void CDuiEditorViewDesign::OnUpdateFocusedFontList(CCmdUI *pCmdUI)
{
	UpdateFontPropertyMenu(pCmdUI, ID_EDIT_SET_FOCUSEDFONT_PROPERTY);
}

void CDuiEditorViewDesign::OnUpdateSelectedFontList(CCmdUI *pCmdUI)
{
	UpdateFontPropertyMenu(pCmdUI, ID_EDIT_SET_SELECTEDFONT_PROPERTY);
}

void CDuiEditorViewDesign::OnUpdateItemFontList(CCmdUI *pCmdUI)
{
	UpdateFontPropertyMenu(pCmdUI, ID_EDIT_SET_ITEMFONT_PROPERTY);
}

BOOL CDuiEditorViewDesign::OnFontListRange(UINT uID)
{
	std::map<UINT, tagFontMenu *>::iterator it = m_mapFontMenu.find(uID);
	if(it == m_mapFontMenu.end()) return FALSE;

	tagFontMenu *pFontMenu = it->second;
	CString sFont = _T("-1");
	if(!pFontMenu->bDefault && pFontMenu->pFontInfo)
		sFont = pFontMenu->pFontInfo->id.GetData();

	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	for (int i=0; i<GetUIManager()->GetUiTracker()->m_arrTracker.GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker.GetAt(i);
		if(pTrackElem)
		{
			g_duiProp.AddAttribute(pTrackElem->m_node, pFontMenu->attrName, sFont, GetUIManager());
			pTrackElem->m_pControl->SetAttribute(pFontMenu->attrName, sFont);
		}
	}	

	for (it=m_mapFontMenu.begin(); it!=m_mapFontMenu.end(); it++)
	{
		delete it->second;
	}
	m_mapFontMenu.clear();

	return TRUE;
}

void CDuiEditorViewDesign::OnUpdateFontListRange(CCmdUI *pCmdUI)
{
	std::map<UINT, tagFontMenu *>::iterator it = m_mapFontMenu.find(pCmdUI->m_nID);
	if(it == m_mapFontMenu.end()) 
		return;

	tagFontMenu *pFontMenu = it->second;
	CString sFont = _T("-1");
	if(!pFontMenu->bDefault && pFontMenu->pFontInfo)
		sFont = pFontMenu->pFontInfo->id.GetData();

	CSciUndoBlock lock(GetUIManager()->GetCodeView()->GetSciWnd());
	for (int i=0; i<GetUIManager()->GetUiTracker()->m_arrTracker.GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *pTrackElem = GetUIManager()->GetUiTracker()->m_arrTracker.GetAt(i);
		if(pTrackElem)
		{
			CString sValue = _T("-1");
			xml_attribute attr = pTrackElem->m_node.attribute(T2XML(pFontMenu->attrName));
			if(attr)
			{
				sValue = XML2T(attr.as_string());
				if(sValue.IsEmpty())
					sValue = _T("-1");
			}
			if(sValue == sFont)
			{
				pCmdUI->SetCheck(TRUE);
			}
		}
	}	
}

void CDuiEditorViewDesign::OnFormatMoveUp()
{
	GetUIManager()->GetUiTracker()->OnkeyUp();
}


void CDuiEditorViewDesign::OnUpdateFormatMoveUp(CCmdUI *pCmdUI)
{
	if(GetUIManager()->GetUiTracker()->GetSize() < 1)
	{
		pCmdUI->Enable(FALSE);
		return;
	}
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(!elem->m_pControl->IsFloat())
		{
			pCmdUI->Enable(FALSE);
			return;
		}
	}
	pCmdUI->Enable(TRUE);
}


void CDuiEditorViewDesign::OnFormatMoveDown()
{
	GetUIManager()->GetUiTracker()->OnkeyDown();
}


void CDuiEditorViewDesign::OnUpdateFormatMoveDown(CCmdUI *pCmdUI)
{
	if(GetUIManager()->GetUiTracker()->GetSize() < 1)
	{
		pCmdUI->Enable(FALSE);
		return;
	}
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(!elem->m_pControl->IsFloat())
		{
			pCmdUI->Enable(FALSE);
			return;
		}
	}
	pCmdUI->Enable(TRUE);
}


void CDuiEditorViewDesign::OnFormatMoveLeft()
{
	GetUIManager()->GetUiTracker()->OnkeyLeft();
}


void CDuiEditorViewDesign::OnUpdateFormatMoveLeft(CCmdUI *pCmdUI)
{
	if(GetUIManager()->GetUiTracker()->GetSize() < 1)
	{
		pCmdUI->Enable(FALSE);
		return;
	}
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(!elem->m_pControl->IsFloat())
		{
			pCmdUI->Enable(FALSE);
			return;
		}
	}
	pCmdUI->Enable(TRUE);
}


void CDuiEditorViewDesign::OnFormatMoveRight()
{
	GetUIManager()->GetUiTracker()->OnkeyRight();
}


void CDuiEditorViewDesign::OnUpdateFormatMoveRight(CCmdUI *pCmdUI)
{
	if(GetUIManager()->GetUiTracker()->GetSize() < 1)
	{
		pCmdUI->Enable(FALSE);
		return;
	}
	for (int i=0; i<GetUIManager()->GetUiTracker()->GetSize(); i++)
	{
		CUITrackerMuliti::CTrackerElement *elem = GetUIManager()->GetUiTracker()->m_arrTracker[i];
		if(!elem->m_pControl->IsFloat())
		{
			pCmdUI->Enable(FALSE);
			return;
		}
	}
	pCmdUI->Enable(TRUE);
}
