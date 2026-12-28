#include "StdAfx.h"
#include "UIIPAddressWndWin32.h"

#ifdef DUILIB_WIN32
#pragma comment( lib, "ws2_32.lib" )

namespace DuiLib
{

//////////////////////////////////////////////////////////////////////////
//
//
CIPAddressWndWin32::CIPAddressWndWin32(CIPAddressUI* pOwner)
	: CIPAddressWnd(pOwner), m_hBkBrush(NULL), m_uFontDpi(0)
{
}

void CIPAddressWndWin32::Init()
{
	if (m_hWnd == NULL)
	{
		INITCOMMONCONTROLSEX   CommCtrl;
		CommCtrl.dwSize = sizeof(CommCtrl);
		CommCtrl.dwICC = ICC_INTERNET_CLASSES;//指定Class
		if (InitCommonControlsEx(&CommCtrl))
		{
			CDuiRect rcPos = CalPos();
			UINT uStyle = WS_CHILD | WS_TABSTOP | WS_GROUP;
			Create(m_pOwner->GetManager()->GetPaintWindow(), NULL, uStyle, 0, rcPos.left, rcPos.top, rcPos.GetWidth(), rcPos.GetHeight());

			LONG_PTR style = GetWindowLongPtr(GetHWND(), GWL_STYLE);
			style &= ~WS_BORDER;
			style |= WS_CLIPCHILDREN;	//自绘背景时不覆盖 4 个字段
			SetWindowLongPtr(GetHWND(), GWL_STYLE, style);
			LONG_PTR exStyle = GetWindowLongPtr(GetHWND(), GWL_EXSTYLE);
			exStyle &= ~WS_EX_CLIENTEDGE;
			SetWindowLongPtr(GetHWND(), GWL_EXSTYLE, exStyle);
			::SetWindowPos(GetHWND(), NULL, 0, 0, 0, 0,
				SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
		}
		//窗口关闭时，这个字体会被卸载掉。
		//SetWindowFont(m_hWnd, m_pOwner->GetManager()->GetFontInfo(m_pOwner->GetFont())->hFont, TRUE);
		m_font = MakeRefPtr<UIFont>(m_pOwner->CloneFontObject());
		m_uFontDpi = m_pOwner->GetManager()->GetDPIObj()->GetDPI();
		::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)m_font->GetHFONT(), (LPARAM)uiTrue);
	}

	DWORD dwIP = m_pOwner->GetIP();
	if (dwIP == 0) dwIP = GetLocalIpAddress();
	::SendMessage(m_hWnd, IPM_SETADDRESS, 0, dwIP);
	::ShowWindow(m_hWnd, SW_SHOW);
	::SetFocus(m_hWnd);
}

void CIPAddressWndWin32::OnFinalMessage(HWND /*hWnd*/)
{
	// Clear reference and die
	if (m_hBkBrush != NULL) ::DeleteObject(m_hBkBrush);
	delete this;
}

uiBool CIPAddressWndWin32::SetWindowPos(int x, int y, int cx, int cy, UINT uFlags)
{
	// 布局时可能已跨 DPI（WM_DPICHANGED 不会转发给子窗口），在这里同步字体
	RefreshFontByDpi();
	return CWindowWin32::SetWindowPos(x, y, cx, cy, uFlags);
}

void CIPAddressWndWin32::RefreshFontByDpi()
{
	CPaintManagerUI* pManager = m_pOwner != NULL ? m_pOwner->GetManager() : NULL;
	if (pManager == NULL) return;

	UINT uDPI = pManager->GetDPIObj()->GetDPI();
	if (uDPI == m_uFontDpi) return;
	m_uFontDpi = uDPI;

	if (m_font == NULL) return;	//字体尚未初始化
	m_font = MakeRefPtr<UIFont>(m_pOwner->CloneFontObject());
	if (m_font != NULL && ::IsWindow(m_hWnd))
		::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)m_font->GetHFONT(), (LPARAM)uiTrue);
}

CDuiColor CIPAddressWndWin32::GetOwnerBkColor() const
{
	CDuiColor dwColor = m_pOwner != NULL ? m_pOwner->GetBkColor() : CDuiColor();
	if (dwColor.IsTransparent()) dwColor = 0xFFFFFFFF;
	return dwColor;
}

CDuiColor CIPAddressWndWin32::GetOwnerTextColor() const
{
	CDuiColor dwColor = m_pOwner != NULL ? m_pOwner->GetTextColor() : CDuiColor();
	if (dwColor.IsTransparent()) dwColor = 0xFF000000;
	return dwColor;
}

HBRUSH CIPAddressWndWin32::GetBkBrush()
{
	if (m_hBkBrush == NULL) m_hBkBrush = ::CreateSolidBrush(GetOwnerBkColor().ToCOLORREF());
	return m_hBkBrush;
}

void CIPAddressWndWin32::PaintClient(HDC hDC)
{
	CDuiRect rcClient;
	::GetClientRect(GetHWND(), &rcClient);
	if (rcClient.IsEmpty()) return;

	::FillRect(hDC, &rcClient, GetBkBrush());

	//4 个字段是独立子窗口，会自绘，这里只需补上它们之间的分隔点
	CDuiRect rcFields[4];
	int nCount = 0;
	HWND hChild = ::GetWindow(GetHWND(), GW_CHILD);
	while (hChild != NULL && nCount < 4)
	{
		CDuiRect rcChild;
		::GetWindowRect(hChild, &rcChild);
		::MapWindowPoints(NULL, GetHWND(), (LPPOINT)&rcChild, 2);

		//按左边界插入排序，避免子窗口顺序不固定
		int i = nCount;
		while (i > 0 && rcFields[i - 1].left > rcChild.left)
		{
			rcFields[i] = rcFields[i - 1];
			--i;
		}
		rcFields[i] = rcChild;
		++nCount;

		hChild = ::GetWindow(hChild, GW_HWNDNEXT);
	}
	if (nCount < 2) return;

	CPaintManagerUI* pManager = m_pOwner != NULL ? m_pOwner->GetManager() : NULL;
	HFONT hOldFont = NULL;
	if (pManager != NULL && m_font != NULL)
		hOldFont = (HFONT)::SelectObject(hDC, m_font->GetHFONT());

	::SetBkMode(hDC, TRANSPARENT);
	::SetTextColor(hDC, GetOwnerTextColor().ToCOLORREF());
	for (int i = 1; i < nCount; ++i)
	{
		CDuiRect rcDot(rcFields[i - 1].right, rcClient.top, rcFields[i].left, rcClient.bottom);
		if (rcDot.GetWidth() <= 0) continue;
		::DrawText(hDC, _T("."), 1, &rcDot, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
	}

	if (hOldFont != NULL) ::SelectObject(hDC, hOldFont);
}

void CIPAddressWndWin32::CenterFields()
{
	CDuiRect rcClient;
	::GetClientRect(GetHWND(), &rcClient);
	if (rcClient.IsEmpty()) return;

	HWND hFirst = ::GetWindow(GetHWND(), GW_CHILD);
	if (hFirst == NULL) return;

	//单行编辑框从自身矩形顶部开始绘制文本，原生 IP 控件给的字段高度偏大，按字体高度重排才能垂直居中
	HFONT hFont = (HFONT)::SendMessage(hFirst, WM_GETFONT, 0, 0);
	if (hFont == NULL && m_font != NULL && m_pOwner != NULL && m_pOwner->GetManager() != NULL)
		hFont = m_font->GetHFONT();

	int nTextHeight = 0;
	HDC hDC = ::GetDC(GetHWND());
	if (hDC != NULL)
	{
		HFONT hOldFont = NULL;
		if (hFont != NULL) hOldFont = (HFONT)::SelectObject(hDC, hFont);
		TEXTMETRIC tm = { 0 };
		if (::GetTextMetrics(hDC, &tm)) nTextHeight = tm.tmHeight;
		if (hOldFont != NULL) ::SelectObject(hDC, hOldFont);
		::ReleaseDC(GetHWND(), hDC);
	}
	if (nTextHeight <= 0 || nTextHeight >= rcClient.GetHeight()) return;

	int nTop = (rcClient.GetHeight() - nTextHeight) / 2;
	for (HWND hChild = hFirst; hChild != NULL; hChild = ::GetWindow(hChild, GW_HWNDNEXT))
	{
		CDuiRect rcChild;
		::GetWindowRect(hChild, &rcChild);
		::MapWindowPoints(NULL, GetHWND(), (LPPOINT)&rcChild, 2);
		if (rcChild.top == nTop && rcChild.GetHeight() == nTextHeight) continue;
		::SetWindowPos(hChild, NULL, rcChild.left, nTop, rcChild.GetWidth(), nTextHeight, SWP_NOZORDER | SWP_NOACTIVATE);
	}
}

LRESULT CIPAddressWndWin32::HandleCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	bHandled = uiFalse;
	//DuiLib 的绘制窗口会把原生控件的 CTLCOLOR 消息以 OCM__BASE+ 的形式镜像回来
	UINT uMsgCode = (uMsg >= OCM__BASE) ? (uMsg - OCM__BASE) : uMsg;
	//原生 IP 控件由 4 个编辑框和 1 个静态框组成，颜色需通过父窗口的 CTLCOLOR 消息提供
	if (uMsgCode == WM_CTLCOLOREDIT || uMsgCode == WM_CTLCOLORSTATIC)
	{
		HDC hDC = (HDC)wParam;
		::SetBkColor(hDC, GetOwnerBkColor().ToCOLORREF());
		::SetTextColor(hDC, GetOwnerTextColor().ToCOLORREF());
		bHandled = uiTrue;
		return (LRESULT)GetBkBrush();
	}
	if (uMsg == WM_ERASEBKGND)
	{
		CDuiRect rcClient;
		::GetClientRect(GetHWND(), &rcClient);
		::FillRect((HDC)wParam, &rcClient, GetBkBrush());
		bHandled = uiTrue;
		return 1;
	}
	if (uMsg == WM_PAINT)
	{
		//IP 控件本身只用系统色绘制背景和字段间的分隔点，这里接管后按主题色重绘
		CenterFields();
		PAINTSTRUCT ps;
		HDC hDC = ::BeginPaint(GetHWND(), &ps);
		PaintClient(hDC);
		::EndPaint(GetHWND(), &ps);
		bHandled = uiTrue;
		return 0;
	}
	if (uMsg == OCM_COMMAND) 
	{
		if (GET_WM_COMMAND_CMD(wParam, lParam) == EN_KILLFOCUS)
		{
			DWORD dwIP = 0;
			::SendMessage(m_hWnd, IPM_GETADDRESS, 0, (LPARAM)&dwIP);
			if(m_pOwner) m_pOwner->SetIP(dwIP);
			::ShowWindow(m_hWnd, SW_HIDE);
			bHandled = uiTrue;
		}
	}
	return 0;
}


DWORD CIPAddressWndWin32::GetLocalIpAddress()
{
	WORD wVersionRequested = MAKEWORD(2, 2);
	WSADATA wsaData;
	if (WSAStartup(wVersionRequested, &wsaData) != 0)
		return 0;
	char local[255] = { 0 };
	gethostname(local, sizeof(local));
	hostent* ph = gethostbyname(local);
	if (ph == NULL)
		return 0;
	in_addr addr;
	memcpy(&addr, ph->h_addr_list[0], sizeof(in_addr));
	DWORD dwIP = MAKEIPADDRESS(addr.S_un.S_un_b.s_b1, addr.S_un.S_un_b.s_b2, addr.S_un.S_un_b.s_b3, addr.S_un.S_un_b.s_b4);
	return dwIP;
}

	
} // namespace DuiLib
#endif // DUILIB_WIN32

