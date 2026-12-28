#ifndef __UIIPADDRESS_WND_SDL_H__
#define __UIIPADDRESS_WND_SDL_H__

#pragma once

#ifdef DUILIB_SDL

namespace DuiLib
{

class UILIB_API CIPAddressWndSdl : public CIPAddressWnd, public CWindowSdl
{
public:
	struct tagIPSegment
	{
		tagIPSegment() { curPos = 0; selStart = 0; selEnd = 0; }
		CDuiRect rc;
		CDuiString sValue;
		int curPos;
		int selStart;
		int selEnd;
	};
public:
	CIPAddressWndSdl(CIPAddressUI* pOwner);
	virtual ~CIPAddressWndSdl();

	// 获取本机 IPv4 地址（网络字节序 DWORD）
	static DWORD GetLocalIpAddress();

	virtual void Init() override;
	virtual UIWND GetHWND() override { return CWindowSdl::GetHWND(); }
	virtual void ShowWindow(bool bShow = true, bool bTakeFocus = true) override 
	{ CWindowSdl::ShowWindow(bShow, bTakeFocus); }
	virtual void Close(UINT nRet = IDOK) override { CWindowSdl::Close(nRet); }
	virtual uiBool SetWindowPos(int x, int y, int cx, int cy, UINT uFlags) override 
	{ return CWindowSdl::SetWindowPos(x, y, cx, cy, uFlags); }

	virtual void OnFinalMessage(UIWND hWnd) override;
	virtual uiBool OnSdlEvent(const void* pEvent) override;

protected:
	virtual LRESULT OnCreate(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnPaint(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnLButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnLButtonDBClick(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnMouseMove(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnSetFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnKillFocus(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;
	virtual LRESULT OnTimer(UINT uMsg, WPARAM wParam, LPARAM lParam, uiBool& bHandled) override;

private:
	void SetFocusSegment(int index, uiBool bDrawCaret);
	void DeleteBackward();
	void DeleteForward();
	void DeleteSelection();
	void MoveLeft();
	void MoveRight();
	void MoveHome();
	void MoveEnd();

	int GetCharPosFromPoint(const CDuiPoint& pt);
	int GetCharXPos(int charIndex);
	CDuiRect GetCaretPos(); 
	void CalcSegmentRects();

	DWORD m_dwOldIp;

	int m_nIndex;				// 当前获得焦点的段索引 0..3
	uiBool m_bShowCaret;			// 是否显示光标. 不显示光标时, 表示在全选状态.
	bool m_bDrawCaret;          // 光标闪烁标志, 定时器负责切换
	UINT m_caretTimerID;
	bool m_bDragging;

	int m_nFontHeight;
	int m_nCaretHeight;
	tagIPSegment m_vSegments[4];	// IP的4个段
	CDuiRect m_rcPoints[3];			//3个点的区域
};

} // namespace DuiLib

#endif // DUILIB_SDL
#endif // __UIIPADDRESS_WND_SDL_H__
