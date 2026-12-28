#ifndef __UICOMBO_SDL_H__
#define __UICOMBO_SDL_H__

#pragma once

#ifdef DUILIB_SDL
namespace DuiLib {
/////////////////////////////////////////////////////////////////////////////////////
//
class CComboWndSdl : public CComboWnd, public CWindowSdl
{
public:
	CComboWndSdl(CComboUI* pOwner);
	virtual ~CComboWndSdl() {}
	virtual void Init() override;
	virtual UIWND GetHWND() override { return CWindowSdl::GetHWND(); }
	virtual void Close(UINT nRet = IDOK) override;
	virtual void OnFinalMessage(UIWND hWnd) override;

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
#endif //#ifdef DUILIB_SDL

#endif // __UICOMBO_SDL_H__

