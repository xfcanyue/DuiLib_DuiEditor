//#include "StdAfx.h"
#include "MainFrame.h"


CMainFrame::CMainFrame(void)
{
}


CMainFrame::~CMainFrame(void)
{

}

void CMainFrame::InitWindow()
{
    GetManager()->SetDPI(288);
    GetManager()->ResetDPIAssets();
    
}

bool CMainFrame::OnCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return false;
}

bool CMainFrame::OnMenuCommand(const MenuCmd *cmd)
{
	return false;
}

// bool CMainFrame::OnMenuUpdateCommandUI(CMenuCmdUI *cmdUI)
// {
// 	return false;
// }

void CMainFrame::OnNotifyClick(TNotifyUI& msg)
{

}