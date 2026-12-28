// tutorial.cpp : 定义应用程序的入口点。
//

#include "stdafx.h"
#include "tutorial.h"



int APIENTRY _tWinMain(HINSTANCE hInstance,
	HINSTANCE hPrevInstance,
	LPTSTR    lpCmdLine,
	int       nCmdShow)
{
	if(!AfxWinInit(::GetModuleHandle(NULL),NULL,::GetCommandLine(),0))
	{
		return 1;
	}

	//_CrtSetBreakAlloc(555);

	//CPaintManagerUI::SetRenderEngineType(DuiLib_Render_Default);
	//CPaintManagerUI::SetRenderEngineType(DuiLib_Render_GdiPlus);
	//CPaintManagerUI::SetRenderEngineType(DuiLib_Render_Cairo);

	//初始化duilib, 注册插件，创建主窗口
	if(!uiApp.InitInstance(hInstance)) 
		return 0;

	//进入消息循环
	uiApp.Run();

	//清理资源。
	uiApp.ExitInstance();
	return 0;
}