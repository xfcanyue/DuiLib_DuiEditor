#include "StdAfx.h"
#include "App.h"

CApp uiApp;

CApp::CApp(void)
{
}


CApp::~CApp(void)
{
}


bool CApp::InitInstance(int argc, LPSTR argv[])
{
	if(!__super::InitInstance(argc, argv))
		return false;


	//设置主窗口的名字
	uiApp.SetAppName(_T("Test"));

	//设置资源路径
	CResourceManager::Instance().SetResourcePath(m_strAppPath + _T("skin"));
	#ifndef _DEBUG
	//设置资源ZIP
	CResourceManager::Instance().SetZipResource(IDR_ZIPRES1, _T("ZIPRES"));
	#endif

	CPaintManagerUI::ImportFont(GetAppPath() + _T("consola.ttf"), _T("consola"));
	CPaintManagerUI::ImportFont(GetAppPath() + _T("宋体.ttc"), _T("微软雅黑"));

	//建立主窗口
	m_pMainWnd = new CMainFrame();
	if( m_pMainWnd == NULL ) return false;
	m_pMainWnd->Create(NULL, GetAppName(), UI_WNDSTYLE_FRAME, 0L, 0, 0, 0, 0);
	m_pMainWnd->CenterWindow();

	return true;
}

int CApp::ExitInstance()
{
	return __super::ExitInstance();
}