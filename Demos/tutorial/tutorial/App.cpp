#include "StdAfx.h"
#include "App.h"
#include "MainFrame.h"

CApp::CApp(void)
{
}


CApp::~CApp(void)
{
}


bool CApp::InitInstance(HINSTANCE hInstance)
{
	if(!__super::InitInstance(hInstance))
		return false;


	//设置主窗口的名字
	SetAppName(_T("DuiLib Tutorial"));

	//设置程序为单一执行实例，允许多实例的话，就不需要这行了。
	SetSingleApplication(true, _T("{1AB793D4-EFE3-873F678-1A84-60190701E8B1}"));

	//设置资源路径
	CResourceManager::Instance().SetResourcePath(m_strAppPath + _T("skin/"));
#ifndef _DEBUG
	//设置资源ZIP
	CResourceManager::Instance().SetZipResource(IDR_ZIPRES1, _T("ZIPRES"));
#endif

	//注册插件库
	DuiPluginsRegister();

	//注册脚本接口
	DuiScriptRegister();

	//加入脚本文件
	CPaintManagerUI::AddScriptFile(_T("Script\\Script.as"));
	CPaintManagerUI::AddScriptFile(_T("Script\\TestDialog.as"));

	//编译脚本
	CPaintManagerUI::CompileScript();

	//语言包路径
	CLangManagerUI::SetLanguage(_T("Lang\\ChineseSimplified"), _T("ChineseSimplified"));

	//调整DPI时，仅缩放显示图片。
	//CPaintManagerUI::SetAdjustDPIRecource(false);

	//建立主窗口
	m_pMainWnd = new CMainFrame();
	if( m_pMainWnd == NULL ) return 0;
	m_pMainWnd->Create(NULL, GetAppName(), UI_WNDSTYLE_FRAME, 0L, 0, 0, 0, 0);
	m_pMainWnd->CenterWindow();

	return true;
}

int CApp::ExitInstance()
{
	return __super::ExitInstance();
}