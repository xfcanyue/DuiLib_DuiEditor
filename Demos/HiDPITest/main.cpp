#include <tchar.h>
#include "UIlib.h"

// Demos/HiDPITest/main.cpp - DPI verification window
//
// Verifies:
//   1. Runtime switching 96/120/144/168/192 DPI via SetAllDPI scales
//      default fonts, fixed sizes, borders and text paddings uniformly.
//   2. Moving the window across monitors lets CFrameWnd handle WM_DPICHANGED.
//   3. XML <Font default> size stays 12 logical pixels at 150%.
//
// Build: xmake build duilib_hidpi && xmake run duilib_hidpi

using namespace DuiLib;

namespace {

class CHidpiWindow : public CUIFrameWndWin32
{
public:
	virtual LPCTSTR GetWindowClassName() const override { return _T("DuiHidpiTestWnd"); }
	virtual CDuiString GetSkinFile() override { return _T("HiDPI.xml"); }

	virtual void InitWindow() override { UpdateDpiLabel(); }

	void OnFinalMessage(UIWND hWnd) override
	{
		CUIFrameWndWin32::OnFinalMessage(hWnd);
		::PostQuitMessage(0);
	}

	virtual LRESULT HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override
	{
		if (uMsg == UIMSG_SET_DPI) {
			UpdateDpiLabel();
			return 0;
		}
		return CUIFrameWndWin32::HandleCustomMessage(uMsg, wParam, lParam, bHandled);
	}

	virtual void OnNotifyClick(TNotifyUI& msg) override
	{
		static const struct { LPCTSTR name; int dpi; } kBtns[] = {
			{ _T("btn_96"), 96 },  { _T("btn_120"), 120 }, { _T("btn_144"), 144 },
			{ _T("btn_168"), 168 }, { _T("btn_192"), 192 },
		};
		for (int i = 0; i < (int)(sizeof(kBtns) / sizeof(kBtns[0])); ++i) {
			if (IsControl(msg, kBtns[i].name)) {
				GetManager()->SetAllDPI(kBtns[i].dpi);
				UpdateDpiLabel();
				return;
			}
		}
	}

private:
	void UpdateDpiLabel()
	{
		CControlUI* p = GetManager()->FindControl(_T("lbldpi"));
		if (p == NULL) return;
		CDuiString s;
		s.Format(_T("DPI: %d  (scale %d%%)"),
			(int)GetManager()->GetDPIObj()->GetDPI(),
			(int)GetManager()->GetDPIObj()->GetScale());
		p->SetText(s.GetData());
	}
};

} // namespace

int APIENTRY _tWinMain(HINSTANCE instance, HINSTANCE, LPTSTR, int)
{
	// Opt into Per-Monitor V2 awareness before creating the first window.
	CDpiWin32::SetPerMonitorV2Awareness();

	CPaintManagerUI::SetInstance(instance);
	CResourceManager::Instance().SetResourcePath(CPaintManagerUI::GetInstancePath());
	CHidpiWindow wnd;
	if (!wnd.Create(NULL, _T("DuiLib HiDPI Test"),
		UI_WNDSTYLE_FRAME, WS_EX_WINDOWEDGE, 0, 0, 900, 640)) return 1;
	wnd.CenterWindow();
	wnd.ShowWindow();
	CPaintManagerWin32UI::MessageLoop();
	return 0;
}