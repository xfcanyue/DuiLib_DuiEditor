#ifndef __UICOMBO_WND_WIN32_H__
#define __UICOMBO_WND_WIN32_H__

#pragma once

#ifdef DUILIB_WIN32
namespace DuiLib {
/////////////////////////////////////////////////////////////////////////////////////
//

class CComboWndWin32 : public CComboWnd, public CWindowWin32
{
public:
	CComboWndWin32(CComboUI* pOwner);
	virtual ~CComboWndWin32() {}
	virtual void Init() override;
	virtual UIWND GetHWND() override					{ return CWindowWin32::GetHWND();	}
	virtual void  Close(UINT nRet = IDOK) override;
	virtual LPCTSTR GetWindowClassName() const override	{ return _T("ComboWnd");			}
	virtual void OnFinalMessage(UIWND hWnd) override;

#if(_WIN32_WINNT >= 0x0501)
	virtual UINT GetClassStyle() const override;
#endif
protected:
	virtual LRESULT OnCreate(UINT, WPARAM, LPARAM, uiBool&) override;
	virtual LRESULT OnClose(UINT, WPARAM, LPARAM, uiBool&) override;
	virtual LRESULT OnKeyDown(UINT, WPARAM, LPARAM, uiBool&) override;
	virtual LRESULT OnKillFocus(UINT, WPARAM, LPARAM, uiBool&) override;
	virtual LRESULT OnMouseWheel(UINT, WPARAM, LPARAM, uiBool&) override;
	virtual LRESULT OnLButtonDown(UINT, WPARAM, LPARAM, uiBool&) override;
	virtual LRESULT OnLButtonUp(UINT, WPARAM, LPARAM, uiBool&) override;
};

} // namespace DuiLib
#endif // #ifdef DUILIB_WIN32
#endif // __UICOMBO_H__


