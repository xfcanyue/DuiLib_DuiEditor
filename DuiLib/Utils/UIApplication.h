#pragma once

namespace DuiLib 
{

class CUIFrameWnd;
class UILIB_API CUIApplicationBase
{
public:
	CUIApplicationBase(void);
	virtual ~CUIApplicationBase(void);

	virtual void SetAppPath(LPCTSTR sAppPath);
	virtual CDuiString GetAppPath();

	virtual void SetAppName(LPCTSTR pstrName);
	virtual CDuiString GetAppName();

	CUIFrameWnd *GetMainWnd() { return m_pMainWnd; }

#ifdef DUILIB_WIN32
	virtual bool InitInstance(HINSTANCE hInstance) = 0;
#endif
#ifdef DUILIB_SDL
	virtual bool InitInstance(int argc, char* argv[]) = 0;
#endif
	virtual void Run() = 0;

protected:
	virtual int ExitInstance() = 0;

	CUIFrameWnd *m_pMainWnd;
protected:
	CDuiString m_strAppPath; //应用程序所在路径
	CDuiString m_strAppName; //应用程序名称，主窗口名称
};

UILIB_API CUIApplicationBase * __stdcall UIGetApp();

} // namespace DuiLib

