#include "StdAfx.h"

#ifdef WIN32
#include <zmouse.h>
#endif

namespace DuiLib {

/////////////////////////////////////////////////////////////////////////////////////
//
//

/////////////////////////////////////////////////////////////////////////////////////
HINSTANCE CPaintManagerUI::m_hInstance = NULL;
CDuiString CPaintManagerUI::m_sInstancePath;
TResInfo CPaintManagerUI::m_SharedResInfo;
CStdRefPtr<UIFont> CPaintManagerUI::m_spDefaultFont;	//共享默认字体的实例
CStdStringPtrMap CPaintManagerUI::s_ImageHash;
bool CPaintManagerUI::m_bUseHSL = false;
bool CPaintManagerUI::m_bForceHSL = false;
short CPaintManagerUI::m_H = 180;
short CPaintManagerUI::m_S = 100;
short CPaintManagerUI::m_L = 100;
CStdPtrArray CPaintManagerUI::m_aPreMessages;
CStdPtrArray CPaintManagerUI::m_aPlugins;
bool CPaintManagerUI::m_bInitDPIFromMonitor = false;
CStdPtrArray CPaintManagerUI::m_aFontFiles;

uiBool CPaintManagerUI::UIDESIGNMODE = uiFalse;
uiBool CPaintManagerUI::UIDESIGNPREVIEW = uiFalse;

emRenderEngine CPaintManagerUI::m_emRenderEngine = DuiLib_Render_Default;

CPaintManagerUI::CPaintManagerUI() :
	m_hWndPaint(NULL),
	m_pWindow(NULL),
	m_hwndTooltip(NULL),
	m_pRoot(NULL),
	m_pFocus(NULL), m_pLastFocus(NULL),
	m_pEventHover(NULL),
	m_pEventClick(NULL),
	m_pEventKey(NULL),
	m_bFirstLayout(true),
	m_bFocusNeeded(false),
	m_bUpdateNeeded(false),
	m_bMouseTracking(false),
	m_bMouseCapture(false),
	m_bUsedVirtualWnd(false),
	m_bAsyncNotifyPosted(false), //add by liqs99, 原版的这个成员没有初始化
	m_bForceUseSharedRes(false),
	m_nOpacity(0xFF),
	m_bLayered(false),
	m_bLayeredChanged(false),
	m_bShowUpdateRect(false),
	m_bUseGdiplusText(false),
	m_trh(0),
	m_pDPI(CDPI::CreateDpiObject()),
	m_iTooltipHoverTime(400UL),
	m_bLockUpdate(false),
	m_bNoActivate(false),
	m_bIsPainting(false),
	m_bOffscreenPaint(false)
{
	GDIPLUS_STARTUP_INSTANCE;
	CResourceManager::Instance();

	static uiBool bInitSharedResInfo = uiFalse;
	if (!bInitSharedResInfo)
	{
		m_SharedResInfo.m_dwDefaultDisabledColor = 0xFFA7A6AA;
		m_SharedResInfo.m_dwDefaultFontColor = 0xFF000000;
		m_SharedResInfo.m_dwDefaultLinkFontColor = 0xFF0000FF;
		m_SharedResInfo.m_dwDefaultLinkHoverFontColor = 0xFFD3215F;
		m_SharedResInfo.m_dwDefaultSelectedBkColor = 0xFFBAE4FF;
		m_SharedResInfo.m_CustomFonts.SetAutoDeleteItem(true);
		m_SharedResInfo.m_DefaultFontInfo = TFontInfo();
		m_SharedResInfo.m_DefaultFontInfo.sFontName = _T("微软雅黑");
		m_SharedResInfo.m_DefaultFontInfo.iSize = 12;
		bInitSharedResInfo = uiTrue;
	}

	m_ResInfo.m_dwDefaultDisabledColor = m_SharedResInfo.m_dwDefaultDisabledColor;
	m_ResInfo.m_dwDefaultFontColor = m_SharedResInfo.m_dwDefaultFontColor;
	m_ResInfo.m_dwDefaultLinkFontColor = m_SharedResInfo.m_dwDefaultLinkFontColor;
	m_ResInfo.m_dwDefaultLinkHoverFontColor = m_SharedResInfo.m_dwDefaultLinkHoverFontColor;
	m_ResInfo.m_dwDefaultSelectedBkColor = m_SharedResInfo.m_dwDefaultSelectedBkColor;
	m_ResInfo.m_CustomFonts.SetAutoDeleteItem(true);



	m_ptLastMousePos.SetPoint(-1, -1);


	CShadowUI::Initialize(m_hInstance);

	m_pLangManager = new CLangManagerUI;
	m_bInitWindowParameter = false;
}

CPaintManagerUI::~CPaintManagerUI()
{
	m_ResInfo.m_CustomFonts.RemoveAll();
	if (m_pDPI != NULL) { delete m_pDPI; m_pDPI = NULL; }
}

void CPaintManagerUI::Init(UIWND hWnd, LPCTSTR pstrName, CWindowWnd *pWindow)
{
	m_mNameHash.Resize();
	m_ResInfo.m_CustomFonts.RemoveAll();
	RemoveAllStyle();
	RemoveAllDefaultAttributeList();
	RemoveAllWindowCustomAttribute();
	RemoveAllOptionGroups();
	RemoveAllTimers();

	m_sName = pstrName;
	if (m_hWndPaint != hWnd)
	{
		m_hWndPaint = hWnd;
		m_pWindow = pWindow;
		m_aPreMessages.Add(this);
	}
}

void CPaintManagerUI::CleanupCommonResources()
{
	if (m_pLangManager)
	{
		delete m_pLangManager;
		m_pLangManager = NULL;
	}

	for (int i = 0; i < m_aDelayedCleanup.GetSize(); ++i)
		delete static_cast<CControlUI*>(m_aDelayedCleanup[i]);
	m_aDelayedCleanup.Resize(0);

	for (int i = 0; i < m_aAsyncNotify.GetSize(); ++i)
		delete static_cast<TNotifyUI*>(m_aAsyncNotify[i]);
	m_aAsyncNotify.Resize(0);

	m_mNameHash.Resize(0);
	if (m_pRoot != NULL)
	{
		delete m_pRoot;
		m_pRoot = NULL;
	}

	//删除根控件期间可能又有控件（例如失焦回收的内嵌控件）进入延迟回收队列，
	//此时首轮冲刷已结束，必须再冲刷一次，否则这些控件会随管理器一起泄漏
	for (int i = 0; i < m_aDelayedCleanup.GetSize(); ++i)
		delete static_cast<CControlUI*>(m_aDelayedCleanup[i]);
	m_aDelayedCleanup.Resize(0);

	m_ResInfo.m_CustomFonts.RemoveAll();
	RemoveAllStyle();
	RemoveAllDefaultAttributeList();
	RemoveAllWindowCustomAttribute();
	RemoveAllOptionGroups();
	RemoveAllTimers();
}

void CPaintManagerUI::DetachCommonResources()
{
	m_aPreMessages.Remove(m_aPreMessages.Find(this));
	m_pRenderEngine = NULL;
}

void CPaintManagerUI::ReleaseRender()
{
	m_pRenderEngine = NULL;
}

void CPaintManagerUI::SetRenderEngineType(emRenderEngine render)
{
	if(m_emRenderEngine == render)
		return;

	m_emRenderEngine = render;	
	UIGlobal::Release();
	
	for( int i = 0; i < m_aPreMessages.GetSize(); i++ ) 
	{
		CPaintManagerUI* pManager = static_cast<CPaintManagerUI*>(m_aPreMessages[i]);
		pManager->m_pRenderEngine = NULL;
	}

	//注意，切换渲染引擎，需要重新构造Font，Images等等与渲染相关的资源。
	//但是动态切换引擎，是非常麻烦的。
	//比如UIPicture加载的图像，Edit等等内部控件的字体，应用端通过UIFont创建的字体，通过UIImage加载的图像。这些通通需要重新载入。
	//所以，就没法支持动态切换！！！（gdi和Gdiplus特殊）
}

emRenderEngine CPaintManagerUI::GetRenderEngineType()
{
	return m_emRenderEngine;
}

HINSTANCE CPaintManagerUI::GetInstance()
{
	return m_hInstance;
}

void CPaintManagerUI::SetInstancePath(LPCTSTR pStrPath)
{
	m_sInstancePath = pStrPath;
	if (m_sInstancePath.IsEmpty()) return;
	TCHAR cEnd = m_sInstancePath.GetAt(m_sInstancePath.GetLength() - 1);
	if (cEnd != _T('\\') && cEnd != _T('/')) m_sInstancePath += _T('/');
}

CDuiString CPaintManagerUI::GetInstancePath()
{
	//如果已经获取过 或者 被外部设置过, 只要不是空的, 就返回
	if (!m_sInstancePath.IsEmpty())
		return m_sInstancePath;

#ifdef WIN32
	if (m_hInstance == NULL) return _T("");
	TCHAR tszModule[MAX_PATH + 1] = { 0 };
	::GetModuleFileName(m_hInstance, tszModule, MAX_PATH);
	CDuiString sInstancePath = tszModule;
	int pos = sInstancePath.ReverseFind(_T('\\'));
	if (pos >= 0) sInstancePath = sInstancePath.Left(pos + 1);
	m_sInstancePath = sInstancePath;
#elif defined __linux__
	char  path[4096];
	//获取当前程序绝对路径
	int len = readlink("/proc/self/exe", path, 4096);
	path[len] = '\0';
	CDuiString sInstancePath = path;
	int pos = sInstancePath.ReverseFind(_T('/'));
	if (pos >= 0) sInstancePath = sInstancePath.Left(pos + 1);
	m_sInstancePath = sInstancePath;
#elif defined __APPLE__
	char path[1025];
    memset(path, 0, 1025*sizeof(char));
	unsigned int size = 1024;
	_NSGetExecutablePath(path, &size);
	CDuiString sInstancePath = path;
	int pos = sInstancePath.ReverseFind(_T('/'));
	if (pos >= 0) sInstancePath = sInstancePath.Left(pos + 1);
	m_sInstancePath = sInstancePath;
#endif
	return m_sInstancePath;
}

CDuiString CPaintManagerUI::GetCurrentPath()
{
#ifdef WIN32
	TCHAR tszModule[MAX_PATH + 1] = { 0 };
	::GetCurrentDirectory(MAX_PATH, tszModule);
	return tszModule;
#endif
	return _T("");
}

void CPaintManagerUI::SetInstance(HINSTANCE hInst)
{
	m_hInstance = hInst;
	CResourceManager::Instance().SetAppInstance(hInst);
}

void CPaintManagerUI::SetCurrentPath(LPCTSTR pStrPath)
{
#ifdef WIN32
	::SetCurrentDirectory(pStrPath);
#endif
}

bool CPaintManagerUI::GetHSL(short* H, short* S, short* L)
{
	*H = m_H;
	*S = m_S;
	*L = m_L;
	return m_bUseHSL;
}

void CPaintManagerUI::SetHSL(short H, short S, short L)
{
	bool bUseHSL = H != 180 || S != 100 || L != 100;
	if( m_bUseHSL || m_bUseHSL != bUseHSL ) 
	{
		m_bUseHSL = bUseHSL;
		if( H == m_H && S == m_S && L == m_L ) return;
		m_H = CLAMP(H, 0, 360);
		m_S = CLAMP(S, 0, 200);
		m_L = CLAMP(L, 0, 200);
		AdjustAllImagesHSL();
		for( int i = 0; i < m_aPreMessages.GetSize(); i++ ) {
			CPaintManagerUI* pManager = static_cast<CPaintManagerUI*>(m_aPreMessages[i]);
			if( pManager != NULL ) pManager->Invalidate();
		}
	}
}

bool CPaintManagerUI::IsUseHSL()
{
	return m_bUseHSL;
}

void CPaintManagerUI::SetForceHSL(bool bForceHSL)
{
	m_bForceHSL = bForceHSL;
}

bool CPaintManagerUI::IsForceHSL()
{
	return m_bForceHSL;
}

void CPaintManagerUI::ReloadSkin()
{
	ClearImageCache();
	for( int i = 0; i < m_aPreMessages.GetSize(); i++ ) {
		CPaintManagerUI* pManager = static_cast<CPaintManagerUI*>(m_aPreMessages[i]);
		if( pManager != NULL ) pManager->Invalidate();
	}
}

CPaintManagerUI* CPaintManagerUI::GetPaintManager(LPCTSTR pstrName)
{
	if( pstrName == NULL ) return NULL;
	CDuiString sName = pstrName;
	if( sName.IsEmpty() ) return NULL;
	for( int i = 0; i < m_aPreMessages.GetSize(); i++ ) {
		CPaintManagerUI* pManager = static_cast<CPaintManagerUI*>(m_aPreMessages[i]);
		if( pManager != NULL && sName == pManager->GetName() ) return pManager;
	}
	return NULL;
}

CStdPtrArray* CPaintManagerUI::GetPaintManagers()
{
	return &m_aPreMessages;
}

LRESULT CPaintManagerUI::UIAction(UIWND hWnd, LPCTSTR sControlName, UINT action, WPARAM wparam, LPARAM lparam)
{
	TUIAction act;
	act.sControlName = sControlName;
	act.action = action;
	act.wParam = wparam;
	act.lParam = lparam;
	return DuiLibWindowWnd::SendMessage(hWnd, UIMSG_CONTROL_ACTION, (WPARAM)&act, 0);
}

uiBool CPaintManagerUI::UIActionAsync(UIWND hWnd, LPCTSTR sControlName, UINT action, WPARAM wparam, LPARAM lparam)
{
	TUIAction *act = new TUIAction;
	act->sControlName = sControlName;
	act->action = action;
	act->wParam = wparam;
	act->lParam = lparam;
	if (!DuiLibWindowWnd::PostMessage(hWnd, UIMSG_CONTROL_ACTION_ASYNC, (WPARAM)act, 0))
	{
		delete act;
		return uiFalse;
	}
	return uiTrue;
}

bool CPaintManagerUI::LoadPlugin(LPCTSTR pstrModuleName)
{
#ifdef WIN32
	ASSERT( !::IsBadStringPtr(pstrModuleName,-1) || pstrModuleName == NULL );
	if( pstrModuleName == NULL ) return false;
	HMODULE hModule = ::LoadLibrary(pstrModuleName);
	if( hModule != NULL ) {
		LPCREATECONTROL lpCreateControl = (LPCREATECONTROL)::GetProcAddress(hModule, "CreateControl");
		if( lpCreateControl != NULL ) {
			if( m_aPlugins.Find(lpCreateControl) >= 0 ) return true;
			m_aPlugins.Add(lpCreateControl);
			return true;
		}
	}
#endif
	return false;
}

CStdPtrArray* CPaintManagerUI::GetPlugins()
{
	return &m_aPlugins;
}

UIWND CPaintManagerUI::GetPaintWindow() const
{
	return m_hWndPaint;
}

CWindowWnd *CPaintManagerUI::GetWindow() const
{
	return m_pWindow;
}

UIWND CPaintManagerUI::GetTooltipWindow() const
{
	return m_hwndTooltip;
}

int CPaintManagerUI::GetTooltipHoverTime() const
{
	return m_iTooltipHoverTime;
}

void CPaintManagerUI::SetTooltipHoverTime(int iTime)
{
	m_iTooltipHoverTime = iTime;
}

CDuiString CPaintManagerUI::GetName() const
{
	return m_sName;
}

CDuiPoint CPaintManagerUI::GetLastMousePos() const
{
	return m_ptLastMousePos;
}

CDuiSize CPaintManagerUI::GetInitSize()
{
	return m_szInitWindowSize;
}

void CPaintManagerUI::SetInitSize(int cx, int cy)
{
	m_szInitWindowSize.SetSize(cx, cy);
	if( m_pRoot == NULL && m_hWndPaint != NULL ) {
		SetWindowPos(0, 0, cx, cy, SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
	}
}

CDuiRect& CPaintManagerUI::GetSizeBox()
{
	return m_rcSizeBox;
}

void CPaintManagerUI::SetSizeBox(CDuiRect rcSizeBox)
{
	m_rcSizeBox = rcSizeBox;
}

CDuiRect& CPaintManagerUI::GetCaptionRect()
{
	return m_rcCaption;
}

void CPaintManagerUI::SetCaptionRect(CDuiRect rcCaption)
{
	m_rcCaption = rcCaption;
}

CDuiSize CPaintManagerUI::GetRoundCorner() const
{
	return m_szRoundCorner;
}

void CPaintManagerUI::SetRoundCorner(int cx, int cy)
{
	m_szRoundCorner.SetSize(cx, cy);
}

CDuiSize CPaintManagerUI::GetMinInfo()
{ 
	return GetDPIObj()->LogicalToPixel(m_szMinWindow);
}

void CPaintManagerUI::SetMinInfo(int cx, int cy)
{
	ASSERT(cx>=0 && cy>=0);
	
	m_szMinWindow.SetSize(cx, cy);
}

CDuiSize CPaintManagerUI::GetMaxInfo()
{ 
	return GetDPIObj()->LogicalToPixel(m_szMaxWindow);
}

void CPaintManagerUI::SetMaxInfo(int cx, int cy)
{
	ASSERT(cx>=0 && cy>=0);
	m_szMaxWindow.SetSize(cx, cy);
}

bool CPaintManagerUI::IsShowUpdateRect() const
{
	return m_bShowUpdateRect;
}

void CPaintManagerUI::SetShowUpdateRect(bool show)
{
	m_bShowUpdateRect = show;
}

bool CPaintManagerUI::IsNoActivate()
{
	return m_bNoActivate;
}

void CPaintManagerUI::SetNoActivate(bool bNoActivate)
{
	m_bNoActivate = bNoActivate;
}

BYTE CPaintManagerUI::GetOpacity() const
{
	return m_nOpacity;
}

void CPaintManagerUI::SetOpacity(BYTE nOpacity)
{
	m_nOpacity = nOpacity;
#ifdef DUILIB_WIN32
	if( m_hWndPaint != NULL ) {
		typedef uiBool (__stdcall *PFUNCSETLAYEREDWINDOWATTR)(HWND, COLORREF, BYTE, DWORD);
		PFUNCSETLAYEREDWINDOWATTR fSetLayeredWindowAttributes = NULL;

		HMODULE hUser32 = ::GetModuleHandle(_T("User32.dll"));
		if (hUser32)
		{
			fSetLayeredWindowAttributes = 
				(PFUNCSETLAYEREDWINDOWATTR)::GetProcAddress(hUser32, "SetLayeredWindowAttributes");
			if( fSetLayeredWindowAttributes == NULL ) return;
		}

		DWORD dwStyle = ::GetWindowLong(m_hWndPaint, GWL_EXSTYLE);
		DWORD dwNewStyle = dwStyle;
		if( nOpacity >= 0 && nOpacity < 256 ) dwNewStyle |= WS_EX_LAYERED;
		else dwNewStyle &= ~WS_EX_LAYERED;
		if(dwStyle != dwNewStyle) ::SetWindowLong(m_hWndPaint, GWL_EXSTYLE, dwNewStyle);
		fSetLayeredWindowAttributes(m_hWndPaint, 0, nOpacity, LWA_ALPHA);
	}
#endif
}

bool CPaintManagerUI::IsLayered()
{
	return m_bLayered;
}

CDuiRect& CPaintManagerUI::GetLayeredInset()
{
	return m_rcLayeredInset;
}

void CPaintManagerUI::SetLayeredInset(CDuiRect& rcLayeredInset)
{
	m_rcLayeredInset = rcLayeredInset;
	m_bLayeredChanged = true;
	Invalidate();
}

BYTE CPaintManagerUI::GetLayeredOpacity()
{
	return m_nOpacity;
}

void CPaintManagerUI::SetLayeredOpacity(BYTE nOpacity)
{
	m_nOpacity = nOpacity;
	m_bLayeredChanged = true;
	Invalidate();
}

CDuiString CPaintManagerUI::GetLayeredImage()
{
	return m_pLayeredImage != NULL ? m_pLayeredImage->GetAttrString() : CDuiString();
}

void CPaintManagerUI::SetLayeredImage(LPCTSTR pstrImage)
{
	if (m_pLayeredImage == NULL) m_pLayeredImage = MakeRefPtr<UIImageAttr>(new UIImageAttr);
	m_pLayeredImage->SetAttrString(pstrImage, this);
	m_bLayeredChanged = true;
	Invalidate();
}

void CPaintManagerUI::SetLayeredChanged(bool bChange) { m_bLayeredChanged = bChange; }

bool CPaintManagerUI::IsLayeredChanged() const { return m_bLayeredChanged; }

bool CPaintManagerUI::IsFocusNeeded() const { return m_bFocusNeeded; }

CShadowUI* CPaintManagerUI::GetShadow()
{
	return &m_shadow;
}

void CPaintManagerUI::SetUseGdiplusText(bool bUse)
{
	m_bUseGdiplusText = bUse;
}

bool CPaintManagerUI::IsUseGdiplusText() const
{
	return m_bUseGdiplusText;
}

void CPaintManagerUI::SetGdiplusTextRenderingHint(int trh)
{
	m_trh = trh;
}

int CPaintManagerUI::GetGdiplusTextRenderingHint() const
{
	return m_trh;
}

bool CPaintManagerUI::IsNeedUpdate() const
{
	return m_bUpdateNeeded;
}

void CPaintManagerUI::NeedUpdate()
{
	m_bUpdateNeeded = true;
}

void CPaintManagerUI::LockUpdate(bool bLock)
{
	if (m_bLockUpdate == bLock) return;
	m_bLockUpdate = bLock;
	// 解锁时补发被延后的布局请求，避免锁定期间反复触发重绘。
	if (!bLock && m_bUpdateNeeded && m_hWndPaint) Invalidate();
}

bool CPaintManagerUI::IsLockUpdate()
{
	return m_bLockUpdate;
}
void CPaintManagerUI::Invalidate()
{
	CDuiRect rcClient;
	GetClientRect(&rcClient);
	m_rcLayeredUpdate.Union(m_rcLayeredUpdate, rcClient);
	InvalidateRect(m_hWndPaint, NULL, uiFalse);
}

void CPaintManagerUI::Invalidate(CDuiRect& rcItem)
{
	const int left = rcItem.left < 0 ? 0 : rcItem.left;
	const int top = rcItem.top < 0 ? 0 : rcItem.top;
	const int right = rcItem.right < left ? left : rcItem.right;
	const int bottom = rcItem.bottom < top ? top : rcItem.bottom;
	rcItem.SetRect(left, top, right, bottom);
	m_rcLayeredUpdate.Union(m_rcLayeredUpdate, rcItem);
	InvalidateRect(m_hWndPaint, &rcItem, uiFalse);
}

bool CPaintManagerUI::AttachDialog(CControlUI* pControl)
{
	ASSERT(IsWindow());
	// 创建阴影窗口
	m_shadow.Create(this);

	// Reset any previous attachment
	SetFocus(NULL);
	m_pEventKey = NULL;
	m_pEventHover = NULL;
	m_pEventClick = NULL;
	// Remove the existing control-tree. We might have gotten inside this function as
	// a result of an event fired or similar, so we cannot just delete the objects and
	// pull the internal memory of the calling code. We'll delay the cleanup.
	if( m_pRoot != NULL ) {
		m_aPostPaintControls.Empty();
		AddDelayedCleanup(m_pRoot);
	}
	// Set the dialog root element
	m_pRoot = pControl;
	// Go ahead...
	m_bUpdateNeeded = true;
	m_bFirstLayout = true;
	m_bFocusNeeded = true;
	// Initiate all control
	return InitControls(pControl);
}

bool CPaintManagerUI::InitControls(CControlUI* pControl, CControlUI* pParent /*= NULL*/)
{
	ASSERT(pControl);
	if( pControl == NULL ) return false;
	pControl->SetManager(this, pParent != NULL ? pParent : pControl->GetParent(), true);
	pControl->FindControl(__FindControlFromNameHash, this, UIFIND_ALL);
	return true;
}

void CPaintManagerUI::ReapObjects(CControlUI* pControl)
{
	if( pControl == m_pEventKey ) m_pEventKey = NULL;
	if( pControl == m_pEventHover ) m_pEventHover = NULL;
	if( pControl == m_pEventClick ) m_pEventClick = NULL;
	if( pControl == m_pFocus ) m_pFocus = NULL;
	KillTimer(pControl, -1);
	const CDuiString& sName = pControl->GetName();
	if( !sName.IsEmpty() ) {
		if( pControl == FindControl(sName) ) m_mNameHash.Remove(sName);
	}
	for( int i = 0; i < m_aAsyncNotify.GetSize(); i++ ) {
		TNotifyUI* pMsg = static_cast<TNotifyUI*>(m_aAsyncNotify[i]);
		if( pMsg->pSender == pControl ) pMsg->pSender = NULL;
	}    
}

bool CPaintManagerUI::AddOptionGroup(LPCTSTR pStrGroupName, CControlUI* pControl)
{
	LPVOID lp = m_mOptionGroup.Find(pStrGroupName);
	if( lp ) {
		CStdPtrArray* aOptionGroup = static_cast<CStdPtrArray*>(lp);
		for( int i = 0; i < aOptionGroup->GetSize(); i++ ) {
			if( static_cast<CControlUI*>(aOptionGroup->GetAt(i)) == pControl ) {
				return false;
			}
		}
		aOptionGroup->Add(pControl);
	}
	else {
		CStdPtrArray* aOptionGroup = new CStdPtrArray(6);
		aOptionGroup->Add(pControl);
		m_mOptionGroup.Insert(pStrGroupName, aOptionGroup);
	}
	return true;
}

CStdPtrArray* CPaintManagerUI::GetOptionGroup(LPCTSTR pStrGroupName)
{
	LPVOID lp = m_mOptionGroup.Find(pStrGroupName);
	if( lp ) return static_cast<CStdPtrArray*>(lp);
	return NULL;
}

void CPaintManagerUI::RemoveOptionGroup(LPCTSTR pStrGroupName, CControlUI* pControl)
{
	LPVOID lp = m_mOptionGroup.Find(pStrGroupName);
	if( lp ) {
		CStdPtrArray* aOptionGroup = static_cast<CStdPtrArray*>(lp);
		if( aOptionGroup == NULL ) return;
		for( int i = 0; i < aOptionGroup->GetSize(); i++ ) {
			if( static_cast<CControlUI*>(aOptionGroup->GetAt(i)) == pControl ) {
				aOptionGroup->Remove(i);
				break;
			}
		}
		if( aOptionGroup->IsEmpty() ) {
			delete aOptionGroup;
			m_mOptionGroup.Remove(pStrGroupName);
		}
	}
}

void CPaintManagerUI::RemoveAllOptionGroups()
{
	CStdPtrArray* aOptionGroup;
	for( int i = 0; i< m_mOptionGroup.GetSize(); i++ ) {
		CDuiString key = m_mOptionGroup.GetAt(i);
		if(!key.IsEmpty()) {
			aOptionGroup = static_cast<CStdPtrArray*>(m_mOptionGroup.Find(key));
			delete aOptionGroup;
		}
	}
	m_mOptionGroup.RemoveAll();
}

void CPaintManagerUI::Term()
{
	//卸载脚本引擎
	if(m_funDeleteScriptEngine){
		(*m_funDeleteScriptEngine)(m_pSharedScriptEngine);
	}

	// 销毁资源管理器
	CControlFactory::GetInstance()->Release();
	CLangManagerUI::ReleaseStringTable();

	// 清理共享资源
	// 图片
	ClearImageCache();

	// 字体：释放共享字体实例
	m_SharedResInfo.m_CustomFonts.RemoveAll();
	m_spDefaultFont = NULL;

	// 字体：释放已导入字体文件
	for (int i = 0; i < m_aFontFiles.GetSize(); ++i)
	{
		delete static_cast<tagFontFile*>(m_aFontFiles.GetAt(i));
	}
	m_aFontFiles.Empty();

	// 样式
	CDuiString* pStyle;
	for( int i = 0; i< m_SharedResInfo.m_StyleHash.GetSize(); i++ ) {
		CDuiString key = m_SharedResInfo.m_StyleHash.GetAt(i);
		if(!key.IsEmpty()) {
			pStyle = static_cast<CDuiString*>(m_SharedResInfo.m_StyleHash.Find(key, false));
			if (pStyle) {
				delete pStyle;
				pStyle = NULL;
			}
		}
	}
	m_SharedResInfo.m_StyleHash.RemoveAll();

	// 样式
	CDuiString* pAttr;
	for( int i = 0; i< m_SharedResInfo.m_AttrHash.GetSize(); i++ ) {
		CDuiString key = m_SharedResInfo.m_AttrHash.GetAt(i);
		if(!key.IsEmpty()) {
			pAttr = static_cast<CDuiString*>(m_SharedResInfo.m_AttrHash.Find(key, false));
			if (pAttr) {
				delete pAttr;
				pAttr = NULL;
			}
		}
	}
	m_SharedResInfo.m_AttrHash.RemoveAll();
	// ZIP 句柄已由 CResourceManager 析构时自动关闭


}

CDPI * CPaintManagerUI::GetDPIObj()
{
	ASSERT(m_pDPI != NULL);
	return m_pDPI;
}

void CPaintManagerUI::SetDPI(int iDPI)
{
	SetDPI(iDPI, NULL);
}

void CPaintManagerUI::SetDPI(int iDPI, const CDuiRect* pSuggestedRect)
{
	if (iDPI <= 0 || MulDiv(iDPI, 100, 96) <= 0) return;
	CDPI* pDPI = GetDPIObj();
	const bool bChanged = pDPI->GetDPI() != static_cast<UINT>(iDPI);
	if (!bChanged && !pSuggestedRect) return;

	CDuiRect rcWnd;
	const bool bHasWindow = GetWindowRect(&rcWnd) != uiFalse;
	const bool bResize = bHasWindow && !IsZoomed();
	CDuiSize szWindowLogical;
	if (bResize && !pSuggestedRect)
		szWindowLogical = pDPI->PixelToLogical(CDuiSize(rcWnd));

	if (bChanged)
	{
		pDPI->SetDPI(iDPI);
		ResetDPIAssets();
	}

	if (bHasWindow)
	{
		// 跨屏时优先使用系统建议的位置和尺寸，最大化窗口保持原矩形。
		if (bResize)
		{
			if (pSuggestedRect)
				rcWnd = *pSuggestedRect;
			else
				rcWnd.SetRect(rcWnd.LeftTop(), pDPI->LogicalToPixel(szWindowLogical));
		}
		SetWindowPos(rcWnd.left, rcWnd.top, rcWnd.GetWidth(), rcWnd.GetHeight(), SWP_NOZORDER | SWP_NOACTIVATE);
	}
	if (GetRoot() != NULL) GetRoot()->NeedUpdate();
	PostMessage(UIMSG_SET_DPI, 0, 0);
}

bool CPaintManagerUI::SetInitDPIFromMonitor(bool bAuto)
{
	const bool bOld = m_bInitDPIFromMonitor;
	m_bInitDPIFromMonitor = bAuto;
	return bOld;
}

bool CPaintManagerUI::EnablePerMonitorDPIAwareness()
{
#ifdef DUILIB_WIN32
	static bool bEnabled = false;
	if (!bEnabled) bEnabled = CDpiWin32::SetPerMonitorV2Awareness() != uiFalse;
	return bEnabled;
#else
	return false;
#endif
}

void CPaintManagerUI::SetMainMonitorDefaultDPI()
{
	SetDPI(GetDPIObj()->GetMainMonitorDPI());
}

void CPaintManagerUI::SetAllDPI(int iDPI)
{
	for (int i = 0; i < m_aPreMessages.GetSize(); i++) {
		CPaintManagerUI* pManager = static_cast<CPaintManagerUI*>(m_aPreMessages[i]);
		pManager->SetDPI(iDPI);
	}
}

void CPaintManagerUI::ResetDPIAssets()
{
	// 字体由各控件按当前 DPI 懒解析；RichEdit 在估算、布局、绘制前自行同步宿主字体
}

CControlUI* CPaintManagerUI::GetLastFocus() const //add by liqs99
{
	if(m_pLastFocus == NULL)	return NULL;
	if(!m_pLastFocus->IsEnabled() || !m_pLastFocus->IsVisible())	return NULL;
	return m_pLastFocus;
}

CControlUI* CPaintManagerUI::GetFocus() const
{
	return m_pFocus;
}

void CPaintManagerUI::SetFocus(CControlUI* pControl)
{
	// Already has focus?
	if( pControl == m_pFocus ) return;
	// Remove focus from old control
	if( m_pFocus != NULL ) 
	{
		TEventUI event = { 0 };
		event.Type = UIEVENT_KILLFOCUS;
		event.pSender = pControl;
		event.dwTimestamp = GetTickCount();
		m_pFocus->Event(event);
		SendNotify(m_pFocus, DUI_MSGTYPE_KILLFOCUS);
		m_pLastFocus = m_pFocus;
		m_pFocus = NULL;
	}
	// SetWndFocus 会同步触发 WM_SETFOCUS，须先清空旧焦点，避免原生 EDIT 再次抢回焦点。
	if (!UIDESIGNMODE && GetWndFocus() != m_hWndPaint) SetWndFocus();
	if( pControl == NULL ) return;
	// Set focus to new control
	if( pControl != NULL 
		&& pControl->GetManager() == this 
		&& pControl->IsVisible() 
		&& pControl->IsEnabled() ) 
	{
		m_pFocus = pControl;
		TEventUI event = { 0 };
		event.Type = UIEVENT_SETFOCUS;
		event.pSender = pControl;
		event.dwTimestamp = GetTickCount();
		m_pFocus->Event(event);
		SendNotify(m_pFocus, DUI_MSGTYPE_SETFOCUS);
	}
}

void CPaintManagerUI::SetFocusNeeded(CControlUI* pControl)
{
	SetWndFocus();
	if( pControl == NULL ) return;
	if( m_pFocus != NULL ) {
		TEventUI event = { 0 };
		event.Type = UIEVENT_KILLFOCUS;
		event.pSender = pControl;
		event.dwTimestamp = GetTickCount();
		m_pFocus->Event(event);
		SendNotify(m_pFocus, DUI_MSGTYPE_KILLFOCUS);
		m_pFocus = NULL;
	}
	FINDTABINFO info = { 0 };
	info.pFocus = pControl;
	info.bForward = false;
	m_pFocus = m_pRoot->FindControl(__FindControlFromTab, &info, UIFIND_VISIBLE | UIFIND_ENABLED | UIFIND_ME_FIRST);
	m_bFocusNeeded = true;
	if( m_pRoot != NULL ) m_pRoot->NeedUpdate();
}

bool CPaintManagerUI::SetTimer(CControlUI* pControl, UINT nTimerID, UINT uElapse)
{
	ASSERT(pControl != NULL);
	ASSERT(uElapse > 0);
	for (int i = 0; i < m_aTimers.GetSize(); i++) 
	{
		TIMERINFO* pTimer = static_cast<TIMERINFO*>(m_aTimers[i]);
		if (pTimer->pSender == pControl && pTimer->hWnd == m_hWndPaint && pTimer->nLocalID == nTimerID) 
		{
			if (pTimer->bKilled == true) 
			{
				if (SetTimer(uElapse, pTimer))
				{
					pTimer->bKilled = false;
					return true;
				}
				return false;
			}
			return false;
		}
	}

	TIMERINFO* pTimer = new TIMERINFO;
	if (pTimer == NULL) return uiFalse;
	pTimer->hWnd = m_hWndPaint;
	pTimer->pSender = pControl;
	pTimer->nLocalID = nTimerID;
	pTimer->uWinTimer = 0; // win32的timerID在子类生成
	pTimer->bKilled = false;
	if (!SetTimer(uElapse, pTimer))
	{
		delete pTimer;
		return uiFalse;
	}
	return m_aTimers.Add(pTimer);
}

bool CPaintManagerUI::KillTimer(CControlUI* pControl, UINT nTimerID)
{
	ASSERT(pControl != NULL);
	for (int i = 0; i < m_aTimers.GetSize(); i++) 
	{
		TIMERINFO* pTimer = static_cast<TIMERINFO*>(m_aTimers[i]);
		if (pTimer->pSender == pControl
			&& pTimer->hWnd == m_hWndPaint
			&& pTimer->nLocalID == nTimerID)
		{
			if (pTimer->bKilled == false) 
			{
				KillTimer(pTimer);
				pTimer->bKilled = true;
				return true;
			}
		}
	}
	return false;
}

void CPaintManagerUI::RemoveAllTimers()
{
	for( int i = 0; i < m_aTimers.GetSize(); i++ ) 
	{
		TIMERINFO* pTimer = static_cast<TIMERINFO*>(m_aTimers[i]);
		if( pTimer->hWnd == m_hWndPaint ) 
		{
			if( pTimer->bKilled == false ) 
			{
				KillTimer(pTimer);
			}
			delete pTimer;
		}
	}

	m_aTimers.Empty();
}

void CPaintManagerUI::SetCapture()
{
	m_bMouseCapture = true;
}

void CPaintManagerUI::ReleaseCapture()
{
	m_bMouseCapture = false;
}

bool CPaintManagerUI::IsCaptured()
{
	return m_bMouseCapture;
}

bool CPaintManagerUI::IsPainting()
{
	return m_bIsPainting;
}

void CPaintManagerUI::SetPainting(bool bIsPainting)
{
	m_bIsPainting = bIsPainting;
}

bool CPaintManagerUI::SetNextTabControl(bool bForward)
{
	// If we're in the process of restructuring the layout we can delay the
	// focus calulation until the next repaint.
	if( m_bUpdateNeeded && bForward ) {
		m_bFocusNeeded = true;
		InvalidateRect(m_hWndPaint, NULL, uiFalse);
		return true;
	}
	// Find next/previous tabbable control
	FINDTABINFO info1 = { 0 };
	info1.pFocus = m_pFocus;
	info1.bForward = bForward;
	CControlUI* pControl = m_pRoot->FindControl(__FindControlFromTab, &info1, UIFIND_VISIBLE | UIFIND_ENABLED | UIFIND_ME_FIRST);
	if( pControl == NULL ) {  
		if( bForward ) {
			// Wrap around
			FINDTABINFO info2 = { 0 };
			info2.pFocus = bForward ? NULL : info1.pLast;
			info2.bForward = bForward;
			pControl = m_pRoot->FindControl(__FindControlFromTab, &info2, UIFIND_VISIBLE | UIFIND_ENABLED | UIFIND_ME_FIRST);
		}
		else {
			pControl = info1.pLast;
		}
	}
	if( pControl != NULL ) SetFocus(pControl);
	m_bFocusNeeded = false;
	return true;
}

bool CPaintManagerUI::AddNotifier(INotifyUI* pNotifier)
{
	ASSERT(m_aNotifiers.Find(pNotifier)<0);
	return m_aNotifiers.Add(pNotifier);
}

bool CPaintManagerUI::RemoveNotifier(INotifyUI* pNotifier)
{
	for( int i = 0; i < m_aNotifiers.GetSize(); i++ ) {
		if( static_cast<INotifyUI*>(m_aNotifiers[i]) == pNotifier ) {
			return m_aNotifiers.Remove(i);
		}
	}
	return false;
}

bool CPaintManagerUI::AddPreMessageFilter(IMessageFilterUI* pFilter)
{
	ASSERT(m_aPreMessageFilters.Find(pFilter)<0);
	return m_aPreMessageFilters.Add(pFilter);
}

bool CPaintManagerUI::RemovePreMessageFilter(IMessageFilterUI* pFilter)
{
	for( int i = 0; i < m_aPreMessageFilters.GetSize(); i++ ) {
		if( static_cast<IMessageFilterUI*>(m_aPreMessageFilters[i]) == pFilter ) {
			return m_aPreMessageFilters.Remove(i);
		}
	}
	return false;
}

bool CPaintManagerUI::AddMessageFilter(IMessageFilterUI* pFilter)
{
	ASSERT(m_aMessageFilters.Find(pFilter)<0);
	return m_aMessageFilters.Add(pFilter);
}

bool CPaintManagerUI::RemoveMessageFilter(IMessageFilterUI* pFilter)
{
	for( int i = 0; i < m_aMessageFilters.GetSize(); i++ ) {
		if( static_cast<IMessageFilterUI*>(m_aMessageFilters[i]) == pFilter ) {
			return m_aMessageFilters.Remove(i);
		}
	}
	return false;
}

int CPaintManagerUI::GetPostPaintCount() const
{
	return m_aPostPaintControls.GetSize();
}

bool CPaintManagerUI::IsPostPaint(CControlUI* pControl)
{
	return m_aPostPaintControls.Find(pControl) >= 0;
}

bool CPaintManagerUI::AddPostPaint(CControlUI* pControl)
{
	ASSERT(m_aPostPaintControls.Find(pControl) < 0);
	return m_aPostPaintControls.Add(pControl);
}

bool CPaintManagerUI::RemovePostPaint(CControlUI* pControl)
{
	for( int i = 0; i < m_aPostPaintControls.GetSize(); i++ ) {
		if( static_cast<CControlUI*>(m_aPostPaintControls[i]) == pControl ) {
			return m_aPostPaintControls.Remove(i);
		}
	}
	return false;
}

bool CPaintManagerUI::SetPostPaintIndex(CControlUI* pControl, int iIndex)
{
	RemovePostPaint(pControl);
	return m_aPostPaintControls.InsertAt(iIndex, pControl);
}

void CPaintManagerUI::AddDelayedCleanup(CControlUI* pControl)
{
	if (pControl == NULL) return;
	pControl->SetManager(this, NULL, false);
	m_aDelayedCleanup.Add(pControl);
	PostAsyncNotify();
}

void CPaintManagerUI::AddMouseLeaveNeeded(CControlUI* pControl)
{
	if (pControl == NULL) return;
	for( int i = 0; i < m_aNeedMouseLeaveNeeded.GetSize(); i++ ) {
		if( static_cast<CControlUI*>(m_aNeedMouseLeaveNeeded[i]) == pControl ) {
			return;
		}
	}
	m_aNeedMouseLeaveNeeded.Add(pControl);
}

bool CPaintManagerUI::RemoveMouseLeaveNeeded(CControlUI* pControl)
{
	if (pControl == NULL) return false;
	for( int i = 0; i < m_aNeedMouseLeaveNeeded.GetSize(); i++ ) {
		if( static_cast<CControlUI*>(m_aNeedMouseLeaveNeeded[i]) == pControl ) {
			return m_aNeedMouseLeaveNeeded.Remove(i);
		}
	}
	return false;
}

void CPaintManagerUI::SendNotify(CControlUI* pControl, LPCTSTR pstrMessage, WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/, bool bAsync /*= false*/)
{
	TNotifyUI Msg;
	Msg.pSender = pControl;
	Msg.sType = pstrMessage;
	Msg.wParam = wParam;
	Msg.lParam = lParam;
	SendNotify(Msg, bAsync);
}

void CPaintManagerUI::SendNotify(TNotifyUI& Msg, bool bAsync /*= false*/)
{
	Msg.ptMouse = m_ptLastMousePos;
	Msg.dwTimestamp = GetTickCount();
	if( m_bUsedVirtualWnd )
	{
		Msg.sVirtualWnd = Msg.pSender->GetVirtualWnd();
	}

	if( !bAsync ) {
		// Send to all listeners
		if( Msg.pSender != NULL ) {
			if( Msg.pSender->OnNotify ) Msg.pSender->OnNotify(&Msg);
			if(!Msg.pSender->m_asOnNotify.IsEmpty()) 
				ExecuteScript(Msg.pSender->m_asOnNotify, Msg.pSender, &Msg);
		}
		for( int i = 0; i < m_aNotifiers.GetSize(); i++ ) {
			static_cast<INotifyUI*>(m_aNotifiers[i])->Notify(Msg);
		}
	}
	else 
	{
		//CDuiInnerLock lock(&m_lockAsyncNotify);//add by liq99

		TNotifyUI *pMsg = new TNotifyUI;
		pMsg->pSender = Msg.pSender;
		pMsg->sType = Msg.sType;
		pMsg->wParam = Msg.wParam;
		pMsg->lParam = Msg.lParam;
		pMsg->ptMouse = Msg.ptMouse;
		pMsg->dwTimestamp = Msg.dwTimestamp;
		m_aAsyncNotify.Add(pMsg);

		PostAsyncNotify();
	}
}

bool CPaintManagerUI::IsForceUseSharedRes() const
{
	return m_bForceUseSharedRes;
}

void CPaintManagerUI::SetForceUseSharedRes(bool bForce)
{
	m_bForceUseSharedRes = bForce;
}

CDuiColor CPaintManagerUI::GetDefaultDisabledColor() const
{
	return m_ResInfo.m_dwDefaultDisabledColor;
}

void CPaintManagerUI::SetDefaultDisabledColor(CDuiColor dwColor, bool bShared)
{
	if (bShared)
	{
		if (m_ResInfo.m_dwDefaultDisabledColor == m_SharedResInfo.m_dwDefaultDisabledColor)
			m_ResInfo.m_dwDefaultDisabledColor = dwColor;
		m_SharedResInfo.m_dwDefaultDisabledColor = dwColor;
	}
	else
	{
		m_ResInfo.m_dwDefaultDisabledColor = dwColor;
	}
}

CDuiColor CPaintManagerUI::GetDefaultFontColor() const
{
	return m_ResInfo.m_dwDefaultFontColor;
}

void CPaintManagerUI::SetDefaultFontColor(CDuiColor dwColor, bool bShared)
{
	if (bShared)
	{
		if (m_ResInfo.m_dwDefaultFontColor == m_SharedResInfo.m_dwDefaultFontColor)
			m_ResInfo.m_dwDefaultFontColor = dwColor;
		m_SharedResInfo.m_dwDefaultFontColor = dwColor;
	}
	else
	{
		m_ResInfo.m_dwDefaultFontColor = dwColor;
	}
}

CDuiColor CPaintManagerUI::GetDefaultLinkFontColor() const
{
	return m_ResInfo.m_dwDefaultLinkFontColor;
}

void CPaintManagerUI::SetDefaultLinkFontColor(CDuiColor dwColor, bool bShared)
{
	if (bShared)
	{
		if (m_ResInfo.m_dwDefaultLinkFontColor == m_SharedResInfo.m_dwDefaultLinkFontColor)
			m_ResInfo.m_dwDefaultLinkFontColor = dwColor;
		m_SharedResInfo.m_dwDefaultLinkFontColor = dwColor;
	}
	else
	{
		m_ResInfo.m_dwDefaultLinkFontColor = dwColor;
	}
}

CDuiColor CPaintManagerUI::GetDefaultLinkHoverFontColor() const
{
	return m_ResInfo.m_dwDefaultLinkHoverFontColor;
}

void CPaintManagerUI::SetDefaultLinkHoverFontColor(CDuiColor dwColor, bool bShared)
{
	if (bShared)
	{
		if (m_ResInfo.m_dwDefaultLinkHoverFontColor == m_SharedResInfo.m_dwDefaultLinkHoverFontColor)
			m_ResInfo.m_dwDefaultLinkHoverFontColor = dwColor;
		m_SharedResInfo.m_dwDefaultLinkHoverFontColor = dwColor;
	}
	else
	{
		m_ResInfo.m_dwDefaultLinkHoverFontColor = dwColor;
	}
}

CDuiColor CPaintManagerUI::GetDefaultSelectedBkColor() const
{
	return m_ResInfo.m_dwDefaultSelectedBkColor;
}

void CPaintManagerUI::SetDefaultSelectedBkColor(CDuiColor dwColor, bool bShared)
{
	if (bShared)
	{
		if (m_ResInfo.m_dwDefaultSelectedBkColor == m_SharedResInfo.m_dwDefaultSelectedBkColor)
			m_ResInfo.m_dwDefaultSelectedBkColor = dwColor;
		m_SharedResInfo.m_dwDefaultSelectedBkColor = dwColor;
	}
	else
	{
		m_ResInfo.m_dwDefaultSelectedBkColor = dwColor;
	}
}

void CPaintManagerUI::RemoveImage(const UIImage* pImage)
{
	if (pImage == NULL) return;
	for (int i = 0; i < s_ImageHash.GetSize(); i++)
	{
		CDuiString key = s_ImageHash.GetAt(i);
		if (!key.IsEmpty() && s_ImageHash.Find(key, false) == pImage)
		{
			s_ImageHash.Remove(key);
			return;
		}
	}
}

void CPaintManagerUI::RemoveImage(LPCTSTR key)
{
	s_ImageHash.Remove(key);
}

RefUIImage CPaintManagerUI::GetImage(LPCTSTR key)
{
	return RefUIImage(static_cast<UIImage *>(s_ImageHash.Find(key, false)));
}

bool CPaintManagerUI::AddImage(LPCTSTR key, UIImage* pImage)
{
	if (!key || *key == _T('\0')) return false;
	if (s_ImageHash.Find(key, false))
		return false;
	if (s_ImageHash.Insert(key, pImage))
	{
		pImage->SetBindingImageCash(uiTrue);
		return uiTrue;
	}
	return uiFalse;
}

void CPaintManagerUI::AdjustAllImagesHSL()
{
	for (int i = 0; i < s_ImageHash.GetSize(); i++)
	{
		CDuiString key = s_ImageHash.GetAt(i);
		if (key.IsEmpty()) continue;
		UIImage* data = static_cast<UIImage*>(s_ImageHash.Find(key, false));
		if (data && (data->bUseHSL || IsForceHSL()))
		{
			data->AdjustHslImage(m_bUseHSL, m_H, m_S, m_L);
		}
	}
}

void CPaintManagerUI::ClearImageCache()
{
	//弱索引表不持有引用：这里只断开关联，对象由 UIImageAttr 的 CStdRefPtr 持有，
	//引用归零时 UIImage::OnFinalRelease() 会自行调用 RemoveImage() 摘除表项
	for (int i = 0; i < s_ImageHash.GetSize(); i++)
	{
		CDuiString key = s_ImageHash.GetAt(i);
		UIImage* pImage = static_cast<UIImage*>(s_ImageHash.Find(key, false));
		if (pImage) pImage->SetDirty(uiTrue); //仅做标记
	}
	s_ImageHash.RemoveAll();
}

void CPaintManagerUI::PostAsyncNotify()
{
	if (!m_bAsyncNotifyPosted) {
		PostMessage(WM_APP + 1, 0, 0L);
		m_bAsyncNotifyPosted = true;
	}
}

void CPaintManagerUI::AddDefaultAttributeList(LPCTSTR pStrControlName, LPCTSTR pStrControlAttrList, bool bShared)
{
	if (bShared || m_bForceUseSharedRes)
	{
		CDuiString* pDefaultAttr = new CDuiString(pStrControlAttrList);
		if (pDefaultAttr != NULL)
		{
			CDuiString* pOldDefaultAttr = static_cast<CDuiString*>(m_SharedResInfo.m_AttrHash.Set(pStrControlName, (LPVOID)pDefaultAttr));
			if (pOldDefaultAttr) delete pOldDefaultAttr;
		}
	}
	else
	{
		CDuiString* pDefaultAttr = new CDuiString(pStrControlAttrList);
		if (pDefaultAttr != NULL)
		{
			CDuiString* pOldDefaultAttr = static_cast<CDuiString*>(m_ResInfo.m_AttrHash.Set(pStrControlName, (LPVOID)pDefaultAttr));
			if (pOldDefaultAttr) delete pOldDefaultAttr;
		}
	}
}

CDuiString CPaintManagerUI::GetDefaultAttributeList(LPCTSTR pStrControlName) const
{
	CDuiString* pDefaultAttr = static_cast<CDuiString*>(m_ResInfo.m_AttrHash.Find(pStrControlName));
	if( !pDefaultAttr ) pDefaultAttr = static_cast<CDuiString*>(m_SharedResInfo.m_AttrHash.Find(pStrControlName));
	if (pDefaultAttr) return *pDefaultAttr;
	return CDuiString();
}

bool CPaintManagerUI::RemoveDefaultAttributeList(LPCTSTR pStrControlName, bool bShared)
{
	if (bShared)
	{
		CDuiString* pDefaultAttr = static_cast<CDuiString*>(m_SharedResInfo.m_AttrHash.Find(pStrControlName));
		if( !pDefaultAttr ) return false;

		delete pDefaultAttr;
		return m_SharedResInfo.m_AttrHash.Remove(pStrControlName);
	}
	else
	{
		CDuiString* pDefaultAttr = static_cast<CDuiString*>(m_ResInfo.m_AttrHash.Find(pStrControlName));
		if( !pDefaultAttr ) return false;

		delete pDefaultAttr;
		return m_ResInfo.m_AttrHash.Remove(pStrControlName);
	}
}

void CPaintManagerUI::RemoveAllDefaultAttributeList(bool bShared)
{
	if (bShared)
	{
		CDuiString* pDefaultAttr;
		for( int i = 0; i< m_SharedResInfo.m_AttrHash.GetSize(); i++ ) {
			CDuiString key = m_SharedResInfo.m_AttrHash.GetAt(i);
			if(!key.IsEmpty()) {
				pDefaultAttr = static_cast<CDuiString*>(m_SharedResInfo.m_AttrHash.Find(key));
				if (pDefaultAttr) delete pDefaultAttr;
			}
		}
		m_SharedResInfo.m_AttrHash.RemoveAll();
	}
	else
	{
		CDuiString* pDefaultAttr;
		for( int i = 0; i< m_ResInfo.m_AttrHash.GetSize(); i++ ) {
			CDuiString key = m_ResInfo.m_AttrHash.GetAt(i);
			if(!key.IsEmpty()) {
				pDefaultAttr = static_cast<CDuiString*>(m_ResInfo.m_AttrHash.Find(key));
				if (pDefaultAttr) delete pDefaultAttr;
			}
		}
		m_ResInfo.m_AttrHash.RemoveAll();
	}
}

void CPaintManagerUI::AddWindowCustomAttribute(LPCTSTR pstrName, LPCTSTR pstrAttr)
{
	if( pstrName == NULL || pstrName[0] == _T('\0') || pstrAttr == NULL || pstrAttr[0] == _T('\0') ) return;
	CDuiString* pCostomAttr = new CDuiString(pstrAttr);
	if (pCostomAttr != NULL) {
		if (m_mWindowCustomAttrHash.Find(pstrName) == NULL)
			m_mWindowCustomAttrHash.Set(pstrName, (LPVOID)pCostomAttr);
		else
			delete pCostomAttr;
	}
}

CDuiString CPaintManagerUI::GetWindowCustomAttribute(LPCTSTR pstrName) const
{
	if( pstrName == NULL || pstrName[0] == _T('\0') ) return CDuiString();
	CDuiString* pCostomAttr = static_cast<CDuiString*>(m_mWindowCustomAttrHash.Find(pstrName));
	if( pCostomAttr ) return *pCostomAttr;
	return CDuiString();
}

bool CPaintManagerUI::RemoveWindowCustomAttribute(LPCTSTR pstrName)
{
	if( pstrName == NULL || pstrName[0] == _T('\0') ) return NULL;
	CDuiString* pCostomAttr = static_cast<CDuiString*>(m_mWindowCustomAttrHash.Find(pstrName));
	if( !pCostomAttr ) return false;

	delete pCostomAttr;
	return m_mWindowCustomAttrHash.Remove(pstrName);
}

void CPaintManagerUI::RemoveAllWindowCustomAttribute()
{
	CDuiString* pCostomAttr;
	for( int i = 0; i< m_mWindowCustomAttrHash.GetSize(); i++ ) {
		CDuiString key = m_mWindowCustomAttrHash.GetAt(i);
		if(!key.IsEmpty()) {
			pCostomAttr = static_cast<CDuiString*>(m_mWindowCustomAttrHash.Find(key));
			delete pCostomAttr;
		}
	}
	m_mWindowCustomAttrHash.Resize();
}

CControlUI* CPaintManagerUI::GetRoot() const
{
	//ASSERT(m_pRoot);
	return m_pRoot;
}

CControlUI* CPaintManagerUI::FindControl(CDuiPoint pt) const
{
	//ASSERT(m_pRoot);
	if(!m_pRoot) return NULL;
	return m_pRoot->FindControl(__FindControlFromPoint, &pt, UIFIND_VISIBLE | UIFIND_HITTEST | UIFIND_TOP_FIRST);
}

CControlUI* CPaintManagerUI::FindControl(LPCTSTR pstrName) const
{
	//ASSERT(m_pRoot);
	if(!m_pRoot) return NULL;
	return static_cast<CControlUI*>(m_mNameHash.Find(pstrName));
}

// 	CControlUI* CPaintManagerUI::FindControl(const CDuiString &strName) const
// 	{
// 		if(!m_pRoot) return NULL;
// 		return static_cast<CControlUI*>(m_mNameHash.Find(strName));
// 	}

CControlUI* CPaintManagerUI::FindSubControlByPoint(CControlUI* pParent, CDuiPoint pt) const
{
	if( pParent == NULL ) pParent = GetRoot();
	//ASSERT(pParent);
	if(!pParent) return NULL;
	return pParent->FindControl(__FindControlFromPoint, &pt, UIFIND_VISIBLE | UIFIND_HITTEST | UIFIND_TOP_FIRST);
}

CControlUI* CPaintManagerUI::FindSubControlByName(CControlUI* pParent, LPCTSTR pstrName) const
{
	if( pParent == NULL ) pParent = GetRoot();
	//ASSERT(pParent);
	if(!pParent) return NULL;
	return pParent->FindControl(__FindControlFromName, (LPVOID)pstrName, UIFIND_ALL);
}

CControlUI* CPaintManagerUI::FindSubControlByClass(CControlUI* pParent, LPCTSTR pstrClass, int iIndex)
{
	if( pParent == NULL ) pParent = GetRoot();
	//ASSERT(pParent);
	if(!pParent) return NULL;
	m_aFoundControls.Resize(iIndex + 1);
	return pParent->FindControl(__FindControlFromClass, (LPVOID)pstrClass, UIFIND_ALL);
}

CStdPtrArray* CPaintManagerUI::FindSubControlsByClass(CControlUI* pParent, LPCTSTR pstrClass)
{
	if( pParent == NULL ) pParent = GetRoot();
	//ASSERT(pParent);
	if(!pParent) return NULL;
	m_aFoundControls.Empty();
	pParent->FindControl(__FindControlsFromClass, (LPVOID)pstrClass, UIFIND_ALL);
	return &m_aFoundControls;
}

CStdPtrArray* CPaintManagerUI::FindSubControlsByInterface(CControlUI* pParent, LPCTSTR pstrClass)
{
	if (pParent == NULL) pParent = GetRoot();
	//ASSERT(pParent);
	if (!pParent) return NULL;
	m_aFoundControls.Empty();
	pParent->FindControl(__FindControlsFromInterface, (LPVOID)pstrClass, UIFIND_ALL);
	return &m_aFoundControls;
}

CStdPtrArray* CPaintManagerUI::GetFoundControls()
{
	return &m_aFoundControls;
}

CControlUI* CALLBACK CPaintManagerUI::__FindControlFromNameHash(CControlUI* pThis, LPVOID pData)
{
	CPaintManagerUI* pManager = static_cast<CPaintManagerUI*>(pData);
	const CDuiString& sName = pThis->GetName();
	if( sName.IsEmpty() ) return NULL;
	// Add this control to the hash list
	pManager->m_mNameHash.Set(sName, pThis);
	return NULL; // Attempt to add all controls
}

CControlUI* CALLBACK CPaintManagerUI::__FindControlFromCount(CControlUI* /*pThis*/, LPVOID pData)
{
	int* pnCount = static_cast<int*>(pData);
	(*pnCount)++;
	return NULL;  // Count all controls
}

CControlUI* CALLBACK CPaintManagerUI::__FindControlFromPoint(CControlUI* pThis, LPVOID pData)
{
	LPPOINT pPoint = static_cast<LPPOINT>(pData);
	return pThis->GetPos().PtInRect(*pPoint) ? pThis : NULL;
}

CControlUI* CALLBACK CPaintManagerUI::__FindControlFromTab(CControlUI* pThis, LPVOID pData)
{
	FINDTABINFO* pInfo = static_cast<FINDTABINFO*>(pData);
	if( pInfo->pFocus == pThis ) {
		if( pInfo->bForward ) pInfo->bNextIsIt = true;
		return pInfo->bForward ? NULL : pInfo->pLast;
	}
	if( (pThis->GetControlFlags() & UIFLAG_TABSTOP) == 0 ) return NULL;
	pInfo->pLast = pThis;
	if( pInfo->bNextIsIt ) return pThis;
	if( pInfo->pFocus == NULL ) return pThis;
	return NULL;  // Examine all controls
}

CControlUI* CALLBACK CPaintManagerUI::__FindControlFromShortcut(CControlUI* pThis, LPVOID pData)
{
	if( !pThis->IsVisible() ) return NULL; 
	FINDSHORTCUT* pFS = static_cast<FINDSHORTCUT*>(pData);
	if( pFS->ch == toupper(pThis->GetShortcut()) ) pFS->bPickNext = true;
	if( _tcsicmp(pThis->GetClass(), _T("Label")) == 0 ) return NULL;   // Labels never get focus!
	return pFS->bPickNext ? pThis : NULL;
}

CControlUI* CALLBACK CPaintManagerUI::__FindControlFromName(CControlUI* pThis, LPVOID pData)
{
	LPCTSTR pstrName = static_cast<LPCTSTR>(pData);
	const CDuiString& sName = pThis->GetName();
	if( sName.IsEmpty() ) return NULL;
	return (_tcsicmp(sName, pstrName) == 0) ? pThis : NULL;
}

CControlUI* CALLBACK CPaintManagerUI::__FindControlFromClass(CControlUI* pThis, LPVOID pData)
{
	LPCTSTR pstrType = static_cast<LPCTSTR>(pData);
	CStdPtrArray* pFoundControls = pThis->GetManager()->GetFoundControls();
	if( _tcscmp(pstrType, _T("*")) == 0 || _tcscmp(pstrType, pThis->GetClass()) == 0 ) {
		int iIndex = -1;
		while( pFoundControls->GetAt(++iIndex) != NULL ) ;
		if( iIndex < pFoundControls->GetSize() ) pFoundControls->SetAt(iIndex, pThis);
	}
	if( pFoundControls->GetAt(pFoundControls->GetSize() - 1) != NULL ) return pThis; 
	return NULL;
}

CControlUI* CALLBACK CPaintManagerUI::__FindControlsFromClass(CControlUI* pThis, LPVOID pData)
{
	LPCTSTR pstrType = static_cast<LPCTSTR>(pData);
	if( _tcscmp(pstrType, _T("*")) == 0 || _tcscmp(pstrType, pThis->GetClass()) == 0 ) 
		pThis->GetManager()->GetFoundControls()->Add((LPVOID)pThis);
	return NULL;
}

CControlUI* CALLBACK CPaintManagerUI::__FindControlsFromInterface(CControlUI* pThis, LPVOID pData)
{
	LPCTSTR pstrType = static_cast<LPCTSTR>(pData);
	if (pThis->GetInterface(pstrType) != NULL)
		pThis->GetManager()->GetFoundControls()->Add((LPVOID)pThis);
	return NULL;
}

CControlUI* CALLBACK CPaintManagerUI::__FindControlsFromUpdate(CControlUI* pThis, LPVOID pData)
{
	if( pThis->IsUpdateNeeded() ) {
		pThis->GetManager()->GetFoundControls()->Add((LPVOID)pThis);
		return pThis;
	}
	return NULL;
}

bool CPaintManagerUI::TranslateMessage(const LPMSG pMsg)
{
	// Pretranslate Message takes care of system-wide messages, such as
	// tabbing and shortcut key-combos. We'll look for all messages for
	// each window and any child control attached.
	LRESULT lRes = 0;
	if (DuiLibWindowWnd::IsChildWindow((UIWND)pMsg->hwnd))
	{
		UIWND hWndParent = DuiLibWindowWnd::GetParentWindow((UIWND)pMsg->hwnd);

		for (int i = 0; i < m_aPreMessages.GetSize(); i++)
		{
			CPaintManagerUI* pT = static_cast<CPaintManagerUI*>(m_aPreMessages[i]);
			UIWND hTempParent = hWndParent;
			while (hTempParent)
			{
				if ((UIWND)pMsg->hwnd == pT->GetPaintWindow() || hTempParent == pT->GetPaintWindow())
				{
					if (pT->TranslateAccelerator(pMsg))
						return true;

					pT->PreMessageHandler(pMsg->message, pMsg->wParam, pMsg->lParam, lRes);
				}
				hTempParent = DuiLibWindowWnd::GetParentWindow(hTempParent);
			}
		}
	}
	else
	{
		for (int i = 0; i < m_aPreMessages.GetSize(); i++)
		{
			CPaintManagerUI* pT = static_cast<CPaintManagerUI*>(m_aPreMessages[i]);
			if ((UIWND)pMsg->hwnd == pT->GetPaintWindow())
			{
				if (pT->TranslateAccelerator(pMsg))
					return true;

				if (pT->PreMessageHandler(pMsg->message, pMsg->wParam, pMsg->lParam, lRes))
					return true;

				return false;
			}
		}
	}
	return false;
}

bool CPaintManagerUI::AddTranslateAccelerator(ITranslateAccelerator* pTranslateAccelerator)
{
	ASSERT(m_aTranslateAccelerator.Find(pTranslateAccelerator) < 0);
	return m_aTranslateAccelerator.Add(pTranslateAccelerator);
}

bool CPaintManagerUI::RemoveTranslateAccelerator(ITranslateAccelerator* pTranslateAccelerator)
{
	for (int i = 0; i < m_aTranslateAccelerator.GetSize(); i++)
	{
		if (static_cast<ITranslateAccelerator*>(m_aTranslateAccelerator[i]) == pTranslateAccelerator)
		{
			return m_aTranslateAccelerator.Remove(i);
		}
	}
	return false;
}

bool CPaintManagerUI::TranslateAccelerator(LPMSG pMsg)
{
	for (int i = 0; i < m_aTranslateAccelerator.GetSize(); i++)
	{
		LRESULT lResult = static_cast<ITranslateAccelerator*>(m_aTranslateAccelerator[i])->TranslateAccelerator(pMsg);
		if (lResult == S_OK) return true;
	}
	return false;
}

bool CPaintManagerUI::PreMessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT& /*lRes*/)
{
	for (int i = 0; i < m_aPreMessageFilters.GetSize(); i++)
	{
		bool bHandled = false;
		LRESULT lResult = static_cast<IMessageFilterUI*>(m_aPreMessageFilters[i])->MessageHandler(uMsg, wParam, lParam, bHandled);
		if (bHandled) {
			return true;
		}
	}

	switch (uMsg) 
	{
		case WM_KEYDOWN:
			{
				// Tabbing between controls
				if (wParam == VK_TAB) 
				{
					#ifdef DUILIB_WIN32
					if (m_pFocus && m_pFocus->IsVisible() && m_pFocus->IsEnabled() && _tcsstr(m_pFocus->GetClass(), _T("RichEdit")) != NULL) {
						if (static_cast<CRichEditUI*>(m_pFocus)->IsWantTab()) 
							return false;
					}
					#endif
					if (m_pFocus && m_pFocus->IsVisible() && m_pFocus->IsEnabled() && _tcsstr(m_pFocus->GetClass(), _T("WkeWebkitUI")) != NULL) {
						return false;
					}
					SetNextTabControl(!IsShiftKeyDown());
					return true;
				}
			}
			break;
		case WM_SYSCHAR:
			{
				// Handle ALT-shortcut key-combinations
				FINDSHORTCUT fs = { 0 };
				fs.ch = toupper((int)wParam);
				CControlUI* pControl = m_pRoot->FindControl(__FindControlFromShortcut, &fs, UIFIND_ENABLED | UIFIND_ME_FIRST | UIFIND_TOP_FIRST);
				if (pControl != NULL) 
				{
					pControl->SetFocus();
					pControl->Activate();
					return true;
				}
			}
			break;
		case WM_SYSKEYDOWN:
			{
				if (m_pFocus != NULL) 
				{
					TEventUI event = { 0 };
					event.Type = UIEVENT_SYSKEY;
					event.chKey = (TCHAR)wParam;
					event.ptMouse = m_ptLastMousePos;
					event.wKeyState = MapKeyState();
					event.dwTimestamp = GetTickCount();
					m_pFocus->Event(event);
				}
			}
			break;
	}
	return false;
}

bool CPaintManagerUI::MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (m_hWndPaint == NULL) return false;
#ifdef DUILIB_WIN32
	if (uMsg == WM_CAPTURECHANGED || uMsg == WM_CANCELMODE)
	{
		if (uMsg == WM_CAPTURECHANGED) m_bMouseCapture = false;
		// 捕获意外丢失时取消拖动，不用模拟抬起提交滑块位置。
		if (m_pEventClick)
		{
			CScrollBarUI* pBar = static_cast<CScrollBarUI*>(m_pEventClick->GetInterface(DUI_CTR_SCROLLBAR));
			if (pBar)
			{
				m_pEventClick = NULL;
				pBar->CancelInteraction();
			}
		}
	}
#endif
	// Cycle through listeners
	for (int i = 0; i < m_aMessageFilters.GetSize(); i++)
	{
		bool bHandled = false;
		LRESULT lResult = static_cast<IMessageFilterUI*>(m_aMessageFilters[i])->MessageHandler(uMsg, wParam, lParam, bHandled);
		if (bHandled) {
			lRes = lResult;
			switch (uMsg) {
				case WM_MOUSEMOVE:
				case WM_LBUTTONDOWN:
				case WM_LBUTTONDBLCLK:
				case WM_LBUTTONUP:
					{
						CDuiPoint pt(lParam);
						m_ptLastMousePos = pt;
					}
					break;
				case WM_CONTEXTMENU:
				case WM_MOUSEWHEEL:
					{
						CDuiPoint pt(lParam);
						ScreenToClient(&pt);
						m_ptLastMousePos = pt;
					}
					break;
			}
			return true;
		}
	}

	if (m_bLayered) 
	{
		switch (uMsg) 
		{
			case WM_NCACTIVATE:
				if (!IsIconic()) 
				{
					lRes = (wParam == 0) ? uiTrue : uiFalse;
					return true;
				}
				break;
			case WM_NCCALCSIZE:
			case WM_NCPAINT:
				lRes = 0;
				return true;
		}
	}

	// Custom handling of events
	switch (uMsg) {
		case WM_APP + 1:
			return OnApp1(wParam, lParam, lRes);
			break;
		case WM_CLOSE:
			return OnClose(wParam, lParam, lRes);
			break;
		case WM_ERASEBKGND:
			{
				// We'll do the painting here...
				lRes = 1;
				return true;
				return OnEraseBkgnd(wParam, lParam, lRes); //预留，不调用
			}
			break;
		case WM_PAINT:
			return OnPaint(wParam, lParam, lRes);
			break;
		case WM_PRINTCLIENT:
			return false;
			return OnPrintClient(wParam, lParam, lRes);
			break;
#ifdef DUILIB_WIN32
		case WM_MOVE:
			// 分层窗口的原生 EDIT 是独立弹窗，不随宿主自动移动。
			if (IsLayered() && m_pFocus)
			{
				CEditUI* pEdit = static_cast<CEditUI*>(m_pFocus->GetInterface(DUI_CTR_EDIT));
				if (pEdit) pEdit->UpdateNativeWindowPosition();
			}
			return false;
#endif
		case WM_DPICHANGED:
#ifdef DUILIB_WIN32
			if (lParam)
			{
				CDuiRect rcSuggested(reinterpret_cast<LPCRECT>(lParam));
				SetDPI(LOWORD(wParam), &rcSuggested);
			}
			else
#endif
				SetDPI(LOWORD(wParam));
			lRes = 0;
			return true;
		case WM_GETMINMAXINFO:
			return OnGetMaxMinInfo(wParam, lParam, lRes);
			break;
		case WM_SIZE:
			return OnSize(wParam, lParam, lRes);
			break;
		case WM_TIMER:
			return OnTimer(wParam, lParam, lRes);
			break;
		case WM_MOUSEHOVER:
			return OnMouseOver(wParam, lParam, lRes);
			break;
		case WM_MOUSELEAVE:
			return OnMouseLeave(wParam, lParam, lRes);
			break;
		case WM_MOUSEMOVE:
			return OnMouseMove(wParam, lParam, lRes);
			break;
		case WM_LBUTTONDOWN:
			return OnLButtonDown(wParam, lParam, lRes);
			break;
		case WM_LBUTTONDBLCLK:
			return OnLButtonDbClick(wParam, lParam, lRes);
			break;
		case WM_LBUTTONUP:
			return OnLButtonUp(wParam, lParam, lRes);
			break;
		case WM_RBUTTONDOWN:
			return OnRButtonDown(wParam, lParam, lRes);
			break;
		case WM_RBUTTONUP:
			return OnRButtonUp(wParam, lParam, lRes);
			break;
		case WM_MBUTTONDOWN:
			return OnMButtonDown(wParam, lParam, lRes);
			break;
		case WM_MBUTTONUP:
			return OnMButtonUp(wParam, lParam, lRes);
			break;
		case WM_CONTEXTMENU:
			return OnContextMenu(wParam, lParam, lRes);
			break;
		case WM_MOUSEWHEEL:
			return OnMouseWheel(wParam, lParam, lRes);
			break;
		case WM_CHAR:
			return OnChar(wParam, lParam, lRes);
			break;
		case WM_KEYDOWN:
			return OnKeyDown(wParam, lParam, lRes);
			break;
		case WM_KEYUP:
			return OnKeyUp(wParam, lParam, lRes);
			break;
		case WM_SETCURSOR:
			return OnSetCursor(wParam, lParam, lRes);
			break;
		case WM_SETFOCUS:
			return OnSetFocus(wParam, lParam, lRes);
			break;
		case WM_KILLFOCUS:
			return OnKillFocus(wParam, lParam, lRes);
			break;
		case WM_NOTIFY:
			return OnNotify(wParam, lParam, lRes);
			break;
		case WM_COMMAND:
			return OnCommand(wParam, lParam, lRes);
			break;
		case WM_CTLCOLOREDIT:
			return OnCtlColorEdit(wParam, lParam, lRes);
			break;
		case WM_CTLCOLORSTATIC:
			return OnCtlColorStatic(wParam, lParam, lRes);
			break;
		default:
			break;
	}
	return false;
}

bool CPaintManagerUI::OnApp1(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	for (int i = 0; i < m_aDelayedCleanup.GetSize(); i++)
		delete static_cast<CControlUI*>(m_aDelayedCleanup[i]);
	m_aDelayedCleanup.Empty();

	//CDuiInnerLock lock(&m_lockAsyncNotify); //add by liq99
	m_bAsyncNotifyPosted = false;

	TNotifyUI* pMsg = NULL;
	while (pMsg = static_cast<TNotifyUI*>(m_aAsyncNotify.GetAt(0))) {
		m_aAsyncNotify.Remove(0);
		if (pMsg->pSender != NULL) {
			if (pMsg->pSender->OnNotify) pMsg->pSender->OnNotify(pMsg);
			if (!pMsg->pSender->m_asOnNotify.IsEmpty())
				ExecuteScript(pMsg->pSender->m_asOnNotify, pMsg->pSender, pMsg);
		}
		for (int j = 0; j < m_aNotifiers.GetSize(); j++) {
			static_cast<INotifyUI*>(m_aNotifiers[j])->Notify(*pMsg);
		}
		delete pMsg;
	}
	return false;
}

bool CPaintManagerUI::OnSize(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (m_pFocus != NULL) {
		TEventUI event = { 0 };
		event.Type = UIEVENT_WINDOWSIZE;
		event.pSender = m_pFocus;
		event.dwTimestamp = GetTickCount();
		m_pFocus->Event(event);
	}
	if (m_pRoot != NULL) m_pRoot->NeedUpdate();

	return true;
}

bool CPaintManagerUI::OnTimer(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	//DUITRACE(_T("CPaintManagerWin32UI::OnTimer"));
	for (int i = 0; i < m_aTimers.GetSize(); i++) {
		const TIMERINFO* pTimer = static_cast<TIMERINFO*>(m_aTimers[i]);
		if (pTimer->hWnd == m_hWndPaint &&
			pTimer->uWinTimer == LOWORD(wParam) &&
			pTimer->bKilled == false)
		{
			TEventUI event = { 0 };
			event.Type = UIEVENT_TIMER;
			event.pSender = pTimer->pSender;
			event.dwTimestamp = GetTickCount();
			event.ptMouse = m_ptLastMousePos;
			event.wKeyState = MapKeyState();
			event.wParam = pTimer->nLocalID;
			event.lParam = lParam;
			pTimer->pSender->Event(event);
			break;
		}
	}

	return false;
}

bool CPaintManagerUI::OnMouseOver(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	m_bMouseTracking = false;
	CDuiPoint pt(lParam);
	if (FindControl(pt) == NULL) return false;
	if (m_pEventHover != NULL) {
		TEventUI event = { 0 };
		event.Type = UIEVENT_MOUSEHOVER;
		event.pSender = m_pEventHover;
		event.wParam = wParam;
		event.lParam = lParam;
		event.dwTimestamp = GetTickCount();
		event.ptMouse = pt;
		event.wKeyState = MapKeyState();
		m_pEventHover->Event(event);
	}
	return true;
}

bool CPaintManagerUI::OnMouseMove(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	CDuiPoint pt(lParam);
	m_ptLastMousePos = pt;
	CControlUI* pNewHover = FindControl(pt);
	if (pNewHover != NULL && pNewHover->GetManager() != this) return false;

	TEventUI event = { 0 };
	event.ptMouse = pt;
	event.wParam = wParam;
	event.lParam = lParam;
	event.dwTimestamp = GetTickCount();
	event.wKeyState = MapKeyState();
	if (!IsCaptured()) {
		pNewHover = FindControl(pt);
		if (pNewHover != NULL && pNewHover->GetManager() != this) return false;
		if (pNewHover != m_pEventHover && m_pEventHover != NULL) {
			event.Type = UIEVENT_MOUSELEAVE;
			event.pSender = m_pEventHover;

			CStdPtrArray aNeedMouseLeaveNeeded(m_aNeedMouseLeaveNeeded.GetSize());
			aNeedMouseLeaveNeeded.Resize(m_aNeedMouseLeaveNeeded.GetSize());
			memcpy(aNeedMouseLeaveNeeded.GetData(), m_aNeedMouseLeaveNeeded.GetData(),
				m_aNeedMouseLeaveNeeded.GetSize() * sizeof(LPVOID));
			for (int i = 0; i < aNeedMouseLeaveNeeded.GetSize(); ++i) {
				static_cast<CControlUI*>(aNeedMouseLeaveNeeded[i])->Event(event);
			}

			m_pEventHover->Event(event);
			m_pEventHover = NULL;
		}
		if (pNewHover != m_pEventHover && pNewHover != NULL) {
			event.Type = UIEVENT_MOUSEENTER;
			event.pSender = pNewHover;
			pNewHover->Event(event);
			m_pEventHover = pNewHover;
		}
	}
	if (m_pEventClick != NULL) {
		event.Type = UIEVENT_MOUSEMOVE;
		event.pSender = m_pEventClick;
		m_pEventClick->Event(event);
	}
	else if (pNewHover != NULL) {
		event.Type = UIEVENT_MOUSEMOVE;
		event.pSender = pNewHover;
		pNewHover->Event(event);
	}
	return false;
}

bool CPaintManagerUI::OnMouseWheel(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (m_pRoot == NULL) return false;
	const int zDelta = (short)HIWORD(wParam);
	if (zDelta == 0) return false;

	const CDuiPoint& pt = m_ptLastMousePos;
	CControlUI* pControl = FindControl(pt);
	if (pControl == NULL || pControl->GetManager() != this) return false;

	TEventUI event = { 0 };
	event.Type = UIEVENT_SCROLLWHEEL;
	event.pSender = pControl;
	event.wParam = MAKELPARAM(zDelta < 0 ? SB_LINEDOWN : SB_LINEUP, zDelta);
	event.lParam = lParam;
	event.ptMouse = pt;
	event.wKeyState = MapKeyState();
	event.dwTimestamp = GetTickCount();
	pControl->Event(event);
	return false;
}

bool CPaintManagerUI::OnLButtonDown(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	// We alway set focus back to our app (this helps
	// when Win32 child windows are placed on the dialog
	// and we need to remove them on focus change).
	if (!m_bNoActivate) SetWndFocus();
	if (m_pRoot == NULL) return false;
	CDuiPoint pt(lParam);
	m_ptLastMousePos = pt;
	CControlUI* pControl = FindControl(pt);
	if (pControl == NULL) return false;
	if (pControl->GetManager() != this) return false;

	// 开启捕获
	SetCapture();
#ifdef DUILIB_WIN32
	if (!IsCaptured() && pControl->IsEnabled() && pControl->IsMouseEnabled() && pControl->GetInterface(DUI_CTR_SCROLLBAR))
		return false;
#endif
	// 事件处理
	m_pEventClick = pControl;
	pControl->SetFocus();

	TEventUI event = { 0 };
	event.Type = UIEVENT_BUTTONDOWN;
	event.pSender = pControl;
	event.wParam = wParam;
	event.lParam = lParam;
	event.ptMouse = pt;
	event.wKeyState = (WORD)wParam;
	event.dwTimestamp = GetTickCount();
	pControl->Event(event);

	return false;
}

bool CPaintManagerUI::OnLButtonUp(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	CDuiPoint pt(lParam);
	m_ptLastMousePos = pt;
	if (m_pEventClick == NULL) return false;
	// 正常抬起先取走点击目标，避免 ReleaseCapture 同步触发取消。
	CControlUI* pClick = m_pEventClick;
	m_pEventClick = NULL;
	ReleaseCapture();
	TEventUI event = { 0 };
	event.Type = UIEVENT_BUTTONUP;
	event.pSender = pClick;
	event.wParam = wParam;
	event.lParam = lParam;
	event.ptMouse = pt;
	event.wKeyState = (WORD)wParam;
	event.dwTimestamp = GetTickCount();

	pClick->Event(event);

	return false;
}

bool CPaintManagerUI::OnLButtonDbClick(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (!m_bNoActivate) SetWndFocus();

	//由于duilib把单击和双击混淆一起，
	//在双击事件之后弹出窗口，如果在窗口中改变了父窗口控件，可能导致m_pEvenClick失效
	//双击时事件的处理顺序是 1左键按下 -- 2左键弹起  -- 3双击 
	//左键弹起时，写了m_pEventClick = NULL; 双击之后没机会进行m_pEventClick = NULL了

	CDuiPoint pt(lParam);
	m_ptLastMousePos = pt;
	CControlUI* pControl = FindControl(pt);
	if (pControl == NULL) return false;
	if (pControl->GetManager() != this) return false;
	SetCapture();
	TEventUI event = { 0 };
	event.Type = UIEVENT_DBLCLICK;
	event.pSender = pControl;
	event.ptMouse = pt;
	event.wParam = wParam;
	event.lParam = lParam;
	event.wKeyState = (WORD)wParam;
	event.dwTimestamp = GetTickCount();
	pControl->Event(event);
	m_pEventClick = pControl;

	return false;
}

bool CPaintManagerUI::OnRButtonDown(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (!m_bNoActivate) SetWndFocus();
	CDuiPoint pt(lParam);
	m_ptLastMousePos = pt;
	CControlUI* pControl = FindControl(pt);
	if (pControl == NULL) return false;
	if (pControl->GetManager() != this) return false;
	pControl->SetFocus();
	SetCapture();
	TEventUI event = { 0 };
	event.Type = UIEVENT_RBUTTONDOWN;
	event.pSender = pControl;
	event.wParam = wParam;
	event.lParam = lParam;
	event.ptMouse = pt;
	event.wKeyState = (WORD)wParam;
	event.dwTimestamp = GetTickCount();
	pControl->Event(event);
	m_pEventClick = pControl;

	return false;
}

bool CPaintManagerUI::OnRButtonUp(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (m_bMouseCapture) ReleaseCapture();
	CDuiPoint pt(lParam);
	m_ptLastMousePos = pt;
	m_pEventClick = FindControl(pt);
	if (m_pEventClick == NULL) return false;

	TEventUI event = { 0 };
	event.Type = UIEVENT_RBUTTONUP;
	event.pSender = m_pEventClick;
	event.wParam = wParam;
	event.lParam = lParam;
	event.ptMouse = pt;
	event.wKeyState = (WORD)wParam;
	event.dwTimestamp = GetTickCount();
	m_pEventClick->Event(event);

	return false;
}

bool CPaintManagerUI::OnRButtonDbClick(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	return false;
}

bool CPaintManagerUI::OnMButtonDown(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (!m_bNoActivate) SetWndFocus();
	CDuiPoint pt(lParam);
	m_ptLastMousePos = pt;
	CControlUI* pControl = FindControl(pt);
	if (pControl == NULL) return false;
	if (pControl->GetManager() != this) return false;
	pControl->SetFocus();
	SetCapture();
	TEventUI event = { 0 };
	event.Type = UIEVENT_MBUTTONDOWN;
	event.pSender = pControl;
	event.wParam = wParam;
	event.lParam = lParam;
	event.ptMouse = pt;
	event.wKeyState = (WORD)wParam;
	event.dwTimestamp = GetTickCount();
	pControl->Event(event);
	m_pEventClick = pControl;

	return false;
}

bool CPaintManagerUI::OnMButtonUp(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (m_bMouseCapture) ReleaseCapture();
	CDuiPoint pt(lParam);
	m_ptLastMousePos = pt;
	m_pEventClick = FindControl(pt);
	if (m_pEventClick == NULL) return false;

	TEventUI event = { 0 };
	event.Type = UIEVENT_MBUTTONUP;
	event.pSender = m_pEventClick;
	event.wParam = wParam;
	event.lParam = lParam;
	event.ptMouse = pt;
	event.wKeyState = (WORD)wParam;
	event.dwTimestamp = GetTickCount();
	m_pEventClick->Event(event);

	return false;
}

bool CPaintManagerUI::OnChar(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (m_pRoot == NULL) return false;
	if (m_pFocus == NULL) return false;
	TEventUI event = { 0 };
	event.Type = UIEVENT_CHAR;
	event.pSender = m_pFocus;
	event.wParam = wParam;
	event.lParam = lParam;
	event.chKey = (TCHAR)wParam;
	event.ptMouse = m_ptLastMousePos;
	event.wKeyState = MapKeyState();
	event.dwTimestamp = GetTickCount();
	m_pFocus->Event(event);

	return false;
}

bool CPaintManagerUI::OnKeyDown(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (m_pRoot == NULL) return false;
	if (m_pFocus == NULL) return false;
	TEventUI event = { 0 };
	event.Type = UIEVENT_KEYDOWN;
	event.pSender = m_pFocus;
	event.wParam = wParam;
	event.lParam = lParam;
	event.chKey = (TCHAR)wParam;
	event.ptMouse = m_ptLastMousePos;
	event.wKeyState = MapKeyState();
	event.dwTimestamp = GetTickCount();
	m_pFocus->Event(event);
	m_pEventKey = m_pFocus;

	return false;
}

bool CPaintManagerUI::OnKeyUp(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (m_pRoot == NULL) return false;
	if (m_pEventKey == NULL) return false;
	TEventUI event = { 0 };
	event.Type = UIEVENT_KEYUP;
	event.pSender = m_pEventKey;
	event.wParam = wParam;
	event.lParam = lParam;
	event.chKey = (TCHAR)wParam;
	event.ptMouse = m_ptLastMousePos;
	event.wKeyState = MapKeyState();
	event.dwTimestamp = GetTickCount();
	m_pEventKey->Event(event);
	m_pEventKey = NULL;

	return false;
}

bool CPaintManagerUI::OnSetCursor(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (m_pRoot == NULL) return false;
#ifdef DUILIB_WIN32
	if (LOWORD(lParam) != HTCLIENT) return false;
#endif
	if (m_bMouseCapture) return true;

	CDuiPoint pt;
	GetCursorPos(&pt);
	ScreenToClient(&pt);
	CControlUI* pControl = FindControl(pt);
	if (pControl == NULL) return false;
	if ((pControl->GetControlFlags() & UIFLAG_SETCURSOR) == 0) return false;
	TEventUI event = { 0 };
	event.Type = UIEVENT_SETCURSOR;
	event.pSender = pControl;
	event.wParam = wParam;
	event.lParam = lParam;
	event.ptMouse = pt;
	event.wKeyState = MapKeyState();
	event.dwTimestamp = GetTickCount();
	pControl->Event(event);

	return true;
}

bool CPaintManagerUI::OnSetFocus(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (m_pFocus != NULL) {
		TEventUI event = { 0 };
		event.Type = UIEVENT_SETFOCUS;
		event.wParam = wParam;
		event.lParam = lParam;
		event.pSender = m_pFocus;
		event.dwTimestamp = GetTickCount();
		m_pFocus->Event(event);
	}

	return false;
}

bool CPaintManagerUI::OnKillFocus(WPARAM wParam, LPARAM lParam, LRESULT& lRes)
{
	if (IsCaptured()) ReleaseCapture();
	return false;
}

void CPaintManagerUI::UsedVirtualWnd(bool bUsed)
{
	m_bUsedVirtualWnd = bUsed;
}

// 样式管理
void CPaintManagerUI::AddStyle(LPCTSTR pName, LPCTSTR pDeclarationList, bool bShared)
{
	CDuiString* pStyle = new CDuiString(pDeclarationList);
	if(!pStyle) return;

	if(bShared || m_bForceUseSharedRes)
	{
		//用于设计器重新打开文件 和 即时更新Style定义。 modify by liqs99
		CDuiString *pOldStyle = static_cast<CDuiString*>(m_SharedResInfo.m_StyleHash.Set(pName, pStyle));
		if(pOldStyle) delete pOldStyle;
	}
	else
	{
		//用于设计器重新打开文件 和 即时更新Style定义。 modify by liqs99
		CDuiString *pOldStyle = static_cast<CDuiString*>(m_ResInfo.m_StyleHash.Set(pName, pStyle));
		if(pOldStyle) delete pOldStyle;
	}
}

CDuiString CPaintManagerUI::GetStyle(LPCTSTR pName) const
{
	CDuiString* pStyle = static_cast<CDuiString*>(m_ResInfo.m_StyleHash.Find(pName));
	if( !pStyle ) pStyle = static_cast<CDuiString*>(m_SharedResInfo.m_StyleHash.Find(pName));
	if( pStyle ) return *pStyle;
	else return CDuiString();
}

uiBool CPaintManagerUI::RemoveStyle(LPCTSTR pName, bool bShared)
{
	CDuiString* pStyle = NULL;
	if (bShared) 
	{
		pStyle = static_cast<CDuiString*>(m_SharedResInfo.m_StyleHash.Find(pName));
		if (pStyle)
		{
			delete pStyle;
			m_SharedResInfo.m_StyleHash.Remove(pName);
		}
	}
	else
	{
		pStyle = static_cast<CDuiString*>(m_ResInfo.m_StyleHash.Find(pName));
		if (pStyle)
		{
			delete pStyle;
			m_ResInfo.m_StyleHash.Remove(pName);
		}
	}
	return true;
}

const CStdStringPtrMap& CPaintManagerUI::GetStyles(bool bShared) const
{
	if(bShared) return m_SharedResInfo.m_StyleHash;
	else return m_ResInfo.m_StyleHash;
}

void CPaintManagerUI::RemoveAllStyle(bool bShared)
{
	if (bShared)
	{
		CDuiString* pStyle;
		for( int i = 0; i< m_SharedResInfo.m_StyleHash.GetSize(); i++ ) {
			CDuiString key = m_SharedResInfo.m_StyleHash.GetAt(i);
			if(!key.IsEmpty()) {
				pStyle = static_cast<CDuiString*>(m_SharedResInfo.m_StyleHash.Find(key));
				delete pStyle;
			}
		}
		m_SharedResInfo.m_StyleHash.RemoveAll();
	}
	else
	{
		CDuiString* pStyle;
		for( int i = 0; i< m_ResInfo.m_StyleHash.GetSize(); i++ ) {
			CDuiString key = m_ResInfo.m_StyleHash.GetAt(i);
			if(!key.IsEmpty()) {
				pStyle = static_cast<CDuiString*>(m_ResInfo.m_StyleHash.Find(key));
				delete pStyle;
			}
		}
		m_ResInfo.m_StyleHash.RemoveAll();
	}
}

//////////////////////////////////////////////////////////////////////////
// 脚本
//////////////////////////////////////////////////////////////////////////
CREATE_SCRIPT_ENGINE_INSTANCE CPaintManagerUI::m_funCreateScriptEngine = NULL;	//add by liqs99
DELETE_SCRIPT_ENGINE_INSTANCE CPaintManagerUI::m_funDeleteScriptEngine = NULL;	//add by liqs99
IScriptManager* CPaintManagerUI::m_pSharedScriptEngine = NULL;					//add by liqs99

bool CPaintManagerUI::LoadScriptPlugin(CREATE_SCRIPT_ENGINE_INSTANCE pFunCreate, DELETE_SCRIPT_ENGINE_INSTANCE pFunDelete)
{
	m_funCreateScriptEngine = (CREATE_SCRIPT_ENGINE_INSTANCE)pFunCreate;
	m_funDeleteScriptEngine = (DELETE_SCRIPT_ENGINE_INSTANCE)pFunDelete;
	return true;
}

IScriptManager *CPaintManagerUI::GetScriptEngine()
{
	if(m_funCreateScriptEngine == NULL)	
		return NULL;

	if(m_pSharedScriptEngine == NULL)
		m_pSharedScriptEngine = (*m_funCreateScriptEngine)();
	return m_pSharedScriptEngine;
}

void CPaintManagerUI::AddScriptFile(LPCTSTR pstrFileName)
{
	IScriptManager *pScriptEngine = GetScriptEngine();
	if(pScriptEngine == NULL) return;
	pScriptEngine->AddScriptFile(pstrFileName);
}

bool CPaintManagerUI::CompileScript()
{
	IScriptManager *pScriptEngine = GetScriptEngine();
	if(pScriptEngine == NULL) return false;
	return pScriptEngine->CompileScript();
}

bool CPaintManagerUI::ExecuteScript(LPCTSTR lpszFunName, CControlUI *pControl)
{
	IScriptManager *pScriptEngine = GetScriptEngine();
	if(!pScriptEngine)
		return false;

	int r = 0;
	CAutoScriptContext ctx(pScriptEngine);
	if(!ctx)
		return false;

	r = ctx->SetFunByName(lpszFunName); if( r < 0 ) return false;
	r = ctx->SetArgObject(0, pControl); if( r < 0 ) return false;
	if(ctx->Execute() == 0)
	{
		return ctx->GetReturnByte() == 1;
	}

	return false;
}

bool CPaintManagerUI::ExecuteScript(LPCTSTR lpszFunName, CControlUI *pControl, TEventUI *ev)
{
	IScriptManager *pScriptEngine = GetScriptEngine();
	if(!pScriptEngine)
		return false;

	int r = 0;
	CAutoScriptContext ctx(pScriptEngine);
	if(!ctx)
		return false;

	r = ctx->SetFunByName(lpszFunName); if( r < 0 ) return false;
	r = ctx->SetArgObject(0, pControl); if( r < 0 ) return false;
	r = ctx->SetArgObject(1, ev); if( r < 0 ) return false;
	if(ctx->Execute() == 0)
	{
		return ctx->GetReturnByte() == 1;
	}

	return false;
}

bool CPaintManagerUI::ExecuteScript(LPCTSTR lpszFunName, CControlUI *pControl, TNotifyUI *pMsg)
{
	IScriptManager *pScriptEngine = GetScriptEngine();
	if(!pScriptEngine)
		return false;

	int r = 0;
	CAutoScriptContext ctx(pScriptEngine);
	if(!ctx)
		return false;

	r = ctx->SetFunByName(lpszFunName); if( r < 0 ) return false;
	r = ctx->SetArgObject(0, pControl); if( r < 0 ) return false;
	r = ctx->SetArgObject(1, pMsg); if( r < 0 ) return false;
	if(ctx->Execute() == 0)
	{
		return ctx->GetReturnByte() == 1;
	}

	return false;
}

bool CPaintManagerUI::ExecuteScript(LPCTSTR lpszFunName, CControlUI *pControl, UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl)
{
	IScriptManager *pScriptEngine = GetScriptEngine();
	if(!pScriptEngine)
		return false;

	int r = 0;
	CAutoScriptContext ctx(pScriptEngine);
	if(!ctx)
		return false;

	r = ctx->SetFunByName(lpszFunName); if( r < 0 ) return false;
	r = ctx->SetArgObject(0, pControl); if( r < 0 ) return false;
	r = ctx->SetArgAddress(1, pRender); if( r < 0 ) return false;
	r = ctx->SetArgObject(2, (void *)&rcPaint); if( r < 0 ) return false;
	r = ctx->SetArgObject(3, pStopControl); if( r < 0 ) return false;
	if(ctx->Execute() == 0)
	{
		return ctx->GetReturnByte() == 1;
	}

	return false;
}


//////////////////////////////////////////////////////////////////////////
LRESULT CPaintManagerUI::SendMessage(UINT uMsg, WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	return DuiLibWindowWnd::SendMessage(m_hWndPaint, uMsg, wParam, lParam);
}

uiBool CPaintManagerUI::PostMessage(UINT uMsg, WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{
	return DuiLibWindowWnd::PostMessage(m_hWndPaint, uMsg, wParam, lParam);
}

uiBool CPaintManagerUI::IsWindow()
{
	return DuiLibWindowWnd::IsWindow(m_hWndPaint);
}

//////////////////////////////////////////////////////////////////////////
// 字体管理
void CPaintManagerUI::ImportFont(LPCTSTR pstrPath, LPCTSTR FontName)
{
	if (pstrPath == NULL || *pstrPath == _T('\0') || FontName == NULL || *FontName == _T('\0'))
		return;

	for (int i = 0; i < m_aFontFiles.GetSize(); ++i)
	{
		tagFontFile* pExist = static_cast<tagFontFile*>(m_aFontFiles.GetAt(i));
		if (pExist && (pExist->sPathName == pstrPath || pExist->sName == FontName))
			return;
	}

	tagFontFile* pTtfFile = new tagFontFile;
	pTtfFile->sPathName = pstrPath;
	pTtfFile->sName = FontName;
	m_aFontFiles.Add(pTtfFile);
}

const TFontInfo* CPaintManagerUI::GetDefaultFontInfo()
{
	if (!m_ResInfo.m_DefaultFontInfo.sFontName.IsEmpty())
		return &m_ResInfo.m_DefaultFontInfo;
	return &m_SharedResInfo.m_DefaultFontInfo;
}

void CPaintManagerUI::SetDefaultFont(const tagFontInfo &info, uiBool bShared)
{
	if (info.sFontName.IsEmpty() || info.iSize <= 0)
		return;

	if(bShared || m_bForceUseSharedRes)
	{
		m_SharedResInfo.m_DefaultFontInfo = info;
	}
	else
	{
		m_ResInfo.m_DefaultFontInfo = info;
	}
}

uiBool CPaintManagerUI::AddFontInfo(const tagFontInfo &info, uiBool bDefault, uiBool bShared)
{
	if (info.id.IsEmpty() || info.id == _T("-1"))
		return uiFalse;
	if (info.sFontName.IsEmpty() || info.iSize <= 0)
		return uiFalse;

	TResInfo& resInfo = (bShared || m_bForceUseSharedRes) ? m_SharedResInfo : m_ResInfo;
	CStdStringPtrMapT<TFontInfo>& fonts = resInfo.m_CustomFonts;

	TFontInfo* pFontInfo = new TFontInfo(info);
	TFontInfo* pOldFontInfo = fonts.Set(info.id, pFontInfo);
	if (pOldFontInfo)
		delete pOldFontInfo;

	if (bDefault)
		SetDefaultFont(info, bShared);

	return uiTrue;
}

const tagFontInfo* CPaintManagerUI::GetFontInfo(LPCTSTR id)
{
	if (id == NULL || *id == _T('\0') || _tcsicmp(id, _T("-1")) == 0)
		return GetDefaultFontInfo();

	CDuiString sId = id;

	const TFontInfo* pFontInfo = m_ResInfo.m_CustomFonts.Find(sId);
	if (!pFontInfo)
		pFontInfo = m_SharedResInfo.m_CustomFonts.Find(sId);
	if (!pFontInfo)
		return GetDefaultFontInfo();
	return pFontInfo;
}

const tagFontInfo* CPaintManagerUI::GetFontInfo(int nIndex, bool bShared) const
{
	const CStdStringPtrMapT<TFontInfo>& fonts = bShared ? m_SharedResInfo.m_CustomFonts : m_ResInfo.m_CustomFonts;
	if (nIndex < 0 || nIndex >= fonts.GetSize())
		return NULL;

	CDuiString key = fonts.GetAt(nIndex);
	if (key.IsEmpty())
		return NULL;
	return fonts.Find(key, false);
}

DWORD CPaintManagerUI::GetCustomFontCount(bool bShared) const
{
	const CStdStringPtrMapT<TFontInfo>& fonts = bShared ? m_SharedResInfo.m_CustomFonts : m_ResInfo.m_CustomFonts;
	return static_cast<DWORD>(fonts.GetSize());
}

void CPaintManagerUI::RemoveFont(LPCTSTR id, bool bShared)
{
	if (id == NULL || *id == _T('\0'))
		return;

	TResInfo& resInfo = (bShared || m_bForceUseSharedRes) ? m_SharedResInfo : m_ResInfo;
	resInfo.m_CustomFonts.Remove(id);
}

RefUIFont CPaintManagerUI::GetDefaultFont(CPaintManagerUI *pManager)
{
	if (pManager != NULL)
	{
		const TFontInfo* pInfo = pManager->GetDefaultFontInfo();
		if (pInfo != NULL && !pInfo->sFontName.IsEmpty())
		{
			if (!pManager->m_pDefaultFont)
				pManager->m_pDefaultFont = MakeRefPtr<UIFontAttr>();

			pManager->m_pDefaultFont->SetFontInfo(*pInfo);
			RefUIFont pFont = pManager->m_pDefaultFont->GetFont(pManager);
			if (pFont) return pFont;
		}
	}

	// 真正的绝对兜底：不依赖共享默认配置，也不依赖管理器
	if (!m_spDefaultFont)
	{
		RefUIFont pFont = MakeRefPtr<UIFont>(UIGlobal::CreateFont());
		if (pFont && pFont->CreateDefaultFont())
			m_spDefaultFont = pFont;
	}
	return m_spDefaultFont;
}

} // namespace DuiLib


