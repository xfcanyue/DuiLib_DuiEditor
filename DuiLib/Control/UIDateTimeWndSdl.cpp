#include "StdAfx.h"
#include "UIDateTimeWndSdl.h"
#include "../Utils/UIDialogCalendar.h"

#ifdef DUILIB_SDL

namespace DuiLib
{

void CDateTimeWndSdl::GetDayOfWeek(SYSTEMTIME &st)
{
	static int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
// 	st.wYear -= st.wMonth < 3;
// 	st.wDayOfWeek = (st.wYear + st.wYear / 4 - st.wYear / 100 + st.wYear / 400 + t[st.wMonth - 1] + st.wDay) % 7;
	int y = st.wYear - (st.wMonth < 3 ? 1 : 0);
	st.wDayOfWeek = (y + y / 4 - y / 100 + y / 400 + t[st.wMonth - 1] + st.wDay) % 7;
}

int CDateTimeWndSdl::GetDayOfWeek(int y, int m, int d)
{
	static int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
	y -= m < 3;
	return (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;
}

CDateTimeWndSdl::CDateTimeWndSdl(CDateTimeUI* pOwner)
	: CDateTimeWnd(pOwner)
	, m_nIndex(0)
	, m_bReplaceInput(true)
	, m_pWindowDropDown(NULL)
{
	m_sSeparator = _T("-");
	memset(&m_TimerUpButton, 0, sizeof(TIMERINFO));
	memset(&m_TimerDownButton, 0, sizeof(TIMERINFO));
}

void CDateTimeWndSdl::Init(CDuiRect rcBase, UINT uFormatStyle)
{
	m_uFormatStyle = uFormatStyle;
	m_oldSysTime = m_pOwner->GetTime();

	if (m_uFormatStyle == DTS_TIMEFORMAT)
	{
		m_vSegments[0].sValue = m_oldSysTime.wHour;
		m_vSegments[1].sValue = m_oldSysTime.wMinute;
		m_vSegments[2].sValue = m_oldSysTime.wSecond;
		m_sSeparator = _T(":");
	}
	else
	{
		m_vSegments[0].sValue = m_oldSysTime.wYear;
		m_vSegments[1].sValue = m_oldSysTime.wMonth;
		m_vSegments[2].sValue = m_oldSysTime.wDay;
		m_sSeparator = _T("-");
	}

	m_nIndex = 0;
	m_bReplaceInput = true;

	CDuiRect rc = CalPos(rcBase);
	CWindowSdl* pParentWnd = (CWindowSdl*)m_pOwner->GetManager()->GetWindow();
	UIWND pWindow = Create(pParentWnd->GetHWND(), NULL, UI_WNDSTYLE_CHILD, 0,
		rc.left, rc.top, rc.GetWidth(), rc.GetHeight());
	if (!pWindow) return;

	ShowWindow(true, true);

	SDL_StartTextInput(m_hWnd);
}

void CDateTimeWndSdl::OnFinalMessage(UIWND hWnd)
{
	SYSTEMTIME st = m_oldSysTime;
	if (m_uFormatStyle == DTS_TIMEFORMAT)
	{
		st.wHour = m_vSegments[0].sValue.toInt();
		st.wMinute = m_vSegments[1].sValue.toInt();
		st.wSecond = m_vSegments[2].sValue.toInt();
	}
	else
	{
		st.wYear = m_vSegments[0].sValue.toInt();
		st.wMonth = m_vSegments[1].sValue.toInt();
		st.wDay = m_vSegments[2].sValue.toInt();

		if (st.wYear < 1)   st.wYear = 1;
		if (st.wYear > 9999) st.wYear = 9999;
		if (st.wMonth < 1)   st.wMonth = 1;
		if (st.wMonth > 12)  st.wMonth = 12;

		int maxDay = GetMaxDay(st.wYear, st.wMonth);
		if (st.wDay > maxDay) st.wDay = maxDay;
		if (st.wDay < 1) st.wDay = 1;

		GetDayOfWeek(st);
	}

	m_pOwner->SetTime(&st);
	m_pOwner->Invalidate();
	//m_pOwner->GetManager()->SetFocus(NULL);
	if (!HasSiblingWindow() && m_pOwner->GetManager()->GetFocus() == m_pOwner)
	{
		m_pOwner->GetManager()->SetFocus(NULL);
	}
	delete this;
}

void CDateTimeWndSdl::CloseCalendar()
{
	m_pWindowDropDown = NULL;
}

void CDateTimeWndSdl::SetDate(int year, int month, int day)
{
	if (m_uFormatStyle != DTS_TIMEFORMAT)
	{
		m_vSegments[0].sValue = year;
		m_vSegments[1].sValue = month;
		m_vSegments[2].sValue = day;
		ClampDay();
	}
}

uiBool CDateTimeWndSdl::OnSdlEvent(const void* pEvent)
{
	SDL_Event* ev = (SDL_Event*)pEvent;

	if (ev->type == SDL_EVENT_TEXT_INPUT)
	{
		// 普通文本输入：只接受数字
		CDuiString s = CDuiStringUtf8(ev->text.text);
		if (s.GetLength() == 1 && s[0] >= _T('0') && s[0] <= _T('9'))
		{
			if (m_bReplaceInput)
			{
				// 首次输入：直接覆盖
				m_vSegments[m_nIndex].sValue = s;
				m_bReplaceInput = false;
			}
			else
			{
				// 后续输入：尝试追加
				int n = m_vSegments[m_nIndex].sValue.toInt() * 10 + s.toInt();
				if (CheckInput(n))
					m_vSegments[m_nIndex].sValue = n;
				else
					m_vSegments[m_nIndex].sValue = s; // 超界则用新输入覆盖
			}
			Invalidate();
		}
		else if (ev->text.text[0] == '.' ||
			ev->text.text[0] == ',' ||
			ev->text.text[0] == '/')
		{
			SetFocusSegment(m_nIndex + 1);
		}
		return uiTrue;
	}
	else if (ev->type == SDL_EVENT_WINDOW_MOUSE_ENTER)
	{
		GetManager()->SetCursor(DUI_IBEAM);
		return uiTrue;
	}
	else if (ev->type == SDL_EVENT_WINDOW_MOUSE_LEAVE)
	{
		GetManager()->SetCursor(DUI_ARROW);
		return uiTrue;
	}
	else if (ev->type == SDL_EVENT_WINDOW_EXPOSED)
	{
		CalcSegmentRects();
		return uiFalse;
	}
	return uiFalse;
}

LRESULT CDateTimeWndSdl::OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	m_pm.SetForceUseSharedRes(true);
	m_pm.Init(m_hWnd, NULL, this);
	// 同步主窗口 DPI scale，否则 popup 窗口字体按 1.0 scale 比主窗口小
	m_pm.GetDPIObj()->SetScale(m_pOwner->GetManager()->GetDPIObj()->GetScale());
	CalcSegmentRects();
	ShowAndActivateChildWindow();
	return 0;
}

LRESULT CDateTimeWndSdl::OnPaint(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	CDuiRect rcClient;
	GetClientRect(&rcClient);
	if (rcClient.IsEmpty()) return 0;

	UIRender* pRender = GetManager()->Render();
	pRender->BeginPaint();
	pRender->Resize(rcClient);

	// 背景
	pRender->DrawColor(rcClient, CDuiSize(0, 0), 0xFFFFFFFF);

	// 字体
	CDuiColor textColor = m_pOwner->GetTextColor();
	if (textColor.IsTransparent()) textColor = GetManager()->GetDefaultFontColor();

	// 四个段
	for (int i = 0; i < 3; i++)
	{
		if (m_nIndex == i)
		{
			// 全选状态时, 绘制高亮背景
			CDuiColor selColor(255, 0, 120, 215);
			CDuiRect rcText = m_vSegments[i].rc;
			pRender->DrawText(rcText, CDuiRect(), m_vSegments[i].sValue, CDuiColor(), m_pOwner->GetRuntimeFont(), DT_CALCRECT | DT_CENTER | DT_VCENTER | DT_SINGLELINE);
			pRender->DrawColor(rcText, CDuiSize(), selColor);

			CDuiColor selectedColor = 0xFFFFFFFF; // 反白显示为白色
			pRender->DrawText(m_vSegments[i].rc, CDuiRect(), m_vSegments[i].sValue, selectedColor, m_pOwner->GetRuntimeFont(), DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		}
		else
		{
			pRender->DrawText(m_vSegments[i].rc, CDuiRect(), m_vSegments[i].sValue, textColor, m_pOwner->GetRuntimeFont(), DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		}
	}

	//2个点
	for (int i = 0; i < 2; i++)
	{
		pRender->DrawText(m_rcPoints[i], CDuiRect(), m_sSeparator, textColor, m_pOwner->GetRuntimeFont(), DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	}

	// 绘制按钮
	if (m_uFormatStyle == DTS_TIMEFORMAT)
	{
		// 绘制上按钮
		DrawButton(pRender, m_rcUpButton, m_stateUpButton, true);
		// 绘制下按钮
		DrawButton(pRender, m_rcDownButton, m_stateDownButton, false);
	}
	else
	{
		// 绘制下拉按钮（向下箭头）
		DrawDropDownButton(pRender, m_rcDropDownButton, m_stateDropDown);
	}

	pRender->EndPaint();
	return 0;
}

LRESULT CDateTimeWndSdl::OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	switch (wParam)
	{
		case VK_LEFT:
			MoveLeft();
			break;
		case VK_RIGHT:
			MoveRight();
			break;
		case VK_HOME:
			MoveHome();
			break;
		case VK_END:
			MoveEnd();
			break;
		case VK_BACK:
			DeleteBackward();
			break;
		case VK_DELETE:
			DeleteForward();
			break;
		case VK_RETURN:
			m_pOwner->GetManager()->SetFocus(NULL);
			Close();
			break;
		case VK_ESCAPE:
			if (m_uFormatStyle == DTS_TIMEFORMAT)
			{
				m_vSegments[0].sValue = m_oldSysTime.wHour;
				m_vSegments[1].sValue = m_oldSysTime.wMinute;
				m_vSegments[2].sValue = m_oldSysTime.wSecond;
			}
			else
			{
				m_vSegments[0].sValue = m_oldSysTime.wYear;
				m_vSegments[1].sValue = m_oldSysTime.wMonth;
				m_vSegments[2].sValue = m_oldSysTime.wDay;
			}
			m_pOwner->GetManager()->SetFocus(NULL);
			Close();  // 取消编辑，不保存
			break;
		default:
			break;
	}
	Invalidate();
	return 0;
}

LRESULT CDateTimeWndSdl::OnLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	CDuiPoint pt(lParam);

	// 先检查是否点击了按钮
	if (m_uFormatStyle == DTS_TIMEFORMAT)
	{
		if (m_rcUpButton.PtInRect(pt))
		{
			m_stateUpButton.SetPushed(true);
			m_stateUpButton.SetCapture(true);

			GetManager()->SetCapture();
			if (m_TimerUpButton.uWinTimer == 0)
			{
				m_TimerUpButton.hWnd = m_hWnd;
				GetManager()->SetTimer(150, &m_TimerUpButton);
			}

			Invalidate();
			return 0;
		}
		if (m_rcDownButton.PtInRect(pt))
		{
			m_stateDownButton.SetPushed(true);
			m_stateDownButton.SetCapture(true);

			GetManager()->SetCapture();
			if (m_TimerDownButton.uWinTimer == 0)
			{
				m_TimerDownButton.hWnd = m_hWnd;
				GetManager()->SetTimer(150, &m_TimerDownButton);
			}

			Invalidate();
			return 0;
		}
	}
	else
	{
		if (m_rcDropDownButton.PtInRect(pt))
		{
			m_stateDropDown.SetPushed(true);
			m_stateDropDown.SetCapture(true);
			Invalidate();
			return 0;
		}
	}

	for (int i = 0; i < 3; i++)
	{
		if (m_vSegments[i].rc.PtInRect(pt))
		{
			if (i == m_nIndex)
			{
				SetFocusSegment(i);
			}
			else
			{
				SetFocusSegment(i);
				//return 0;
			}
			break;
		}
	}
	return 0;
}

LRESULT CDateTimeWndSdl::OnLButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	CDuiPoint pt(lParam);

	// 时间模式的上下按钮
	if (m_uFormatStyle == DTS_TIMEFORMAT)
	{
		if (m_stateUpButton.IsPushed())
		{
			m_stateUpButton.SetPushed(false);
			m_stateUpButton.SetCapture(false);
			if (m_rcUpButton.PtInRect(pt))
				OnClickUpButton();

			//设置定时器递增
			GetManager()->ReleaseCapture();
			GetManager()->KillTimer(&m_TimerUpButton);
			m_TimerUpButton.uWinTimer = 0;

			Invalidate();
			return 0;
		}
		if (m_stateDownButton.IsPushed())
		{
			m_stateDownButton.SetPushed(false);
			m_stateDownButton.SetCapture(false);
			if (m_rcDownButton.PtInRect(pt))
				OnClickDownButton();

			//设置定时器递减
			GetManager()->ReleaseCapture();
			GetManager()->KillTimer(&m_TimerDownButton);
			m_TimerDownButton.uWinTimer = 0;
			Invalidate();
			return 0;
		}
	}
	else
	{
		if (m_stateDropDown.IsPushed())
		{
			m_stateDropDown.SetPushed(false);
			m_stateDropDown.SetCapture(false);
			if (m_rcDropDownButton.PtInRect(pt))
				OnClickDropDown();
			Invalidate();
			return 0;
		}
	}
	return 0;
}

LRESULT CDateTimeWndSdl::OnMouseMove(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	CDuiPoint pt(lParam);
	bool bHotChanged = false;
	bool bCursorChanged = false;

	if (m_uFormatStyle == DTS_TIMEFORMAT)
	{
		// 上按钮
		if (m_rcUpButton.PtInRect(pt))
		{
			if (!m_stateUpButton.IsHot()) { m_stateUpButton.SetHot(true); bHotChanged = true; }
			GetManager()->SetCursor(DUI_HAND);
			bCursorChanged = true;
		}
		else
		{
			if (m_stateUpButton.IsHot()) { m_stateUpButton.SetHot(false); bHotChanged = true; }
		}

		// 下按钮
		if (m_rcDownButton.PtInRect(pt))
		{
			if (!m_stateDownButton.IsHot()) { m_stateDownButton.SetHot(true); bHotChanged = true; }
			if (!bCursorChanged) { GetManager()->SetCursor(DUI_HAND); bCursorChanged = true; }
		}
		else
		{
			if (m_stateDownButton.IsHot()) { m_stateDownButton.SetHot(false); bHotChanged = true; }
		}
	}
	else
	{
		// 下拉按钮
		if (m_rcDropDownButton.PtInRect(pt))
		{
			if (!m_stateDropDown.IsHot()) { m_stateDropDown.SetHot(true); bHotChanged = true; }
			GetManager()->SetCursor(DUI_HAND);
			bCursorChanged = true;
		}
		else
		{
			if (m_stateDropDown.IsHot()) { m_stateDropDown.SetHot(false); bHotChanged = true; }
		}
	}

	// 如果鼠标不在任何按钮区域，恢复为 IBeam（编辑光标）
	if (!bCursorChanged)
	{
		GetManager()->SetCursor(DUI_IBEAM);
	}

	if (bHotChanged)
		Invalidate();

	return 0;
}

LRESULT CDateTimeWndSdl::OnSetFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	DUITRACE(_T("CDateTimeWndSdl::OnSetFocus wParam=%p"), wParam);
	SDL_StartTextInput(m_hWnd);
	GetManager()->SetCursor(DUI_IBEAM);
	return 0;
}

LRESULT CDateTimeWndSdl::OnKillFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	SDL_StopTextInput(m_hWnd);
	GetManager()->SetCursor(DUI_ARROW);

	// 如果日历窗口存在且新焦点正是该日历窗口，则不关闭当前编辑窗口
	if (m_pWindowDropDown && wParam == (WPARAM)m_pWindowDropDown->GetHWND())
		return 0;

	// 如果日历窗口存在但新焦点不是它，说明用户点击了其他地方，应先关闭日历窗口
	if (m_pWindowDropDown)
	{
		((CDialogCalendar*)m_pWindowDropDown)->m_pParentWindow = NULL; //不要关闭父窗口了
		m_pWindowDropDown->Close();   // 关闭日历窗口
	}

	Close();
	return 0;
}

LRESULT CDateTimeWndSdl::OnTimer(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled)
{
	if (wParam == m_TimerUpButton.uWinTimer)
	{
		OnClickUpButton();
		return 0;
	}
	else if(wParam == m_TimerDownButton.uWinTimer)
	{
		OnClickDownButton();
		return 0;
	}

	bHandled = uiFalse;
	return 0;
}

void CDateTimeWndSdl::SetFocusSegment(int index)
{
	if (index >= 3)
		m_nIndex = 0;
	else
		m_nIndex = index;
	m_bReplaceInput = true; // 切换段后，下一次输入覆盖
	Invalidate();
}

void CDateTimeWndSdl::DeleteBackward()
{

}

void CDateTimeWndSdl::DeleteForward()
{

}

void CDateTimeWndSdl::DeleteSelection()
{

}

void CDateTimeWndSdl::MoveLeft()
{
	if (m_nIndex > 0)
		SetFocusSegment(m_nIndex - 1);
}

void CDateTimeWndSdl::MoveRight()
{
	if (m_nIndex < 2)
		SetFocusSegment(m_nIndex + 1);
	return;
}

void CDateTimeWndSdl::MoveHome()
{
	SetFocusSegment(0);
}

void CDateTimeWndSdl::MoveEnd()
{
	SetFocusSegment(2);
}

uiBool CDateTimeWndSdl::CheckInput(int n)
{
	if (m_uFormatStyle == DTS_TIMEFORMAT) // 时间选取框
	{
		if (m_nIndex == 0) // 小时
		{
			return (n >= 0) && (n < 24);
		}
		else if (m_nIndex == 1) // 分钟
		{
			return (n >= 0) && (n < 60);
		}
		else // 秒
		{
			return (n >= 0) && (n < 60);
		}
	}
	else // 日期选取框
	{
		if (m_nIndex == 0) // 年
		{
			return (n >= 1) && (n <= 9999);
		}
		else if (m_nIndex == 1) // 月
		{
			return (n >= 1) && (n <= 12);
		}
		else // 日
		{
			int nYear = m_vSegments[0].sValue.toInt(2000);
			int nMonth = m_vSegments[1].sValue.toInt(1);
			return (n >= 1) && (n <= GetMaxDay(nYear, nMonth));
		}
	}

	return uiFalse;
}

int CDateTimeWndSdl::GetMaxDay(int nYear, int nMonth)
{
	switch (nMonth)
	{
		case 1: case 3: case 5: case 7: case 8: case 10: case 12:
			return 31;
		case 4: case 6: case 9: case 11:
			return 30;
		case 2:
			{
				uiBool bLeap = ((nYear % 4 == 0) && (nYear % 100 != 0)) || (nYear % 400 == 0);
				return bLeap ? 29 : 28;
			}
		default:
			return 31;
	}
}

void CDateTimeWndSdl::ClampDay()
{
	if (m_uFormatStyle == DTS_TIMEFORMAT) return;   // TIME 模式无 Day

	int nYear = m_vSegments[0].sValue.toInt(2000);
	int nMonth = m_vSegments[1].sValue.toInt(1);
	int nDay = m_vSegments[2].sValue.toInt(1);

	int maxDay = GetMaxDay(nYear, nMonth);
	if (nDay > maxDay)
		m_vSegments[2].sValue = maxDay;
}

void CDateTimeWndSdl::CalcSegmentRects()
{
	CDuiRect rcClient;
	GetClientRect(&rcClient);
	if (rcClient.IsEmpty()) return;

	rcClient.SetPadding(m_pOwner->GetTextPadding());

	CDuiRect rcPointBase = rcClient;
	GetManager()->Render()->DrawText(rcPointBase, CDuiRect(),
		m_sSeparator, CDuiColor(), m_pOwner->GetRuntimeFont(),
		DT_CALCRECT | DT_CENTER | DT_VCENTER | DT_SINGLELINE,
		CDuiColor());

	int btnWidth = 20;
	int btnPadding = 2;

	if (m_uFormatStyle == DTS_TIMEFORMAT)
	{
		int btnHeight = (rcClient.GetHeight() - 4) / 2;

		m_rcUpButton.SetRect(rcClient.right - btnWidth - btnPadding,
			rcClient.top + btnPadding, rcClient.right - btnPadding,
			rcClient.top + btnPadding + btnHeight);

		m_rcDownButton.SetRect(rcClient.right - btnWidth - btnPadding,
			m_rcUpButton.bottom, rcClient.right - btnPadding,
			m_rcUpButton.bottom + btnHeight);
	}
	else
	{
		m_rcDropDownButton.SetRect(rcClient.right - btnWidth - btnPadding,
			rcClient.top + btnPadding, rcClient.right - btnPadding,
			rcClient.bottom - btnPadding);
	}

	int segmentsPerSize = (rcClient.GetWidth() - btnWidth - (rcPointBase.GetWidth() * 2)) / 3;

	int right = rcClient.left;
	for (int i = 0; i < 3; i++)
	{
		m_vSegments[i].rc.SetRect(right, rcClient.top, right + segmentsPerSize, rcClient.bottom);
		right += segmentsPerSize;

		if (i < 2)
		{
			m_rcPoints[i].SetRect(right, rcClient.top, right + rcPointBase.GetWidth(), rcClient.bottom);
			right += rcPointBase.GetWidth();
		}
	}
}

// 绘制上下微调按钮（箭头）
void CDateTimeWndSdl::DrawButton(UIRender* pRender, const CDuiRect& rc, const TButtonState& state, bool bUp)
{
	CDuiColor bkColor = 0xFFEEEEEE;
	CDuiColor borderColor = 0xFFAAAAAA;

	if (state.IsPushed())
	{
		bkColor = 0xFFCCCCCC;
	}
	else if (state.IsHot())
	{
		bkColor = 0xFFDDDDDD;
	}

	// 背景和边框
	pRender->DrawColor(rc, CDuiSize(), bkColor);
	pRender->DrawRect(rc, 1, borderColor);

	// 绘制箭头
	CDuiPoint ptCenter = rc.CenterPoint();
	int arrowSize = min(rc.GetWidth(), rc.GetHeight()) / 5;

	CDuiPoint pts[3];
	if (bUp)
	{
		pts[0].SetPoint(ptCenter.x, ptCenter.y - arrowSize );
		pts[1].SetPoint(ptCenter.x - arrowSize, ptCenter.y + arrowSize );
		pts[2].SetPoint(ptCenter.x + arrowSize, ptCenter.y + arrowSize );
	}
	else
	{
		pts[0].SetPoint(ptCenter.x, ptCenter.y + arrowSize );
		pts[1].SetPoint(ptCenter.x - arrowSize, ptCenter.y - arrowSize );
		pts[2].SetPoint(ptCenter.x + arrowSize, ptCenter.y - arrowSize );
	}

	pRender->DrawLine(pts[0].x, pts[0].y, pts[1].x, pts[1].y, 1, 0xFF000000);
	pRender->DrawLine(pts[1].x, pts[1].y, pts[2].x, pts[2].y, 1, 0xFF000000);
	pRender->DrawLine(pts[2].x, pts[2].y, pts[0].x, pts[0].y, 1, 0xFF000000);
}

void CDateTimeWndSdl::DrawDropDownButton(UIRender* pRender, const CDuiRect& rc, const TButtonState& state)
{
	// 样式同上
	CDuiColor bkColor = 0xFFEEEEEE;
	CDuiColor borderColor = 0xFFAAAAAA;
	if (state.IsPushed())
	{
		bkColor = 0xFFCCCCCC;
	}
	else if (state.IsHot())
	{
		bkColor = 0xFFDDDDDD;
	}
	pRender->DrawColor(rc, CDuiSize(), bkColor);
	pRender->DrawRect(rc, 1, borderColor);

	// 向下箭头
	CDuiPoint ptCenter = rc.CenterPoint();
	int arrowSize = min(rc.GetWidth(), rc.GetHeight()) / 5;

	CDuiPoint pts[3] = {
		{ ptCenter.x - arrowSize, ptCenter.y - arrowSize },
		{ ptCenter.x + arrowSize, ptCenter.y - arrowSize },
		{ ptCenter.x, ptCenter.y + arrowSize }
	};
	for (int i = 0; i < 3; ++i)
		pRender->DrawLine(pts[i].x, pts[i].y, pts[(i + 1) % 3].x, pts[(i + 1) % 3].y, 1, 0xFF000000);
}

void CDateTimeWndSdl::OnClickUpButton()
{
	// 增加当前段的值（小时/分钟/秒）
	int curValue = m_vSegments[m_nIndex].sValue.toInt();
	int newValue = curValue + 1;
	if (CheckInput(newValue))
	{
		m_vSegments[m_nIndex].sValue = newValue;
	}
	else
	{

	}
	Invalidate();
}

void CDateTimeWndSdl::OnClickDownButton()
{
	int curValue = m_vSegments[m_nIndex].sValue.toInt();
	int newValue = curValue - 1;
	if (CheckInput(newValue))
	{
		m_vSegments[m_nIndex].sValue = newValue;
	}
	Invalidate();
}

void CDateTimeWndSdl::OnClickDropDown()
{
	if (m_pWindowDropDown)
	{
		((CDialogCalendar*)m_pWindowDropDown)->m_pParentWindow = NULL; //不要关闭父窗口了
		m_pWindowDropDown->Close();
		m_pWindowDropDown = NULL;
	}

	CDialogCalendar* dlg = new CDialogCalendar;
	dlg->m_pParentWindow = this;
	dlg->m_st.wYear = m_vSegments[0].sValue.toInt();
	dlg->m_st.wMonth = m_vSegments[1].sValue.toInt();
	dlg->m_st.wDay = m_vSegments[2].sValue.toInt();
	GetDayOfWeek(dlg->m_st);
	dlg->ShowDialog(m_hWnd);
	m_pWindowDropDown = dlg;

	CDuiRect rcPos = m_pOwner->GetPos();
	CDuiRect rcWndParent;
	m_pOwner->GetManager()->GetWindowRect(&rcWndParent);

	CDuiSize szDlg = dlg->GetManager()->GetInitSize();

	CDuiRect rcDlg;
	dlg->GetWindowRect(&rcDlg);
	int left = rcWndParent.left + rcPos.left;
	int top = rcWndParent.top + rcPos.bottom;
	rcDlg.SetRect(left, top, left + szDlg.cx, top + szDlg.cy);
	dlg->SetWindowPos(left, top, szDlg.cx, szDlg.cy, 0);
}

} // namespace DuiLib
#endif //#ifdef DUILIB_SDL

