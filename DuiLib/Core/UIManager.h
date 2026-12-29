#ifndef __UIMANAGER_H__
#define __UIMANAGER_H__

#pragma once

namespace DuiLib {
/////////////////////////////////////////////////////////////////////////////////////
//

enum EVENTTYPE_UI
{
	UIEVENT__FIRST = 1,
	UIEVENT__KEYBEGIN,
	UIEVENT_KEYDOWN,
	UIEVENT_KEYUP,
	UIEVENT_CHAR,
	UIEVENT_SYSKEY,
	UIEVENT__KEYEND,
	UIEVENT__MOUSEBEGIN,
	UIEVENT_MOUSEMOVE,
	UIEVENT_MOUSELEAVE,
	UIEVENT_MOUSEENTER,
	UIEVENT_MOUSEHOVER,
	UIEVENT_BUTTONDOWN,
	UIEVENT_BUTTONUP,
	UIEVENT_RBUTTONDOWN,
	UIEVENT_RBUTTONUP,
	UIEVENT_MBUTTONDOWN,
	UIEVENT_MBUTTONUP,
	UIEVENT_DBLCLICK,
	UIEVENT_CONTEXTMENU,
	UIEVENT_SCROLLWHEEL,
	UIEVENT__MOUSEEND,
	UIEVENT_KILLFOCUS,
	UIEVENT_SETFOCUS,
	UIEVENT_WINDOWSIZE,
	UIEVENT_SETCURSOR,
	UIEVENT_TIMER,
	UIEVENT__LAST,
};

enum MSGTYPE_UI
{
	// 内部保留消息
	UIMSG_TRAYICON = WM_USER + 1,
	UIMSG_INSERT_MSG,					//CMsgWnd插入文本
	UIMSG_SET_DPI,
	UIMSG_MENUCLICK,					//用来接收按钮单击的消息
	UIMSG_MENU_UPDATE_COMMAND_UI,		//更新菜单消息
	UIMSG_CREATE_MENU,					//异步创建菜单
	UIMSG_GRID_NOTIFY,					//异步调用CGridUI::EnsureVisible
	UIMSG_CONTROL_ACTION,
	UIMSG_CONTROL_ACTION_ASYNC,

	// 程序自定义消息
	UIMSG_USER = WM_USER + 100,
};
/////////////////////////////////////////////////////////////////////////////////////
//

// Flags for CControlUI::GetControlFlags()
#define UIFLAG_TABSTOP       0x00000001
#define UIFLAG_SETCURSOR     0x00000002
#define UIFLAG_WANTRETURN    0x00000004

// Flags for FindControl()
#define UIFIND_ALL           0x00000000
#define UIFIND_VISIBLE       0x00000001
#define UIFIND_ENABLED       0x00000002
#define UIFIND_HITTEST       0x00000004
#define UIFIND_UPDATETEST    0x00000008
#define UIFIND_TOP_FIRST     0x00000010
#define UIFIND_ME_FIRST      0x80000000

// Flags used for controlling the paint
#define UISTATE_FOCUSED      0x00000001
#define UISTATE_SELECTED     0x00000002
#define UISTATE_DISABLED     0x00000004
#define UISTATE_HOT          0x00000008
#define UISTATE_PUSHED       0x00000010
#define UISTATE_READONLY     0x00000020
#define UISTATE_CAPTURED     0x00000040

typedef struct UILIB_API tagButtonState 
{
	tagButtonState() { m_uState = 0; }

	bool IsEnabled() const					{ return (m_uState & UISTATE_DISABLED) != UISTATE_DISABLED;					}
	void SetEnabled(bool bEnable = true)	
	{ 
		if (bEnable)
			m_uState &= ~UISTATE_DISABLED;
		else
		{
			m_uState |= UISTATE_DISABLED;
			m_uState &= ~(UISTATE_FOCUSED | UISTATE_HOT | UISTATE_CAPTURED | UISTATE_PUSHED);
		}
	}

	bool IsFocused() const					{ return (m_uState & UISTATE_FOCUSED) == UISTATE_FOCUSED;					}
	void SetFocus(bool bFocus)				{ bFocus ? m_uState |= UISTATE_FOCUSED : m_uState &= ~UISTATE_FOCUSED;		}

	bool IsHot() const						{ return (m_uState & UISTATE_HOT) == UISTATE_HOT;							}
	void SetHot(bool bHot = true)			{ bHot ? m_uState |= UISTATE_HOT : m_uState &= ~UISTATE_HOT;				}

	bool IsCapture() const					{ return (m_uState & UISTATE_CAPTURED) == UISTATE_CAPTURED;					}
	void SetCapture(bool bCaptured)			{ bCaptured ? m_uState |= UISTATE_CAPTURED : m_uState &= ~UISTATE_CAPTURED;	}

	bool IsPushed() const					{ return (m_uState & UISTATE_PUSHED) == UISTATE_PUSHED;						}
	void SetPushed(bool bPushed)			{ bPushed ? m_uState |= UISTATE_PUSHED : m_uState &= ~UISTATE_PUSHED;		}

	bool IsSelected() const					{ return (m_uState & UISTATE_SELECTED) == UISTATE_SELECTED;					}
	void SetSelected(bool bSelected)		{ bSelected ? m_uState |= UISTATE_SELECTED : m_uState &= ~UISTATE_SELECTED;	}

	bool IsReadOnly() const					{ return (m_uState & UISTATE_READONLY) == UISTATE_READONLY;					}
	void SetReadonly(bool bReadOnly)		{ bReadOnly ? m_uState |= UISTATE_READONLY : m_uState &= ~UISTATE_READONLY;	}

	UINT m_uState;
}TButtonState;

typedef struct UILIB_API tagTPercentInfo
{
	double left;
	double top;
	double right;
	double bottom;
} TPercentInfo;

typedef struct UILIB_API tagFontFile
{
	CDuiString sPathName;
	CDuiString sName;
} TFontFileTTF;

typedef struct UILIB_API tagTResInfo
{
	CDuiColor m_dwDefaultDisabledColor;
	CDuiColor m_dwDefaultFontColor;
	CDuiColor m_dwDefaultLinkFontColor;
	CDuiColor m_dwDefaultLinkHoverFontColor;
	CDuiColor m_dwDefaultSelectedBkColor;

	TFontInfo m_DefaultFontInfo;					//默认字体
	CStdStringPtrMapT<TFontInfo> m_CustomFonts;		//定义的字体

	CStdStringPtrMap m_AttrHash;
	CStdStringPtrMap m_StyleHash;		//样式表
} TResInfo;

// Structure for notifications from the system
// to the control implementation.
typedef struct UILIB_API tagTEventUI
{
	int Type;
	CControlUI* pSender;
	DWORD dwTimestamp;
	CDuiPoint ptMouse;
	TCHAR chKey;
	WORD wKeyState;
	WPARAM wParam;
	LPARAM lParam;
} TEventUI;

// Drag&Drop control
const TCHAR* const CF_MOVECONTROL = _T("CF_MOVECONTROL");

typedef struct UILIB_API tagTCFMoveUI
{
	CControlUI* pControl;
} TCFMoveUI;

// Listener interface
class INotifyUI
{
public:
	virtual void Notify(TNotifyUI& msg) = 0;
};

// MessageFilter interface
class IMessageFilterUI
{
public:
	virtual LRESULT MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, bool& bHandled) = 0;
};

#ifndef WIN32
typedef struct tagMSG {
	UIWND   hwnd;
	UINT   message;
	WPARAM wParam;
	LPARAM lParam;
	DWORD  time;
	CDuiPoint  pt;
	DWORD  lPrivate;
} MSG, * PMSG, * NPMSG, * LPMSG;
#endif
class ITranslateAccelerator
{
public:
	virtual LRESULT TranslateAccelerator(MSG *pMsg) = 0;
};

typedef struct tagFINDTABINFO
{
	CControlUI* pFocus;
	CControlUI* pLast;
	bool bForward;
	bool bNextIsIt;
} FINDTABINFO;

typedef struct tagFINDSHORTCUT
{
	TCHAR ch;
	bool bPickNext;
} FINDSHORTCUT;

//////////////////////////////////////////////////////////////////////////
//跨线程操作控件
#define UIACTION_BEGIN					0
#define UIACTION_Close					1	//关闭窗口
#define UIACTION_SetText				2	//设置文本
#define UIACTION_SetTextColor			3	//设置文本颜色
#define UIACTION_SetValue				4	//设置进度条当前值
#define UIACTION_SetMinValue			5	//设置进度条之最小值
#define UIACTION_SetMaxValue			6	//设置进度条之最大值
#define UIACTION_SetGridCellText		7	//设置GridUI单元格文本
#define UIACTION_SetGridCellTextColor	8	//设置GridUI单元格内容
#define UIACTION_GridRefresh			9	//刷新GridUI
#define UIACTION_SetVisible				10	//设置控件是否可见
#define UIACTION_AddString				11	//ComboUI添加字符串
#define UIACTION_END					12	//库外部可以定义 #define UIACTION_END+xxx, 并重写 void CUIFrameWnd::UIAction(TUIAction *act, bool bAsync)
typedef struct UILIB_API tagUIAction
{
	CDuiString sControlName;
	UINT action;
	WPARAM wParam;
	LPARAM lParam;
} TUIAction;
/////////////////////////////////////////////////////////////////////////////////////
//
typedef CControlUI* (*LPCREATECONTROL)(LPCTSTR pstrType);

class UILIB_API CPaintManagerUI
{
protected:
	CPaintManagerUI();
	virtual ~CPaintManagerUI();

public:
	virtual void Init(UIWND hWnd, LPCTSTR pstrName = NULL, CWindowWnd *pWindow=NULL);
	virtual UIRender *Render() = 0;
	virtual void ReleaseRender();
	bool IsNeedUpdate() const;
	void NeedUpdate();
	void LockUpdate(bool bLock);
	bool IsLockUpdate();
	void Invalidate();
	void Invalidate(CDuiRect& rcItem);
	virtual uiBool InvalidateRect(UIWND hWnd, const CDuiRect*lpRect, uiBool bErase) = 0;

	CDuiString GetName() const;
#ifdef DUILIB_WIN32
	virtual HDC GetPaintDC() const = 0;
#endif
	UIWND GetPaintWindow() const;
	CWindowWnd *GetWindow() const;
	UIWND GetTooltipWindow() const;
	int GetTooltipHoverTime() const;
	void SetTooltipHoverTime(int iTime);

	CDuiPoint GetLastMousePos() const;

	CDuiSize GetInitSize();
	void SetInitSize(int cx, int cy);
	CDuiRect& GetSizeBox();
	void SetSizeBox(CDuiRect rcSizeBox);
	CDuiRect& GetCaptionRect();
	void SetCaptionRect(CDuiRect rcCaption);
	CDuiSize GetRoundCorner() const;
	void SetRoundCorner(int cx, int cy);
	CDuiSize GetMinInfo();
	void SetMinInfo(int cx, int cy);
	CDuiSize GetMaxInfo();
	void SetMaxInfo(int cx, int cy);
	bool IsShowUpdateRect() const;
	void SetShowUpdateRect(bool show);
	bool IsNoActivate();
	void SetNoActivate(bool bNoActivate);

	BYTE GetOpacity() const;
	void SetOpacity(BYTE nOpacity);

	bool IsLayered();
	virtual void SetLayered(bool bLayered) {}
	CDuiRect& GetLayeredInset();
	void SetLayeredInset(CDuiRect& rcLayeredInset);
	BYTE GetLayeredOpacity();
	void SetLayeredOpacity(BYTE nOpacity);
	CDuiString GetLayeredImage();
	void SetLayeredImage(LPCTSTR pstrImage);
	void SetLayeredChanged(bool bChange);
	bool IsLayeredChanged() const;
	bool IsFocusNeeded() const;

	CShadowUI* GetShadow();

	void SetUseGdiplusText(bool bUse);
	bool IsUseGdiplusText() const;
	void SetGdiplusTextRenderingHint(int trh);
	int GetGdiplusTextRenderingHint() const;

	static void SetRenderEngineType(emRenderEngine render);
	static emRenderEngine GetRenderEngineType();
	static HINSTANCE GetInstance();
	static void SetInstancePath(LPCTSTR pStrPath);
	static CDuiString GetInstancePath();
	static CDuiString GetCurrentPath();
	static void SetInstance(HINSTANCE hInst);
	static void SetCurrentPath(LPCTSTR pStrPath);

	static bool GetHSL(short* H, short* S, short* L);
	static void SetHSL(short H=180, short S=100, short L=100); // H:0~360, S:0~200, L:0~200 

	static bool IsUseHSL();

	static void SetForceHSL(bool bForceHSL);
	static bool IsForceHSL();

	static void ReloadSkin();
	static CPaintManagerUI* GetPaintManager(LPCTSTR pstrName);
	static CStdPtrArray* GetPaintManagers();
	static LRESULT UIAction(UIWND hWnd, LPCTSTR sControlName, UINT action, WPARAM wparam, LPARAM lparam);
	static uiBool UIActionAsync(UIWND hWnd, LPCTSTR sControlName, UINT action, WPARAM wparam, LPARAM lparam);
	static bool LoadPlugin(LPCTSTR pstrModuleName);
	static CStdPtrArray* GetPlugins();

	bool IsForceUseSharedRes() const;
	void SetForceUseSharedRes(bool bForce);

	CDuiColor GetDefaultDisabledColor() const;
	void SetDefaultDisabledColor(CDuiColor dwColor, bool bShared = false);
	CDuiColor GetDefaultFontColor() const;
	void SetDefaultFontColor(CDuiColor dwColor, bool bShared = false);
	CDuiColor GetDefaultLinkFontColor() const;
	void SetDefaultLinkFontColor(CDuiColor dwColor, bool bShared = false);
	CDuiColor GetDefaultLinkHoverFontColor() const;
	void SetDefaultLinkHoverFontColor(CDuiColor dwColor, bool bShared = false);
	CDuiColor GetDefaultSelectedBkColor() const;
	void SetDefaultSelectedBkColor(CDuiColor dwColor, bool bShared = false);

	//-------字体管理---------

	//从文件中安装字体, FontName=字体名字
	static void ImportFont(LPCTSTR pstrPath, LPCTSTR FontName);

	//已导入的字体文件表
	static CStdPtrArray m_aFontFiles;

	const TFontInfo* GetDefaultFontInfo();
	void SetDefaultFont(const tagFontInfo &info, uiBool bShared = false);
	uiBool AddFontInfo(const tagFontInfo &info, uiBool bDefault, uiBool bShared);
	const tagFontInfo* GetFontInfo(LPCTSTR id);
	DWORD GetCustomFontCount(bool bShared = false) const;
	const TFontInfo* GetFontInfo(int nIndex, bool bShared = false) const;
	void RemoveFont(LPCTSTR id, bool bShared = false);

	static RefUIFont GetDefaultFont(CPaintManagerUI *pManager);

	//缓存图片裸指针，这里不负责释放。
	static void RemoveImage(const UIImage* pImage);
	static void RemoveImage(LPCTSTR key);
	static RefUIImage GetImage(LPCTSTR key);
	static bool AddImage(LPCTSTR key, UIImage* pImage);
	static void ClearImageCache();

	void AddDefaultAttributeList(LPCTSTR pStrControlName, LPCTSTR pStrControlAttrList, bool bShared = false);
	CDuiString GetDefaultAttributeList(LPCTSTR pStrControlName) const;
	bool RemoveDefaultAttributeList(LPCTSTR pStrControlName, bool bShared = false);
	void RemoveAllDefaultAttributeList(bool bShared = false);

	void AddWindowCustomAttribute(LPCTSTR pstrName, LPCTSTR pstrAttr);
	CDuiString GetWindowCustomAttribute(LPCTSTR pstrName) const;
	bool RemoveWindowCustomAttribute(LPCTSTR pstrName);
	void RemoveAllWindowCustomAttribute();

	// 样式管理
	void AddStyle(LPCTSTR pName, LPCTSTR pStyle, bool bShared = false);
	CDuiString GetStyle(LPCTSTR pName) const;
	uiBool RemoveStyle(LPCTSTR pName, bool bShared = false);
	const CStdStringPtrMap& GetStyles(bool bShared = false) const;
	void RemoveAllStyle(bool bShared = false);

	bool AttachDialog(CControlUI* pControl);
	bool InitControls(CControlUI* pControl, CControlUI* pParent = NULL);
	void ReapObjects(CControlUI* pControl);

	bool AddOptionGroup(LPCTSTR pStrGroupName, CControlUI* pControl);
	CStdPtrArray* GetOptionGroup(LPCTSTR pStrGroupName);
	void RemoveOptionGroup(LPCTSTR pStrGroupName, CControlUI* pControl);
	void RemoveAllOptionGroups();

	CControlUI* GetLastFocus() const; //add by liqs99
	CControlUI* GetFocus() const;
	void SetFocus(CControlUI* pControl);
	void SetFocusNeeded(CControlUI* pControl);

	virtual void SetCursor(int nCursor) = 0;

	bool SetNextTabControl(bool bForward = true);

	virtual uiBool SetTimer(UINT uElapse, TIMERINFO* pTimer) = 0;
	virtual uiBool KillTimer(TIMERINFO* pTimer) = 0;
	bool SetTimer(CControlUI* pControl, UINT nTimerID, UINT uElapse);
	bool KillTimer(CControlUI* pControl, UINT nTimerID); //uTimeID < 0 时，删除pControl所有定时器
	void RemoveAllTimers();

	virtual void SetCapture();
	virtual void ReleaseCapture();
	virtual bool IsCaptured();

	bool IsPainting();
	void SetPainting(bool bIsPainting);

	bool AddNotifier(INotifyUI* pControl);
	bool RemoveNotifier(INotifyUI* pControl);   
	void SendNotify(TNotifyUI& Msg, bool bAsync = false);
	void SendNotify(CControlUI* pControl, LPCTSTR pstrMessage, WPARAM wParam = 0, LPARAM lParam = 0, bool bAsync = false);

	bool AddPreMessageFilter(IMessageFilterUI* pFilter);
	bool RemovePreMessageFilter(IMessageFilterUI* pFilter);

	bool AddMessageFilter(IMessageFilterUI* pFilter);
	bool RemoveMessageFilter(IMessageFilterUI* pFilter);

	int GetPostPaintCount() const;
	bool IsPostPaint(CControlUI* pControl);
	bool AddPostPaint(CControlUI* pControl);
	bool RemovePostPaint(CControlUI* pControl);
	bool SetPostPaintIndex(CControlUI* pControl, int iIndex);

	void AddDelayedCleanup(CControlUI* pControl);
	void AddMouseLeaveNeeded(CControlUI* pControl);
	bool RemoveMouseLeaveNeeded(CControlUI* pControl);

	CControlUI* GetRoot() const;
	CControlUI* FindControl(CDuiPoint pt) const;
	CControlUI* FindControl(LPCTSTR pstrName) const;
	//CControlUI* FindControl(const CDuiString &strName) const;
	CControlUI* FindSubControlByPoint(CControlUI* pParent, CDuiPoint pt) const;
	CControlUI* FindSubControlByName(CControlUI* pParent, LPCTSTR pstrName) const;
	CControlUI* FindSubControlByClass(CControlUI* pParent, LPCTSTR pstrClass, int iIndex = 0);
	CStdPtrArray* FindSubControlsByClass(CControlUI* pParent, LPCTSTR pstrClass);
	CStdPtrArray* FindSubControlsByInterface(CControlUI* pParent, LPCTSTR pstrClass);

	static void Term();

	CDPI* GetDPIObj();
	void ResetDPIAssets();
	virtual void SetDPI(int iDPI);
	// WM_DPICHANGED 建议的窗口矩形使用屏幕坐标。
	void SetDPI(int iDPI, const CDuiRect* pSuggestedRect);
	// 可选：新建顶层窗口时按所在显示器初始化 DPI，返回原设置。
	static bool SetInitDPIFromMonitor(bool bAuto = true);
	static bool IsInitDPIFromMonitor() { return m_bInitDPIFromMonitor; }
	// 在创建任何窗口之前调用，非 Win32 平台返回 false。
	static bool EnablePerMonitorDPIAwareness();
	void SetMainMonitorDefaultDPI();
	static void SetAllDPI(int iDPI);

	static bool TranslateMessage(const LPMSG pMsg);
	bool AddTranslateAccelerator(ITranslateAccelerator* pTranslateAccelerator);
	bool RemoveTranslateAccelerator(ITranslateAccelerator* pTranslateAccelerator);
	bool TranslateAccelerator(LPMSG pMsg);

	virtual bool PreMessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnApp1(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnClose(WPARAM wParam, LPARAM lParam, LRESULT& lRes) { return false; }
	virtual bool OnPaint(WPARAM wParam, LPARAM lParam, LRESULT& lRes) { return false; }
	virtual bool OnEraseBkgnd(WPARAM wParam, LPARAM lParam, LRESULT& lRes) { return false; }
	virtual bool OnPrintClient(WPARAM wParam, LPARAM lParam, LRESULT& lRes) { return false; }
	virtual bool OnGetMaxMinInfo(WPARAM wParam, LPARAM lParam, LRESULT& lRes) { return false; }
	virtual bool OnSize(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnTimer(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnLButtonDown(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnLButtonUp(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnLButtonDbClick(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnRButtonDown(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnRButtonUp(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnRButtonDbClick(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnMButtonDown(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnMButtonUp(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnMouseOver(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnMouseLeave(WPARAM wParam, LPARAM lParam, LRESULT& lRes) { return false; }
	virtual bool OnMouseMove(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnMouseWheel(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnContextMenu(WPARAM wParam, LPARAM lParam, LRESULT& lRes) { return false; }
	virtual bool OnChar(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnKeyDown(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnKeyUp(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnSetCursor(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnSetFocus(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnKillFocus(WPARAM wParam, LPARAM lParam, LRESULT& lRes);
	virtual bool OnNotify(WPARAM wParam, LPARAM lParam, LRESULT& lRes) { return false; }
	virtual bool OnCommand(WPARAM wParam, LPARAM lParam, LRESULT& lRes) { return false; }
	virtual bool OnCtlColorEdit(WPARAM wParam, LPARAM lParam, LRESULT& lRes) { return false; }
	virtual bool OnCtlColorStatic(WPARAM wParam, LPARAM lParam, LRESULT& lRes) { return false; }


	void UsedVirtualWnd(bool bUsed);
protected:
	CStdPtrArray* GetFoundControls();
	static CControlUI* CALLBACK __FindControlFromNameHash(CControlUI* pThis, LPVOID pData);
	static CControlUI* CALLBACK __FindControlFromCount(CControlUI* pThis, LPVOID pData);
	static CControlUI* CALLBACK __FindControlFromPoint(CControlUI* pThis, LPVOID pData);
	static CControlUI* CALLBACK __FindControlFromTab(CControlUI* pThis, LPVOID pData);
	static CControlUI* CALLBACK __FindControlFromShortcut(CControlUI* pThis, LPVOID pData);
	static CControlUI* CALLBACK __FindControlFromName(CControlUI* pThis, LPVOID pData);
	static CControlUI* CALLBACK __FindControlFromClass(CControlUI* pThis, LPVOID pData);
	static CControlUI* CALLBACK __FindControlsFromClass(CControlUI* pThis, LPVOID pData);
	static CControlUI* CALLBACK __FindControlsFromInterface(CControlUI* pThis, LPVOID pData);
	static CControlUI* CALLBACK __FindControlsFromUpdate(CControlUI* pThis, LPVOID pData);

	static void AdjustAllImagesHSL();	//HSL 变化时重算所有缓存图片
	void PostAsyncNotify();
	void CleanupCommonResources();
	void DetachCommonResources();

public:
	//创建控件的图标，比如拖拽时的图片
	virtual UIBitmap* CreateControlBitmap(CControlUI* pControl, CDuiColor dwFilterColor = 0, CControlUI* pStopControl = NULL) { return NULL; }

	//构造内部窗口的背景画刷
	virtual UIBitmap* CreateControlBackBitmap(CControlUI* pControl, const CDuiRect&rcWnd, CDuiColor dwFilterColor) { return NULL; }

	virtual LRESULT SendMessage(UINT uMsg, WPARAM wParam = 0, LPARAM lParam = 0);
	virtual uiBool PostMessage(UINT uMsg, WPARAM wParam = 0, LPARAM lParam = 0);
	virtual uiBool GetCursorPos(LPPOINT pt) = 0;
	virtual uiBool ScreenToClient(LPPOINT pt) = 0;
	virtual void SetWndFocus() = 0;
	virtual UIWND GetWndFocus() = 0;
	virtual uiBool IsZoomed() = 0;
	virtual uiBool IsIconic() = 0;
	virtual uiBool IsWindow(); 
	virtual uiBool SetWindowPos(int x, int y, int cx, int cy, UINT uFlags) = 0;
	virtual uiBool GetWindowRect(LPRECT lpRect) = 0;
	virtual uiBool GetClientRect(LPRECT lpRect) = 0;
	virtual uiBool IsKeyDown(UINT uKey) = 0;
	virtual uiBool IsKeyUp(UINT uKey) = 0;
	virtual uiBool IsCtrlKeyDown() = 0;
	virtual uiBool IsAltKeyDown() = 0;
	virtual uiBool IsShiftKeyDown() = 0;
	virtual uiBool IsCapsLockKeyOn() = 0;
	virtual uiBool IsNumberLockKeyOn() = 0;
	virtual UINT MapKeyState() = 0;
	virtual DWORD GetTickCount() = 0;
	virtual void GetLocalTime(SYSTEMTIME &st) = 0;

protected:
	static emRenderEngine m_emRenderEngine;
	CStdRefPtr<UIRender> m_pRenderEngine;
	CDuiString m_sName;
	UIWND m_hWndPaint;	//所附加的窗体的句柄
	CWindowWnd *m_pWindow;	//附加的窗口类指针，好无奈。。。WIN32不能用这个指针，因为可能附加MFC的CWnd, 就没法搞了。

	// 提示信息
	UIWND m_hwndTooltip;
	int m_iTooltipHoverTime;
	bool m_bNoActivate;
	bool m_bShowUpdateRect;

	//
	CControlUI* m_pRoot;
	CControlUI* m_pFocus;
	CControlUI* m_pLastFocus; //add by liqs99
	CControlUI* m_pEventHover;
	CControlUI* m_pEventClick;
	CControlUI* m_pEventKey;
	CControlUI* m_pLastToolTip;
	//
	CDuiPoint m_ptLastMousePos;
	CDuiSize m_szMinWindow;
	CDuiSize m_szMaxWindow;
	CDuiSize m_szInitWindowSize;
	CDuiRect m_rcSizeBox;
	CDuiSize m_szRoundCorner;
	CDuiRect m_rcCaption;
	bool m_bFirstLayout;
	bool m_bUpdateNeeded;
	bool m_bLockUpdate;
	bool m_bFocusNeeded;
	bool m_bOffscreenPaint;
	
	BYTE m_nOpacity;
	bool m_bLayered;
	CDuiRect m_rcLayeredInset;
	bool m_bLayeredChanged;
	CDuiRect m_rcLayeredUpdate;
	CStdRefPtr<UIImageAttr> m_pLayeredImage;

	bool m_bMouseTracking;
	bool m_bMouseCapture;
	bool m_bIsPainting;
	bool m_bUsedVirtualWnd;
	bool m_bAsyncNotifyPosted;

	//
	CStdPtrArray m_aNotifiers;
	CStdPtrArray m_aTimers;
	CStdPtrArray m_aTranslateAccelerator;
	CStdPtrArray m_aPreMessageFilters;
	CStdPtrArray m_aMessageFilters;
	CStdPtrArray m_aPostPaintControls;
#ifdef DUILIB_WIN32
	CStdPtrArray m_aNativeWindow;
	CStdPtrArray m_aNativeWindowControl;
#endif
	CStdPtrArray m_aDelayedCleanup;
	CStdPtrArray m_aAsyncNotify; //CDuiLock m_lockAsyncNotify; //add by liq99
	CStdPtrArray m_aFoundControls;
	CStdPtrArray m_aNeedMouseLeaveNeeded;
	CStdStringPtrMap m_mNameHash;
	CStdStringPtrMap m_mWindowCustomAttrHash;
	CStdStringPtrMap m_mOptionGroup;
	
	bool m_bForceUseSharedRes;
	TResInfo m_ResInfo;
	CStdRefPtr<UIFontAttr> m_pDefaultFont;		//默认字体的实例
	static CStdRefPtr<UIFont> m_spDefaultFont;	//共享默认字体的实例，兜底，没有dpi适配。
	
	// 窗口阴影
	CShadowUI m_shadow;
	
	// DPI管理器
	CDPI* m_pDPI;

	//图片缓存弱索引表（不持有引用，真实引用由 UIImageAttr 持有）
	static CStdStringPtrMap s_ImageHash;

	// 是否开启Gdiplus
	bool m_bUseGdiplusText;
	int m_trh;

	//
	static HINSTANCE m_hInstance;
	static CDuiString m_sInstancePath;
	static TResInfo m_SharedResInfo;
	static bool m_bUseHSL;
	static bool m_bForceHSL;
	static short m_H;
	static short m_S;
	static short m_L;
	static CStdPtrArray m_aPreMessages;
	static CStdPtrArray m_aPlugins;
	static bool m_bInitDPIFromMonitor;

public: 
	CLangManagerUI *GetLangManager() { return m_pLangManager; }
	bool IsInitWindowParameter() { return m_bInitWindowParameter; }
	void SetInitWindowParameter(bool bInit) { m_bInitWindowParameter = bInit; }
protected:
	bool m_bInitWindowParameter; //是否已经初始化了Window属性, window属性只能初始化一次,用来过滤Include文件中的window属性 Modify by liqs99
	CLangManagerUI *m_pLangManager;		//多语言管理器, add by liqs99

//////////////////////////////////////////////////////////////////////////
// 脚本
//////////////////////////////////////////////////////////////////////////
public:
	//载入脚本引擎插件
	static bool LoadScriptPlugin(CREATE_SCRIPT_ENGINE_INSTANCE pFunCreate, DELETE_SCRIPT_ENGINE_INSTANCE pFunDelete);
	static IScriptManager *GetScriptEngine();

	static void AddScriptFile(LPCTSTR pstrFileName);
	static bool CompileScript();
	static bool ExecuteScript(LPCTSTR lpszFunName, CControlUI *pControl);
	static bool ExecuteScript(LPCTSTR lpszFunName, CControlUI *pControl, TEventUI *ev);
	static bool ExecuteScript(LPCTSTR lpszFunName, CControlUI *pControl, TNotifyUI *pMsg);
	static bool ExecuteScript(LPCTSTR lpszFunName, CControlUI *pControl, UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl);
private:
	static IScriptManager *m_pSharedScriptEngine;
	static CREATE_SCRIPT_ENGINE_INSTANCE m_funCreateScriptEngine;
	static DELETE_SCRIPT_ENGINE_INSTANCE m_funDeleteScriptEngine;

//////////////////////////////////////////////////////////////////////////
//设计器模式
public:
	static uiBool UIDESIGNMODE;
	static uiBool UIDESIGNPREVIEW;
};

} // namespace DuiLib

#endif // __UIMANAGER_H__

