#include "StdAfx.h"
#include "MainFrame.h"

#include "Dialog1.h"
#include "Dialog2.h"
#include "FormAdvanceControl.h"
#include "FormSciEditor.h"
#include "FormGridList.h"

static const int kDpiScales[] = { 100, 125, 150, 175, 200, 225, 250, 275, 300, 350, 400, 450, 500 };

CMainFrame::CMainFrame(void)
{
	AttachVirtualForm(new CFormAdvanceControl);
	AttachVirtualForm(new CFormSciEditor);
	AttachVirtualForm(new CFormTest);
	AttachVirtualForm(new CFormGridList);
	m_bCheckmenu_cmd_2 = TRUE;
	m_bCheckmenu_cmd_22 = TRUE;
	m_bCheckmenu_cmd_41 = TRUE;
	m_bCheckmenu_cmd_42 = FALSE;
	m_nMenuSelected = 0;

	m_pMenuWnd = NULL;
}


CMainFrame::~CMainFrame(void)
{
	//if(m_pMenuWnd){ delete m_pMenuWnd; m_pMenuWnd = NULL; }
}

void CMainFrame::Notify(TNotifyUI& msg)
{
	CString className = msg.pSender->GetClass();
	CString ControlName = msg.pSender->GetName();
	CString EventName = msg.sType;

// 	if(ControlName != _T("msgwnd_frame"))
// 	{
// 		CString strText;
// 		strText.Format(_T("Notify: class='%s' name='%s' msg='%s'"), className, ControlName, EventName);
// 		InsertMsgUI(strText);
// 	}

	__super::Notify(msg);
}

void CMainFrame::InitWindow()
{
	CControlUI *pRoot = GetManager()->GetRoot();

	//OpenZip(_T(""), NULL);
	//绑定控件指针
	//UI_BINDCONTROL(CImageBoxUI, m_pImageBox, _T("imagebox_1"));
	UI_BINDCONTROL(CProgressUI, m_pProgress1, _T("progress_1"));
	UI_BINDCONTROL(CProgressUI, m_pProgress2, _T("progress_2"));

	//进度条
	m_pProgress1->SetTimer(1, 200);
	m_pProgress2->SetTimer(1, 200);

	CDuiString strText;
	strText += _T("\r\n我");
	strText += _T("\r\n我是");
	strText += _T("\r\n我是字");
	strText += _T("\r\n我是字幕");
	strText += _T("\r\n我是字幕，");
	strText += _T("\r\n我是字幕，我");
	strText += _T("\r\n我是字幕，我是");
	strText += _T("\r\n我是字幕，我是字");
	strText += _T("\r\n我是字幕，我是字幕");
	CControlUI *pRoll1 = FindControl(_T("rolltext_1"));
	CControlUI *pRoll2 = FindControl(_T("rolltext_2"));
	CControlUI *pRoll3 = FindControl(_T("rolltext_3"));
	CControlUI *pRoll4 = FindControl(_T("rolltext_4"));
	pRoll1->SetText(pRoll1->GetText() + strText);
	pRoll2->SetText(pRoll2->GetText() + strText);
	pRoll3->SetText(pRoll3->GetText() + strText);
	pRoll4->SetText(pRoll4->GetText() + strText);

	CDuiString str1 = CLangManagerUI::GetString(1);
	CDuiString str2 = CLangManagerUI::GetStringExtra(1);

	GetManager()->SetDPI(GetManager()->GetDPIObj()->GetMainMonitorDPI());
}

bool CMainFrame::OnCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return false;
}

//响应菜单命令
bool CMainFrame::OnMenuCommand(const MenuCmd *cmd)
{
	CString str;

	str.Format(_T("你点击了菜单: name=%s, text=%s"), cmd->szName, cmd->szText);
	InsertMsgUI(str);

	for (int i = 0; i < (int)(sizeof(kDpiScales) / sizeof(kDpiScales[0])); ++i)
	{
		CString sName;
		sName.Format(_T("dpi_%d"), kDpiScales[i]);
		if (IsMenuCommand(cmd, sName))
		{
			GetManager()->SetDPI(MulDiv(kDpiScales[i], 96, 100));
			GetManager()->ResetDPIAssets();
			return true;
		}
	}
	if(IsMenuCommand(cmd, _T("menu_cmd_2")))
	{
		//更新本地菜单选中状态
		m_bCheckmenu_cmd_2 = !m_bCheckmenu_cmd_2;
	}
	if(IsMenuCommand(cmd, _T("menu_cmd_22")))
	{
		//更新本地菜单选中状态
		m_bCheckmenu_cmd_22 = !m_bCheckmenu_cmd_22;
	}
	if(IsMenuCommand(cmd, _T("menu_cmd_41")))
	{
		//更新本地菜单选中状态
		m_bCheckmenu_cmd_41 = !m_bCheckmenu_cmd_41;
	}
	if(IsMenuCommand(cmd, _T("menu_cmd_42")))
	{
		//更新本地菜单选中状态
		m_bCheckmenu_cmd_42 = !m_bCheckmenu_cmd_42;
	}
	if(IsMenuCommand(cmd, _T("menu_cmd_5")))
	{
		//更新本地菜单选中状态
		m_nMenuSelected = 0;
	}
	if(IsMenuCommand(cmd, _T("menu_cmd_6")))
	{
		//更新本地菜单选中状态
		m_nMenuSelected = 1;
	}
	if(IsMenuCommand(cmd, _T("menu_lang_list")))
	{
		CDuiString sLang = _T("Lang\\");
		sLang += cmd->GetText();
		CLangManagerUI::SetLanguage(sLang, cmd->GetText());
		GetMainWnd()->GetManager()->GetLangManager()->ReloadLanguage();
		return true;
	}
	/*if(IsMenuCommand(cmd, _T("menu_lang_chs")))
	{
		CLangManagerUI::SetLanguage(_T("Lang\\ChineseSimplified"), _T("chs"));
		GetMainWnd()->GetManager()->GetLangManager()->ReloadLanguage();
		return true;
	}
	if(IsMenuCommand(cmd, _T("menu_lang_ChineseTraditional")))
	{
		CLangManagerUI::SetLanguage(_T("Lang\\ChineseTraditional"), _T("chtrad"));
		GetMainWnd()->GetManager()->GetLangManager()->ReloadLanguage();
		return true;
	}
	if(IsMenuCommand(cmd, _T("menu_lang_english")))
	{
		CLangManagerUI::SetLanguage(_T("Lang\\English"), _T("en"));
		GetMainWnd()->GetManager()->GetLangManager()->ReloadLanguage();
		return true;
	}
	if(IsMenuCommand(cmd, _T("menu_lang_japan")))
	{
		CLangManagerUI::SetLanguage(_T("Lang\\Japan"), _T("ja"));
		GetMainWnd()->GetManager()->GetLangManager()->ReloadLanguage();
		return true;
	}
	*/
	if(IsMenuCommand(cmd, _T("menu_render_gdi")))
	{
		CPaintManagerUI::SetRenderEngineType(DuiLib_Render_Default);
		return true;
	}
	if(IsMenuCommand(cmd, _T("menu_render_gdiplus")))
	{
		CPaintManagerUI::SetRenderEngineType(DuiLib_Render_GdiPlus);
		return true;
	}
	return false;
}

/*
	//更新菜单状态的另一种方式
*/
bool CMainFrame::OnMenuUpdateCommandUI(CMenuCmdUI *cmdUI)
{
	if(IsMenuCommand(cmdUI, _T("menu_cmd_1")))
	{
		cmdUI->Enable(FALSE);
		cmdUI->SetText(cmdUI->GetText() + _T(" 禁用"));
		return true;
	}
	if(IsMenuCommand(cmdUI, _T("menu_cmd_2")))
	{
		cmdUI->SetCheck(m_bCheckmenu_cmd_2);
		return true;
	}
	if(IsMenuCommand(cmdUI, _T("menu_cmd_22")))
	{
		cmdUI->SetCheck(m_bCheckmenu_cmd_22);
		return true;
	}
	if(IsMenuCommand(cmdUI, _T("menu_cmd_41")))
	{
		cmdUI->SetCheck(m_bCheckmenu_cmd_41);
		return true;
	}
	if(IsMenuCommand(cmdUI, _T("menu_cmd_42")))
	{
		cmdUI->SetCheck(m_bCheckmenu_cmd_42);
		return true;
	}
	if(IsMenuCommand(cmdUI, _T("menu_cmd_5")))
	{
		cmdUI->SetCheck(m_nMenuSelected == 0);
		return true;
	}
	if(IsMenuCommand(cmdUI, _T("menu_cmd_6")))
	{
		cmdUI->SetCheck(m_nMenuSelected == 1);
		return true;
	}
	if(IsMenuCommand(cmdUI, _T("menu_lang_list")))
	{
		cmdUI->SetCheck(CLangManagerUI::GetLangName() == cmdUI->GetText());
		return true;
	}
	/*
	if(IsMenuCommand(cmdUI, _T("menu_lang_chs")))
	{
		cmdUI->SetCheck(CLangManagerUI::GetLangName() == _T("chs"));
		return true;
	}
	if(IsMenuCommand(cmdUI, _T("menu_lang_ChineseTraditional")))
	{
		cmdUI->SetCheck(CLangManagerUI::GetLangName() == _T("chtrad"));
		return true;
	}
	if(IsMenuCommand(cmdUI, _T("menu_lang_english")))
	{
		cmdUI->SetCheck(CLangManagerUI::GetLangName() == _T("en"));
		return true;
	}
	*/
	if(IsMenuCommand(cmdUI, _T("menu_render_gdi")))
	{
		cmdUI->SetCheck(CPaintManagerUI::GetRenderEngineType() == DuiLib_Render_Default);
		return true;
	}
	if(IsMenuCommand(cmdUI, _T("menu_render_gdiplus")))
	{
		cmdUI->SetCheck(CPaintManagerUI::GetRenderEngineType() == DuiLib_Render_GdiPlus);
		return true;
	}
	for (int i = 0; i < (int)(sizeof(kDpiScales) / sizeof(kDpiScales[0])); ++i)
	{
		CString sName;
		sName.Format(_T("dpi_%d"), kDpiScales[i]);
		if (IsMenuCommand(cmdUI, sName))
		{
			cmdUI->SetCheck((int)GetManager()->GetDPIObj()->GetScale() == kDpiScales[i]);
			return true;
		}
	}
	if(IsMenuCommand(cmdUI, _T("menu_lang")))
	{
		CFileFind finder;
		BOOL bFind = finder.FindFile(uiApp.GetAppPath() + _T("skin\\Lang\\*.*"));
		if(!bFind) return true;
		while (bFind)
		{
			bFind = finder.FindNextFile();
			if(finder.IsDots())
				continue;

			CString FileName = finder.GetFileName();
			CString FilePath = finder.GetFilePath();
			if(finder.IsDirectory())
			{
				CMenuElementUI *pMenuElement = new CMenuElementUI;
				pMenuElement->SetText(FileName);
				pMenuElement->SetName(_T("menu_lang_list"));

				CMenuElementUI *pMenuParent = cmdUI->GetMenuElementUI();
				pMenuParent->Add(pMenuElement);
				pMenuElement->ApplyAttributeList(_T("style_menu_lang_list"));
			}
		}
		
		return true;
	}
	return false;
}

void CMainFrame::OnNotifyClick(TNotifyUI& msg)
{
// 	if(IsControl(msg, _T("btn_showhide_top_pane")))
// 		OnShowHideTopPane();

	//使用UI_COMMAND消息映射
//	UI_COMMAND(_T("btn_showhide_bottom_pane"), OnShowHideBottomPane);

// 	if(IsControl(msg, _T("btn_showhide_left_pane")))
// 	{
// 		CAnimationPaneUI *pPane;
// 		UI_BINDCONTROL(CAnimationPaneUI, pPane, _T("pane_3"));
// 		pPane->SetPaneVisible(!pPane->IsPaneVisible());
// 	}
// 	
// 	if(IsControl(msg, _T("btn_showhide_right_pane")))
// 	{
// 		CAnimationPaneUI *pPane;
// 		UI_BINDCONTROL(CAnimationPaneUI, pPane, _T("pane_4"));
// 		pPane->SetPaneVisible(!pPane->IsPaneVisible());
// 	}

	if(IsControl(msg, _T("btn_domodal")))
	{
		CDialog1 dlg;
		dlg.DoModal(this);
	}

	if(IsControl(msg, _T("btn_show_dialog")))
	{
		CDialog2 *pDlg = new CDialog2;
		pDlg->ShowDialog(this);
	}

	if(IsControl(msg, _T("windowmenubtn")))
	{
		//设置菜单选中信息
		//CMenuWnd::GetGlobalContextMenuObserver().SetMenuCheckInfo(&m_MenuInfos);

		//设置状态
		//CMenuWnd::SetMenuItemInfo(_T("menu_cmd_2"), m_bCheckmenu_cmd_2 == TRUE);

		//if(m_pMenuWnd){ delete m_pMenuWnd; m_pMenuWnd = NULL; }
		m_pMenuWnd = CreateMenu(_T("Menu.xml"));
	}

	if(IsControl(msg, _T("btn_dpi")))
	{
		m_pMenuWnd = CreateMenu(_T("MenuDpi.xml"));
	}


	if(IsControl(msg, _T("btn_test_script_dialog")))
	{
		int r = 0;
		CAutoScriptContext ctx(CPaintManagerUI::GetScriptEngine());
		r = ctx->SetFunByName(_T("TestDialog"));	assert( r >= 0 );
		r = ctx->SetArgAddress(0, GetManager());	assert( r >= 0 );
		r = ctx->Execute();							assert( r >= 0 );
		//CPaintManagerUI::GetScriptEngine()->ReleaseContext(ctx);
		return;
	}
}

void CMainFrame::OnNotifyTimer(TNotifyUI& msg)
{
	if(msg.pSender == m_pProgress1)
	{
		int nNewValue = m_pProgress1->GetValue() + 1;
		if(nNewValue > m_pProgress1->GetMaxValue()) nNewValue = m_pProgress1->GetMinValue();
		m_pProgress1->SetValue(nNewValue);
	}
	else if(msg.pSender == m_pProgress2)
	{
		int nNewValue = m_pProgress2->GetValue() + 1;
		if(nNewValue > m_pProgress2->GetMaxValue()) nNewValue = m_pProgress2->GetMinValue();
		m_pProgress2->SetValue(nNewValue);
	}
}

void CMainFrame::OnShowHideTopPane()
{
// 	CAnimationPaneUI *pPane;
// 	UI_BINDCONTROL(CAnimationPaneUI, pPane, _T("pane_1"));
// 	pPane->SetPaneVisible(!pPane->IsPaneVisible());
}

void CMainFrame::OnShowHideBottomPane()
{
// 	CAnimationPaneUI *pPane;
// 	UI_BINDCONTROL(CAnimationPaneUI, pPane, _T("pane_2"));
// 	pPane->SetPaneVisible(!pPane->IsPaneVisible());
}