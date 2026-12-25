#include <cstring>
#include "App.h"

int main(int argc, char* argv[])
{
	//设置主窗口的名字
	uiApp.SetAppName(_T("Test"));

	//设置程序为单一执行实例，允许多实例的话，就不需要这行了。
	//	uiApp.SetSingleApplication(true, _T("CBD4DD1F-3B18-4DA4-A043-0EA9AEC8D570"));

	//设置xml资源载入方式，选择一种就行
	uiApp.SetResType_File(_T("skin"));								//从文件夹中载入xml文件

	CPaintManagerUI::SetRenderEngineType(DuiLib_Render_Sdl);

	//初始化duilib, 注册插件，创建主窗口
	if (!uiApp.InitInstance(argc, argv)) {
		uiApp.ExitInstance();
		return 1;
	}

	// CI creates a real SDL window and loads the skin without waiting for input.
	if (argc != 2 || std::strcmp(argv[1], "--smoke") != 0)
		uiApp.Run();

	//清理资源。
	uiApp.ExitInstance();
    return 0;
}
