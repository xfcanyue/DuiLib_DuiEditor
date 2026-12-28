#include "StdAfx.h"
#include "UIDateTimeWndWin32.h"

//#include <atlbase.h> 
//#include <atlstr.h> 
//#include <atlconv.h>

#ifdef DUILIB_WIN32
namespace DuiLib
{

CDateTimeWndWin32::CDateTimeWndWin32(CDateTimeUI* pOwner)
	: CDateTimeWnd(pOwner), m_bDropOpen(false), m_uFontDpi(0)
{
	m_uFormatStyle = DTS_SHORTDATEFORMAT;
}

void CDateTimeWndWin32::Init(CDuiRect rcBase, UINT uFormatStyle)
{
	if (m_hWnd == NULL)
	{
		CDuiRect rcPos = CalPos(rcBase);
		UINT uStyle = WS_CHILD;
		if (uFormatStyle == DTS_TIMEFORMAT)
			uStyle |= DTS_TIMEFORMAT;
		else if (uFormatStyle == DTS_SHORTDATEFORMAT)
			uStyle |= DTS_SHORTDATEFORMAT;
		m_uFormatStyle = uFormatStyle;

		Create(m_pOwner->GetManager()->GetPaintWindow(), NULL, uStyle, 0,
			rcPos.left, rcPos.top, rcPos.GetWidth(), rcPos.GetHeight());

		// 字体使用独立克隆体，与管理器共享字体隔离（历史原因，见注释）
		m_font = MakeRefPtr<UIFont>(m_pOwner->CloneFontObject());
		m_uFontDpi = m_pOwner->GetManager()->GetDPIObj()->GetDPI();
		::SendMessage(m_hWnd, WM_SETFONT,
			(WPARAM)m_font->GetHFONT(), (LPARAM)uiTrue);
	}

	SYSTEMTIME& st = m_pOwner->GetTime();
	m_oldSysTime = st;
	::SendMessage(m_hWnd, DTM_SETSYSTEMTIME, 0, (LPARAM)&st);
	::ShowWindow(m_hWnd, SW_SHOWNOACTIVATE);
	::SetFocus(m_hWnd);
}

void CDateTimeWndWin32::OnFinalMessage(HWND hWnd)
{
	delete this;
}

uiBool CDateTimeWndWin32::SetWindowPos(int x, int y, int cx, int cy, UINT uFlags)
{
	// 布局时可能已跨 DPI（WM_DPICHANGED 不会转发给子窗口），在这里同步字体
	RefreshFontByDpi();
	return CWindowWin32::SetWindowPos(x, y, cx, cy, uFlags);
}

void CDateTimeWndWin32::RefreshFontByDpi()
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

LRESULT CDateTimeWndWin32::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	LRESULT lRes = 0;
	uiBool bHandled = uiTrue;
	if (uMsg == WM_CREATE) {
		//m_pOwner->GetManager()->AddNativeWindow(m_pOwner, m_hWnd);
		bHandled = uiFalse;
	}
	else if (uMsg == WM_KEYDOWN && wParam == VK_ESCAPE)
	{
		if (m_uFormatStyle == DTS_SHORTDATEFORMAT)
		{
			SYSTEMTIME &st = m_pOwner->GetTime(); 
			st.wYear = m_oldSysTime.wYear;
			st.wMonth = m_oldSysTime.wMonth;
			st.wDay = m_oldSysTime.wDay;
			st.wDayOfWeek = m_oldSysTime.wDayOfWeek;
		}
		else if (m_uFormatStyle == DTS_TIMEFORMAT)
		{
			SYSTEMTIME &st = m_pOwner->GetTime(); 
			st.wHour = m_oldSysTime.wHour;
			st.wMinute = m_oldSysTime.wMinute;
			st.wSecond = m_oldSysTime.wSecond;
		}
		::PostMessage(m_hWnd, WM_CLOSE, 0, 0);
		return lRes;
	}
	else if (uMsg == OCM_NOTIFY)
	{
		NMHDR* pHeader = (NMHDR*)lParam;
		if (pHeader != NULL && pHeader->hwndFrom == m_hWnd)
		{
			if (pHeader->code == DTN_DATETIMECHANGE)
			{
				//LPNMDATETIMECHANGE lpChage = (LPNMDATETIMECHANGE)lParam;
				SYSTEMTIME st;
				::SendMessage(m_hWnd, DTM_GETSYSTEMTIME, 0, (LPARAM)&st);
				if (m_uFormatStyle == DTS_SHORTDATEFORMAT)
				{
					SYSTEMTIME &st2 = m_pOwner->GetTime(); 
					st2.wYear = st.wYear;
					st2.wMonth = st.wMonth;
					st2.wDay = st.wDay;
					st2.wDayOfWeek = st.wDayOfWeek;
				}
				else if (m_uFormatStyle == DTS_TIMEFORMAT)
				{
					SYSTEMTIME &st2 = m_pOwner->GetTime(); 
					st2.wHour = st.wHour;
					st2.wMinute = st.wMinute;
					st2.wSecond = st.wSecond;
				}
				m_pOwner->GetManager()->SendNotify(m_pOwner, DUI_MSGTYPE_TEXTCHANGED);
			}
			else if (pHeader->code == DTN_DROPDOWN)
			{
				m_bDropOpen = true;

			}
			else if (pHeader->code == DTN_CLOSEUP)
			{
				SYSTEMTIME st;
				::SendMessage(m_hWnd, DTM_GETSYSTEMTIME, 0, (LPARAM)&st);
				if (m_uFormatStyle == DTS_SHORTDATEFORMAT)
				{
					SYSTEMTIME &st2 = m_pOwner->GetTime(); 
					st2.wYear = st.wYear;
					st2.wMonth = st.wMonth;
					st2.wDay = st.wDay;
					st2.wDayOfWeek = st.wDayOfWeek;
				}
				else if (m_uFormatStyle == DTS_TIMEFORMAT)
				{
					SYSTEMTIME &st2 = m_pOwner->GetTime(); 
					st2.wHour = st.wHour;
					st2.wMinute = st.wMinute;
					st2.wSecond = st.wSecond;
				}
				::PostMessage(m_hWnd, WM_CLOSE, 0, 0);
				m_bDropOpen = false;
			}
		}
		bHandled = uiFalse;
	}
	else if (uMsg == WM_KILLFOCUS)
	{
		if (!m_bDropOpen) {
			::PostMessage(m_hWnd, WM_CLOSE, 0, 0);
		}
		bHandled = uiFalse;
	}
	else if (uMsg == WM_PAINT) {
		if (m_pOwner->GetManager()->IsLayered()) {
			//m_pOwner->GetManager()->AddNativeWindow(m_pOwner, m_hWnd);
		}
		bHandled = uiFalse;
	}
	else if (uMsg == WM_SETCURSOR)
	{
		SetCursor(DUI_IBEAM);
	}
	else bHandled = uiFalse;
	if (!bHandled) return DefaultWndProc(uMsg, wParam, lParam);
	return lRes;
}


} // namespace DuiLib
#endif // #ifdef DUILIB_WIN32



