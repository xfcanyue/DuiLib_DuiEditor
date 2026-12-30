#include "StdAfx.h"

#include "../Render/UIRender_sdl.h"

#ifdef DUILIB_SDL
namespace DuiLib {

/////////////////////////////////////////////////////////////////////////////////////
//
//
// 定时器回调（运行在独立线程）
static Uint32 SDLCALL Callback_SDL_Timer(void* userdata, SDL_TimerID timerID, Uint32 interval)
{
	TIMERINFO* pTimer = (TIMERINFO*)userdata;

	// 创建自定义事件
	SDL_Event ev;
	SDL_zero(ev);
	ev.type = SDL_EVENT_USER;
	ev.window.windowID = SDL_GetWindowID(pTimer->hWnd);
	ev.user.code = WM_TIMER;
	ev.user.data1 = userdata;
	ev.user.data2 = NULL;

	if (ev.window.windowID == 0)
	{
		return 0;
	}

	// 推送到主线程事件队列（线程安全）
	if (!SDL_PushEvent(&ev)) {
		DUITRACE(_T("PushEvent failed: %s"), SDL_GetError());
	}

	// 返回相同的间隔，让定时器继续运行
	return interval;
}

CPaintManagerSdlUI::CPaintManagerSdlUI()
{
	
}

CPaintManagerSdlUI::~CPaintManagerSdlUI()
{
	CleanupCommonResources();

	DetachCommonResources();
}

void CPaintManagerSdlUI::Init(UIWND hWnd, LPCTSTR pstrName, CWindowWnd *pWindow)
{
	const bool bNewWindow = m_hWndPaint != hWnd;
	CPaintManagerUI::Init(hWnd, pstrName, pWindow); 
	
	if (bNewWindow)
	{
		Render()->Init(this, (PVOID)m_hWndPaint);
	}
}

UIRender *CPaintManagerSdlUI::Render()
{
	if(!m_pRenderEngine)
	{
		m_pRenderEngine = MakeRefPtr<UIRender>(UIGlobal::CreateRenderTarget());
		//m_pRenderEngine->Init(this, NULL);
	}
	ASSERT(m_pRenderEngine);
	return m_pRenderEngine;
}

void CPaintManagerSdlUI::ClearImageTexture(UIRender* pRender)
{
	if (!pRender) return;

	// 获取 SDL_Renderer*
	SDL_Renderer* pSDLRenderer = static_cast<SDL_Renderer*>(pRender->GetHandle());
	if (!pSDLRenderer) return;

	// 遍历全局图片缓存弱索引表，删除 SDL 纹理
	for (int i = 0; i < CPaintManagerUI::s_ImageHash.GetSize(); ++i) {
		CDuiString key = CPaintManagerUI::s_ImageHash.GetAt(i);
		if (key.IsEmpty()) continue;
		UIImage* pImage = static_cast<UIImage*>(CPaintManagerUI::s_ImageHash.Find(key, false));
		if (pImage && pImage->bitmap) {
			UIBitmap_sdl* pBitmapSDL = dynamic_cast<UIBitmap_sdl*>(pImage->bitmap);
			if (pBitmapSDL) {
				pBitmapSDL->DeleteTexture(pSDLRenderer);
			}
		}
	}
}

uiBool CPaintManagerSdlUI::InvalidateRect(UIWND hWnd, const CDuiRect*lpRect, uiBool bErase)
{
	if (m_pWindow)
	{
		if (lpRect && lpRect->left == 0 && lpRect->top == 0 && lpRect->right == 0 && lpRect->bottom == 0)
			return uiFalse;

		UIRender_sdl* pRender = (UIRender_sdl*)Render();
		pRender->InvalidRect(lpRect);

		Uint64 flags = SDL_GetWindowFlags(m_hWndPaint);
		if (!(flags & SDL_WINDOW_MINIMIZED) && !(flags & SDL_WINDOW_HIDDEN)) 
		{
			CWindowSdl::PostDirtyWindow(SDL_GetWindowID(GetPaintWindow()));
		}
	}
	return uiTrue;
}

void CPaintManagerSdlUI::SetCursor(int nCursor)
{
	if (m_pWindow)
	{
		m_pWindow->SetCursor(nCursor);
	}
}

void CPaintManagerSdlUI::SetCapture()
{
	m_bMouseCapture = true;
	SDL_CaptureMouse(true);
}

void CPaintManagerSdlUI::ReleaseCapture()
{
	m_bMouseCapture = false;
	SDL_CaptureMouse(false);
}

bool CPaintManagerSdlUI::IsCaptured()
{
	return m_bMouseCapture;
}

uiBool CPaintManagerSdlUI::SetTimer(UINT uElapse, TIMERINFO* pTimer)
{
	pTimer->uWinTimer = SDL_AddTimer(uElapse, Callback_SDL_Timer, pTimer);
	return pTimer->uWinTimer != 0;
}

uiBool CPaintManagerSdlUI::KillTimer(TIMERINFO* pTimer)
{
	if (pTimer == NULL || pTimer->uWinTimer == 0) return uiFalse;
	if (SDL_RemoveTimer(pTimer->uWinTimer))
	{
		return uiTrue;
	}
	return uiFalse;
}

uiBool CPaintManagerSdlUI::GetCursorPos(LPPOINT pt)
{
	float x, y;
// 		SDL_GetMouseState(&x, &y);
	SDL_GetGlobalMouseState(&x, &y);
	pt->x = (int)x;
	pt->y = (int)y;
	return uiTrue;
}

uiBool CPaintManagerSdlUI::ScreenToClient(LPPOINT pt)
{
	int wx, wy;
	SDL_GetWindowPosition(m_hWndPaint, &wx, &wy);
	pt->x -= wx;
	pt->y -= wy;
	return uiTrue;
}

void CPaintManagerSdlUI::SetWndFocus()
{
	SDL_RaiseWindow(m_hWndPaint);
}

UIWND CPaintManagerSdlUI::GetWndFocus()
{
	return NULL;
}

uiBool CPaintManagerSdlUI::IsZoomed()
{
	Uint64 flags = SDL_GetWindowFlags(m_hWndPaint);
	return (flags & SDL_WINDOW_MAXIMIZED) == SDL_WINDOW_MAXIMIZED;
}

uiBool CPaintManagerSdlUI::IsIconic()
{
	Uint64 flags = SDL_GetWindowFlags(m_hWndPaint);
	return (flags & SDL_WINDOW_MINIMIZED) == SDL_WINDOW_MINIMIZED;
}

uiBool CPaintManagerSdlUI::SetWindowPos(int x, int y, int cx, int cy, UINT uFlags)
{
	if (!IsWindow()) return uiFalse;
	return m_pWindow->SetWindowPos(x, y, cx, cy, uFlags);
}

uiBool CPaintManagerSdlUI::GetWindowRect(LPRECT lpRect)
{
	if (!IsWindow()) return uiFalse;
	return m_pWindow->GetWindowRect(lpRect);
}

uiBool CPaintManagerSdlUI::GetClientRect(LPRECT lpRect)
{
	if (!IsWindow()) return uiFalse;
	return m_pWindow->GetClientRect(lpRect);
}

uiBool CPaintManagerSdlUI::IsKeyDown(UINT uKey)
{
	auto it = DuiLibWindowWnd::m_keyWin32ToSdl.find(uKey);
	if (it == DuiLibWindowWnd::m_keyWin32ToSdl.end())
		return uiFalse;
	const bool* state = SDL_GetKeyboardState(NULL);
	SDL_Scancode scancode = SDL_GetScancodeFromKey((SDL_Keycode)it->second, NULL);
	return state[scancode];
}

uiBool CPaintManagerSdlUI::IsKeyUp(UINT uKey)
{
	return !IsKeyDown(uKey);
}

uiBool CPaintManagerSdlUI::IsCtrlKeyDown()		
{ 
	const bool* state = SDL_GetKeyboardState(NULL);
	return (state[SDL_SCANCODE_LCTRL] || state[SDL_SCANCODE_RCTRL]);
}

uiBool CPaintManagerSdlUI::IsAltKeyDown()			
{ 
	const bool* state = SDL_GetKeyboardState(NULL);
	return (state[SDL_SCANCODE_LALT] || state[SDL_SCANCODE_RALT]);
}

uiBool CPaintManagerSdlUI::IsShiftKeyDown()			
{ 
	const bool* state = SDL_GetKeyboardState(NULL);
	return (state[SDL_SCANCODE_LSHIFT] || state[SDL_SCANCODE_RSHIFT]);
}

uiBool CPaintManagerSdlUI::IsCapsLockKeyOn()		
{ 
	//const bool* state = SDL_GetKeyboardState(NULL);
	//return state[SDL_SCANCODE_CAPSLOCK];
	//上面代码只是获取当前的按下状态,而不是锁状态
	//跨平台方案暂不实现
	return uiFalse;
}

uiBool CPaintManagerSdlUI::IsNumberLockKeyOn()	
{ 
	//const bool* state = SDL_GetKeyboardState(NULL);
	//return state[SDL_SCANCODE_NUMLOCKCLEAR];
	//上面代码只是获取当前的按下状态,而不是锁状态
	//跨平台方案暂不实现
	return uiFalse;
}

UINT CPaintManagerSdlUI::MapKeyState()
{
	UINT uState = 0;
	const bool* state = SDL_GetKeyboardState(NULL);
	if (state[SDL_SCANCODE_LCTRL] || state[SDL_SCANCODE_RCTRL])
		uState |= MK_CONTROL;
	if (state[SDL_SCANCODE_LSHIFT] || state[SDL_SCANCODE_RSHIFT])
		uState |= MK_SHIFT;
	if (state[SDL_SCANCODE_LALT] || state[SDL_SCANCODE_RALT])
		uState |= MK_ALT;
	Uint32 mouse = SDL_GetMouseState(NULL, NULL);
	if (mouse & SDL_BUTTON_LMASK)
		uState |= MK_LBUTTON;
	if (mouse & SDL_BUTTON_RMASK)
		uState |= MK_RBUTTON;
	if (mouse & SDL_BUTTON_MMASK)
		uState |= MK_MBUTTON;
	return uState;
}

DWORD CPaintManagerSdlUI::GetTickCount()
{
	return SDL_GetTicks();
}

void CPaintManagerSdlUI::GetLocalTime(SYSTEMTIME& st)
{
	time_t rawtime;
	struct tm* timeinfo;
	time(&rawtime);
	timeinfo = localtime(&rawtime);
	st.wYear = timeinfo->tm_year + 1900;
	st.wMonth = timeinfo->tm_mon + 1;
	st.wDayOfWeek = timeinfo->tm_wday;
	st.wDay = timeinfo->tm_mday;
	st.wHour = timeinfo->tm_hour;
	st.wMinute = timeinfo->tm_min;
	st.wSecond = timeinfo->tm_sec;
	st.wMilliseconds = 0;
}

void CPaintManagerSdlUI::MessageLoop()
{
	SDL_Event ev;
	MSG msg = { 0 };
	while (CWindowSdl::GetMessage(&ev, &msg))
	{			
		if (ev.type == CWindowSdl::m_EVENT_PAINT_WAKE) //收到唤醒消息
		{
			CWindowSdl::MarkDirtyWindow(ev.user.windowID);
		}
		else
		{
			if (!CWindowSdl::TranslateMessage(&ev, &msg))
				break;
			if (!CPaintManagerUI::TranslateMessage(&msg))
				CWindowSdl::DispatchMessage(&ev, &msg);
		}		

		//队列中没有剩余消息时再去绘制。
		SDL_Event peek;
		if (SDL_PeepEvents(&peek, 1, SDL_PEEKEVENT, SDL_EVENT_FIRST, SDL_EVENT_LAST) <= 0)
		{
			CWindowSdl::PaintDirtyWindow();
		}
	}
}

bool CPaintManagerSdlUI::OnClose(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	TEventUI event = { 0 };
	event.ptMouse = m_ptLastMousePos;
	event.wKeyState = MapKeyState();
	event.dwTimestamp = GetTickCount();
	if (m_pEventHover != NULL) {
		event.Type = UIEVENT_MOUSELEAVE;
		event.pSender = m_pEventHover;
		m_pEventHover->Event(event);
	}
	if (m_pEventClick != NULL) {
		event.Type = UIEVENT_BUTTONUP;
		event.pSender = m_pEventClick;
		m_pEventClick->Event(event);
	}

	SDL_Event ev;
	SDL_zero(ev);
	ev.type = SDL_EVENT_USER;
	ev.window.windowID = SDL_GetWindowID(GetPaintWindow());
	ev.user.code = WM_DESTROY;
	ev.user.data1 = NULL;
	ev.user.data2 = NULL;
	SDL_PushEvent(&ev);
	return false;
}

bool CPaintManagerSdlUI::OnPaint(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (m_pRoot == NULL)
	{
		return true;
	}

	CDuiRect rcClient;
	GetClientRect(&rcClient);
	if (rcClient.IsEmpty())
		return true;

	UIRender_sdl* pRender = (UIRender_sdl*)Render();
	CDuiRect rcPaint = pRender->GetInvalidRect();
	pRender->InvalidRect(NULL);   // 取完就清，OnPaint 内新累积的保留到下次
	if (rcPaint.IsEmpty())
		rcPaint = rcClient;

	bool bNeedSizeMsg = false;

	SetPainting(true);
	if (m_bUpdateNeeded && !m_bLockUpdate)
	{
		m_bUpdateNeeded = false;
		if (m_pRoot->IsUpdateNeeded())
		{
			CDuiRect rcRoot = rcClient;
			m_pRoot->SetPos(rcRoot, true);
			bNeedSizeMsg = true;
		}
		else
		{
			//单独NeedUpdate某个控件时
			CControlUI* pControl = NULL;
			m_aFoundControls.Empty();
			m_pRoot->FindControl(__FindControlsFromUpdate, NULL, UIFIND_VISIBLE | UIFIND_ME_FIRST | UIFIND_UPDATETEST);
			for (int it = 0; it < m_aFoundControls.GetSize(); it++) {
				pControl = static_cast<CControlUI*>(m_aFoundControls[it]);
				//float控件不需要重新计算RelativePos，因为第一次SetPos时，已经把偏移计算好了，并且保存到m_rcItem。
				//if( !pControl->IsFloat() ) pControl->SetPos(pControl->GetPos(), true);
				//else pControl->SetPos(pControl->GetRelativePos(), true);
				pControl->SetPos(pControl->GetPos(), true);
			}
			bNeedSizeMsg = true;
		}

		//第一次绘制窗口之前，发送DUI_MSGTYPE_WINDOWINIT消息
		if (m_bFirstLayout)
		{
			m_bFirstLayout = false;
			SendNotify(m_pRoot, DUI_MSGTYPE_WINDOWINIT, 0, 0, false);
		}
	}

	Render()->BeginPaint();
	Render()->Resize(rcClient);
	//Render()->ClearAlpha(rcPaint);
	GetRoot()->Paint(Render(), rcPaint, NULL);

	for (int i = 0; i < m_aPostPaintControls.GetSize(); i++) {
		CControlUI* pPostPaintControl = static_cast<CControlUI*>(m_aPostPaintControls[i]);
		pPostPaintControl->DoPostPaint(Render(), rcPaint);
	}

	Render()->EndPaint();

	SetPainting(false);
	if (m_bUpdateNeeded) Invalidate();

	// 发送窗口大小改变消息
	if (bNeedSizeMsg) {
		this->SendNotify(m_pRoot, DUI_MSGTYPE_WINDOWSIZE, 0, 0, true);
	}
	return true;
}

bool CPaintManagerSdlUI::OnGetMaxMinInfo(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	return false;
}

bool CPaintManagerSdlUI::OnMouseOver(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (!CPaintManagerUI::OnMouseOver(wParam, lParam, lRes)) return false;
	if (m_pEventHover != NULL) {
		TEventUI event = { 0 };
		event.Type = UIEVENT_SETCURSOR;
		event.pSender = m_pEventHover;
		event.wParam = wParam;
		event.lParam = lParam;
		event.dwTimestamp = GetTickCount();
		event.ptMouse = CDuiPoint(lParam);
		event.wKeyState = MapKeyState();
		m_pEventHover->Event(event);
	}
	return true;
}

bool CPaintManagerSdlUI::OnMouseLeave(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (m_bMouseTracking) 
	{
		SendMessage(WM_MOUSEMOVE, 0, (LPARAM)-1);
	}
	m_bMouseTracking = false;
	return false;
}

bool CPaintManagerSdlUI::OnMouseMove(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	CDuiPoint pt(lParam);
	CControlUI* pNewHover = FindControl(pt);
	if (pNewHover != NULL && pNewHover->GetManager() != this) return false;
	const bool bSendSetCursor = m_pEventClick == NULL;
	CPaintManagerUI::OnMouseMove(wParam, lParam, lRes);
	if (bSendSetCursor && pNewHover != NULL) {
		TEventUI event = { 0 };
		event.Type = UIEVENT_SETCURSOR;
		event.pSender = pNewHover;
		event.ptMouse = pt;
		event.wParam = wParam;
		event.lParam = lParam;
		event.dwTimestamp = GetTickCount();
		event.wKeyState = MapKeyState();
		pNewHover->Event(event);
	}
	return false;
}

bool CPaintManagerSdlUI::OnMouseWheel(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	CDuiPoint pt(lParam);
	m_ptLastMousePos = pt;
	CPaintManagerUI::OnMouseWheel(wParam, lParam, lRes);
	return false;
}

} // namespace DuiLib
#endif //#ifdef DUILIB_SDL

