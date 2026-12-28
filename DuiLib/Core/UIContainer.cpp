#include "StdAfx.h"

namespace DuiLib
{

/////////////////////////////////////////////////////////////////////////////////////
//
//
IMPLEMENT_DUICONTROL(CContainerUI)

	CContainerUI::CContainerUI()
	: m_iChildPadding(0),
	m_iChildAlign(DT_LEFT),
	m_iChildVAlign(DT_TOP),
	m_bAutoDestroy(true),
	m_bDelayedDestroy(true),
	m_bMouseChildEnabled(true),
	m_pVerticalScrollBar(NULL),
	m_pHorizontalScrollBar(NULL),
	m_nScrollStepSize(0)
{
	m_pCalcControl = NULL;
	m_bCalcResult = false;
}

CContainerUI::~CContainerUI()
{
	m_bDelayedDestroy = false;
	RemoveAll();
	if( m_pVerticalScrollBar ) {
		delete m_pVerticalScrollBar;
		m_pVerticalScrollBar = NULL;
	}
	if( m_pHorizontalScrollBar ) {
		delete m_pHorizontalScrollBar;
		m_pHorizontalScrollBar = NULL;
	}
}

LPCTSTR CContainerUI::GetClass() const
{
	return _T("Container");
}

LPVOID CContainerUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, _T("IContainer")) == 0 ) return static_cast<IContainerUI*>(this);
	else if( _tcsicmp(pstrName, DUI_CTR_CONTAINER) == 0 ) return static_cast<CContainerUI*>(this);
	return CControlUI::GetInterface(pstrName);
}

CControlUI* CContainerUI::GetItemAt(int iIndex) const
{
	if( iIndex < 0 || iIndex >= m_items.GetSize() ) return NULL;
	return static_cast<CControlUI*>(m_items[iIndex]);
}

int CContainerUI::GetItemIndex(CControlUI* pControl) const
{
	for( int it = 0; it < m_items.GetSize(); it++ ) {
		if( static_cast<CControlUI*>(m_items[it]) == pControl ) {
			return it;
		}
	}

	return -1;
}

bool CContainerUI::SetItemIndex(CControlUI* pControl, int iIndex)
{
	for( int it = 0; it < m_items.GetSize(); it++ ) {
		if( static_cast<CControlUI*>(m_items[it]) == pControl ) {
			NeedUpdate();            
			m_items.Remove(it);
			return m_items.InsertAt(iIndex, pControl);
		}
	}

	return false;
}

int CContainerUI::GetCount() const
{
	return m_items.GetSize();
}

bool CContainerUI::Add(CControlUI* pControl)
{
	if( pControl == NULL) return false;

	if( m_pManager != NULL ) m_pManager->InitControls(pControl, this);
	if( IsVisible() ) NeedUpdate();
	else pControl->SetInternVisible(false);
	return m_items.Add(pControl);   
}

bool CContainerUI::AddAt(CControlUI* pControl, int iIndex)
{
	if( pControl == NULL) return false;

	if( m_pManager != NULL ) m_pManager->InitControls(pControl, this);
	if( IsVisible() ) NeedUpdate();
	else pControl->SetInternVisible(false);
	return m_items.InsertAt(iIndex, pControl);
}

bool CContainerUI::AddAt(CControlUI* pControl,CControlUI* _IndexControl)
{
	int nIndex = GetItemIndex(_IndexControl);
	if(nIndex < 0) return false;
	return AddAt(pControl, nIndex);
}

bool CContainerUI::Remove(CControlUI* pControl, bool bDoNotDestroy )
{
	if( pControl == NULL) return false;

	for( int it = 0; it < m_items.GetSize(); it++ ) {
		if( static_cast<CControlUI*>(m_items[it]) == pControl ) {
			NeedUpdate();
			if( !bDoNotDestroy && m_bAutoDestroy ) {
				if( m_bDelayedDestroy && m_pManager ) m_pManager->AddDelayedCleanup(pControl);             
				else delete pControl;
			}
			return m_items.Remove(it);
		}
	}
	return false;
}

bool CContainerUI::RemoveAt(int iIndex, bool bDoNotDestroy )
{
	CControlUI* pControl = GetItemAt(iIndex);
	if (pControl != NULL) {
		return CContainerUI::Remove(pControl, bDoNotDestroy);
	}

	return false;
}

void CContainerUI::RemoveAll()
{
	if( m_bAutoDestroy ) {
		for( int it = 0; it < m_items.GetSize(); it++ ) {
			CControlUI* pItem = static_cast<CControlUI*>(m_items[it]);
			if( m_bDelayedDestroy && m_pManager ) {
				m_pManager->AddDelayedCleanup(pItem);
			}
			else {
				delete pItem;
			}
		}
	}
	m_items.Empty();
	NeedUpdate();
}

bool CContainerUI::IsAutoDestroy() const
{
	return m_bAutoDestroy;
}

void CContainerUI::SetAutoDestroy(bool bAuto)
{
	m_bAutoDestroy = bAuto;
}

bool CContainerUI::IsDelayedDestroy() const
{
	return m_bDelayedDestroy;
}

void CContainerUI::SetDelayedDestroy(bool bDelayed)
{
	m_bDelayedDestroy = bDelayed;
}

CDuiRect CContainerUI::GetInset() const
{
	return LogicalToPixelThickness(m_rcInset);
}

void CContainerUI::SetInset(CDuiRect rcInset)
{
	m_rcInset = rcInset;
	NeedUpdate();
}

int CContainerUI::GetChildPadding() const
{
	return LogicalToPixel(m_iChildPadding);
}


void CContainerUI::SetChildPadding(int iPadding)
{
	m_iChildPadding = iPadding;
	NeedUpdate();
}

UINT CContainerUI::GetChildAlign() const
{
	return m_iChildAlign;
}

void CContainerUI::SetChildAlign(UINT iAlign)
{
	m_iChildAlign = iAlign;
	NeedUpdate();
}

UINT CContainerUI::GetChildVAlign() const
{
	return m_iChildVAlign;
}

void CContainerUI::SetChildVAlign(UINT iVAlign)
{
	m_iChildVAlign = iVAlign;
	NeedUpdate();
}

bool CContainerUI::IsMouseChildEnabled() const
{
	return m_bMouseChildEnabled;
}

void CContainerUI::SetMouseChildEnabled(bool bEnable)
{
	m_bMouseChildEnabled = bEnable;
}

void CContainerUI::SetVisible(bool bVisible)
{
	if( m_bVisible == bVisible ) return;
	CControlUI::SetVisible(bVisible);
	for( int it = 0; it < m_items.GetSize(); it++ ) {
		static_cast<CControlUI*>(m_items[it])->SetInternVisible(IsVisible());
	}
}

// 逻辑上，对于Container控件不公开此方法
void CContainerUI::SetInternVisible(bool bVisible)
{
	CControlUI::SetInternVisible(bVisible);
	if( m_items.IsEmpty() ) return;
	for( int it = 0; it < m_items.GetSize(); it++ ) 
	{
		// 控制子控件显示状态
		// InternVisible状态应由子控件自己控制
		static_cast<CControlUI*>(m_items[it])->SetInternVisible(IsVisible());
	}
}

void CContainerUI::SetEnabled(bool bEnabled)
{
	if( IsEnabled() == bEnabled ) return;

	m_state.SetEnabled(bEnabled);

	for( int it = 0; it < m_items.GetSize(); it++ ) 
	{
		static_cast<CControlUI*>(m_items[it])->SetEnabled(bEnabled);
	}
	Invalidate();
}

void CContainerUI::SetMouseEnabled(bool bEnabled)
{
	if( m_pVerticalScrollBar != NULL ) m_pVerticalScrollBar->SetMouseEnabled(bEnabled);
	if( m_pHorizontalScrollBar != NULL ) m_pHorizontalScrollBar->SetMouseEnabled(bEnabled);
	CControlUI::SetMouseEnabled(bEnabled);
}

void CContainerUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pParent != NULL ) m_pParent->DoEvent(event);
		else CControlUI::DoEvent(event);
		return;
	}

	if( event.Type == UIEVENT_SETFOCUS ) 
	{
		SetFocusState(true);
		return;
	}
	if( event.Type == UIEVENT_KILLFOCUS ) 
	{
		SetFocusState(false);
		return;
	}
	if( m_pVerticalScrollBar != NULL && m_pVerticalScrollBar->IsVisible() && m_pVerticalScrollBar->IsEnabled() )
	{
		if( event.Type == UIEVENT_KEYDOWN ) 
		{
			switch( event.chKey ) {
			case VK_DOWN:
				LineDown();
				return;
			case VK_UP:
				LineUp();
				return;
			case VK_NEXT:
				PageDown();
				return;
			case VK_PRIOR:
				PageUp();
				return;
			case VK_HOME:
				HomeUp();
				return;
			case VK_END:
				EndDown();
				return;
			}
		}
		else if( event.Type == UIEVENT_SCROLLWHEEL )
		{
			switch( LOWORD(event.wParam) ) {
			case SB_LINEUP:
				LineUp();
				return;
			case SB_LINEDOWN:
				LineDown();
				return;
			}
		}
	}
	if( m_pHorizontalScrollBar != NULL && m_pHorizontalScrollBar->IsVisible() && m_pHorizontalScrollBar->IsEnabled() ) {
		if( event.Type == UIEVENT_KEYDOWN ) 
		{
			switch( event.chKey ) {
			case VK_DOWN:
			case VK_LEFT:
				LineRight();
				return;
			case VK_UP:
			case VK_RIGHT:
				LineLeft();
				return;
			case VK_NEXT:
				PageRight();
				return;
			case VK_PRIOR:
				PageLeft();
				return;
			case VK_HOME:
				HomeLeft();
				return;
			case VK_END:
				EndRight();
				return;
			}
		}
		else if( event.Type == UIEVENT_SCROLLWHEEL )
		{
			switch( LOWORD(event.wParam) ) {
			case SB_LINEUP:
				LineLeft();
				return;
			case SB_LINEDOWN:
				LineRight();
				return;
			}
		}
	}
	CControlUI::DoEvent(event);
}

CDuiSize CContainerUI::GetScrollPos() const
{
	CDuiSize sz;
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) sz.cy = m_pVerticalScrollBar->GetScrollPos();
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) sz.cx = m_pHorizontalScrollBar->GetScrollPos();
	return sz;
}

CDuiSize CContainerUI::GetScrollRange() const
{
	CDuiSize sz;
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) sz.cy = m_pVerticalScrollBar->GetScrollRange();
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) sz.cx = m_pHorizontalScrollBar->GetScrollRange();
	return sz;
}

void CContainerUI::SetScrollPos(CDuiSize szPos, bool bMsg)
{
	int cx = 0;
	int cy = 0;
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) {
		int iLastScrollPos = m_pVerticalScrollBar->GetScrollPos();
		m_pVerticalScrollBar->SetScrollPos(szPos.cy);
		cy = m_pVerticalScrollBar->GetScrollPos() - iLastScrollPos;
	}

	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) {
		int iLastScrollPos = m_pHorizontalScrollBar->GetScrollPos();
		m_pHorizontalScrollBar->SetScrollPos(szPos.cx);
		cx = m_pHorizontalScrollBar->GetScrollPos() - iLastScrollPos;
	}

	if( cx == 0 && cy == 0 ) return;

	for( int it2 = 0; it2 < m_items.GetSize(); it2++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(m_items[it2]);
		if( !pControl->IsVisible() ) continue;
		if( pControl->IsFloat() ) continue;

		CDuiRect rcPos = pControl->GetPos();
		rcPos.Offset(-cx, -cy);
		pControl->SetPos(rcPos,false);
	}

	Invalidate();

	if(m_pVerticalScrollBar)
	{
		// 发送滚动消息
		if( m_pManager != NULL && bMsg ) {
			int nPage = (m_pVerticalScrollBar->GetScrollPos() + m_pVerticalScrollBar->GetLineSize()) / m_pVerticalScrollBar->GetLineSize();
			m_pManager->SendNotify(this, DUI_MSGTYPE_SCROLL, (WPARAM)nPage);
		}
	}
}

void CContainerUI::SetScrollStepSize(int nSize)
{
	if (nSize >0)
		m_nScrollStepSize = nSize;
}

int CContainerUI::GetScrollStepSize() const
{
	return LogicalToPixel(m_nScrollStepSize);
}

void CContainerUI::LineUp()
{
	int cyLine = GetScrollStepSize();
	if (cyLine == 0) {
		cyLine = LogicalToPixel(8);
		if( m_pManager ) cyLine = GetFontHeight() + LogicalToPixel(8);
	}

	CDuiSize sz = GetScrollPos();
	sz.Deflate(0, cyLine);
	SetScrollPos(sz);
}

void CContainerUI::LineDown()
{
	int cyLine = GetScrollStepSize();
	if (cyLine == 0) {
		cyLine = LogicalToPixel(8);
		if( m_pManager ) cyLine = GetFontHeight() + LogicalToPixel(8);
	}

	CDuiSize sz = GetScrollPos();
	sz.Inflate(0, cyLine);
	SetScrollPos(sz);
}

void CContainerUI::PageUp()
{
	CDuiSize sz = GetScrollPos();
	CDuiRect rcInset = GetInset();
	int iOffset = m_rcItem.GetHeight() - rcInset.top - rcInset.bottom;
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) iOffset -= m_pHorizontalScrollBar->GetFixedHeight();
	sz.Deflate(0, iOffset);
	SetScrollPos(sz);
}

void CContainerUI::PageDown()
{
	CDuiSize sz = GetScrollPos(); 
	CDuiRect rcInset = GetInset();
	int iOffset = m_rcItem.GetHeight() - rcInset.top - rcInset.bottom;
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) iOffset -= m_pHorizontalScrollBar->GetFixedHeight();
	sz.Inflate(0, iOffset);
	SetScrollPos(sz);
}

void CContainerUI::HomeUp()
{
	CDuiSize sz = GetScrollPos();
	sz.cy = 0;
	SetScrollPos(sz);
}

void CContainerUI::EndDown()
{
	CDuiSize sz = GetScrollPos();
	sz.cy = GetScrollRange().cy;
	SetScrollPos(sz);
}

void CContainerUI::LineLeft()
{
	int nScrollStepSize = GetScrollStepSize();
	int cxLine = nScrollStepSize == 0 ? 8 : nScrollStepSize;

	CDuiSize sz = GetScrollPos();
	sz.Deflate(cxLine, 0);
	SetScrollPos(sz);
}

void CContainerUI::LineRight()
{
	int nScrollStepSize = GetScrollStepSize();
	int cxLine = nScrollStepSize == 0 ? 8 : nScrollStepSize;

	CDuiSize sz = GetScrollPos();
	sz.Inflate(cxLine, 0);
	SetScrollPos(sz);
}

void CContainerUI::PageLeft()
{
	CDuiSize sz = GetScrollPos();
	CDuiRect rcInset = GetInset();
	int iOffset = m_rcItem.GetWidth() - rcInset.left - rcInset.right;
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) iOffset -= m_pVerticalScrollBar->GetFixedWidth();
	sz.Deflate(iOffset, 0);
	SetScrollPos(sz);
}

void CContainerUI::PageRight()
{
	CDuiSize sz = GetScrollPos();
	CDuiRect rcInset = GetInset();
	int iOffset = m_rcItem.GetWidth() - rcInset.left - rcInset.right;
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) iOffset -= m_pVerticalScrollBar->GetFixedWidth();
	sz.Inflate(iOffset, 0);
	SetScrollPos(sz);
}

void CContainerUI::HomeLeft()
{
	CDuiSize sz = GetScrollPos();
	sz.cx = 0;
	SetScrollPos(sz);
}

void CContainerUI::EndRight()
{
	CDuiSize sz = GetScrollPos();
	sz.cx = GetScrollRange().cx;
	SetScrollPos(sz);
}

void CContainerUI::EnableScrollBar(bool bEnableVertical, bool bEnableHorizontal)
{
	if( bEnableVertical && !m_pVerticalScrollBar ) {
		m_pVerticalScrollBar = new CScrollBarUI;
		m_pVerticalScrollBar->SetOwner(this);
		m_pVerticalScrollBar->SetManager(m_pManager, NULL, false);
		if ( m_pManager ) 
		{
			CThemeManager::Instance().ApplyControls(m_pVerticalScrollBar);
			CDuiString sDefaultAttributes = m_pManager->GetDefaultAttributeList(_T("VScrollBar"));
			if( !sDefaultAttributes.IsEmpty() ) {
				m_pVerticalScrollBar->ApplyAttributeList(sDefaultAttributes);
			}
		}
	}
	else if( !bEnableVertical && m_pVerticalScrollBar ) {
		delete m_pVerticalScrollBar;
		m_pVerticalScrollBar = NULL;
	}

	if( bEnableHorizontal && !m_pHorizontalScrollBar ) {
		m_pHorizontalScrollBar = new CScrollBarUI;
		m_pHorizontalScrollBar->SetHorizontal(true);
		m_pHorizontalScrollBar->SetOwner(this);
		m_pHorizontalScrollBar->SetManager(m_pManager, NULL, false);

		if (m_pManager) 
		{
			CThemeManager::Instance().ApplyControls(m_pHorizontalScrollBar);
			CDuiString sDefaultAttributes = m_pManager->GetDefaultAttributeList(_T("HScrollBar"));
			if( !sDefaultAttributes.IsEmpty() ) {
				m_pHorizontalScrollBar->ApplyAttributeList(sDefaultAttributes);
			}
		}
	}
	else if( !bEnableHorizontal && m_pHorizontalScrollBar ) {
		delete m_pHorizontalScrollBar;
		m_pHorizontalScrollBar = NULL;
	}

	NeedUpdate();
}

CScrollBarUI* CContainerUI::GetVerticalScrollBar() const
{
	return m_pVerticalScrollBar;
}

CScrollBarUI* CContainerUI::GetHorizontalScrollBar() const
{
	return m_pHorizontalScrollBar;
}

int CContainerUI::FindSelectable(int iIndex, bool bForward /*= true*/) const
{
	// NOTE: This is actually a helper-function for the list/combo/ect controls
	//       that allow them to find the next enabled/available selectable item
	int nCount = GetCount();
	if( nCount == 0 ) return -1;
	iIndex = CLAMP(iIndex, 0, nCount - 1);
	if( bForward ) {
		for( int i = iIndex; i < nCount; i++ ) {
			CControlUI* pItem = GetItemAt(i);
			if( pItem->GetInterface(_T("ListItem")) != NULL
				&& pItem->IsVisible()
				&& pItem->IsEnabled() ) return i;
		}
		return -1;
	}
	else {
		for( int i = iIndex; i >= 0; --i ) {
			CControlUI* pItem = GetItemAt(i);
			if( pItem->GetInterface(_T("ListItem")) != NULL
				&& pItem->IsVisible()
				&& pItem->IsEnabled() ) return i;
		}
		return FindSelectable(0, true);
	}
}

CDuiRect CContainerUI::GetClientPos()
{
	CDuiRect rc = m_rcItem;
	CDuiRect rcInset = GetInset();
	rc.SetInset(rcInset);

	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) {
		rc.Offset(0, -m_pVerticalScrollBar->GetScrollPos());
		rc.bottom += m_pVerticalScrollBar->GetScrollRange();
		rc.right -= m_pVerticalScrollBar->GetFixedWidth();
	}
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) {
		rc.Offset(-m_pHorizontalScrollBar->GetScrollPos(), 0);
		rc.right += m_pHorizontalScrollBar->GetScrollRange();
		rc.bottom -= m_pHorizontalScrollBar->GetFixedHeight();
	}
	return rc;
}

void CContainerUI::Move(CDuiSize szOffset, bool bNeedInvalidate)
{
	CControlUI::Move(szOffset, bNeedInvalidate);
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) m_pVerticalScrollBar->Move(szOffset, false);
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) m_pHorizontalScrollBar->Move(szOffset, false);
	for( int it = 0; it < m_items.GetSize(); it++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(m_items[it]);
		if( pControl != NULL && pControl->IsVisible() ) pControl->Move(szOffset, false);
	}
}

CDuiSize CContainerUI::EstimateSize(CDuiSize szAvailable)
{	
	if(IsAnimationRunning(ANIMATION_ID_SHOW) || IsAnimationRunning(ANIMATION_ID_HIDE)) {
		return m_szAnimationCurrect;
	}

	if(!IsPaneVisible())
	{
		return m_szAnimationCurrect;
	}

	if(IsAutoCalcWidth() || IsAutoCalcHeight())
	{
		CDuiSize sz;
		const int nCount = GetCount();
		for (int it=0; it<nCount; it++)
		{
			CDuiSize szControl;
			CControlUI *pControl = GetItemAt(it);
			if(!pControl->IsVisible()) continue;
			szControl = pControl->EstimateSize(szAvailable);
			CDuiRect padding = pControl->GetPadding();
			if(IsAutoCalcWidth())
			{
				if (sz.cx < szControl.cx + padding.left + padding.right)
					sz.cx = szControl.cx + padding.left + padding.right;
			}

			if(IsAutoCalcHeight())
			{	
				if (sz.cy < szControl.cy + padding.top + padding.bottom)
				{
					sz.cy = szControl.cy + padding.top + padding.bottom;
				}
			}
		}

		CDuiRect rcInset = GetInset();
		if(IsAutoCalcWidth())
		{
			sz.Inflate(rcInset.left + rcInset.right, 0);
		}
		if(IsAutoCalcHeight())
		{
			sz.Inflate(0, rcInset.top + rcInset.bottom);
		}

		return sz;
	}
	return CControlUI::EstimateSize(szAvailable);
}

void CContainerUI::SetPos(CDuiRect rc1, bool bNeedInvalidate)
{
	CControlUI::SetPos(rc1, bNeedInvalidate);
	if( m_items.IsEmpty() ) return;

	CDuiRect rc = m_rcItem;
	rc.Deflate(GetInset());

	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) 
	{
		rc.Offset(0, -m_pVerticalScrollBar->GetScrollPos());
		rc.Inflate(0, 0, 0, m_pVerticalScrollBar->GetScrollRange());
		rc.Deflate(0, 0, m_pVerticalScrollBar->GetFixedWidth(), 0);
	}
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) 
	{
		rc.Offset(-m_pHorizontalScrollBar->GetScrollPos(), 0);
		rc.Inflate(0, 0, m_pHorizontalScrollBar->GetScrollRange(), 0);
		rc.Deflate(0, 0, 0, m_pHorizontalScrollBar->GetFixedHeight());
	}

	for( int it = 0; it < m_items.GetSize(); it++ ) 
	{
		CControlUI* pControl = static_cast<CControlUI*>(m_items[it]);
		if( !pControl->IsVisible() ) 
			continue;
		if( pControl->IsFloat() ) 
		{
			SetFloatPos(it);
		}
		else 
		{ 
			CDuiSize sz = AdjustMaxMinSize(CDuiSize(rc), pControl);

			//铺满，不考虑pControl的padding
			CDuiRect rcCtrl(rc.LeftTop(), sz);
			if(m_pCalcControl) { m_rcCalcChild = rcCtrl; m_bCalcResult = true; return; }
			pControl->SetPos(rcCtrl, false);
		}
	}
}

bool CContainerUI::CalcPos(CControlUI *pChildControl, CDuiRect &rcChild)
{
	m_pCalcControl = pChildControl;
	m_bCalcResult = false;

	SetPos(GetPos(), false);

	if(m_bCalcResult)
	{
		rcChild = m_rcCalcChild;
		m_rcCalcChild.Empty();
		m_pCalcControl = NULL;
		//CMsgWndUI::InsertMsgV(_T("CalcPos pControl=%p, rcChild=%s"), pChildControl, rcChild.ToString().toString());
		return true;
	}
	m_rcCalcChild.Empty();
	m_pCalcControl = NULL;
	return false;
}

void CContainerUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("inset")) == 0 ) 
	{  
		SetInset(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("mousechild")) == 0 ) SetMouseChildEnabled(_tcsicmp(pstrValue, _T("true")) == 0);
	else if( _tcsicmp(pstrName, _T("vscrollbar")) == 0 ) {
		EnableScrollBar(_tcsicmp(pstrValue, _T("true")) == 0, GetHorizontalScrollBar() != NULL);
	}
	else if( _tcsicmp(pstrName, _T("vscrollbarstyle")) == 0 ) {
		m_sVerticalScrollBarStyle = pstrValue;
		EnableScrollBar(uiTrue, GetHorizontalScrollBar() != NULL);
		if( GetVerticalScrollBar() ) {
			CDuiString sStyle = m_pManager->GetStyle(m_sVerticalScrollBarStyle);
			if( !sStyle.IsEmpty() ) {
				GetVerticalScrollBar()->ApplyAttributeList(sStyle);
			}
			else {
				GetVerticalScrollBar()->ApplyAttributeList(pstrValue);
			}
		}
	}
	else if( _tcsicmp(pstrName, _T("hscrollbar")) == 0 ) {
		EnableScrollBar(GetVerticalScrollBar() != NULL, _tcsicmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcsicmp(pstrName, _T("hscrollbarstyle")) == 0 ) {
		m_sHorizontalScrollBarStyle = pstrValue;
		EnableScrollBar(uiTrue, GetHorizontalScrollBar() != NULL);
		if( GetHorizontalScrollBar() ) {
			CDuiString sStyle = m_pManager->GetStyle(m_sHorizontalScrollBarStyle);
			if( !sStyle.IsEmpty() ) {
				GetHorizontalScrollBar()->ApplyAttributeList(sStyle);
			}
			else {
				GetHorizontalScrollBar()->ApplyAttributeList(pstrValue);
			}
		}
	}
	else if( _tcsicmp(pstrName, _T("childpadding")) == 0 ) SetChildPadding(_ttoi(pstrValue));
	else if( _tcscmp(pstrName, _T("childalign")) == 0 ) {
		if( _tcscmp(pstrValue, _T("left")) == 0 ) m_iChildAlign = DT_LEFT;
		else if( _tcscmp(pstrValue, _T("center")) == 0 ) m_iChildAlign = DT_CENTER;
		else if( _tcscmp(pstrValue, _T("right")) == 0 ) m_iChildAlign = DT_RIGHT;
	}
	else if( _tcscmp(pstrName, _T("childvalign")) == 0 ) {
		if( _tcscmp(pstrValue, _T("top")) == 0 ) m_iChildVAlign = DT_TOP;
		else if( _tcscmp(pstrValue, _T("vcenter")) == 0 ) m_iChildVAlign = DT_VCENTER;
		else if( _tcscmp(pstrValue, _T("bottom")) == 0 ) m_iChildVAlign = DT_BOTTOM;
	}
	else if( _tcsicmp(pstrName, _T("scrollstepsize")) == 0 ) SetScrollStepSize(_ttoi(pstrValue));
	else CControlUI::SetAttribute(pstrName, pstrValue);
}

void CContainerUI::SetManager(CPaintManagerUI* pManager, CControlUI* pParent, bool bInit)
{
	for( int it = 0; it < m_items.GetSize(); it++ ) {
		static_cast<CControlUI*>(m_items[it])->SetManager(pManager, this, bInit);
	}

	if( m_pVerticalScrollBar != NULL ) m_pVerticalScrollBar->SetManager(pManager, this, bInit);
	if( m_pHorizontalScrollBar != NULL ) m_pHorizontalScrollBar->SetManager(pManager, this, bInit);
	CControlUI::SetManager(pManager, pParent, bInit);
}

CControlUI* CContainerUI::FindControl(FINDCONTROLPROC Proc, LPVOID pData, UINT uFlags)
{
	if( (uFlags & UIFIND_VISIBLE) != 0 && !IsVisible() ) return NULL;
	if( (uFlags & UIFIND_ENABLED) != 0 && !IsEnabled() ) return NULL;
	if( (uFlags & UIFIND_HITTEST) != 0 && !m_rcItem.PtInRect(*(static_cast<LPPOINT>(pData))) ) return NULL;
	if( (uFlags & UIFIND_UPDATETEST) != 0 && Proc(this, pData) != NULL ) return NULL;

	CControlUI* pResult = NULL;
	if( (uFlags & UIFIND_ME_FIRST) != 0 ) {
		if( (uFlags & UIFIND_HITTEST) == 0 || IsMouseEnabled() ) pResult = Proc(this, pData);
	}
	if( pResult == NULL && m_pVerticalScrollBar != NULL ) {
		if( (uFlags & UIFIND_HITTEST) == 0 || IsMouseEnabled() ) pResult = m_pVerticalScrollBar->FindControl(Proc, pData, uFlags);
	}
	if( pResult == NULL && m_pHorizontalScrollBar != NULL ) {
		if( (uFlags & UIFIND_HITTEST) == 0 || IsMouseEnabled() ) pResult = m_pHorizontalScrollBar->FindControl(Proc, pData, uFlags);
	}
	if( pResult != NULL ) return pResult;

	if( (uFlags & UIFIND_HITTEST) == 0 || IsMouseChildEnabled() ) {
		CDuiRect rc = m_rcItem;
		CDuiRect rcInset = GetInset();
		rc.SetInset(rcInset);
		if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) rc.right -= m_pVerticalScrollBar->GetFixedWidth();
		if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) rc.bottom -= m_pHorizontalScrollBar->GetFixedHeight();
		if( (uFlags & UIFIND_TOP_FIRST) != 0 ) {
			for( int it = m_items.GetSize() - 1; it >= 0; it-- ) {
				pResult = static_cast<CControlUI*>(m_items[it])->FindControl(Proc, pData, uFlags);
				if( pResult != NULL ) {
					if( (uFlags & UIFIND_HITTEST) != 0 && !pResult->IsFloat() && !rc.PtInRect(*(static_cast<LPPOINT>(pData))) )
						continue;
					else 
						return pResult;
				}          
			}
		}
		else {
			for( int it = 0; it < m_items.GetSize(); it++ ) {
				pResult = static_cast<CControlUI*>(m_items[it])->FindControl(Proc, pData, uFlags);
				if( pResult != NULL ) {
					if( (uFlags & UIFIND_HITTEST) != 0 && !pResult->IsFloat() && !rc.PtInRect(*(static_cast<LPPOINT>(pData))) )
						continue;
					else 
						return pResult;
				} 
			}
		}
	}

	pResult = NULL;
	if( pResult == NULL && (uFlags & UIFIND_ME_FIRST) == 0 ) {
		if( (uFlags & UIFIND_HITTEST) == 0 || IsMouseEnabled() ) pResult = Proc(this, pData);
	}
	return pResult;
}

bool CContainerUI::DoPaint(UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl)
{
	CDuiRect rcTemp;
	if( !rcTemp.Intersect(rcPaint, m_rcItem) ) return true;

	UIClip clip;
	clip.GenerateClip(pRender, rcTemp);
	CControlUI::DoPaint(pRender, rcPaint, pStopControl);

	if( m_items.GetSize() > 0 ) {
		CDuiRect rcInset = GetInset();
		CDuiRect rc = m_rcItem;
		rc.SetInset(rcInset);
		if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) rc.right -= m_pVerticalScrollBar->GetFixedWidth();
		if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) rc.bottom -= m_pHorizontalScrollBar->GetFixedHeight();

		if( !rcTemp.Intersect(rcPaint, rc) ) {
			for( int it = 0; it < m_items.GetSize(); it++ ) {
				CControlUI* pControl = static_cast<CControlUI*>(m_items[it]);
				if( pControl == pStopControl ) return false;
				if( !pControl->IsVisible() ) continue;
				if( !rcTemp.Intersect(rcPaint, pControl->GetPos()) ) continue;
				if( pControl ->IsFloat() ) {
					if( !rcTemp.Intersect(m_rcItem, pControl->GetPos()) ) continue;
					if( !pControl->Paint(pRender, rcPaint, pStopControl) ) return false;
				}
			}
		}
		else {
			UIClip childClip;
			childClip.GenerateClip(pRender, rcTemp);
			for( int it = 0; it < m_items.GetSize(); it++ ) {
				CControlUI* pControl = static_cast<CControlUI*>(m_items[it]);
				if( pControl == pStopControl ) return false;
				if( !pControl->IsVisible() ) continue;
				if( !rcTemp.Intersect(rcPaint, pControl->GetPos()) ) continue;
				if( pControl->IsFloat() ) {
					if( !rcTemp.Intersect(m_rcItem, pControl->GetPos()) ) continue;
					childClip.UseOldClipBegin(pRender);
					bool bRet = pControl->Paint(pRender, rcPaint, pStopControl);
					childClip.UseOldClipEnd(pRender);
					if (!bRet) return false;
				}
				else {
					if( !rcTemp.Intersect(rc, pControl->GetPos()) ) continue;
                    if( !pControl->Paint(pRender, rcPaint, pStopControl) ) return false;
				}
			}
		}
	}

	if( m_pVerticalScrollBar != NULL && m_pVerticalScrollBar->IsVisible() ) {
		if( m_pVerticalScrollBar == pStopControl ) return false;
		if( rcTemp.Intersect(rcPaint, m_pVerticalScrollBar->GetPos()) ) {
			if( !m_pVerticalScrollBar->Paint(pRender, rcPaint, pStopControl) ) return false;
		}
	}

	if( m_pHorizontalScrollBar != NULL && m_pHorizontalScrollBar->IsVisible() ) {
		if( m_pHorizontalScrollBar == pStopControl ) return false;
		if( rcTemp.Intersect(rcPaint, m_pHorizontalScrollBar->GetPos()) ) {
			if( !m_pHorizontalScrollBar->Paint(pRender, rcPaint, pStopControl) ) return false;
		}
	}
	return true;
}

void CContainerUI::SetFloatPos(int iIndex)
{
	// 因为CControlUI::SetPos对float的操作影响，这里不能对float组件添加滚动条的影响
	if( iIndex < 0 || iIndex >= m_items.GetSize() ) return;

	CControlUI* pControl = static_cast<CControlUI*>(m_items[iIndex]);

	if( !pControl->IsVisible() ) return;
	if( !pControl->IsFloat() ) return;

	CDuiSize szXY = pControl->GetFixedXY();
	CDuiSize sz(pControl->GetFixedWidth(), pControl->GetFixedHeight());

	int nParentWidth = m_rcItem.GetWidth();
	int nParentHeight = m_rcItem.GetHeight();

	UINT uAlign = pControl->GetFloatAlign();
	TPercentInfo rcPercent = pControl->GetFloatPercent();
	if(uAlign != 0) 
	{
		CDuiRect rcCtrl(0, 0, sz.cx, sz.cy);
		if((uAlign & DT_CENTER) != 0) {
			rcCtrl.Offset((nParentWidth - sz.cx) / 2, 0);
		}
		else if((uAlign & DT_RIGHT) != 0) {
			rcCtrl.Offset(nParentWidth - sz.cx, 0);
		}
		else {
			rcCtrl.Offset(szXY.cx, 0);
		}

		if((uAlign & DT_VCENTER) != 0) {
			rcCtrl.Offset(0, (nParentHeight - sz.cy) / 2);
		}
		else if((uAlign & DT_BOTTOM) != 0) {
			rcCtrl.Offset(0, nParentHeight - sz.cy);
		}
		else {
			rcCtrl.Offset(0, szXY.cy);
		}

		rcCtrl.Offset(m_rcItem.left, m_rcItem.top);
		pControl->SetPos(rcCtrl, false);
	}
	else if(rcPercent.left !=0 || rcPercent.top != 0 || rcPercent.right != 0 || rcPercent.bottom != 0)
	{
		LONG width = m_rcItem.GetWidth();
		LONG height = m_rcItem.GetHeight();
		CDuiRect rcCtrl;
		rcCtrl.SetRect(
			(LONG)(width*rcPercent.left) + szXY.cx+ m_rcItem.left,
			(LONG)(height*rcPercent.top) + szXY.cy+ m_rcItem.top,
			(LONG)(width*rcPercent.right) + szXY.cx + sz.cx+ m_rcItem.left,
			(LONG)(height*rcPercent.bottom) + szXY.cy + sz.cy+ m_rcItem.top);
		pControl->SetPos(rcCtrl, false);
	}
	else 
	{
		CDuiRect rcCtrl;
		rcCtrl.SetRect(szXY.cx + m_rcItem.left, szXY.cy + m_rcItem.top,
			szXY.cx + sz.cx+ m_rcItem.left, szXY.cy + sz.cy+ m_rcItem.top);

		//根据百分比调整位置
		LONG width = m_rcItem.GetWidth();
		LONG height = m_rcItem.GetHeight();
		CDuiPoint ptPosition = pControl->GetFloatPosition();
		if(ptPosition.x != 0 && szXY.cx == 0)
		{
			rcCtrl.left  = width*ptPosition.x/100 + m_rcItem.left;
			rcCtrl.right = rcCtrl.left + sz.cx;
		}
		if(ptPosition.y != 0 && szXY.cy == 0)
		{
			rcCtrl.top  = height*ptPosition.y/100 + m_rcItem.top;
			rcCtrl.bottom = rcCtrl.top + sz.cy;
		}

		//根据百分比调整大小
		CDuiSize szFloat(pControl->GetFixedWidthPercent(), pControl->GetFixedHeightPercent());
		if(szFloat.cx != 0 && sz.cx == 0)
		{
			rcCtrl.right = width*szFloat.cx/100 + rcCtrl.left;
		}
		if(szFloat.cy != 0 && sz.cy == 0)
		{
			rcCtrl.bottom = height*szFloat.cy/100 + rcCtrl.top;
		}
		pControl->SetPos(rcCtrl, false);
	}
}

void CContainerUI::ProcessScrollBar(CDuiRect rc, int cxRequired, int cyRequired)
{
	while (m_pHorizontalScrollBar)
	{
		// Scroll needed
		if (cxRequired > rc.GetWidth() && !m_pHorizontalScrollBar->IsVisible())
		{
			m_pHorizontalScrollBar->SetVisible(true);
			m_pHorizontalScrollBar->SetScrollRange(cxRequired - rc.GetWidth());
			m_pHorizontalScrollBar->SetScrollPos(0);
			SetPos(m_rcItem);
			break;
		}

		// No scrollbar required
		if (!m_pHorizontalScrollBar->IsVisible()) break;

		// Scroll not needed anymore?
		int cxScroll = cxRequired - rc.GetWidth();
		if (cxScroll <= 0)
		{
			m_pHorizontalScrollBar->SetVisible(false);
			m_pHorizontalScrollBar->SetScrollPos(0);
			m_pHorizontalScrollBar->SetScrollRange(0);
			SetPos(m_rcItem);
		}
		else
		{
			CDuiRect rcScrollBarPos(rc.left, rc.bottom, rc.right, rc.bottom + m_pHorizontalScrollBar->GetFixedHeight());
			m_pHorizontalScrollBar->SetPos(rcScrollBarPos);

			if (m_pHorizontalScrollBar->GetScrollRange() != cxScroll) 
			{
				int iScrollPos = m_pHorizontalScrollBar->GetScrollPos();
				m_pHorizontalScrollBar->SetScrollRange(::abs(cxScroll)); // if scrollpos>range then scrollpos=range
				if(iScrollPos > m_pHorizontalScrollBar->GetScrollPos()) 
				{
					SetPos(m_rcItem);
				}
			}
		}
		break;
	}

	while (m_pVerticalScrollBar)
	{
		// Scroll needed
		if (cyRequired > rc.GetHeight() && !m_pVerticalScrollBar->IsVisible()) 
		{
			m_pVerticalScrollBar->SetVisible(true);
			m_pVerticalScrollBar->SetScrollRange(cyRequired - rc.GetHeight());
			m_pVerticalScrollBar->SetScrollPos(0);
			SetPos(m_rcItem);
			break;
		}

		// No scrollbar required
		if (!m_pVerticalScrollBar->IsVisible()) break;

		// Scroll not needed anymore?
		int cyScroll = cyRequired - rc.GetHeight();
		if (cyScroll <= 0) 
		{
			m_pVerticalScrollBar->SetVisible(false);
			m_pVerticalScrollBar->SetScrollPos(0);
			m_pVerticalScrollBar->SetScrollRange(0);
			SetPos(m_rcItem);
			break;
		}

		CDuiRect rcScrollBarPos(rc.right, rc.top, rc.right + m_pVerticalScrollBar->GetFixedWidth(), rc.bottom );
		m_pVerticalScrollBar->SetPos(rcScrollBarPos);

		if (m_pVerticalScrollBar->GetScrollRange() != cyScroll)
		{
			int iScrollPos = m_pVerticalScrollBar->GetScrollPos();
			m_pVerticalScrollBar->SetScrollRange(::abs(cyScroll)); // if scrollpos>range then scrollpos=range
			if(iScrollPos > m_pVerticalScrollBar->GetScrollPos()) 
			{
				SetPos(m_rcItem);
			}
		}
		break;
	}
}

bool CContainerUI::SetSubControlText( LPCTSTR pstrSubControlName,LPCTSTR pstrText )
{
	CControlUI* pSubControl=NULL;
	pSubControl=this->FindSubControl(pstrSubControlName);
	if (pSubControl!=NULL)
	{
		pSubControl->SetText(pstrText);
		return uiTrue;
	}
	else
		return uiFalse;
}

bool CContainerUI::SetSubControlFixedHeight( LPCTSTR pstrSubControlName,int cy )
{
	CControlUI* pSubControl=NULL;
	pSubControl=this->FindSubControl(pstrSubControlName);
	if (pSubControl!=NULL)
	{
		pSubControl->SetFixedHeight(cy);
		return uiTrue;
	}
	else
		return uiFalse;
}

bool CContainerUI::SetSubControlFixedWidth( LPCTSTR pstrSubControlName,int cx )
{
	CControlUI* pSubControl=NULL;
	pSubControl=this->FindSubControl(pstrSubControlName);
	if (pSubControl!=NULL)
	{
		pSubControl->SetFixedWidth(cx);
		return uiTrue;
	}
	else
		return uiFalse;
}

bool CContainerUI::SetSubControlUserData( LPCTSTR pstrSubControlName,LPCTSTR pstrText )
{
	CControlUI* pSubControl=NULL;
	pSubControl=this->FindSubControl(pstrSubControlName);
	if (pSubControl!=NULL)
	{
		pSubControl->SetUserData(pstrText);
		return uiTrue;
	}
	else
		return uiFalse;
}

CDuiString CContainerUI::GetSubControlText( LPCTSTR pstrSubControlName )
{
	CControlUI* pSubControl=NULL;
	pSubControl=this->FindSubControl(pstrSubControlName);
	if (pSubControl==NULL)
		return _T("");
	else
		return pSubControl->GetText();
}

int CContainerUI::GetSubControlFixedHeight( LPCTSTR pstrSubControlName )
{
	CControlUI* pSubControl=NULL;
	pSubControl=this->FindSubControl(pstrSubControlName);
	if (pSubControl==NULL)
		return -1;
	else
		return pSubControl->GetFixedHeight();
}

int CContainerUI::GetSubControlFixedWdith( LPCTSTR pstrSubControlName )
{
	CControlUI* pSubControl=NULL;
	pSubControl=this->FindSubControl(pstrSubControlName);
	if (pSubControl==NULL)
		return -1;
	else
		return pSubControl->GetFixedWidth();
}
 
const CDuiString CContainerUI::GetSubControlUserData( LPCTSTR pstrSubControlName )
{
	CControlUI* pSubControl=NULL;
	pSubControl=this->FindSubControl(pstrSubControlName);
	if (pSubControl==NULL)
		return _T("");
	else
		return pSubControl->GetUserData();
}

CControlUI* CContainerUI::FindSubControl( LPCTSTR pstrSubControlName )
{
	CControlUI* pSubControl=NULL;
	if(m_pManager != NULL) pSubControl = static_cast<CControlUI*>(m_pManager->FindSubControlByName(this,pstrSubControlName));
	return pSubControl;
}

void CContainerUI::SetPosHorizontalLayout(CDuiRect rc1, bool bNeedInvalidate)
{
	if(!m_pCalcControl)
	{
		CControlUI::SetPos(rc1, bNeedInvalidate);
	}
	CDuiRect rc = m_rcItem;

	// Adjust for inset
	rc.Deflate(GetInset());

	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) 
		rc.Deflate(0, 0, m_pVerticalScrollBar->GetFixedWidth(), 0);
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) 
		rc.Deflate(0,0,0,m_pHorizontalScrollBar->GetFixedHeight());

	const int iChildPadding = GetChildPadding();

	if( m_items.GetSize() == 0) 
	{
		if(m_pCalcControl)
		{
			m_bCalcResult = false;
		}
		else
		{
			ProcessScrollBar(rc, 0, 0);
		}
		return;
	}

	// Determine the minimum size
	CDuiSize szAvailable(rc);
	const int kUnboundedEstimate = 8192; // EstimateSize 的上限，足够大让子控件返回自然尺寸
	if( m_pHorizontalScrollBar ) 
	{
		if( m_pHorizontalScrollBar->IsVisible() ) 
			szAvailable.Inflate(m_pHorizontalScrollBar->GetScrollRange(), 0);
		else
			szAvailable.cx = max(szAvailable.cx, kUnboundedEstimate);
	}
	if( m_pVerticalScrollBar ) 
	{
		if( m_pVerticalScrollBar->IsVisible() ) 
			szAvailable.Inflate(0, m_pVerticalScrollBar->GetScrollRange());
		else
			szAvailable.cy = max(szAvailable.cy, kUnboundedEstimate);
	}

	//第一次循环，计算哪些控件需要自动布局，以及剩余可自动布局的尺寸。
	int nAutoSizeCount = 0;	//需要自动布局的数量
	int nUsedSize = 0;		//已使用的尺寸
	int nEstimateCount = 0;	//需要布局的数量，Visible 和 非Float 的
	for (int i=0; i<m_items.GetSize(); i++) //注意这里一定要用m_Items，CListUI有重写GetCount()
	{
		CControlUI *pControl = static_cast<CControlUI*>(m_items.GetAt(i));//注意这里一定要用m_Items，CListUI有重写GetItemAt()
		if(m_pCalcControl)
		{
			if( !pControl->IsVisible() && !IsPaneVisible())
				continue;
		}
		else
		{
			if( !pControl->IsVisible() ) 
				continue;
		}

		if( pControl->IsFloat() ) 
		{
			if(m_pCalcControl)
			{
				if(m_pCalcControl == pControl)
				{
					m_rcCalcChild = pControl->GetPos(); m_bCalcResult = true; return;
				}
			}
			continue;
		}

		CDuiRect rcPadding = pControl->GetPadding();
		CDuiSize szControlAvailable = GetAvailableMaxSize(szAvailable, rcPadding, pControl);
		CDuiSize sz = pControl->EstimateSize(szControlAvailable);
		sz = AdjustMaxMinSize(sz, pControl);
		if(sz.cx == 0 && pControl->GetFixedWidthPercent() > 0)
		{
			sz.cx = szAvailable.cx * pControl->GetFixedWidthPercent() / 100;
		}
		sz = AdjustMaxMinSize(sz, pControl);

		if( sz.cx == 0 ) //控件的宽度为0，需要自动布局
		{ 
			nAutoSizeCount++;		
		}

		nUsedSize += sz.cx + rcPadding.left + rcPadding.right;
		nEstimateCount++;
	}
	nUsedSize += (nEstimateCount - 1) * iChildPadding;

	//////////////////////////////////////////////////////////////////////////
	int xPos = rc.left;
	//计算布局的初始位置
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) 
	{
		xPos -= m_pHorizontalScrollBar->GetScrollPos();
	}
	else 
	{	
		if(nAutoSizeCount == 0 && nUsedSize < rc.GetWidth()) //没有自动布局的控件且内容不溢出时才支持横向对齐。
		{
			UINT iChildAlign = GetChildAlign(); 
			if (iChildAlign == DT_CENTER) 
			{
				xPos += (rc.GetWidth() - nUsedSize) / 2;
			}
			else if (iChildAlign == DT_RIGHT) 
			{
				xPos += (rc.GetWidth() - nUsedSize);
			}
		}
	}

	//第二次循环，设置子控件位置，剩余可自动布局的空间分给需要自动布局的子控件。
	int cxNeededEx = 0;
	int cyNeededEx = 0;
	int nIndex = 0;
	int nAdjustUsedSize = 0;
	for (int i=0; i<m_items.GetSize(); i++)
	{
		CControlUI *pControl = static_cast<CControlUI*>(m_items.GetAt(i));;
		if(m_pCalcControl)
		{
			if( !pControl->IsVisible() && !IsPaneVisible())
				continue;
		}
		else
		{
			if( !pControl->IsVisible() ) 
				continue;
		}
		if( pControl->IsFloat() ) 
		{
			if(m_pCalcControl)
			{
				if(m_pCalcControl == pControl)
				{
					m_rcCalcChild = pControl->GetPos(); m_bCalcResult = true; return;
				}
			}
			else
			{
				SetFloatPos(i);
			}
			continue;
		}

		CDuiRect rcPadding = pControl->GetPadding();
		CDuiSize szControlAvailable = GetAvailableMaxSize(szAvailable, rcPadding, pControl);
		CDuiSize sz = pControl->EstimateSize(szControlAvailable);
		sz = AdjustMaxMinSize(sz, pControl);
		if(sz.cx == 0 && pControl->GetFixedWidthPercent() > 0)
		{
			sz.cx = szAvailable.cx * pControl->GetFixedWidthPercent() / 100;
		}
		if( sz.cx == 0 ) //控件的宽度为0，需要自动布局
		{ 
			sz.cx = (szAvailable.cx - nUsedSize - nAdjustUsedSize) / (nAutoSizeCount - nIndex);
			nIndex++;
			sz = AdjustMaxMinSize(sz, pControl);
			nAdjustUsedSize += sz.cx;	
		}
		else
		{
			sz = AdjustMaxMinSize(sz, pControl);
		}

		if(sz.cy == 0 && pControl->GetFixedHeightPercent() > 0) 
			sz.cy = szAvailable.cy * pControl->GetFixedHeightPercent() / 100;
		// 水平布局中，若无纵向滚动条则子控件高度默认拉满；有纵向滚动条时保留自然高度以允许溢出
		if( sz.cy == 0 && m_pVerticalScrollBar == NULL ) 
			sz.cy = szAvailable.cy - rcPadding.top - rcPadding.bottom;
		// 有纵向滚动条时，子控件高度可以超出容器（依赖后续滚动条机制处理）
		if( m_pVerticalScrollBar == NULL && sz.cy > szControlAvailable.cy ) 
			sz.cy = szControlAvailable.cy;
		sz = AdjustMaxMinSize(sz, pControl);

		UINT iChildVAlign = GetChildVAlign(); 
		CDuiRect rcCtrl;
		CDuiSize szCtrl = sz;
		// 有纵向滚动条时，子控件保持自然高度，纵向对齐方式改为 DT_TOP（避免对齐到容器外）
		if( m_pVerticalScrollBar != NULL ) 
		{
			iChildVAlign = DT_TOP;
			// 未指定高度的子控件在有纵向滚动条时也需要一个合理的默认高度（使用实际可视高度，避免使用测量用的放大值）
			if( szCtrl.cy == 0 ) 
				szCtrl.cy = rc.GetHeight() - rcPadding.top - rcPadding.bottom;
		}
		if (iChildVAlign == DT_VCENTER) 
		{
			int yPos = rc.top + rc.GetHeight()/2;
			if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) 
			{
				yPos += m_pVerticalScrollBar->GetScrollRange() / 2;
				yPos -= m_pVerticalScrollBar->GetScrollPos();
			}
			rcCtrl.SetRect(xPos + rcPadding.left,
				yPos - szCtrl.cy/2,
				xPos + rcPadding.left + sz.cx,
				yPos - szCtrl.cy/2 + szCtrl.cy);

			if(m_pCalcControl) 
			{ 
				if(m_pCalcControl == pControl)
				{
					m_rcCalcChild = rcCtrl; m_bCalcResult = true; return;
				}
			}
			else
				pControl->SetPos(rcCtrl, false);
		}
		else if (iChildVAlign == DT_BOTTOM) 
		{
			int yPos = rc.bottom;
			if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) 
			{
				yPos += m_pVerticalScrollBar->GetScrollRange();
				yPos -= m_pVerticalScrollBar->GetScrollPos();
			}
			rcCtrl.SetRect(xPos + rcPadding.left,
				yPos - rcPadding.bottom - szCtrl.cy,
				xPos + rcPadding.left + sz.cx,
				yPos - rcPadding.bottom);

			if(m_pCalcControl) 
			{ 
				if(m_pCalcControl == pControl)
				{
					m_rcCalcChild = rcCtrl; m_bCalcResult = true; return;
				}
			}
			else
				pControl->SetPos(rcCtrl, false);
		}
		else //DT_TOP
		{
			int yPos = rc.top;
			if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) 
			{
				yPos -= m_pVerticalScrollBar->GetScrollPos();
			}
			rcCtrl.SetRect(xPos + rcPadding.left,
				yPos + rcPadding.top,
				xPos + rcPadding.left + sz.cx,
				yPos + rcPadding.top + szCtrl.cy);

			if(m_pCalcControl) 
			{ 
				if(m_pCalcControl == pControl)
				{
					m_rcCalcChild = rcCtrl; m_bCalcResult = true; return;
				}
			}
			else
				pControl->SetPos(rcCtrl, false);
		}

		xPos += sz.cx + iChildPadding + rcPadding.left + rcPadding.right;
		cxNeededEx += sz.cx + rcPadding.left + rcPadding.right;
		if(cyNeededEx < szCtrl.cy + rcPadding.top + rcPadding.bottom)
			cyNeededEx = szCtrl.cy + rcPadding.top + rcPadding.bottom;
	}
	cxNeededEx += (nEstimateCount - 1) * iChildPadding;

	// Process the scrollbar
	ProcessScrollBar(rc, cxNeededEx, cyNeededEx);
}

void CContainerUI::SetPosVerticalLayout(CDuiRect rc1, bool bNeedInvalidate)
{
	if(!m_pCalcControl)
	{
		CControlUI::SetPos(rc1, bNeedInvalidate);
	}
	CDuiRect rc = m_rcItem;

	// Adjust for inset
	rc.Deflate(GetInset());

	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) 
		rc.Deflate(0, 0, m_pVerticalScrollBar->GetFixedWidth(), 0);
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) 
		rc.Deflate(0, 0, 0, m_pHorizontalScrollBar->GetFixedHeight());

	const int iChildPadding = GetChildPadding();

	if( m_items.GetSize() == 0) 
	{
		if(m_pCalcControl)
		{
			m_bCalcResult = false;
		}
		else
		{
			ProcessScrollBar(rc, 0, 0);
		}
		return;
	}

	// Determine the minimum size
	CDuiSize szAvailable(rc);
	const int kUnboundedEstimate = 8192; // EstimateSize 的上限，足够大让子控件返回自然尺寸
	if( m_pHorizontalScrollBar ) 
	{
		if( m_pHorizontalScrollBar->IsVisible() ) 
			szAvailable.Inflate(m_pHorizontalScrollBar->GetScrollRange(), 0);
		else
			szAvailable.cx = max(szAvailable.cx, kUnboundedEstimate);
	}
	if( m_pVerticalScrollBar ) 
	{
		if( m_pVerticalScrollBar->IsVisible() ) 
			szAvailable.Inflate(0, m_pVerticalScrollBar->GetScrollRange());
		else
			szAvailable.cy = max(szAvailable.cy, kUnboundedEstimate);
	}

	//第一次循环，计算哪些控件需要自动布局，以及剩余可自动布局的尺寸。
	int nAutoSizeCount = 0;	//需要自动布局的数量
	int nUsedSize = 0;		//已使用的尺寸
	int nEstimateCount = 0;	//需要布局的数量，Visible 和 非Float 的
	for (int i=0; i<m_items.GetSize(); i++) //注意这里一定要用m_Items，CListUI有重写GetCount()
	{
		CControlUI *pControl = static_cast<CControlUI*>(m_items.GetAt(i));//注意这里一定要用m_Items，CListUI有重写GetItemAt()
		if(m_pCalcControl)
		{
			if( !pControl->IsVisible() && !IsPaneVisible())
				continue;
		}
		else
		{
			if( !pControl->IsVisible() ) 
				continue;
		}

		if( pControl->IsFloat() ) 
		{
			if(m_pCalcControl)
			{
				if(m_pCalcControl == pControl)
				{
					m_rcCalcChild = pControl->GetPos(); m_bCalcResult = true; return;
				}
			}
			continue;
		}

		CDuiRect rcPadding = pControl->GetPadding();
		CDuiSize szControlAvailable = GetAvailableMaxSize(szAvailable, rcPadding, pControl);
		CDuiSize sz = pControl->EstimateSize(szControlAvailable);
		sz = AdjustMaxMinSize(sz, pControl);
		if(sz.cy == 0 && pControl->GetFixedHeightPercent() > 0)
		{
			sz.cy = szAvailable.cy * pControl->GetFixedHeightPercent() / 100;
		}
		sz = AdjustMaxMinSize(sz, pControl);

		if( sz.cy == 0 ) //控件的高度为0，需要自动布局
		{ 
			nAutoSizeCount++;		
		}

		nUsedSize += sz.cy + rcPadding.top + rcPadding.bottom;
		nEstimateCount++;
	}
	nUsedSize += (nEstimateCount - 1) * iChildPadding;

	//////////////////////////////////////////////////////////////////////////
	int yPos = rc.top;
	//计算布局的初始位置
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) 
	{
		yPos -= m_pVerticalScrollBar->GetScrollPos();
	}
	else 
	{	
		if(nAutoSizeCount == 0 && nUsedSize < rc.GetHeight()) //没有自动布局的控件且内容不溢出时才支持纵向对齐。
		{
			UINT iChildVAlign = GetChildVAlign(); 
			if (iChildVAlign == DT_VCENTER) 
			{
				yPos += (rc.GetHeight() - nUsedSize) / 2;
			}
			else if (iChildVAlign == DT_BOTTOM) 
			{
				yPos += (rc.GetHeight() - nUsedSize);
			}
		}
	}

	//第二次循环，设置子控件位置，剩余可自动布局的空间分给需要自动布局的子控件。
	int cyNeededEx = 0;
	int cxNeededEx = 0;
	int nIndex = 0;
	int nAdjustUsedSize = 0;
	for (int i=0; i<m_items.GetSize(); i++)
	{
		CControlUI *pControl = static_cast<CControlUI*>(m_items.GetAt(i));
		if(m_pCalcControl)
		{
			if( !pControl->IsVisible() && !IsPaneVisible())
				continue;
		}
		else
		{
			if( !pControl->IsVisible() ) 
				continue;
		}
		if( pControl->IsFloat() ) 
		{
			if(m_pCalcControl)
			{
				if(m_pCalcControl == pControl)
				{
					m_rcCalcChild = pControl->GetPos(); m_bCalcResult = true; return;
				}
			}
			else
			{
				SetFloatPos(i);
			}
			continue;
		}

		CDuiRect rcPadding = pControl->GetPadding();
		CDuiSize szControlAvailable = GetAvailableMaxSize(szAvailable, rcPadding, pControl);
		CDuiSize sz = pControl->EstimateSize(szControlAvailable);
		sz = AdjustMaxMinSize(sz, pControl);
		if(sz.cy == 0 && pControl->GetFixedHeightPercent() > 0)
		{
			sz.cy = szAvailable.cy * pControl->GetFixedHeightPercent() / 100;
		}
		if( sz.cy == 0 ) //控件的高度为0，需要自动布局
		{ 
			sz.cy = (szAvailable.cy - nUsedSize - nAdjustUsedSize) / (nAutoSizeCount - nIndex);
			nIndex++;
			sz = AdjustMaxMinSize(sz, pControl);
			nAdjustUsedSize += sz.cy;	
		}
		else
		{
			sz = AdjustMaxMinSize(sz, pControl);
		}

		if(sz.cx == 0 && pControl->GetFixedWidthPercent() > 0) 
			sz.cx = szAvailable.cx * pControl->GetFixedWidthPercent() / 100;
		// 垂直布局中，若无横向滚动条则子控件宽度默认拉满；有横向滚动条时保留自然宽度以允许溢出
		if( sz.cx == 0 && m_pHorizontalScrollBar == NULL ) 
			sz.cx = szAvailable.cx - rcPadding.left - rcPadding.right;
		// 有横向滚动条时，子控件宽度可以超出容器（依赖后续滚动条机制处理）
		if( m_pHorizontalScrollBar == NULL && sz.cx > szControlAvailable.cx ) 
			sz.cx = szControlAvailable.cx;
		sz = AdjustMaxMinSize(sz, pControl);

		UINT iChildAlign = GetChildAlign(); 
		CDuiRect rcCtrl;
		CDuiSize szCtrl = sz;
		// 有横向滚动条时，子控件保持自然宽度，横向对齐方式改为 DT_LEFT（避免对齐到容器外）
		if( m_pHorizontalScrollBar != NULL ) 
		{
			iChildAlign = DT_LEFT;
			// 未指定宽度的子控件在有横向滚动条时也需要一个合理的默认宽度（使用实际可视宽度，避免使用测量用的放大值）
			if( szCtrl.cx == 0 ) 
				szCtrl.cx = rc.GetWidth() - rcPadding.left - rcPadding.right;
		}
		if (iChildAlign == DT_CENTER) 
		{
			int xPos = rc.left + rc.GetWidth()/2;
			if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) 
			{
				xPos += m_pHorizontalScrollBar->GetScrollRange() / 2;
				xPos -= m_pHorizontalScrollBar->GetScrollPos();
			}
			rcCtrl.SetRect(xPos - szCtrl.cx/2,
				yPos + rcPadding.top,
				xPos - szCtrl.cx/2 + szCtrl.cx,
				yPos + rcPadding.top + sz.cy);

			if(m_pCalcControl) 
			{ 
				if(m_pCalcControl == pControl)
				{
					m_rcCalcChild = rcCtrl; m_bCalcResult = true; return;
				}
			}
			else
				pControl->SetPos(rcCtrl, false);
		}
		else if (iChildAlign == DT_RIGHT) 
		{
			int xPos = rc.right;
			if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) 
			{
				xPos += m_pHorizontalScrollBar->GetScrollRange();
				xPos -= m_pHorizontalScrollBar->GetScrollPos();
			}
			rcCtrl.SetRect(xPos - rcPadding.right - szCtrl.cx,
				yPos + rcPadding.top,
				xPos - rcPadding.right,
				yPos + rcPadding.top + sz.cy);

			if(m_pCalcControl) 
			{ 
				if(m_pCalcControl == pControl)
				{
					m_rcCalcChild = rcCtrl; m_bCalcResult = true; return;
				}
			}
			else
				pControl->SetPos(rcCtrl, false);
		}
		else //DT_LEFT
		{
			int xPos = rc.left;
			if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) 
			{
				xPos -= m_pHorizontalScrollBar->GetScrollPos();
			}
			rcCtrl.SetRect(xPos + rcPadding.left,
				yPos + rcPadding.top,
				xPos + rcPadding.left + szCtrl.cx,
				yPos + rcPadding.top + sz.cy);

			if(m_pCalcControl) 
			{ 
				if(m_pCalcControl == pControl)
				{
					m_rcCalcChild = rcCtrl; m_bCalcResult = true; return;
				}
			}
			else
				pControl->SetPos(rcCtrl, false);
		}

		yPos += sz.cy + iChildPadding + rcPadding.top + rcPadding.bottom;
		cyNeededEx += sz.cy + rcPadding.top + rcPadding.bottom;
		if(cxNeededEx < szCtrl.cx + rcPadding.left + rcPadding.right)
			cxNeededEx = szCtrl.cx + rcPadding.left + rcPadding.right;
	}
	cyNeededEx += (nEstimateCount - 1) * iChildPadding;

	// Process the scrollbar
	ProcessScrollBar(rc, cxNeededEx, cyNeededEx);
}

//按控件的预设尺寸/最大尺寸收敛可用空间（调用方已扣除 padding）
inline CDuiSize CContainerUI::GetAvailableMaxSize(CDuiSize szAvailable, const CDuiRect& rcPadding, CControlUI* pControl)
{
	szAvailable.Deflate(0, rcPadding.top + rcPadding.bottom);

	int iControlMaxWidth = pControl->GetFixedWidth();
	int iControlMaxHeight = pControl->GetFixedHeight();
	if (iControlMaxWidth <= 0) iControlMaxWidth = pControl->GetMaxWidth();
	if (iControlMaxHeight <= 0) iControlMaxHeight = pControl->GetMaxHeight();
	if (szAvailable.cx > iControlMaxWidth) szAvailable.cx = iControlMaxWidth;
	if (szAvailable.cy > iControlMaxHeight) szAvailable.cy = iControlMaxHeight;
	return szAvailable;
}

//把尺寸收敛到控件的 Min/Max 范围内
inline CDuiSize CContainerUI::AdjustMaxMinSize(CDuiSize sz, CControlUI* pControl)
{
	if (sz.cx < pControl->GetMinWidth()) sz.cx = pControl->GetMinWidth();
	if (sz.cx > pControl->GetMaxWidth()) sz.cx = pControl->GetMaxWidth();
	if (sz.cy < pControl->GetMinHeight()) sz.cy = pControl->GetMinHeight();
	if (sz.cy > pControl->GetMaxHeight()) sz.cy = pControl->GetMaxHeight();
	return sz;
}

} // namespace DuiLib


