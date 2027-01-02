// DuiEditorCode.cpp : 实现文件
//

#include "stdafx.h"
#include "DuiEditor.h"
#include "DuiEditorViewCode.h"

#include <algorithm>

#include "TinyXml2/tinyxml2.h"

#include "DuiEditorDoc.h"
#include "MainFrm.h"
#include "ChildFrm.h"
#include "UIManager.h"
#include "SciXmlParse.h"
#include "xmlMatchedTagsHighlighter.h"
// CDuiEditorCode

IMPLEMENT_DYNCREATE(CDuiEditorViewCode, CView)

CDuiEditorViewCode::CDuiEditorViewCode()
{
	m_bFirstLoading = TRUE;
	m_pUIManager = NULL;
	m_nTargetLine = -1;
	m_bAutoUpdateDesign = TRUE;
	m_bNeedUpdate = FALSE;
	m_bUpdateDesignWhileModified = TRUE;
	m_xmlParseResult.status = CDuiXmlParseResult::status_ok;

	m_dwLastClickCode = 0;
}

CDuiEditorViewCode::~CDuiEditorViewCode()
{
}

BEGIN_MESSAGE_MAP(CDuiEditorViewCode, CView)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_MESSAGE(WM_SCIWND_CLICK, OnSciClick)
	ON_MESSAGE(WM_SCIWND_MOUSEMOVE, OnSciMouseMove)
	ON_COMMAND(ID_EDIT_CUT, &CDuiEditorViewCode::OnEditCut)
	ON_UPDATE_COMMAND_UI(ID_EDIT_CUT, &CDuiEditorViewCode::OnUpdateEditCut)
	ON_COMMAND(ID_EDIT_COPY, &CDuiEditorViewCode::OnEditCopy)
	ON_UPDATE_COMMAND_UI(ID_EDIT_COPY, &CDuiEditorViewCode::OnUpdateEditCopy)
	ON_COMMAND(ID_EDIT_PASTE, &CDuiEditorViewCode::OnEditPaste)
	ON_UPDATE_COMMAND_UI(ID_EDIT_PASTE, &CDuiEditorViewCode::OnUpdateEditPaste)
	ON_WM_CONTEXTMENU()
	ON_COMMAND(ID_SCI_REFRESH, &CDuiEditorViewCode::OnEditRefresh)
	ON_COMMAND(ID_SCI_SELECT_ALL, &CDuiEditorViewCode::OnEditSelectAll)
	ON_COMMAND(ID_SCI_UPDATE_DESIGN, &CDuiEditorViewCode::OnSciUpdateDesign)
	ON_UPDATE_COMMAND_UI(ID_SCI_UPDATE_DESIGN, &CDuiEditorViewCode::OnUpdateSciUpdateDesign)
	ON_WM_ERASEBKGND()
	ON_COMMAND(ID_SCI_PARSE_XML, &CDuiEditorViewCode::OnSciParseXml)
	ON_COMMAND(ID_SCI_APPLY_DESIGN, &CDuiEditorViewCode::OnSciApplyDesign)
	ON_UPDATE_COMMAND_UI(ID_SCI_APPLY_DESIGN, &CDuiEditorViewCode::OnUpdateSciApplyDesign)
	ON_COMMAND(ID_SCI_WRAP_LINE, &CDuiEditorViewCode::OnSciWrapLine)
	ON_UPDATE_COMMAND_UI(ID_SCI_WRAP_LINE, &CDuiEditorViewCode::OnUpdateSciWrapLine)
	ON_COMMAND(ID_SCI_UPDATE_WHILE_MODIFY, &CDuiEditorViewCode::OnSciUpdateWhileModify)
	ON_UPDATE_COMMAND_UI(ID_SCI_UPDATE_WHILE_MODIFY, &CDuiEditorViewCode::OnUpdateSciUpdateWhileModify)
END_MESSAGE_MAP()


// CDuiEditorCode 绘图
inline CDuiEditorDoc* CDuiEditorViewCode::GetDocument() const
{ return reinterpret_cast<CDuiEditorDoc*>(m_pDocument); }

void CDuiEditorViewCode::OnDraw(CDC* pDC)
{
	CDocument* pDoc = GetDocument();
	// TODO: 在此添加绘制代码
}

BOOL CDuiEditorViewCode::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	return TRUE;
	return CView::OnEraseBkgnd(pDC);
}

// CDuiEditorCode 消息处理程序


int CDuiEditorViewCode::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  在此添加您专用的创建代码
	SetUIManager(GetDocument()->GetUIManager());
	GetUIManager()->_setDesignCode(this);
	CRect rectDummy;
	rectDummy.SetRect(0,0,100,100);
	if (!sci.Create(0, WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_CLIPCHILDREN, rectDummy, this, ID_SCI_WND))
	{
		AfxMessageBox(_T("create SciLexer window error."));
		return -1;      // 未能创建
	}
	sci.InitXML();
	sci.sci_UsePopup(FALSE);

	sci.SendEditor(SCI_STYLESETFONT, STYLE_DEFAULT, (LPARAM)(const char *)CDuiString((LPCTSTR)(g_cfg.strXmlFontName)).convert_to_utf8());
	sci.sci_StyleSetSize(STYLE_DEFAULT, g_cfg.nXmlFontSize);

	sci.sci_StyleSetBack(STYLE_DEFAULT, g_cfg.crXmlBkColor);
	sci.sci_StyleSetBack(STYLE_LINENUMBER, g_cfg.crXmlBkColor);
	sci.sci_StyleSetBack(STYLE_INDENTGUIDE, g_cfg.crXmlBkColor);
	for (int i = SCE_H_DEFAULT; i <= SCE_H_SGML_BLOCK_DEFAULT; i++)
	{
		sci.sci_StyleSetBack(i,	g_cfg.crXmlBkColor);
	}

	sci.sci_SetSelBack(STYLE_DEFAULT, g_cfg.crXmlSelBkColor);
	sci.sci_SetExtraDescent(g_cfg.nXmlLineSpace);
	sci.sci_SetExtraAscent(g_cfg.nXmlLineSpace);
	sci.sci_SetCaretLineBack(g_cfg.crXmlCaretLineBkColor);

	sci.execute(SCI_SETPROPERTY, reinterpret_cast<WPARAM>("lexer.xml.allow.scripts"), reinterpret_cast<LPARAM>("0"));
	return 0;
}

void CDuiEditorViewCode::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	//初始化打开的文档，不应该从xml中载入，因为手写的xml并不标准，容易产生定位错误。
	CString xmlfile = GetUIManager()->GetDocument()->m_strSessionFile;

	if(xmlfile.IsEmpty()) //应该是新建的文档
	{
		m_bAutoUpdateDesign = FALSE;
		sci.sci_SetText(GetUIManager()->GetDocument()->m_doc.ToStringUtf8());
		m_bAutoUpdateDesign = TRUE;
	}
	else //直接从文件中载入
	{
		m_bAutoUpdateDesign = FALSE;

		CFile file;
		if(file.Open(xmlfile, CFile::modeRead))
		{
			UINT buflen = (UINT)file.GetLength();

			char *pBuffer = new char[buflen + 1];
			file.Read((void *)pBuffer, buflen);
			pBuffer[buflen] = 0;
			sci.sci_SetText(pBuffer);
			delete []pBuffer;
			file.Close();
		}

		m_bAutoUpdateDesign = TRUE;
	}

// 	GetUIManager()->GetDocument()->SetModifiedFlag(FALSE);
 	sci.sci_SetSavePoint();
 	sci.sci_EmptyUndoBuffer(); //清理历史记录
}

void CDuiEditorViewCode::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 在此处添加消息处理程序代码
	if(!sci.GetSafeHwnd())	return;

	CRect rcClient;
	rcClient.DeflateRect(1,1,1,1);
	GetClientRect(rcClient);
	sci.MoveWindow(rcClient);
}



void CDuiEditorViewCode::LoadDocument()
{
#ifdef _DEBUG
	InsertMsg(_T("LoadDocument"));
#endif
	CDuiEditorDoc *pDoc = (CDuiEditorDoc *)GetDocument();

	//初始化打开的文档，不应该从xml中载入，因为手写的xml并不标准，容易产生定位错误。
	m_bAutoUpdateDesign = FALSE;
	sci.sci_ClearTextAll();
	sci.sci_InsertText(0, pDoc->m_doc.ToStringUtf8());
	m_bAutoUpdateDesign = TRUE;

	if(m_nTargetLine >= 0)
	{
		int line = m_nTargetLine;
		int lineposbegin = sci.sci_PositionFromLine(line);
		int lineposend = sci.sci_GetLineEndPosition(line);

		//想办法居中
		int firstline = sci.sci_GetFirstVisibleLine();
		int lastline = firstline + sci.sci_LineSonScreen();
		int centerline = firstline + (lastline - firstline)/2;
		if(line < centerline)
			sci.sci_LineScroll(0, line - centerline);
		else
			sci.sci_LineScroll(0, line - centerline);

		sci.sci_SetSel(lineposend, lineposbegin);

		m_nTargetLine = -1;
	}
}

BOOL CDuiEditorViewCode::ApplyDocument()
{
	m_nTargetLine = sci.sci_GetCurLine();

	CStringA strTextUtf8;
	sci.sci_GetTextAll(strTextUtf8);
	CString strText = CDuiString(CDuiStringUtf8((LPCSTR)(strTextUtf8))).GetData();

	//尝试解析修改后的xml文档
// 	tinyxml2::XMLDocument xml;
// 	tinyxml2::XMLError err = xml.LoadBuffer(strTextUtf8, strTextUtf8.GetLength());
// 	if(xml.Error())
// 	{
// 		CStringA strMsg;
// 		strMsg.Format("解析错误: \r\nErrorID:  %d \r\nErrorName:  %s \r\n\r\n错误所在行:  %d", 
// 			xml.ErrorID(), xml.ErrorIDToName(err), xml.GetErrorLineNum());
// 		::MessageBoxA(NULL, strMsg, "XML ERROR", MB_OK);
// 		return FALSE;
// 	}

	CDuiXmlDocument doc;
	CDuiXmlParseResult ret = doc.load_string(strText);
	if(ret.status != CDuiXmlParseResult::status_ok)
	{
		CString temp;
		int row = sci.sci_LineFromPosition(ret.offset);
		int col = ret.offset - sci.sci_PositionFromLine(row);
		temp.Format(_T("解析错误: \r\n行: %d \r\n列: %d \r\n位置: %d \r\n错误信息: %s"), 
			row+1, col+1,
			ret.offset, 
			CDuiString(ret.description()).GetData());
		AfxMessageBox(temp);
		return FALSE;
	}

	//更新到主框架
	// Clear the tracker before replacing the XML document, otherwise it
	// keeps CDuiXmlNode / control pointers into the freed old document.
	GetUIManager()->GetUiTracker()->RemoveAll();
	CDuiEditorDoc *pDoc = (CDuiEditorDoc *)GetDocument();
	pDoc->m_doc.load_string(strText);

	GetUIManager()->GetTreeView()->InitTreeContent();
	GetUIManager()->GetDesignView()->InitView();
	//pDoc->SetModifiedFlag(TRUE);
	return TRUE;
}

BOOL CDuiEditorViewCode::UpdateDocument()
{
	CStringA strTextUtf8;
	sci.sci_GetTextAll(strTextUtf8);
	CString strText = CDuiString(CDuiStringUtf8((LPCSTR)(strTextUtf8))).GetData();

	CDuiXmlDocument xml;
	CDuiXmlParseResult ret = xml.load_string(strText);
	if(ret.status != CDuiXmlParseResult::status_ok)
	{
		CString temp;
		int row = sci.sci_LineFromPosition(ret.offset);
		int col = ret.offset - sci.sci_PositionFromLine(row);
		temp.Format(_T("解析错误: \r\n行: %d \r\n列: %d \r\n位置: %d \r\n错误信息: %s"), 
			row+1, col+1,
			ret.offset, 
			CDuiString(ret.description()).GetData());
		AfxMessageBox(temp);
		return FALSE;
	}

	CSciXmlParse parse;
	parse.SetUIManager(GetUIManager());
	parse.Parse(GetUIManager()->GetDocument()->m_doc, xml);

	//重新计算控件大小，并且刷新Tracker
	GetUIManager()->GetUiFrom()->SetPos(GetUIManager()->GetUiFrom()->GetPos());
	GetUIManager()->GetUiTracker()->RefreshRect();

	GetUIManager()->GetDocument()->SetModifiedFlag(TRUE);
	//sci.sci_SetSavePoint();
	return TRUE;
}

void CDuiEditorViewCode::SelectXmlNode(CControlUI *pControl)
{
	//切换到行，设计界面中选中的控件
	CDuiXmlNode node(pControl->GetTag());
	SelectXmlNode(node);
}

void CDuiEditorViewCode::SelectXmlNode(CDuiXmlNode node)
{
	//文档有变动，重新载入一次
	if(m_bNeedUpdate)
	{
		AfxMessageBox(_T("XML文档已修改，可能无法定位控件在文档中的位置。 请先提交更新。"));
	}

	if(node)
	{
		int lineposbegin = node.get_open_start_pos();
		int lineposend = node.get_open_end_pos();
		int line = sci.sci_LineFromPosition(lineposbegin);

		//想办法居中
		int firstline = sci.sci_GetFirstVisibleLine();
		int lastline = firstline + sci.sci_LineSonScreen();
		int centerline = firstline + (lastline - firstline)/2;
		if(line < centerline)
			sci.sci_LineScroll(0, line - centerline);
		else
			sci.sci_LineScroll(0, line - centerline);

		sci.sci_SetSel(lineposend, lineposbegin);
	}

#ifdef _DEBUG
//	InsertMsgV(_T("node:%s, open_start_pos=%d, open_end_pos=%d, close_start_pos=%d, close_end_pos=%d"), 
//		node.name(), node.get_open_start_pos(), node.get_open_end_pos(), node.get_close_start_pos(), node.get_close_end_pos());
#endif
}

void CDuiEditorViewCode::AddNode(CDuiXmlNode node)
{
	m_bAutoUpdateDesign = FALSE;
	CSciXmlWriter w(&sci);
	w.AddNode(node);
	m_bAutoUpdateDesign = TRUE;
}

void CDuiEditorViewCode::DeleteNode(CDuiXmlNode node)
{
	m_bAutoUpdateDesign = FALSE;
	CSciXmlWriter w(&sci);
	w.DeleteNode(node);
	m_bAutoUpdateDesign = TRUE;
}

void CDuiEditorViewCode::AddAttribute(CDuiXmlNode node, CDuiXmlAttribute attr)
{
	m_bAutoUpdateDesign = FALSE;
	CSciXmlWriter w(&sci);
	w.AddAttribute(node, attr);
	m_bAutoUpdateDesign = TRUE;
}

void CDuiEditorViewCode::ModifyAttribute(CDuiXmlNode node, CDuiXmlAttribute attr)
{
	m_bAutoUpdateDesign = FALSE;
	CSciXmlWriter w(&sci);
	w.ModifyAttribute(node, attr);
	m_bAutoUpdateDesign = TRUE;
}

void CDuiEditorViewCode::DeleteAttribute(CDuiXmlNode node, CDuiXmlAttribute attr)
{
	m_bAutoUpdateDesign = FALSE;
	CSciXmlWriter w(&sci);
	w.DeleteAttribute(node, attr);
	m_bAutoUpdateDesign = TRUE;
}

BOOL CDuiEditorViewCode::SelectControlUI(int pos, CDuiXmlNode node)
{
	CUIManager *pManager = GetUIManager();

	if((pos>=node.get_open_start_pos() && pos<=node.get_open_end_pos()) ||
		(pos>=node.get_close_start_pos() && pos<=node.get_close_end_pos()))
	{
		CControlUI *pControl = (CControlUI *)node.get_tag();
		GetUIManager()->SelectItem(pControl);
		GetUIManager()->EnsureVisible(node);
		GetUIManager()->GetTreeView()->SelectXmlNode(node);

		//切换左边控件树
		CMainFrame *pMain = (CMainFrame *)AfxGetMainWnd();
		if(!pMain->m_wndControl.IsPaneVisible())
		{
			pMain->m_wndControl.ShowPane(TRUE, TRUE, TRUE);
		}
		
#ifdef _DEBUG
//		InsertMsgV(_T("node:%s, open_start_pos=%d, open_end_pos=%d, close_start_pos=%d, close_end_pos=%d"), 
//			node.name(), node.get_open_start_pos(), node.get_open_end_pos(), node.get_close_start_pos(), node.get_close_end_pos());
#endif
		for (CDuiXmlAttribute attr=node.first_attribute(); attr; attr=attr.next_attribute())
		{
			if(pos >= attr.get_name_start_pos() && pos <= attr.get_value_end_pos()+1)
			{
#ifdef _DEBUG
//				InsertMsgV(_T("attr: %s, name_start_pos=%d, name_end_pos=%d, value_start_pos=%d, value_end_pos=%d"), 
//					attr.name(), attr.get_name_start_pos(), attr.get_name_end_pos(), attr.get_value_start_pos(), attr.get_value_end_pos());
#endif
				continue;
			}
		}
		
		return TRUE;
	}

	for (CDuiXmlNode nd=node.first_child(); nd; nd=nd.next_sibling())
	{
		if(SelectControlUI(pos, nd))
			return TRUE;
	}
	
	return FALSE;
}

LRESULT CDuiEditorViewCode::OnSciClick(WPARAM WParam, LPARAM LParam)
{
	m_dwLastClickCode = GetTickCount();
	if(GetUIManager()->GetSplitterMode() == SPLIT_CODE)
		return 0;

	//点击文档内容时，同时选中设计界面中的控件 以及 树控件
	int pos = (int)WParam;

	CDuiXmlNode node = GetDocument()->m_doc.first_child();
	if(node.type() == ui_node_declaration)
	{
		if((pos>=node.get_open_start_pos() && pos<=node.get_open_end_pos()) ||
			(pos>=node.get_close_start_pos() && pos<=node.get_close_end_pos()))
		{
#ifdef _DEBUG
//			InsertMsgV(_T("node:%s, open_start_pos=%d, open_end_pos=%d, close_start_pos=%d, close_end_pos=%d"), 
//				node.name(), node.get_open_start_pos(), node.get_open_end_pos(), node.get_close_start_pos(), node.get_close_end_pos());
#endif
			for (CDuiXmlAttribute attr=node.first_attribute(); attr; attr=attr.next_attribute())
			{
				if(pos >= attr.get_name_start_pos() && pos <= attr.get_value_end_pos()+1)
				{
#ifdef _DEBUG
//					InsertMsgV(_T("attr: %s, name_start_pos=%d, name_end_pos=%d, value_start_pos=%d, value_end_pos=%d"), 
//						attr.name(), attr.get_name_start_pos(), attr.get_name_end_pos(), attr.get_value_start_pos(), attr.get_value_end_pos());
#endif
					continue;
				}
			}
			return 0;
		}
	}

	CDuiXmlNode root = GetDocument()->m_doc.child("Window");
	SelectControlUI(pos, root);
	return 0;
}

LRESULT CDuiEditorViewCode::OnSciMouseMove(WPARAM WParam, LPARAM LParam)
{
	CPoint pt;
	::GetCursorPos(&pt);
	::ScreenToClient(sci.GetSafeHwnd(), &pt);

	int pos = sci.sci_PostionFromPoint(pt.x, pt.y);
	int row = sci.sci_LineFromPosition(pos);
	int col = pos - sci.sci_PositionFromLine(row);

	CMainFrame *pMain = (CMainFrame *)AfxGetMainWnd();
	CString temp;
	temp.Format(_T("%d"), pos);
	pMain->m_wndStatusBar.SetPaneTextByID(ID_INDICATOR_CURSOR_POS, temp);
//	pMain->m_wndStatusBar.SetPaneTextByID(ID_INDICATOR_CURSOR_POS, _T(""));
	return 0;
}

void CDuiEditorViewCode::UpdateFrameStatus()
{
	CMainFrame *pFrame = (CMainFrame *)AfxGetMainWnd();
	int curLine = sci.sci_GetCurLine();
	int curPos = sci.sci_GetCurrentPos();

	if(m_bUpdateDesignWhileModified)
		pFrame->m_wndStatusBar.SetXmlUpdateStatus(!m_bNeedUpdate);
	else
		pFrame->m_wndStatusBar.SetXmlUpdateStatus(m_xmlParseResult.status == CDuiXmlParseResult::status_ok);

	CString temp;
	temp.Format(_T("行: %d"), curLine+1);
	pFrame->m_wndStatusBar.SetPaneTextByID(ID_INDICATOR_LINE, temp);

	int col = curPos - sci.sci_PositionFromLine(curLine);
	temp.Format(_T("列: %d"), col);
	pFrame->m_wndStatusBar.SetPaneTextByID(ID_INDICATOR_COL, temp);

	temp.Format(_T("位置: %d"), curPos);
	pFrame->m_wndStatusBar.SetPaneTextByID(ID_INDICATOR_CURRENT_POS, temp);

	temp.Format(_T("总长度: %d"), sci.sci_GetLength());
	pFrame->m_wndStatusBar.SetPaneTextByID(ID_INDICATOR_LENGTH, temp);

	temp.Format(_T("总行数: %d"), sci.sci_GetLineCount());
	pFrame->m_wndStatusBar.SetPaneTextByID(ID_INDICATOR_TOTAL_LINE, temp);
}

BOOL CDuiEditorViewCode::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{

	NMHDR *phDR;
	phDR = (NMHDR*)lParam;

	if (phDR == NULL || phDR->hwndFrom != sci.m_hWnd)
	{
		return CWnd::OnNotify(wParam, lParam, pResult);
	}

	//输入"<",  列出Control
	//输入"<x",  列出包含'x'的Control
	//输入"</", 反括号, 回溯寻找未封闭的左括号, 自动列出未封闭的控件名
	//<Control a, 找到Control名 列出Control的属性列表


	SCNotification *pMsg = (SCNotification*)lParam;
	sci.OnParentNotify(pMsg);

	switch (pMsg->nmhdr.code)
	{
	case SCK_BACK:
		{
			//InsertMsg(_T("SCK_BACK"));
		}
		break;
	case SCN_CHARADDED:	//输入字符
		{
			//while input char is enter, auto indentation
			int lineEndings = sci.sci_GetEolMode();
			if((lineEndings==SC_EOL_CRLF && pMsg->ch=='\n') || (lineEndings==SC_EOL_LF  && pMsg->ch=='\n') || (lineEndings==SC_EOL_CR  && pMsg->ch=='\r'))
			{	
				int tabWidth = sci.sci_GetTabWidth();
				int pos = sci.sci_GetCurrentPos();
				int line = sci.sci_LineFromPosition(pos);	
				int lineIndent = sci.sci_GetLineIndentation(line-1);
				int tabcount = lineIndent / tabWidth;
				if(line > 1)
				{
					for (int i=0; i<tabcount; i++)
					{
						pos = sci.sci_GetCurrentPos();
						sci.sci_InsertText(pos, "\t");
						sci.sci_GoToPos(pos+1);
					}
				}
			}
			else if(pMsg->ch == '<' || pMsg->ch == '/')
			{
				AutoCompleteNode(_T(""));
			}
			else if(pMsg->ch == ' ')
			{
				std::vector<CString> properties;
				AutoCompleteProperty(GetNodeName(), TEXT(""), &properties);

				CString propertiesName;

#ifdef USE_CPP_VER_11
				for (auto& it : properties)
				{
					propertiesName += it + _T(" ");
				}
#else
				for (std::vector<CString>::iterator it=properties.begin(); it!=properties.end(); it++)
				{
					propertiesName += (*it) + _T(" ");
				}
#endif

				if (!propertiesName.IsEmpty()) {
					sci.sci_AutocShow(0, CDuiString((LPCTSTR)(propertiesName)).convert_to_utf8());
				}
			}
			else if(pMsg->ch == '>')
			{
			}
			else if(pMsg->ch == '=')
			{

			}
			else if(pMsg->ch == '"')
			{

			}
			else
			{
				int pos = sci.sci_GetCurrentPos();
				int startPos = sci.sci_WordStartPosition(pos-1, TRUE);
				int endPos = sci.sci_WordEndPosition(pos-1, TRUE);

				CStringA objectNameA;
				sci.sci_GetTextRange(startPos, endPos, objectNameA);

				CStringA strLeftA;
				sci.sci_GetTextRange(startPos-1, startPos, strLeftA);
				if(strLeftA == '<' || strLeftA == '/')
				{
					AutoCompleteNode(CDuiString(CDuiStringUtf8((LPCSTR)(objectNameA))).GetData());
				}
				else
				{
					std::vector<CString> properties;
					AutoCompleteProperty(GetNodeName(), CDuiString(CDuiStringUtf8((LPCSTR)(objectNameA))).GetData(), &properties);

					CString propertiesName;

#ifdef USE_CPP_VER_11
					for (auto& it : properties)
					{
						propertiesName += it + _T(" ");
					}
#else
					for (std::vector<CString>::iterator it=properties.begin(); it!=properties.end(); it++)
					{
						propertiesName += (*it) + _T(" ");
					}
#endif

					if (!propertiesName.IsEmpty()) {
						sci.sci_AutocShow(0, CDuiString((LPCTSTR)(propertiesName)).convert_to_utf8());
					}
				}
			}			
		}
		break;
	case SCN_MODIFIED:
		{
			//InsertMsg(_T("SCN_MODIFIED"));
			if( (pMsg->modificationType & SC_MOD_INSERTTEXT) || (pMsg->modificationType & SC_MOD_DELETETEXT) )
				GetUIManager()->GetDocument()->SaveBackupFile();
			if(m_bAutoUpdateDesign && 
				((pMsg->modificationType & SC_MOD_INSERTTEXT) || (pMsg->modificationType & SC_MOD_DELETETEXT)) )
			{
				//InsertMsg(_T("SCN_MODIFIED"));
				CStringA strTextUtf8;
				sci.sci_GetTextAll(strTextUtf8);
				CString strText = CDuiString(CDuiStringUtf8((LPCSTR)(strTextUtf8))).GetData();
				CDuiXmlDocument xml;
				m_xmlParseResult = xml.load_string(strText);

				//尝试实时提交修改
				if(m_bUpdateDesignWhileModified && 
					((GetUIManager()->GetSplitterMode() == SPLIT_UPDOWN) || (GetUIManager()->GetSplitterMode() == SPLIT_LEFTRIGHT)) )
				{
					m_bNeedUpdate = TRUE;

					if(m_xmlParseResult.status == CDuiXmlParseResult::status_ok)
					{
						CSciXmlParse parse;
						parse.SetUIManager(GetUIManager());
						parse.Parse(GetUIManager()->GetDocument()->m_doc, xml);

						//重新计算控件大小，并且刷新Tracker
						GetUIManager()->GetUiFrom()->SetPos(GetUIManager()->GetUiFrom()->GetPos());
						GetUIManager()->GetUiTracker()->RefreshRect();
						m_bNeedUpdate = FALSE;
					}
				}
			}
		}
		break;
	case SCN_SAVEPOINTREACHED:	//文件被保存
		{
			//InsertMsg(_T("SCN_SAVEPOINTREACHED"));
			GetUIManager()->GetDocument()->SetModifiedFlag(FALSE);
		}
		break;
	case SCN_SAVEPOINTLEFT: //文件被修改
		{
			//InsertMsg(_T("SCN_SAVEPOINTLEFT"));
			//第一次载入文件不做标记
			if(m_bFirstLoading) 
			{
				m_bFirstLoading = FALSE;
				sci.sci_SetSavePoint();
			}
			else GetUIManager()->GetDocument()->SetModifiedFlag(TRUE);
		}
		break;
	case SCN_UPDATEUI:
		{	
			braceMatch();
			XmlMatchedTagsHighlighter xmlTagMatchHiliter(&sci, this);
			xmlTagMatchHiliter.tagMatch(true);
			UpdateFrameStatus();
		}
		break;
	case SCN_AUTOCSELECTION:
		{
			int pos = sci.sci_GetCurrentPos();
			int charpos = pos - 1;

			//如果只按空格，在弹出的选择框里面直接选取，pos不能减一。
			char ch = sci.sci_GetCharAt(pos);
			if(ch == ' ' || ch == '	')
			{
				charpos = pos;
			}

			int startPos = sci.sci_WordStartPosition(charpos, TRUE);
			int endPos = sci.sci_WordEndPosition(charpos, TRUE);
			CStringA strSelected;
			sci.sci_AutocGetCurrentText(strSelected);

			sci.sci_SetTargetStart(startPos);
			sci.sci_SetTargetEnd(endPos);
			sci.sci_ReplaceTarget(-1, strSelected);
			sci.sci_GoToPos(startPos + strSelected.GetLength());

			//判断当前编辑的是不是属性。 如果是属性，考虑把 ="" 自动补全。
			char ch2 = sci.sci_GetCharAt(startPos-1);
			if(ch2 != '<' && ch2 != '/')
			{
				pos = sci.sci_GetCurrentPos();
				if(sci.sci_GetCharAt(pos+1) != '=') //如果属性后面没有 “=”，自动补上
				{
					sci.sci_SetTargetStart(pos);
					sci.sci_SetTargetEnd(pos);
					sci.sci_ReplaceTarget(-1, "=\"\"");
					sci.sci_GoToPos(pos+2);
				}
			}

			sci.sci_AutocCancel(); //不使用默认的插人
			return TRUE;
		}
		break;
	case SCN_FOCUSOUT:
//		InsertMsg(_T("SCN_FOCUSOUT"));
		if(GetTickCount() - m_dwLastClickCode < 500)
		{
			sci.sci_SetFocus(TRUE);
		}
		break;
	}	
	return __super::OnNotify(wParam, lParam, pResult);
}

CString CDuiEditorViewCode::GetNodeName()
{
	CString strRet;
	int pos = sci.sci_GetCurrentPos();

	CStringA strText;
	sci.sci_GetTextRange(0, pos, strText);
	int nSpacePos = -1;
	for (int i=strText.GetLength()-1; i>=0; i--)
	{
		if(strText[i] == ' ')
		{
			nSpacePos = i;
		}
		else if(strText[i] == '<')
		{
			int nodePos = i-1;
			if(nSpacePos >= 0)
			{
				CStringA strRetA;
				sci.sci_GetTextRange(nodePos+2, nSpacePos, strRetA);
				//InsertMsg(CStringToolExt::CStrA2CStrW(strRetA));
				strRet = CDuiString(CDuiStringUtf8((LPCSTR)(strRetA))).GetData();
				break;
			}
		}
	}


	//InsertMsg(CStringToolExt::CStrA2CStrW(strText));

	return strRet;
}

void CDuiEditorViewCode::AutoCompleteNode(CString objectName)		//自动完成控件名
{
	CString strShow;

	objectName.MakeUpper();

	for (CDuiXmlNode node=g_duiProp.GetRoot().first_child(); node; node=node.next_sibling())
	{
		CString nodeName = node.name().GetData();
		nodeName.MakeUpper();
		if(nodeName.Find(objectName) >= 0)
		{
			strShow += node.name().GetData();
			strShow += _T(" ");
		}
	}

	if(!strShow.IsEmpty())
	{
		sci.sci_AutocShow(0, CDuiString((LPCTSTR)(strShow)).convert_to_utf8());
	}
}

void CDuiEditorViewCode::AutoCompleteProperty(CString objectName, CString AttrName, std::vector<CString>* PtrProperties) {
	CDuiXmlNode node = g_duiProp.FindControl(objectName);

	for (CDuiXmlNode nodeAttr = node.first_child(); nodeAttr; nodeAttr = nodeAttr.next_sibling())
	{
		CString className = nodeAttr.attribute("name").value().GetData();

		auto FindPropertiesName = [className](const CString& name) {
			return name == className;
		};

		if (AttrName.IsEmpty())
		{
			if (!std::any_of(PtrProperties->begin(), PtrProperties->end(), FindPropertiesName))
			{
				PtrProperties->emplace_back(className);
			}
		}
		else
		{
			CString strClass = className;
			strClass.MakeUpper();
			AttrName.MakeUpper();
			if (strClass.Find(AttrName) >= 0)
			{
				if (!std::any_of(PtrProperties->begin(), PtrProperties->end(), FindPropertiesName))
				{
					PtrProperties->emplace_back(className);
				}
			}
		}
	}

	CString parentName = node.attribute("parent").as_string().GetData();
	if (!parentName.IsEmpty())
	{
		AutoCompleteProperty(parentName, AttrName, PtrProperties);
	}
}

void CDuiEditorViewCode::findMatchingBracePos(int & braceAtCaret, int & braceOpposite)
{
	int caretPos = sci.sci_GetCurrentPos();
	braceAtCaret = -1;
	braceOpposite = -1;
	TCHAR charBefore = '\0';

	int lengthDoc = sci.sci_GetLength();

	if ((lengthDoc > 0) && (caretPos > 0))
	{
		charBefore = sci.sci_GetCharAt(caretPos - 1);
	}
	// Priority goes to character before caret
	if (charBefore && _tcschr(TEXT("[](){}\"\""), charBefore))
	{
		braceAtCaret = caretPos - 1;
	}

	if (lengthDoc > 0  && (braceAtCaret < 0))
	{
		// No brace found so check other side
		TCHAR charAfter = sci.sci_GetCharAt(caretPos);
		if (charAfter && _tcschr(TEXT("[](){}\"\""), charAfter))
		{
			braceAtCaret = caretPos;
		}
	}
	if (braceAtCaret >= 0)
		braceOpposite = sci.sci_BraceMatch(braceAtCaret, 0);
}

bool CDuiEditorViewCode::braceMatch()
{
	int braceAtCaret = -1;
	int braceOpposite = -1;
	findMatchingBracePos(braceAtCaret, braceOpposite);

	if ((braceAtCaret != -1) && (braceOpposite == -1))
	{
		sci.sci_BraceBadLight(braceAtCaret);
		sci.sci_SetHighlightGuide(0);
	}
	else
	{
		sci.sci_BraceHighlight(braceAtCaret, braceOpposite);

		if (sci.sci_GetIndentationGuides())
		{
			int columnAtCaret = sci.sci_GetColumn(braceAtCaret);
			int columnOpposite = sci.sci_GetColumn(braceOpposite);
			sci.sci_SetHighlightGuide((columnAtCaret < columnOpposite)?columnAtCaret:columnOpposite);
		}
	}
	return (braceAtCaret != -1);
}

bool CDuiEditorViewCode::BraceHighLightAttributes(int attrbegin, int attrend, int openTagTailLen)
{
	bool highlightAttr = false;

	int pos = sci.sci_GetCurrentPos();

	//当前光标点击在某个属性上
#ifdef _DEBUG
	// 	CStringA temp;
	// 	sci_GetTextRange(attrbegin, attrend, temp);
	// 	InsertMsg(CDuiString(temp).GetData());
#endif
	//先找双引号，然后在双引号里面寻找单引号
	int findpos1 = 0; 
	int findpos2 = 0;
	sci.sci_SetTargetStart(attrbegin);
	sci.sci_SetTargetEnd(attrend);
	findpos1 = sci.sci_SearchInTarget(1, "\"");

	sci.sci_SetTargetStart(findpos1+1);
	sci.sci_SetTargetEnd(attrend);
	findpos2 = sci.sci_SearchInTarget(1, "\"");

	if(findpos1 >= 0 && findpos2 >= 0)
	{
		sci.sci_BraceHighlight(findpos1, findpos2);
		highlightAttr = true;
	}
	else if((findpos1 >=0 && findpos2 < 0) || (findpos1 <0 && findpos2 >= 0) )
	{
		if(findpos1 > 0) sci.sci_BraceBadLight(findpos1);
		if(findpos2 > 0) sci.sci_BraceBadLight(findpos2);
		highlightAttr = true;
		return highlightAttr;
	}

#ifdef _DEBUG
	// 	sci_GetTextRange(findpos1+1, findpos2, temp);
	// 	InsertMsg(CDuiString(temp).GetData());
#endif

	//检查双引号内部的单引号匹配
	int findpos3 = findpos1+1; 
	int findpos4 = 0;
	int bracebegin = -1;
	int braceend = -1;
	while (true)
	{
		sci.sci_SetTargetStart(findpos3);
		sci.sci_SetTargetEnd(findpos2);
		findpos3 = sci.sci_SearchInTarget(1, "\'");
		if(findpos3 < 0)
			break;

		sci.sci_SetTargetStart(findpos3+1);
		sci.sci_SetTargetEnd(findpos2);
		findpos4 = sci.sci_SearchInTarget(1, "\'");
		if(findpos4 < 0) //匹配失败
		{
			sci.sci_BraceBadLight(findpos3);
			bracebegin = -1;
			braceend = -1;
			highlightAttr = true;
			break;
		}

		if(pos >= findpos3 && pos <= findpos4)
		{
			bracebegin = findpos3;
			braceend = findpos4;
		}

		findpos3 = findpos4+1;
	}

	if(bracebegin >= 0 && braceend >= 0)
	{
		sci.sci_BraceHighlight(bracebegin, braceend);
		highlightAttr = true;
	}
	return highlightAttr;
}

BOOL CDuiEditorViewCode::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此添加专用代码和/或调用基类
	cs.dwExStyle |= WS_EX_CLIENTEDGE;
	cs.style &= ~WS_BORDER;
	cs.lpszClass = AfxRegisterWndClass(CS_HREDRAW|CS_VREDRAW|CS_DBLCLKS, 
		::LoadCursor(NULL, IDC_ARROW), reinterpret_cast<HBRUSH>(COLOR_WINDOW+1), NULL);

	return CView::PreCreateWindow(cs);
}

void CDuiEditorViewCode::OnActivateView(BOOL bActivate, CView* pActivateView, CView* pDeactiveView)
{
	//if(bActivate) InsertMsg(_T("CDuiEditorViewCode::OnActivateView"));

	/*
	CMainFrame *pMain = (CMainFrame *)AfxGetMainWnd();

	if(bActivate && pActivateView==this && pDeactiveView!=this)
	{
		pMain->m_wndControl.SetActiveTreeView(GetUIManager()->GetTreeView());
		pMain->m_wndProperty.SetActivePropList(GetUIManager()->GetPropList());

		if(GetUIManager()->GetSplitterMode() == SPLIT_CODE)
		{
			pMain->HideAllPane();
		}

		//InsertMsg(_T("OnActivateCode"));
	}
	*/
	CView::OnActivateView(bActivate, pActivateView, pDeactiveView);
}

//////////////////////////////////////////////////////////////////////////
void CDuiEditorViewCode::OnContextMenu(CWnd* /*pWnd*/, CPoint point)
{
	CPoint pt = point;
	ScreenToClient(&pt);

	CMenu popmenu;
	popmenu.LoadMenu(IDR_MENU_DESIGN_CODE);
	
#ifndef _DEBUG
	CMenu *pMenu = popmenu.GetSubMenu(0);
	pMenu->DeleteMenu(ID_SCI_PARSE_XML, MF_BYCOMMAND);
#endif
	theApp.GetContextMenuManager()->ShowPopupMenu(popmenu.GetSubMenu(0)->m_hMenu, point.x, point.y, AfxGetMainWnd(), TRUE);
}


void CDuiEditorViewCode::OnEditCut()
{
	sci.sci_Cut();
}


void CDuiEditorViewCode::OnUpdateEditCut(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(sci.sci_CanCut());
}


void CDuiEditorViewCode::OnEditCopy()
{
	sci.sci_Copy();
}


void CDuiEditorViewCode::OnUpdateEditCopy(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(sci.sci_CanCopy());
}

void CDuiEditorViewCode::OnEditPaste()
{
	sci.sci_Paste();
}


void CDuiEditorViewCode::OnUpdateEditPaste(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(sci.sci_CanPaste());
}


void CDuiEditorViewCode::OnEditRefresh()
{
	LoadDocument();
	UpdateDocument();
}


void CDuiEditorViewCode::OnEditSelectAll()
{
	sci.sci_SelectAll();
}


void CDuiEditorViewCode::OnSciUpdateDesign()
{
	UpdateDocument();
}

void CDuiEditorViewCode::OnUpdateSciUpdateDesign(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(m_bNeedUpdate);
}


void CDuiEditorViewCode::OnSciParseXml()
{
	return;
}

void CDuiEditorViewCode::OnSciApplyDesign()
{
	m_nTargetLine = sci.sci_GetCurLine();
	ApplyDocument();
}


void CDuiEditorViewCode::OnUpdateSciApplyDesign(CCmdUI *pCmdUI)
{
	// TODO: 在此添加命令更新用户界面处理程序代码
}


void CDuiEditorViewCode::OnSciWrapLine()
{
	BOOL bAutoWrapLine = sci.sci_GetWrapMode() != SC_WRAP_NONE;

	g_cfg.bAutoWrapLine = !bAutoWrapLine;
	g_cfg.SaveConfig();

	if(g_cfg.bAutoWrapLine)
		sci.sci_SetWrapMode(SC_WRAP_WORD);
	else
		sci.sci_SetWrapMode(SC_WRAP_NONE);
}


void CDuiEditorViewCode::OnUpdateSciWrapLine(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(sci.sci_GetWrapMode() != SC_WRAP_NONE);
}


void CDuiEditorViewCode::OnSciUpdateWhileModify()
{
	m_bUpdateDesignWhileModified = !m_bUpdateDesignWhileModified;
}


void CDuiEditorViewCode::OnUpdateSciUpdateWhileModify(CCmdUI *pCmdUI)
{
	pCmdUI->SetCheck(m_bUpdateDesignWhileModified);
}

