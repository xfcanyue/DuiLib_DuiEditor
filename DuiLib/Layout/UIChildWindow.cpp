#include "StdAfx.h"
#include "UIChildWindow.h"

#ifdef DUILIB_WIN32
namespace DuiLib
{

class CChildWnd : public CWindowWin32
{
public:
	CChildWnd(): m_pOwner(NULL)
	{

	}

	void Init(CChildWindowUI* pOwner)
	{
		m_pOwner = pOwner;
		UINT uStyle = WS_CHILD | WS_VISIBLE;
		Create(m_pOwner->GetManager()->GetPaintWindow(), _T(""), uStyle, 0, 0, 0, 0, NULL);
	}

	virtual LPCTSTR GetWindowClassName() const override
	{
		return _T("ChildWindow");
	}

	virtual void OnFinalMessage(HWND hWnd) override
	{
		m_pOwner->m_pWindow = NULL;
		CWindowWnd::OnFinalMessage(hWnd);
		delete this;
	}

	virtual LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) override
	{
		LRESULT lRes = 0;
		uiBool bHandled = uiFalse;

		if( uMsg == WM_CREATE )
		{
			m_pm.Init(GetHWND(), NULL, this);
		}
		else if( uMsg == WM_PAINT)
		{
			CDuiRect rc = m_pOwner->GetPos();
			PAINTSTRUCT ps = { 0 };
			::BeginPaint(m_hWnd, &ps);

			CDuiRect rcPaint;
			::GetClientRect(m_hWnd, &rcPaint);

			m_pm.Render()->Resize(rcPaint);
			if(m_pOwner->GetBkColor() == 0)
				m_pm.Render()->DrawColor(ps.rcPaint, CDuiSize(0,0), 0xFF000000);
			else
				m_pm.Render()->DrawColor(ps.rcPaint, CDuiSize(0,0), m_pOwner->GetBkColor());
			::BitBlt(ps.hdc, rcPaint.left, rcPaint.top, rcPaint.GetWidth(), rcPaint.GetHeight(), m_pm.Render()->GetDC(), rcPaint.left, rcPaint.top, SRCCOPY);

			::EndPaint(m_hWnd, &ps);
		}
		else if( uMsg == WM_SIZE)
		{
			m_pOwner->GetManager()->SendNotify(m_pOwner, DUI_MSGTYPE_WINDOWSIZE, 0, 0);
		}
		else if( uMsg == WM_CLOSE)
		{
			::DestroyWindow(m_hWnd);
			bHandled = uiTrue;
		}

		if( !bHandled ) 
		{
			return DefaultWndProc(uMsg, wParam, lParam);
		}
		return lRes;
	}

	CDuiRect CalPos()
	{
		CDuiRect rcPos = m_pOwner->GetPos();
		CDuiRect rcInset = m_pOwner->GetInset();
		rcPos.SetInset(rcInset);

		CContainerUI* pParent = m_pOwner;
		CDuiRect rcParent;
		while( pParent = (CContainerUI*)pParent->GetParent() ) {
			if( !pParent->IsVisible() ) {
				rcPos.Empty();
				break;
			}
			CDuiString s = pParent->GetName();
			//rcParent = pParent->GetClientPos();
			rcParent = pParent->GetPos(); //子窗口不可超出父窗口区域，所以不要计入滚动条
			CDuiRect rcInset = pParent->GetInset();
			rcParent.SetInset(rcInset);
			if( !rcPos.Intersect(rcPos, rcParent) ) {
				rcPos.Empty();
				break;
			}
		}

		return rcPos;
	}
private:
	CChildWindowUI *m_pOwner;
};

///////////////////////////////////////////////////////////////////////////////

IMPLEMENT_DUICONTROL(CChildWindowUI)

CChildWindowUI::CChildWindowUI(void) : m_pWindow(NULL)
{

}


CChildWindowUI::~CChildWindowUI(void)
{	
	DestroyWnd();
}

void CChildWindowUI::DoInit()
{
	CreateWnd();
}

void CChildWindowUI::SetVisible(bool bVisible)
{
	CControlUI::SetVisible(bVisible);
	SetInternVisible(bVisible);
}

void CChildWindowUI::SetInternVisible(bool bVisible)
{
	CControlUI::SetInternVisible(bVisible);
	if(m_pWindow && ::IsWindow(m_pWindow->GetHWND()))
	{
		if(bVisible)
			::ShowWindow(m_pWindow->GetHWND(), SW_SHOW);
		else
			::ShowWindow(m_pWindow->GetHWND(), SW_HIDE);
	}
}

LPCTSTR CChildWindowUI::GetClass() const
{
	return _T("ChildWindow");
}

LPVOID CChildWindowUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcscmp(pstrName, DUI_CTR_CHILDWINDOW) == 0 ) return static_cast<CChildWindowUI*>(this);
	return CControlUI::GetInterface(pstrName);
}

void CChildWindowUI::DoEvent(TEventUI& event)
{
	CContainerUI::DoEvent(event);
}

void CChildWindowUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	CContainerUI::SetPos(rc, bNeedInvalidate);

	if(m_pWindow && ::IsWindow(m_pWindow->GetHWND()))
	{
		CDuiRect rcPos = ((CChildWnd *)m_pWindow)->CalPos();
		::SetWindowPos(m_pWindow->GetHWND(), NULL, rcPos.left, rcPos.top, rcPos.GetWidth(),
			rcPos.GetHeight(), SWP_NOZORDER | SWP_NOACTIVATE);
	}
}

void CChildWindowUI::Move(CDuiSize szOffset, bool bNeedInvalidate)
{
	CContainerUI::Move(szOffset, bNeedInvalidate);

	if(m_pWindow && ::IsWindow(m_pWindow->GetHWND()))
	{
		CDuiRect rcPos = ((CChildWnd *)m_pWindow)->CalPos();
		::SetWindowPos(m_pWindow->GetHWND(), NULL, rcPos.left, rcPos.top, rcPos.GetWidth(),
			rcPos.GetHeight(), SWP_NOZORDER | SWP_NOACTIVATE);
	}
}

void CChildWindowUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
// 	if (_tcscmp(pstrName, _T("homepage")) == 0)
// 	{
// 		m_strURL = pstrValue;
// 	}
// 	else 
		CContainerUI::SetAttribute(pstrName,pstrValue);
}


CWindowWnd *CChildWindowUI::CreateWnd()
{
	if(m_pWindow != NULL)
		return m_pWindow;

	m_pWindow = new CChildWnd();
	((CChildWnd *)m_pWindow)->Init(this);
	return m_pWindow;
}

void CChildWindowUI::DestroyWnd()
{
	if(m_pWindow && ::IsWindow(m_pWindow->GetHWND()))
	{
		::SendMessage(m_pWindow->GetHWND(), WM_CLOSE, 0, 0);
		m_pWindow = NULL;
	}
}

CWindowWnd *CChildWindowUI::GetWnd()
{
	return m_pWindow;
}

void CChildWindowUI::RefreshWindow()
{
	if(m_pWindow)
		::InvalidateRect(m_pWindow->GetHWND(), NULL, uiTrue);
}

} // namespace DuiLib
#endif //#ifdef DUILIB_WIN32

