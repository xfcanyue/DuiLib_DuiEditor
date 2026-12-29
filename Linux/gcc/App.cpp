#include <cstdio>
#include "App.h"

CApp uiApp;

CApp::CApp(void)
{
}


CApp::~CApp(void)
{
}


bool CApp::InitInstance(int argc, char* argv[])
{
	if(!CUIApplication::InitInstance(argc, argv))
		return false;

	CResourceManager::Instance().SetResourcePath(GetAppPath() + _T("skin"));

	// Prefer a portable font beside the binary. Do not require a bundled
	// Windows font to run the desktop SDL example on a clean machine.
	CDuiString font = GetAppPath() + _T("宋体.ttc");
	if (!CUIFile::IsFileExist(font)) {
#ifdef DUILIB_MACOS
		font = _T("/System/Library/Fonts/Helvetica.ttc");
#else
		font = _T("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
#endif
	}
	if (!CUIFile::IsFileExist(font)) {
		fprintf(stderr, "No demo font found: %s\n", font.GetData());
		return false;
	}
	CPaintManagerUI::ImportFont(font, _T("微软雅黑"));

	m_pMainWnd = new CMainFrame();
	if (!m_pMainWnd->Create(NULL, GetAppName(), UI_WNDSTYLE_FRAME, 0L, 0, 0, 400, 300)
		|| !m_pMainWnd->GetRoot()) {
		fprintf(stderr, "Cannot create the SDL window or load skin/MainFrame.xml\n");
		return false;
	}
	m_pMainWnd->CenterWindow();

	return true;
}

int CApp::ExitInstance()
{
	return CUIApplication::ExitInstance();
}
