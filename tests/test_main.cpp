// tests/test_main.cpp —— DuiLib Win32 回归测试
//
// 轻量断言，零外部依赖（不引 gtest/check）。随 tests/xmake.lua 的
// target("duilib_test") 构建，set_default(false) 不影响默认构建；
// 运行：xmake run duilib_test（或 xmake test）。
//
// 覆盖方向：
//   1-2. pugixml 独立编译单元——
//        本 TU 只带声明，实现经 DuiLib → pugixml target 链入，
//        链接/运行失败即回归（含 PUGIXML_WCHAR_MODE ABI 一致性）；
//   3-4. 核心工具件 CDuiString / CDuiRect（含 ATL 门控触点
//        CDuiRect(int,int,int,int)）；
//   5.   控件工厂（ATL 门控下注册集合变化的行为面）；
//   6.   nanosvg 解析（含原 tests/test_invariant_nanosvg.h 的
//        gradient-stops 不变量移植）；
//   7.   stb PNG 写入/读回内存回路（实现位于 Render/IRender.cpp 单 TU）；
//   8.   DPI 缩放/回缩往返不变量（CDpiWin32，scale>=100 恒等）；
//   9.   XML <Font default> 不预缩放。

#ifndef UILIB_STATIC
#error The static DuiLib target must export UILIB_STATIC
#endif
#include <UIlib.h>
#include "../DuiLib/Utils/WindowGeometryWin32.h"

using namespace DuiLib;

#define PUGIXML_WCHAR_MODE
#include "../DuiLib/Utils/pugixml/pugixml.hpp"

#include "../DuiLib/Utils/nanosvg.h"
#include "../DuiLib/Utils/stb_image.h"
#include "../DuiLib/Utils/stb_image_write.h"

// stb_image_write.h 全部内容位于 STB_IMAGE_WRITE_IMPLEMENTATION 之内
// （上游设计，声明不外露）；此处手工 extern "C" 声明与 Render/IRender.cpp
// 单 TU 中的实例（STBIWDEF=extern "C"）符号一致，链接经 DuiLib.lib 完成。
extern "C" unsigned char *stbi_write_png_to_mem(const unsigned char *pixels,
	int stride_bytes, int x, int y, int comp, int *out_len);

#include <string.h>
#include <stdlib.h>
#include <sstream>
#include <string>

static int g_passed = 0;
static int g_failed = 0;

#define CHECK(cond) \
	do { \
		if (!(cond)) { \
			++g_failed; \
			wprintf(L"[FAIL] %hs(%d): %hs\n", __FILE__, __LINE__, #cond); \
		} else { \
			++g_passed; \
		} \
	} while (0)

#define RUN_TEST(fn) \
	do { \
		int before = g_failed; \
		fn(); \
		wprintf(L"[ %s ] %hs\n", (g_failed == before) ? L" ok " : L"FAIL", #fn); \
	} while (0)

//////////////////////////////////////////////////////////////////////////
// 1/2. 注意：本仓 pugixml 的命名空间被重命名为 ui_pugi，测试以 ui_pugi 引用；
//      实现经 DuiLib → pugixml target 链入，链接失败即回归。
// 1. pugixml 基础解析（独立 TU 链接回归）
static void test_pugixml_parse_basic()
{
	ui_pugi::xml_document doc;
	ui_pugi::xml_parse_result result = doc.load_string(
		L"<skin><window name='main' width='800'>hello</window></skin>");
	CHECK(result);
	CHECK(wcscmp(doc.child(L"skin").child(L"window").name(), L"window") == 0);
	CHECK(wcscmp(doc.child(L"skin").child(L"window").attribute(L"name").as_string(), L"main") == 0);
	CHECK(doc.child(L"skin").child(L"window").attribute(L"width").as_int() == 800);
	CHECK(wcscmp(doc.child(L"skin").child(L"window").child_value(), L"hello") == 0);
}

// 2. pugixml 编辑 + 序列化回路（WCHAR_MODE 下 wchar_t ABI）
static void test_pugixml_edit_roundtrip()
{
	// 宽字符收集 writer（xml_writer_stream 在 save 默认编码下按字节写入
	// wostream 会错位，故显式 encoding_wchar 自行收集）
	struct wstr_writer : ui_pugi::xml_writer
	{
		std::wstring out;
		virtual void write(const void* data, size_t size)
		{
			out.append(static_cast<const wchar_t*>(data), size / sizeof(wchar_t));
		}
	};

	ui_pugi::xml_document doc;
	CHECK(doc.load_string(L"<root/>"));
	ui_pugi::xml_node node = doc.child(L"root");
	node.append_child(L"item").text().set(L"中文值");
	node.child(L"item").append_attribute(L"id").set_value(42);

	wstr_writer writer;
	doc.save(writer, L"\t", ui_pugi::format_default, ui_pugi::encoding_wchar);
	const std::wstring& out = writer.out;
	CHECK(wcsstr(out.c_str(), L"<item id=\"42\">中文值</item>") != NULL);

	CHECK(doc.load_string(out.c_str()));
	CHECK(wcscmp(doc.child(L"root").child(L"item").attribute(L"id").as_string(), L"42") == 0);
}

// 3. CDuiString 基础操作
static void test_duistring_ops()
{
	CDuiString s = L"abc";
	s += L"def";
	CHECK(s == L"abcdef");
	CHECK(s.GetLength() == 6);
	CHECK(s.Find(L"cd") == 2);
	CHECK(s.Find(L"zz") < 0);
	CHECK(s.Left(3) == L"abc");
	CHECK(s.Mid(2, 2) == L"cd");
	CHECK(s.Right(3) == L"def");
	s.Format(L"n=%d", 7);
	CHECK(s == L"n=7");
}

// 4. CDuiRect 四参构造（ATL 门控改造触点）+ 几何
static void test_colorref_conversion()
{
    CDuiColor color(0x78123456u);
    CHECK(color.ToCOLORREF() == 0x00563412u);
    color.FromCOLORREF(0x00563412u);
    CHECK(color == 0xFF123456u);
    CHECK(color.ToCOLORREF() == 0x00563412u);
}

static void test_duirect_ctor_and_geometry()
{
	CDuiRect rc(10, 20, 110, 70);
	CHECK(rc.GetWidth() == 100);
	CHECK(rc.GetHeight() == 50);
	CHECK(rc.left == 10 && rc.top == 20 && rc.right == 110 && rc.bottom == 70);

	CDuiRect inverted(50, 0, 10, 40);
	inverted.Normalize();
	CHECK(inverted.left == 10 && inverted.right == 50);
	CHECK(inverted.GetWidth() == 40);

	CDuiRect copied((const RECT&)rc);
	CHECK(copied.left == rc.left && copied.top == rc.top
		&& copied.right == rc.right && copied.bottom == rc.bottom);
}

// 5. 控件工厂：默认注册集合 + 未知类名
static void test_control_factory()
{
	CControlFactory* factory = CControlFactory::GetInstance();
	CHECK(factory != NULL);

	// 注册键为完整类名（CreateControl 内部 MakeLower，大小写不敏感）；
	// GetClass() 返回 XML 控件名，两者分开核对
	const LPCTSTR keys[] = {
		L"CButtonUI", L"CLabelUI", L"CContainerUI", L"CVerticalLayoutUI",
		L"CComboUI", L"CEditUI",
	};
	const LPCTSTR classes[] = {
		L"Button", L"Label", L"Container", L"VerticalLayout",
		L"Combo", L"Edit",
	};
	for (int i = 0; i < (int)(sizeof(keys) / sizeof(keys[0])); ++i) {
		CControlUI* control = CControlFactory::GetInstance()->CreateControl(keys[i]);
		CHECK(control != NULL);
		if (control != NULL) {
			CHECK(wcscmp(control->GetClass(), classes[i]) == 0);
			delete control;
		}
	}
	CHECK(CControlFactory::GetInstance()->CreateControl(L"NoSuchControlUI") == NULL);

// ATL 门控下 CImageBoxExUI 不注册（默认构建注册），两态行为面锁定
#ifndef DUILIB_NO_IMAGEBOXEX
	{
		CControlUI* control = CControlFactory::GetInstance()->CreateControl(L"CImageBoxExUI");
		CHECK(control != NULL);
		delete control;
	}
#endif
}

// 6. nanosvg：基础尺寸 + gradient-stops 不变量（自 test_invariant_nanosvg.h 移植）
static void test_nanosvg_parse()
{
	char svg[] = "<svg xmlns='http://www.w3.org/2000/svg' width='100px' height='50px'>"
		"<rect width='100' height='50'/></svg>";
	NSVGimage* image = nsvgParse(svg, "px", 96.0f);
	CHECK(image != NULL);
	if (image != NULL) {
		CHECK(image->width == 100.0f);
		CHECK(image->height == 50.0f);
		nsvgDelete(image);
	}
}

static void test_nanosvg_gradient_stops_invariant()
{
	// 不变量：恶意/边界 gradient stops 输入不得崩溃，解析要么安全成功要么返回 NULL。
	const char* payloads[] = {
		"<svg><defs><linearGradient id='g'>"
		"<stop offset='0'/><stop offset='0.1'/><stop offset='0.2'/><stop offset='0.3'/>"
		"<stop offset='0.4'/><stop offset='0.5'/><stop offset='0.6'/><stop offset='0.7'/>"
		"<stop offset='0.8'/><stop offset='0.9'/><stop offset='1.0'/><stop offset='1.1'/>"
		"<stop offset='1.2'/><stop offset='1.3'/><stop offset='1.4'/><stop offset='1.5'/>"
		"</linearGradient></defs><rect fill='url(#g)'/></svg>",
		"<svg><defs><linearGradient id='g'>"
		"<stop offset='0'/><stop offset='1'/>"
		"</linearGradient></defs><rect fill='url(#g)'/></svg>",
		"<svg><defs><linearGradient id='g'><stop offset='0.5'/></linearGradient></defs>"
		"<rect fill='url(#g)'/></svg>",
	};
	for (int i = 0; i < (int)(sizeof(payloads) / sizeof(payloads[0])); ++i) {
		char* input = _strdup(payloads[i]);
		CHECK(input != NULL);
		if (input != NULL) {
			NSVGimage* image = nsvgParse(input, "px", 96.0f);
			if (image != NULL) {
				CHECK(image->width >= 0.0f);
				nsvgDelete(image);
			}
			free(input);
		}
	}
}

// 7. stb：PNG 内存写/读回路（实现经 IRender.cpp 单 TU 链入）
static void test_stb_png_roundtrip()
{
	const int w = 4, h = 3, comp = 4;
	unsigned char pixels[4 * 3 * 4];
	for (int i = 0; i < w * h; ++i) {
		pixels[i * comp + 0] = (unsigned char)(i * 7);
		pixels[i * comp + 1] = (unsigned char)(i * 11);
		pixels[i * comp + 2] = (unsigned char)(i * 13);
		pixels[i * comp + 3] = 255;
	}
	int png_len = 0;
	unsigned char* png = stbi_write_png_to_mem(pixels, w * comp, w, h, comp, &png_len);
	CHECK(png != NULL);
	CHECK(png_len > 0);

	int w2 = 0, h2 = 0, n2 = 0;
	unsigned char* decoded = stbi_load_from_memory(png, png_len, &w2, &h2, &n2, comp);
	CHECK(decoded != NULL);
	if (decoded != NULL) {
		CHECK(w2 == w && h2 == h && n2 == comp);
		CHECK(memcmp(decoded, pixels, w * h * comp) == 0);
		stbi_image_free(decoded);
	}
	if (png != NULL)
		free(png);
}

// 8. DPI：缩放/回缩往返不变量。MulDiv 上/下两方向均为四舍五入，scale>=100
//    （DPI>=96）时往返偏差 <0.5 逻辑像素，恒等成立；scale<100（降档）不保证
//    （MulDiv(2,100,75)=3），是引入 ScaleVerify 校验的依据。
static void test_dpi_scale_roundtrip()
{
	static const UINT kDpis[] = { 96, 120, 144, 168, 192, 240 };
	CDpiWin32 dpi;
	for (int d = 0; d < (int)(sizeof(kDpis) / sizeof(kDpis[0])); ++d) {
		dpi.SetDPI(kDpis[d]);
		CHECK((int)dpi.GetScale() == MulDiv(kDpis[d], 100, 96));
		CHECK((int)dpi.GetDPI() == (int)kDpis[d]);

		int bad = 0;
		for (int x = 0; x <= 2000; ++x) {
			if (dpi.ScaleIntBack(dpi.ScaleInt(x)) != x)
				++bad;
		}
		CHECK(bad == 0);

		CDuiRect rc(13, 17, 13 + 123, 17 + 77);
		RECT r = { rc.left, rc.top, rc.right, rc.bottom };
		dpi.ScaleRect(&r);
		dpi.ScaleRectBack(&r);
		CHECK(r.left == 13 && r.top == 17 && r.right == 13 + 123 && r.bottom == 17 + 77);
	}
}

// 9. DPI：XML <Font default="true"> 的字号必须存 96 DPI 逻辑值，不得在
//    builder 侧预缩放。修复前：UIDlgBuilder 先 ScaleInt
//    再 SetDefaultFont，_buildFont 构建时又 ScaleInt → 150% 下默认字体双倍
//    大小（此处断言 144 DPI 下 iSize==12，修复前为 18）。
static void test_dpi_default_font_not_prescaled()
{
	CPaintManagerWin32UI pm;
	pm.GetDPIObj()->SetDPI(144);	// 150%

	CDialogBuilder builder;
	CUIFile xml;
	CHECK(xml.LoadResource(MAKEINTRESOURCE(101), RT_RCDATA));
	CControlUI* pRoot = builder.Create(xml, &pm);
	CHECK(pRoot != NULL);
	// 注意：不走 pm.AttachDialog(pRoot)——其中 ASSERT(IsWindow()) 对 headless
	// 管理器恒假，debug CRT(_ASSERTE)默认弹窗会让进程挂死（CI debug/static
	// 矩阵实测挂死 15min+）。_Parse 侧 SetManager(..., bInit=false) 不注册
	// 所有权，manager 析构不涉及 pRoot，此处手动 delete。
	const TFontInfo* pDef = pm.GetDefaultFontInfo();
	CHECK(pDef != NULL);
	if (pDef != NULL)
		CHECK(pDef->iSize == 12);

	const TFontInfo* pF0 = pm.GetFontInfo(_T("0"));
	CHECK(pF0 != NULL);
	if (pF0 != NULL)
		CHECK(pF0->id == _T("0") && pF0->iSize == 12);

	if (pRoot != NULL)
		delete pRoot;
}

// 10. NeedUpdate 在控件隐藏期间置位不丢失,修复前早退
//     整个丢弃 → SetVisible(true) 后无显式 NeedUpdate 不重绘。
static void test_needupdate_while_hidden()
{
	CPaintManagerWin32UI pm;
	CDialogBuilder builder;
	CUIFile xml;
	CHECK(xml.LoadResource(MAKEINTRESOURCE(102), RT_RCDATA));
	CControlUI* pRoot = builder.Create(xml, &pm);
	CHECK(pRoot != NULL);
	// 包装节点约定:builder 返回值即第一个子元素(此处就是名字为 l 的 Label);
	// 不走 AttachDialog(见 test_dpi_default_font_not_prescaled 的注释),
	// manager 名字哈希也未注册,直接用返回指针。
	CControlUI* pLabel = pRoot;
	if (pLabel != NULL) {
		pLabel->SetVisible(false);
		pLabel->NeedUpdate();
		CHECK(pLabel->IsUpdateNeeded());	// 修复前为 false(早退丢弃)
		pLabel->SetVisible(true);			// NeedParentUpdate 链在无窗口下安全
		pLabel->NeedUpdate();
		CHECK(pLabel->IsUpdateNeeded());
	}
	if (pRoot != NULL) delete pRoot;
}

// 11. normalbkcolor 别名解析(此前静默忽略);
//     hotbkcolor/pushedbkcolor 经状态链本就支持(登记误诊更正)。
static void test_button_state_bkcolor_attrs()
{
	CPaintManagerWin32UI pm;
	CDialogBuilder builder;
	CUIFile xml;
	CHECK(xml.LoadResource(MAKEINTRESOURCE(103), RT_RCDATA));
	CControlUI* pRoot = builder.Create(xml, &pm);
	CHECK(pRoot != NULL);
	CControlUI* pBtn = pRoot;	// 同上:builder 返回值即该 Button 本身
	if (pBtn != NULL) {
		CHECK(pBtn->GetBkColor().ToARGB() == 0xFF112233);		// normalbkcolor 别名
		CHECK(pBtn->GetHotBkColor().ToARGB() == 0xFF445566);
		CHECK(pBtn->GetPushedBkColor().ToARGB() == 0xFF778899);
	}
	if (pRoot != NULL) delete pRoot;
}

// #23-④:初始 DPI opt-in 开关默认关闭;setter 返回旧值
static void test_setinitdpi_flag()
{
	CHECK(CPaintManagerUI::IsInitDPIFromMonitor() == false);
	CHECK(CPaintManagerUI::SetInitDPIFromMonitor(true) == false);	// 旧值 false
	CHECK(CPaintManagerUI::IsInitDPIFromMonitor() == true);
	CHECK(CPaintManagerUI::SetInitDPIFromMonitor(false) == true);	// 恢复,返回旧值 true
	CHECK(CPaintManagerUI::IsInitDPIFromMonitor() == false);
}

static void test_work_area_and_tracking()
{
    MONITORINFO monitor = { sizeof(monitor) };
    monitor.rcMonitor = { -1600, -120, 0, 780 };
    monitor.rcWork = { -1552, -88, 0, 780 };
    MINMAXINFO limits = {};
    WindowGeometry::ApplyWorkArea(limits, monitor, CDuiSize(320, 280), CDuiSize(0, 0));
    CHECK(limits.ptMaxPosition.x == 48 && limits.ptMaxPosition.y == 32);
    CHECK(limits.ptMaxSize.x == 1552 && limits.ptMaxSize.y == 868);
    CHECK(limits.ptMinTrackSize.x == 320 && limits.ptMinTrackSize.y == 280);
    WindowGeometry::ApplyWorkArea(limits, monitor, CDuiSize(2048, 1280), CDuiSize(800, 0));
    CHECK(limits.ptMinTrackSize.x == 800 && limits.ptMinTrackSize.y == 868);
}

static void test_scroll_range_after_resize()
{
    CVerticalLayoutUI column;
    column.EnableScrollBar(true, true);
    CControlUI* wide = new CControlUI();
    wide->SetMinWidth(350);
    wide->SetFixedHeight(200);
    column.Add(wide);
    column.Add(new CControlUI());
    column.SetPos(CDuiRect(0, 0, 250, 120), false);
    CHECK(column.GetHorizontalScrollBar()->IsVisible());
    CHECK(column.GetVerticalScrollBar()->IsVisible());
    column.SetPos(CDuiRect(0, 0, 600, 480), false);
    CHECK(!column.GetHorizontalScrollBar()->IsVisible());
    CHECK(!column.GetVerticalScrollBar()->IsVisible());
    CHECK(column.GetScrollRange().cx == 0 && column.GetScrollRange().cy == 0);
}

static void test_slim_scroll_drag()
{
    CPaintManagerWin32UI manager;
    for (int dpi : {96, 144, 192}) {
        manager.GetDPIObj()->SetDPI(dpi);
        for (bool horizontal : {false, true}) {
            CScrollBarUI bar;
            bar.SetManager(&manager, NULL, false);
            bar.SetHorizontal(horizontal);
            const int original = horizontal ? bar.GetFixedHeight() : bar.GetFixedWidth();
            bar.SetSlimThumb(true);
            const int width = dpi / 8;
            CHECK(!bar.GetShowButton1() && !bar.GetShowButton2());
            CHECK((horizontal ? bar.GetFixedHeight() : bar.GetFixedWidth()) == width);
            bar.SetPos(CDuiRect(0, 0, horizontal ? 400 : width, horizontal ? width : 400), false);
            bar.SetScrollRange(400);
            auto send = [&](int type, int at) {
                TEventUI event{};
                event.Type = type;
                event.ptMouse.x = horizontal ? at : 1;
                event.ptMouse.y = horizontal ? 1 : at;
                bar.DoEvent(event);
            };
            send(UIEVENT_BUTTONDOWN, 10);
            send(UIEVENT_MOUSEMOVE, 110);
            CHECK(bar.GetScrollPos() == 200);
            send(UIEVENT_BUTTONUP, 210);
            CHECK(bar.GetScrollPos() == 400);
            send(UIEVENT_BUTTONDOWN, 220);
            send(UIEVENT_BUTTONUP, 20);
            CHECK(bar.GetScrollPos() == 0);
            for (int mode : {0, 1, 2, 3}) {
                bar.SetScrollPos(0);
                send(UIEVENT_BUTTONDOWN, 10);
                send(UIEVENT_MOUSEMOVE, 110);
                CHECK(bar.GetScrollPos() == 200);
                if (mode == 0) bar.CancelInteraction();
                if (mode == 1) { bar.SetVisible(false); bar.SetVisible(true); }
                if (mode == 2) { bar.SetEnabled(false); bar.SetEnabled(true); }
                if (mode == 3) { bar.SetInternVisible(false); bar.SetInternVisible(true); }
                send(UIEVENT_MOUSEMOVE, 160);
                send(UIEVENT_BUTTONUP, 210);
                CHECK(bar.GetScrollPos() == 200);
            }
            bar.SetScrollPos(0);
            bar.SetScrollRange(2000000000);
            send(UIEVENT_BUTTONDOWN, 3);
            send(UIEVENT_BUTTONUP, 403 - width);
            CHECK(bar.GetScrollPos() == 2000000000);
            bar.SetSlimThumb(false);
            CHECK(bar.GetShowButton1() && bar.GetShowButton2());
            CHECK((horizontal ? bar.GetFixedHeight() : bar.GetFixedWidth()) == original);
        }
    }
}

static void test_native_focus_handoff()
{
    struct Manager : CPaintManagerWin32UI {
        UIWND GetWndFocus() override { return reinterpret_cast<UIWND>(1); }
        void SetWndFocus() override {
            // Win32 SetFocus sends WM_SETFOCUS synchronously, before returning.
            LRESULT result = 0;
            OnSetFocus(0, 0, result);
        }
    } manager;
    struct Control : CControlUI {
        int focusCount = 0;
        void DoEvent(TEventUI& event) override {
            if (event.Type == UIEVENT_SETFOCUS) ++focusCount;
            CControlUI::DoEvent(event);
        }
    } first, second;
    first.SetManager(&manager, NULL, false);
    second.SetManager(&manager, NULL, false);
    manager.SetFocus(&first);
    CHECK(first.focusCount == 1);
    manager.SetFocus(&second);
    CHECK(first.focusCount == 1 && second.focusCount == 1);
    second.SetInternVisible(false);
    CHECK(manager.GetFocus() == NULL && second.focusCount == 1);
    manager.SetFocus(&first);
    manager.SetWndFocus(); // Genuine host reactivation still restores the active control.
    CHECK(first.focusCount == 3);
    first.SetVisible(false);
    CHECK(manager.GetFocus() == NULL && first.focusCount == 3);
}

static void test_layout_noop_and_early_dpi()
{
    CPaintManagerWin32UI pm;
    CControlUI control;
    control.SetManager(&pm, NULL, false);
    control.SetFixedWidth(40);
    control.SetFixedHeight(32);
    control.SetPos(CDuiRect(0, 0, 40, 32), false);
    control.SetFixedWidth(40);
    control.SetFixedHeight(32);
    CHECK(!control.IsUpdateNeeded());
    control.SetFixedHeight(33);
    CHECK(control.IsUpdateNeeded());

    pm.GetDPIObj()->SetDPI(144);
    pm.ResetDPIAssets(); // No HWND, paint DC or control tree yet.
    pm.SetDPI(0);
    CHECK(pm.GetDPIObj()->GetScale() == 150);
}


#ifdef DUILIB_WIN32
namespace {
// A hidden host with only message reflection; it never becomes a visible UI.
constexpr UINT kTestReflectBase = WM_USER + 0x1C00;
LRESULT CALLBACK NativeEditTestHostProc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp)
{
    if (message == WM_CAPTURECHANGED || message == WM_CANCELMODE) {
        auto* manager = reinterpret_cast<CPaintManagerUI*>(::GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        LRESULT result = 0;
        if (manager) manager->MessageHandler(message, wp, lp, result);
    }
    if (message == WM_COMMAND && lp != 0)
        return ::SendMessageW(reinterpret_cast<HWND>(lp), kTestReflectBase + message, wp, lp);
    if ((message == WM_CTLCOLOREDIT || message == WM_CTLCOLORSTATIC) && lp != 0)
        return ::SendMessageW(reinterpret_cast<HWND>(lp), kTestReflectBase + message, wp, lp);
    return ::DefWindowProcW(hwnd, message, wp, lp);
}

void DrainNativeEditMessages()
{
    MSG message{};
    while (::PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
        if (message.message != WM_QUIT) ::DispatchMessageW(&message);
    }
}

bool GetNativeLogFont(HWND edit, LOGFONTW& info)
{
    const HFONT font = reinterpret_cast<HFONT>(::SendMessageW(edit, WM_GETFONT, 0, 0));
    return font && ::GetObjectW(font, sizeof(info), &info) == sizeof(info);
}

void CheckNativeEditColors(HWND edit, COLORREF text, COLORREF background, UINT color_message)
{
    HDC dc = ::CreateCompatibleDC(nullptr);
    CHECK(dc != nullptr);
    if (!dc) return;
    ::SetTextColor(dc, RGB(1, 2, 3));
    const HBRUSH brush = reinterpret_cast<HBRUSH>(::SendMessageW(
        edit, kTestReflectBase + color_message, reinterpret_cast<WPARAM>(dc), reinterpret_cast<LPARAM>(edit)));
    CHECK(brush != nullptr);
    CHECK(::GetTextColor(dc) == text);
    if (brush) {
        LOGBRUSH info{};
        CHECK(::GetObjectW(brush, sizeof(info), &info) == sizeof(info));
        CHECK(info.lbStyle == BS_SOLID && info.lbColor == background);
    }
    ::DeleteDC(dc);
}

// NormalControl.xml scrolls a titled GroupBox into view. Measuring its title
// must not switch the bitmap underneath the controls that paint after it.
void CheckScrollPainting(HWND host)
{
    CPaintManagerWin32UI pm;
    pm.Init(host);
    pm.GetDPIObj()->SetDPI(96);
    auto* column = new CVerticalLayoutUI;
    column->EnableScrollBar(true, false);
    column->SetScrollStepSize(32);
    column->SetBkColor(0xFF101010);
    auto* spacer = new CControlUI;
    spacer->SetFixedHeight(160);
    column->Add(spacer);
    auto* group = new CGroupBoxUI;
    group->SetText(L"Title");
    group->SetFixedHeight(40);
    column->Add(group);
    auto* row = new CControlUI;
    row->SetFixedHeight(200);
    row->SetBkColor(0xFF336699);
    column->Add(row);
    pm.AttachDialog(column);
    const CDuiRect viewport(0, 0, 240, 160);
    column->SetPos(viewport, false);
    POINT pt{10, 10};
    ::ClientToScreen(host, &pt);
    UIRender* render = pm.Render();
    // Scroll past the group and back through it, not just to the first visible row.
    for (int i = 0; i <= 14; ++i) {
        const int step = i <= 7 ? i : 14 - i;
        if (i) {
            LRESULT result = 0;
            const int delta = i <= 7 ? -WHEEL_DELTA : WHEEL_DELTA;
            pm.MessageHandler(WM_MOUSEWHEEL, MAKEWPARAM(0, delta), MAKELPARAM(pt.x, pt.y), result);
        }
        CHECK(column->GetScrollPos().cy == step * 32);
        CHECK(row->GetPos().top == 200 - step * 32);
        // Follow OnPaint's DC and object restore order on the hidden test host.
        CHECK(render->Resize(viewport) == (i == 0));
        const HBITMAP target = render->GetBitmap()->GetHBITMAP();
        render->SaveDC();
        column->Paint(render, viewport, nullptr);
        CHECK(::GetCurrentObject(render->GetDC(), OBJ_BITMAP) == target);
        render->RestoreDC();
        CHECK(::GetPixel(render->GetDC(), 30, 150) == (step < 2 ? RGB(16, 16, 16) : RGB(51, 102, 153)));
        render->RestoreObject();
        CHECK(render->GetBitmap()->GetHBITMAP() == target);
        CHECK(render->GetWidth() == 240 && render->GetHeight() == 160);
    }
}

void CheckDeferredLayout(HWND host)
{
    struct Manager : CPaintManagerWin32UI {
        int invalidations = 0;
        uiBool InvalidateRect(UIWND, const CDuiRect*, uiBool) override {
            ++invalidations;
            return uiTrue;
        }
    } pm;
    pm.Init(host);
    pm.LockUpdate(true);
    pm.NeedUpdate();
    pm.invalidations = 0;
    pm.LockUpdate(false);
    CHECK(pm.invalidations == 1);
    pm.LockUpdate(false);
    CHECK(pm.invalidations == 1);
}

void CheckBackBufferResize(HWND host)
{
    CPaintManagerWin32UI pm;
    pm.Init(host);
    UIRender* render = pm.Render();
    CHECK(render->Resize(64, 64));
    CHECK(render->Resize(128, 128));
    CHECK(render->Resize(32, 32));
    const HBITMAP target = render->GetBitmap()->GetHBITMAP();
    const COLORREF marker = RGB(17, 33, 55);
    CHECK(::SetPixelV(render->GetDC(), 8, 12, marker));
    CHECK(!render->Resize(32, 32));
    CHECK(!render->Resize(0, 32));
    CHECK(render->GetWidth() == 32 && render->GetHeight() == 32);
    render->RestoreDefaultObject();
    CHECK(::GetCurrentObject(render->GetDC(), OBJ_BITMAP) == target);
    CHECK(::GetPixel(render->GetDC(), 8, 12) == marker);

    // A temporary drawing surface still needs to restore the original canvas.
    CStdRefPtr<UIBitmap> temp = MakeRefPtr<UIBitmap>(UIGlobal::CreateBitmap());
    CHECK(temp->CreateARGB32Bitmap(render->GetDC(), 16, 16, uiTrue));
    render->SelectObject(temp);
    CHECK(render->Resize(24, 24));
    render->RestoreObject();
    CHECK(::GetCurrentObject(render->GetDC(), OBJ_BITMAP) == target);
    CHECK(::GetPixel(render->GetDC(), 8, 12) == marker);
}

void CheckScrollCapture(HWND host)
{
    struct Manager : CPaintManagerWin32UI {
        void SetTestRoot(CControlUI* root) { m_pRoot = root; }
    } pm;
    pm.Init(host);
    ::SetWindowLongPtrW(host, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&pm));
    CScrollBarUI bar;
    bar.SetManager(&pm, nullptr, false);
    bar.SetSlimThumb(true);
    bar.SetPos(CDuiRect(0, 0, 20, 400), false);
    bar.SetScrollRange(400);
    pm.SetTestRoot(&bar);
    TEventUI down{};
    down.Type = UIEVENT_BUTTONDOWN;
    down.ptMouse = CDuiPoint(2, 10);
    bar.DoEvent(down);
    CHECK(::GetCapture() != host);
    bar.CancelInteraction();
    auto send = [&](UINT msg, int y) {
        LRESULT result = 0;
        pm.MessageHandler(msg, msg == WM_LBUTTONUP ? 0 : MK_LBUTTON, MAKELPARAM(2, y), result);
    };
    for (bool alreadyCaptured : {false, true}) {
        bar.SetScrollPos(0);
        if (alreadyCaptured) ::SetCapture(host);
        send(WM_LBUTTONDOWN, 10);
        CHECK(::GetCapture() == host && pm.IsCaptured());
        send(WM_MOUSEMOVE, 110);
        CHECK(bar.GetScrollPos() == 200);
        send(WM_MOUSELEAVE, 0);
        CHECK(bar.GetScrollPos() == 200);
        send(WM_LBUTTONUP, 210);
        CHECK(!pm.IsCaptured() && ::GetCapture() != host && bar.GetScrollPos() == 400);
        send(WM_LBUTTONDOWN, 220);
        ::SendMessageW(host, WM_CANCELMODE, 0, 0);
        send(WM_MOUSEMOVE, 50);
        CHECK(!pm.IsCaptured() && ::GetCapture() != host && bar.GetScrollPos() == 400);
        send(WM_LBUTTONDOWN, 220);
        ::ReleaseCapture();
        send(WM_MOUSEMOVE, 50);
        CHECK(!pm.IsCaptured() && bar.GetScrollPos() == 400);
    }
    pm.SetFocus(nullptr);
    pm.SetTestRoot(nullptr);
    ::SetWindowLongPtrW(host, GWLP_USERDATA, 0);
}

DWORD WINAPI Win32RegressionThread(void*)
{
    const wchar_t* class_name = L"DuiLibWin32RegressionHost";
    WNDCLASSW wc{};
    wc.lpfnWndProc = NativeEditTestHostProc;
    wc.hInstance = ::GetModuleHandleW(nullptr);
    wc.lpszClassName = class_name;
    const ATOM registered = ::RegisterClassW(&wc);
    CHECK(registered != 0);
    if (!registered) return 1;
    HWND host = ::CreateWindowExW(0, class_name, L"", WS_OVERLAPPED,
                                   0, 0, 480, 240, nullptr, nullptr, wc.hInstance, nullptr);
    CHECK(host != nullptr);
    if (!host) {
        ::UnregisterClassW(class_name, wc.hInstance);
        return 1;
    }
    CHECK(!::IsWindowVisible(host));
    CheckScrollCapture(host);
    CheckScrollPainting(host);
    CheckBackBufferResize(host);
    CheckDeferredLayout(host);
    {
        CPaintManagerWin32UI pm;
        pm.Init(host);
        TFontInfo font;
        font.sFontName = _T("Arial");
        font.iSize = 12;
        pm.SetDefaultFont(font);
        {
            // Stack controls are not attached to the manager's owned root.
            // They are destroyed before the manager and its HWND, avoiding double deletion.
            CEditUI a, b;
            a.SetManager(&pm, nullptr, false);
            b.SetManager(&pm, nullptr, false);
            a.SetPos(CDuiRect(10, 10, 300, 45), false);
            b.SetPos(CDuiRect(10, 55, 300, 90), false);
            a.SetText(_T("initial"));
            CHECK(a.GetNativeEditWindow() == nullptr);
            a.SetFocus();
            HWND first = a.GetNativeEditWindow();
            CHECK(first != nullptr && ::IsWindow(first));
            if (first && ::IsWindow(first)) {
                CHECK(::GetParent(first) == host);
                CHECK(pm.GetFocus() == &a);
                // Hidden windows cannot acquire focus on every CI desktop. Exercise
                // actual Win32 focus only if this thread can acquire it without showing UI.
                const bool can_focus_hidden = ::GetFocus() == first;
                if (can_focus_hidden) {
                    ::SetFocus(host);
                    CHECK(::GetFocus() == host);
                    a.SetFocus();
                    CHECK(::GetFocus() == first);
                    DrainNativeEditMessages();
                    CHECK(::GetFocus() == first);
                    CHECK(a.GetNativeEditWindow() == first);
                } else {
                    wprintf(L"[ skip ] native focus assertions: hidden host cannot acquire focus\n");
                    a.SetFocus();
                    CHECK(pm.GetFocus() == &a);
                }

                if (can_focus_hidden) {
                    ::SetFocus(host);
                    DrainNativeEditMessages();
                    CHECK(!a.GetNativeEditWindow());
                    a.SetText(L"");
                    TEventUI typed{};
                    typed.Type = UIEVENT_CHAR;
                    typed.wParam = L'q';
                    typed.lParam = 1;
                    a.DoEvent(typed);
                    first = a.GetNativeEditWindow();
                    CHECK(first && ::GetFocus() == first);
                    CHECK(a.GetText() == L"q");
                }
                a.SetMaxChar(4096);
                CHECK(::SendMessageW(first, EM_GETLIMITTEXT, 0, 0) == 4096);
                std::wstring long_value(1024, L'x');
                ::SendMessageW(first, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(long_value.c_str()));
                CHECK(::GetWindowTextLengthW(first) == 1024);
                CHECK(a.GetText().GetLength() == 1024);
                a.SetMaxChar(300);
                CHECK(::SendMessageW(first, EM_GETLIMITTEXT, 0, 0) == 300);
                // Reducing the limit must not truncate an existing value.
                CHECK(::GetWindowTextLengthW(first) == 1024);
                ::SendMessageW(first, WM_SETTEXT, 0, reinterpret_cast<LPARAM>(L""));
                ::SendMessageW(first, EM_REPLACESEL, FALSE, reinterpret_cast<LPARAM>(long_value.c_str()));
                CHECK(::GetWindowTextLengthW(first) == 300);

                a.SetReadOnly(true);
                CHECK((::GetWindowLongPtrW(first, GWL_STYLE) & ES_READONLY) != 0);
                ::SendMessageW(first, EM_SETSEL, 0, -1);
                ::SendMessageW(first, WM_CHAR, L'z', 1);
                CHECK(::GetWindowTextLengthW(first) == 300);
                a.SetReadOnly(false);
                CHECK((::GetWindowLongPtrW(first, GWL_STYLE) & ES_READONLY) == 0);

                a.SetNativeEditTextColor(0xFF123456u);
                a.SetNativeEditBkColor(0xFF789ABCu);
                CheckNativeEditColors(first, RGB(0x12, 0x34, 0x56), RGB(0x78, 0x9A, 0xBC), WM_CTLCOLOREDIT);
                a.SetNativeEditTextColor(0xFF2468ACu);
                a.SetNativeEditBkColor(0xFF13579Bu);
                CheckNativeEditColors(first, RGB(0x24, 0x68, 0xAC), RGB(0x13, 0x57, 0x9B), WM_CTLCOLOREDIT);
                a.SetReadOnly(true);
                CheckNativeEditColors(first, RGB(0x24, 0x68, 0xAC), RGB(0x13, 0x57, 0x9B), WM_CTLCOLORSTATIC);
                a.SetReadOnly(false);
                a.SetNativeEditBkColor(0xFFFFFFFFu);
                CheckNativeEditColors(first, RGB(0x24, 0x68, 0xAC), ::GetSysColor(COLOR_WINDOW), WM_CTLCOLOREDIT);

                LOGFONTW before{}, after{};
                CHECK(GetNativeLogFont(first, before));
                font.iSize = 22;
                pm.SetDefaultFont(font);
                a.SetPos(CDuiRect(10, 10, 300, 45), false);
                CHECK(GetNativeLogFont(first, after));
                CHECK(before.lfHeight != after.lfHeight);
                font.id = _T("7");
                font.iSize = 13;
                CHECK(pm.AddFontInfo(font, false, false));
                a.SetFont(_T("7"));
                CHECK(GetNativeLogFont(first, before));
                font.iSize = 24;
                CHECK(pm.AddFontInfo(font, false, false));
                a.SetFont(_T("7"));
                CHECK(GetNativeLogFont(first, after));
                CHECK(before.lfHeight != after.lfHeight);

                b.SetFocus();
                HWND second = b.GetNativeEditWindow();
                CHECK(second != nullptr && ::IsWindow(second));
                CHECK(pm.GetFocus() == &b);
                if (can_focus_hidden && second && ::IsWindow(second)) CHECK(::GetFocus() == second);
                // A may still be alive until its deferred focus-loss message is processed.
                a.SetVisible(false);
                CHECK(pm.GetFocus() == &b);
                if (can_focus_hidden && second && ::IsWindow(second)) CHECK(::GetFocus() == second);
                DrainNativeEditMessages();
                CHECK(pm.GetFocus() == &b);
                if (can_focus_hidden && second && ::IsWindow(second)) CHECK(::GetFocus() == second);
            }
            pm.SetFocus(nullptr);
        }
        DrainNativeEditMessages();
    }
    ::DestroyWindow(host);
    ::UnregisterClassW(class_name, wc.hInstance);
    return 0;
}
} // namespace

static void test_win32_window_regressions()
{
    // A private message queue prevents focus and message pumping from touching the
    // test runner's window thread or requiring a foreground interactive desktop.
    HANDLE thread = ::CreateThread(nullptr, 0, Win32RegressionThread, nullptr, 0, nullptr);
    CHECK(thread != nullptr);
    if (!thread) return;
    CHECK(::WaitForSingleObject(thread, INFINITE) == WAIT_OBJECT_0);
    ::CloseHandle(thread);
}
#endif

int main()
{
	wprintf(L"== duilib_test ==\n");
	RUN_TEST(test_pugixml_parse_basic);
	RUN_TEST(test_pugixml_edit_roundtrip);
	RUN_TEST(test_duistring_ops);
	RUN_TEST(test_colorref_conversion);
	RUN_TEST(test_duirect_ctor_and_geometry);
	RUN_TEST(test_control_factory);
	RUN_TEST(test_nanosvg_parse);
	RUN_TEST(test_nanosvg_gradient_stops_invariant);
	RUN_TEST(test_stb_png_roundtrip);
	RUN_TEST(test_dpi_scale_roundtrip);
	RUN_TEST(test_dpi_default_font_not_prescaled);
	RUN_TEST(test_needupdate_while_hidden);
	RUN_TEST(test_button_state_bkcolor_attrs);
	RUN_TEST(test_setinitdpi_flag);
	RUN_TEST(test_work_area_and_tracking);
	RUN_TEST(test_scroll_range_after_resize);
	RUN_TEST(test_slim_scroll_drag);
	RUN_TEST(test_native_focus_handoff);
	RUN_TEST(test_layout_noop_and_early_dpi);
#ifdef DUILIB_WIN32
	RUN_TEST(test_win32_window_regressions);
#endif

	wprintf(L"== %d passed, %d failed ==\n", g_passed, g_failed);
	return g_failed == 0 ? 0 : 1;
}
