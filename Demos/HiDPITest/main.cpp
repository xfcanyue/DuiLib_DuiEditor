#include <tchar.h>
#include "UIlib.h"

// Demos/HiDPITest/main.cpp —— DPI 验证窗
//
// 验证点：
//   1. 运行时点击 96/120/144/168/192 按钮切 DPI（SetAllDPI）：默认字体、
//      固定尺寸控件、边框/文本内边距应整体等比缩放；
//   2. 跨显示器拖动窗口：CFrameWnd 一族应收到 WM_DPICHANGED 并自适应
//      （包含边框和文本内边距）；
//   3. XML <Font default> 字号在 150% 下不得异常放大（肉眼验证）。
//
// 构建：xmake build duilib_hidpi && xmake run duilib_hidpi

using namespace DuiLib;

namespace {

class CHidpiWindow : public CUIFrameWndWin32
{
public:
	virtual LPCTSTR GetWindowClassName() const override { return _T("DuiHidpiTestWnd"); }
	virtual CDuiString GetSkinFile() override { return _T("HiDPI.xml"); }

	// 对照实验开关：/nodpi 时跳过基类 Create 末尾的 SetDPI(主屏 DPI 兜底)，
	// 验证"创建期 SetDPI 是否破坏首次全量布局"。正常路径已由 opt-in
	// 在 Init 阶段按所在屏设定,基类兜底自动让位(_tWinMain 按开关设好)。
	virtual UIWND Create(UIWND hwndParent, LPCTSTR pstrName, DWORD dwStyle, DWORD dwExStyle, int x, int y, int cx, int cy) override
	{
		if (GetModuleHandle(NULL) && __argc > 1 && _tcsstr(__targv[1], _T("/nodpi")) != NULL) {
			return CWindowWin32::Create(hwndParent, pstrName, dwStyle, dwExStyle, x, y, cx, cy);
		}
		return CUIFrameWndWin32::Create(hwndParent, pstrName, dwStyle, dwExStyle, x, y, cx, cy);
	}

	virtual void InitWindow() override { UpdateDpiLabel(); }

	void OnFinalMessage(UIWND hWnd) override
	{
		CUIFrameWndWin32::OnFinalMessage(hWnd);
		::PostQuitMessage(0);
	}

	// SetDPI 完成时（含 CFrameWnd 创建期的初始 DPI、跨屏 WM_DPICHANGED、
	// 本 demo 的按钮切换三条路径）都会 PostMessage(UIMSG_SET_DPI)，
	// 在此统一刷新标签，避免 InitWindow 早于初始 SetDPI 的时序问题。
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
		s.Format(_T("当前 DPI: %d  (scale %d%%)"),
			(int)GetManager()->GetDPIObj()->GetDPI(),
			(int)GetManager()->GetDPIObj()->GetScale());
		p->SetText(s.GetData());
	}
};

} // namespace

int APIENTRY _tWinMain(HINSTANCE instance, HINSTANCE, LPTSTR, int)
{
	bool bNoDpi = (GetModuleHandle(NULL) && __argc > 1 && _tcsstr(__targv[1], _T("/nodpi")) != NULL);

	// 新入口:进程级 Per-Monitor DPI 感知,替代旧的"临时 manager 调 SetDPIAwareness"绕法。
	// 必须先于首个窗口建立(漏调则整进程被 DWM 虚拟化,一切库内 DPI 机制空转)。
	CPaintManagerUI::EnablePerMonitorDPIAwareness();

	// opt-in:窗口初建即按所在显示器 DPI 初始化(替代基类 Create 末尾的主屏 DPI);
	// /nodpi 对照实验保持旧行为——跳过库内一切创建期 DPI 干预
	CPaintManagerUI::SetInitDPIFromMonitor(!bNoDpi);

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
