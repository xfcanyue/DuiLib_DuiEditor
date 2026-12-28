#include "StdAfx.h"

#include "UIMenu.h"
#include <algorithm>

namespace DuiLib {

//modify by liqs99
//1, lstrcpy 改为 _tcscpy
/////////////////////////////////////////////////////////////////////////////////////
//
IMPLEMENT_DUICONTROL(CMenuUI)

CMenuUI::CMenuUI():
m_pWindow(NULL), m_nIconWidth(26), m_dwIconBkColor(0xFFE8EDEE)
{
	m_ListInfo.dwDisabledBkColor = 0x00000000;

	if (GetHeader() != NULL)
		GetHeader()->SetVisible(false);
}

CMenuUI::~CMenuUI()
{

}

LPCTSTR CMenuUI::GetClass() const
{
	return _T("Menu");
}

LPVOID CMenuUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, _T("Menu")) == 0 ) return static_cast<CMenuUI*>(this);
	return CListUI::GetInterface(pstrName);
}

UINT CMenuUI::GetListType()
{
	return LT_MENU;
}

void CMenuUI::DoEvent(TEventUI& event)
{
	return CListUI::DoEvent(event);
}

bool CMenuUI::Add(CControlUI* pControl)
{
	CMenuElementUI* pMenuItem = static_cast<CMenuElementUI*>(pControl->GetInterface(_T("MenuElement")));
	if (pMenuItem == NULL)
		return false;

	for (int i = 0; i < pMenuItem->GetCount(); ++i)
	{
		if (pMenuItem->GetItemAt(i)->GetInterface(_T("MenuElement")) != NULL)
		{
			(static_cast<CMenuElementUI*>(pMenuItem->GetItemAt(i)->GetInterface(_T("MenuElement"))))->SetInternVisible(false);
		}
	}
	return CListUI::Add(pControl);
}

bool CMenuUI::AddAt(CControlUI* pControl, int iIndex)
{
	CMenuElementUI* pMenuItem = static_cast<CMenuElementUI*>(pControl->GetInterface(_T("MenuElement")));
	if (pMenuItem == NULL)
		return false;

	for (int i = 0; i < pMenuItem->GetCount(); ++i)
	{
		if (pMenuItem->GetItemAt(i)->GetInterface(_T("MenuElement")) != NULL)
		{
			(static_cast<CMenuElementUI*>(pMenuItem->GetItemAt(i)->GetInterface(_T("MenuElement"))))->SetInternVisible(false);
		}
	}
	return CListUI::AddAt(pControl, iIndex);
}

int CMenuUI::GetItemIndex(CControlUI* pControl) const
{
	CMenuElementUI* pMenuItem = static_cast<CMenuElementUI*>(pControl->GetInterface(_T("MenuElement")));
	if (pMenuItem == NULL)
		return -1;

	return CListUI::GetItemIndex(pControl);
}

bool CMenuUI::SetItemIndex(CControlUI* pControl, int iIndex)
{
	CMenuElementUI* pMenuItem = static_cast<CMenuElementUI*>(pControl->GetInterface(_T("MenuElement")));
	if (pMenuItem == NULL)
		return false;

	return CListUI::SetItemIndex(pControl, iIndex);
}

bool CMenuUI::Remove(CControlUI* pControl, bool bDoNotDestroy )
{
	CMenuElementUI* pMenuItem = static_cast<CMenuElementUI*>(pControl->GetInterface(_T("MenuElement")));
	if (pMenuItem == NULL)
		return false;

	return CListUI::Remove(pControl, bDoNotDestroy);
}

CDuiSize CMenuUI::EstimateSize(CDuiSize szAvailable)
{
	int cxFixed = 0;
	int cyFixed = 0;
	for( int it = 0; it < GetCount(); it++ ) 
	{
		CControlUI* pControl = static_cast<CControlUI*>(GetItemAt(it));
		if( !pControl->IsVisible() ) continue;
		CDuiSize sz = pControl->EstimateSize(szAvailable);
		cyFixed += sz.cy;
		if( cxFixed < sz.cx )
			cxFixed = sz.cx;
	}

// 		for (int it = 0; it < GetCount(); it++) 
// 		{
// 			CControlUI* pControl = static_cast<CControlUI*>(GetItemAt(it));
// 			if (!pControl->IsVisible()) continue;
// 
// 			pControl->SetFixedWidth(PixelToLogical(cxFixed));
// 		}

	return CDuiSize(cxFixed, cyFixed);
}

void CMenuUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("expandicon")) == 0){
		SetExpandIcon(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("checkicon")) == 0){
		SetCheckIcon(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("iconwidth")) == 0){
		SetIconWidth(_ttoi(pstrValue));
	}
	else if( _tcsicmp(pstrName, _T("iconbkcolor")) == 0) SetIconBkColor(pstrValue);
	else
		CListUI::SetAttribute(pstrName, pstrValue);
}

void CMenuUI::SetExpandIcon(LPCTSTR strIcon) 
{ 
	SetImageAttr(m_pExpandIcon, strIcon);
}
CDuiString CMenuUI::GetExpandIcon() 
{ 
	return GetImageString(m_pExpandIcon);
}
void CMenuUI::SetCheckIcon(LPCTSTR strIcon) 
{ 
	SetImageAttr(m_pCheckIcon, strIcon);
}
CDuiString CMenuUI::GetCheckIcon() 
{ 
	return GetImageString(m_pCheckIcon);
}
void CMenuUI::SetIconWidth(int nWidth)
{
	m_nIconWidth = nWidth;
}
int CMenuUI::GetIconWidth()
{
	return LogicalToPixel(m_nIconWidth);
}
void CMenuUI::SetIconBkColor(CDuiColor dwColor)
{
	m_dwIconBkColor = dwColor;
}
CDuiColor CMenuUI::GetIconBkColor()
{
	return m_dwIconBkColor;
}

/////////////////////////////////////////////////////////////////////////////////////
//
IMPLEMENT_DUICONTROL(CMenuElementUI)

CMenuElementUI::CMenuElementUI():
m_pWindow(NULL),
	m_bDrawLine(false),
	m_dwLineColor(DEFAULT_LINE_COLOR),
	m_bCheckItem(false), m_bCheck(false),
	m_bShowExplandIcon(false)
{
	m_cxyFixed.SetSize(ITEM_DEFAULT_WIDTH, ITEM_DEFAULT_HEIGHT);
	m_szIconSize.SetSize(ITEM_DEFAULT_ICON_SIZE, ITEM_DEFAULT_ICON_SIZE);

	m_rcLinePadding.left = DEFAULT_LINE_LEFT_INSET;
	m_rcLinePadding.right = DEFAULT_LINE_RIGHT_INSET;
}

CMenuElementUI::~CMenuElementUI()
{}

LPCTSTR CMenuElementUI::GetClass() const
{
	return _T("MenuElement");
}

LPVOID CMenuElementUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, _T("MenuElement")) == 0 ) return static_cast<CMenuElementUI*>(this);    
	return CListContainerElementUI::GetInterface(pstrName);
}

bool CMenuElementUI::DoPaint(UIRender* pRender, const CDuiRect& rcPaint, CControlUI* pStopControl)
{
	CDuiSize cxyFixed(GetFixedWidth(), GetFixedHeight()); 
	CDuiRect rcLinePadding = GetLinePadding();

	CDuiRect rcClip;
	if (!rcClip.Intersect(rcPaint, m_rcItem)) return true;

	if (m_bDrawLine)
	{
		CDuiRect rcLine(m_rcItem.left + rcLinePadding.left, m_rcItem.top + cxyFixed.cy / 2, m_rcItem.right - rcLinePadding.right, m_rcItem.top + cxyFixed.cy / 2);
		pRender->DrawLine(rcLine, 1, m_dwLineColor);
	}
	else
	{
		UIClip clip;
		clip.GenerateClip(pRender, rcClip);
		CMenuElementUI::DrawItemBk(pRender, m_rcItem);
		DrawItemText(pRender, m_rcItem);
		DrawItemBorder(pRender, rcClip);
		DrawItemIcon(pRender, m_rcItem);
		DrawItemExpland(pRender, m_rcItem);

		if (m_items.GetSize() > 0) {
			CDuiRect rc = m_rcItem;
			CDuiRect rcInset = GetInset();
			rc.SetInset(rcInset);
			if (m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible()) rc.right -= m_pVerticalScrollBar->GetFixedWidth();
			if (m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible()) rc.bottom -= m_pHorizontalScrollBar->GetFixedHeight();

			// 子项区域裁剪，只求一次，供后续循环条件使用
			CDuiRect rcChildren;
			if (!rcChildren.Intersect(rcPaint, rc)) {
				for (int it = 0; it < m_items.GetSize(); it++) {
					CControlUI* pControl = static_cast<CControlUI*>(m_items[it]);
					if (pControl == pStopControl) return false;
					if (!pControl->IsVisible()) continue;
					if (pControl->GetInterface(_T("MenuElement")) != NULL) continue;

					// 每项独立求交，不污染 rcChildren
					CDuiRect rcInter;
					if (!rcInter.Intersect(rcPaint, pControl->GetPos())) continue;

					if (pControl->IsFloat()) {
						CDuiRect rcFloat;
						if (!rcFloat.Intersect(m_rcItem, pControl->GetPos())) continue;
						if (!pControl->Paint(pRender, rcPaint, pStopControl)) return false;
					}
				}
			}
			else {
				UIClip childClip;
				childClip.GenerateClip(pRender, rcChildren);
				for (int it = 0; it < m_items.GetSize(); it++) {
					CControlUI* pControl = static_cast<CControlUI*>(m_items[it]);
					if (pControl == pStopControl) return false;
					if (!pControl->IsVisible()) continue;
					if (pControl->GetInterface(_T("MenuElement")) != NULL) continue;

					CDuiRect rcInter;
					if (!rcInter.Intersect(rcPaint, pControl->GetPos())) continue;

					if (pControl->IsFloat()) {
						CDuiRect rcFloat;
						if (!rcFloat.Intersect(m_rcItem, pControl->GetPos())) continue;
						childClip.UseOldClipBegin(pRender);
						if (!pControl->Paint(pRender, rcPaint, pStopControl)) return false;
						childClip.UseOldClipEnd(pRender);
					}
					else {
						CDuiRect rcNormal;
						if (!rcNormal.Intersect(rc, pControl->GetPos())) continue;
						if (!pControl->Paint(pRender, rcPaint, pStopControl)) return false;
					}
				}
			}
		}
	}

	if (m_pVerticalScrollBar != NULL) {
		if (m_pVerticalScrollBar == pStopControl) return false;
		if (m_pVerticalScrollBar->IsVisible()) {
			CDuiRect rcScroll;
			if (rcScroll.Intersect(rcPaint, m_pVerticalScrollBar->GetPos())) {
				if (!m_pVerticalScrollBar->Paint(pRender, rcPaint, pStopControl)) return false;
			}
		}
	}

	if (m_pHorizontalScrollBar != NULL) {
		if (m_pHorizontalScrollBar == pStopControl) return false;
		if (m_pHorizontalScrollBar->IsVisible()) {
			CDuiRect rcScroll;
			if (rcScroll.Intersect(rcPaint, m_pHorizontalScrollBar->GetPos())) {
				if (!m_pHorizontalScrollBar->Paint(pRender, rcPaint, pStopControl)) return false;
			}
		}
	}
	return true;
}

void CMenuElementUI::DrawItemIcon(UIRender *pRender, const CDuiRect& rcItem)
{
	CStdRefPtr<UIImageAttr> pIcon = m_pIcon;
	if(GetCheckItem())	//如果是复选框
	{
		if(GetChecked())
		{
			//如果当前没有设置图标, 使用默认的
			if(m_pIcon == NULL && GetMenuUI()) 
			{
				pIcon = GetMenuUI()->GetCheckIconAttr();
			}
		}
		else
		{
			pIcon = m_pUnCheckIcon;
		}
	}

	if(pIcon == NULL) return;

	CDuiSize cxyFixed(GetFixedWidth(), GetFixedHeight());

	CDuiSize szIconSize = LogicalToPixel(m_szIconSize);
	int nWidth = 0;
	if (GetMenuUI()) nWidth = GetMenuUI()->GetIconWidth();
	int padding = (nWidth - szIconSize.cx) / 2;
	CDuiRect rcDest(
		padding,
		(cxyFixed.cy - szIconSize.cy) / 2,
		padding + szIconSize.cx,
		(cxyFixed.cy - szIconSize.cy) / 2 + szIconSize.cy
	);

	pIcon->SetDest(rcDest);
	DrawImage(pRender, pIcon);
}

void CMenuElementUI::DrawItemExpland(UIRender *pRender, const CDuiRect& rcItem)
{
	if (m_bShowExplandIcon && IsEnabled())
	{
		CDuiString strExplandIcon = GetManager()->GetDefaultAttributeList(_T("ExplandIcon"));
		CStdRefPtr<UIImageAttr> pIcon;
		if (strExplandIcon.IsEmpty()) 
		{
			if(GetMenuUI())
				pIcon = GetMenuUI()->GetExpandIconAttr();
		}
		else
		{
			pIcon = MakeRefPtr<UIImageAttr>(new UIImageAttr());
			pIcon->SetAttrString(strExplandIcon, GetManager());
		}
		if (pIcon == NULL) 
			return;

		CDuiSize cxyFixed(GetFixedWidth(), GetFixedHeight());
		int padding = LogicalToPixel(ITEM_DEFAULT_EXPLAND_ICON_WIDTH) / 3;
		int nIcon = LogicalToPixel(ITEM_DEFAULT_EXPLAND_ICON_SIZE);
		CDuiRect rcDest(
			cxyFixed.cx - nIcon - padding,
			(cxyFixed.cy - nIcon) / 2,
			cxyFixed.cx - padding,
			(cxyFixed.cy - nIcon) / 2 + nIcon
		);
		pIcon->SetDest(rcDest);
		DrawImage(pRender, pIcon);
	}
}

void CMenuElementUI::DrawItemText(UIRender *pRender, const CDuiRect& rcItem)
{
	CDuiString sText = GetText();
	if( sText.IsEmpty() ) return;

	if( m_pOwner == NULL ) return;
	TListInfoUI* pInfo = m_pOwner->GetListInfo();
	CDuiColor iTextColor = pInfo->dwTextColor;
	if( IsHotState() ) {
		iTextColor = pInfo->dwHotTextColor;
	}
	if( IsSelected() ) {
		iTextColor = pInfo->dwSelectedTextColor;
	}
	if( !IsEnabled() ) {
		iTextColor = pInfo->dwDisabledTextColor;
	}

	CDuiRect rcText = rcItem;
	CDuiRect rcTextPadding = LogicalToPixelThickness(pInfo->rcTextPadding);
	
	RefUIFont pFont;
	if(pInfo->pFont) pFont = pInfo->pFont->GetFont(GetManager());
	pRender->DrawText(rcText, rcTextPadding, sText, iTextColor, \
		pFont, DT_SINGLELINE | pInfo->uTextStyle);
}

void CMenuElementUI::DrawItemBorder(UIRender *pRender, const CDuiRect& rcItem)
{
	CDuiColor dwColor = 0;

	if(dwColor.IsTransparent() && !IsEnabled() && !GetDisableBorderColor().IsTransparent())
		dwColor = GetDisableBorderColor();

	if(dwColor.IsTransparent() && IsFocused() && !GetFocusBorderColor().IsTransparent())
		dwColor = GetFocusBorderColor();

	if(dwColor.IsTransparent() && IsHotState() && !GetHotBorderColor().IsTransparent())
		dwColor = GetHotBorderColor();

	if(dwColor.IsTransparent()) 
		dwColor = GetBorderColor();

	if(dwColor.IsTransparent()) 
		return;

	pRender->DrawBorder(rcItem, GetBorderSize(), GetBorderRound(), 
		GetBorderRectSize(), GetAdjustColor(dwColor), GetBorderStyle());
}

CDuiSize CMenuElementUI::EstimateSize(CDuiSize szAvailable)
{
	CDuiSize cxyFixed(GetFixedWidth(), GetFixedHeight());
	CDuiSize cXY;
	for( int it = 0; it < GetCount(); it++ ) 
	{
		CControlUI* pControl = static_cast<CControlUI*>(GetItemAt(it));
		if( !pControl->IsVisible() ) continue;
		CDuiSize sz = pControl->EstimateSize(szAvailable);
		cXY.Inflate(0, sz.cy);
		if( cXY.cx < sz.cx )
			cXY.cx = sz.cx;
	}

	if(m_pOwner == NULL) //不判断下面就崩了，暂时先这样啊
	{
		return cxyFixed;
	}

	if(cXY.cy == 0) {
		TListInfoUI* pInfo = m_pOwner->GetListInfo();

		CDuiColor iTextColor = pInfo->dwTextColor;
		if( IsHotState() ) {
			iTextColor = pInfo->dwHotTextColor;
		}
		if( IsSelected() ) {
			iTextColor = pInfo->dwSelectedTextColor;
		}
		if( !IsEnabled() ) {
			iTextColor = pInfo->dwDisabledTextColor;
		}
		CDuiString sText = GetText();

		CDuiRect rcText(0, 0, MAX(szAvailable.cx, cxyFixed.cx), 9999 );
		CDuiRect rcTextPadding = LogicalToPixelThickness(pInfo->rcTextPadding);
		rcText.SetPadding(CDuiRect(rcTextPadding.left, 0, rcTextPadding.right, 0));
		
		RefUIFont pFont;
		if(pInfo->pFont) pFont = pInfo->pFont->GetFont(GetManager());
		GetManager()->Render()->DrawText(rcText, rcTextPadding, sText, iTextColor, pFont, DT_CALCRECT | pInfo->uTextStyle);
		
		cXY.SetSize(rcText.GetWidth() + rcTextPadding.left + rcTextPadding.right,
			rcText.GetHeight() + rcTextPadding.top + rcTextPadding.bottom);
	}

	if( cxyFixed.cy != 0 ) cXY.cy = cxyFixed.cy;
	if ( cXY.cx < cxyFixed.cx )
		cXY.cx =  cxyFixed.cx;

	//m_cxyFixed.cx = PixelToLogical(cXY.cx);
	//m_cxyFixed.cy = PixelToLogical(cXY.cy);
	return cXY;
}

void CMenuElementUI::DoEvent(TEventUI& event)
{
	if( event.Type == UIEVENT_MOUSEENTER )
	{
		CListContainerElementUI::DoEvent(event);
		if( m_pWindow ) return;
		SetHotState(true);
		bool hasSubMenu = false;
		for( int i = 0; i < GetCount(); ++i )
		{
			if( GetItemAt(i)->GetInterface(_T("MenuElement")) != NULL )
			{
				(static_cast<CMenuElementUI*>(GetItemAt(i)->GetInterface(_T("MenuElement"))))->SetVisible(true);
				(static_cast<CMenuElementUI*>(GetItemAt(i)->GetInterface(_T("MenuElement"))))->SetInternVisible(true);

				hasSubMenu = true;
			}
		}
		if( hasSubMenu && IsEnabled())
		{
			m_pOwner->SelectItem(GetIndex(), true);
			CreateMenuWnd();
		}
		else
		{
			CMenuManager::Instance().CloseChildren(m_pManager->GetPaintWindow());
			m_pOwner->SelectItem(GetIndex(), true);
		}
		return;
	}


	if (event.Type == UIEVENT_MOUSELEAVE) {
		SetHotState(false);
		bool hasSubMenu = false;
		for (int i = 0; i < GetCount(); ++i)
		{
			if (GetItemAt(i)->GetInterface(_T("MenuElement")) != NULL)
			{
				
				hasSubMenu = true;
			}
		}

		if (!hasSubMenu) {
			m_pOwner->SelectItem(-1, true);
		}
	}

	if( event.Type == UIEVENT_BUTTONUP )
	{
		if( IsEnabled() ){
			CListContainerElementUI::DoEvent(event);

			if( m_pWindow ) return;

			bool hasSubMenu = false;
			for( int i = 0; i < GetCount(); ++i ) {
				if( GetItemAt(i)->GetInterface(_T("MenuElement")) != NULL ) {
					(static_cast<CMenuElementUI*>(GetItemAt(i)->GetInterface(_T("MenuElement"))))->SetVisible(true);
					(static_cast<CMenuElementUI*>(GetItemAt(i)->GetInterface(_T("MenuElement"))))->SetInternVisible(true);

					hasSubMenu = true;
				}
			}
			if( hasSubMenu )
			{
				CreateMenuWnd();
			}
			else
			{
				SetChecked(!GetChecked());
			
				CMenuUI* menuUI = dynamic_cast<CMenuUI*>(GetManager()->GetRoot());
				bool isClosing = (menuUI != NULL && menuUI->m_pWindow != NULL) ?
					menuUI->m_pWindow->isClosing : false;
				if (!isClosing) 
				{
					OnCommandUI();
				}

				CMenuManager::Instance().CloseAll();
			}
		}

		return;
	}

	if ( event.Type == UIEVENT_KEYDOWN && event.chKey == VK_RIGHT )
	{
		if( m_pWindow ) return;
		bool hasSubMenu = false;
		for( int i = 0; i < GetCount(); ++i )
		{
			if( GetItemAt(i)->GetInterface(_T("MenuElement")) != NULL )
			{
				(static_cast<CMenuElementUI*>(GetItemAt(i)->GetInterface(_T("MenuElement"))))->SetVisible(true);
				(static_cast<CMenuElementUI*>(GetItemAt(i)->GetInterface(_T("MenuElement"))))->SetInternVisible(true);
				hasSubMenu = true;
			}
		}
		if( hasSubMenu )
		{
			m_pOwner->SelectItem(GetIndex(), true);
			CreateMenuWnd();
		}
		else
		{
			CMenuManager::Instance().CloseChildren(m_pManager->GetPaintWindow());
			m_pOwner->SelectItem(GetIndex(), true);
		}

		return;
	}

	CListContainerElementUI::DoEvent(event);
}

CMenuWnd* CMenuElementUI::GetMenuWnd()
{
	return m_pWindow;
}

CMenuUI* CMenuElementUI::GetMenuUI()
{
	//return dynamic_cast<CMenuUI*>(GetManager()->GetRoot());
	return dynamic_cast<CMenuUI*>(GetOwner());
}

void CMenuElementUI::CreateMenuWnd()
{
	if( m_pWindow ) return;

	CMenuManager::Instance().CloseChildren(m_pManager->GetPaintWindow());

	m_pWindow = CMenuWnd::CreateMenu(this, _T(""), CDuiPoint(), NULL);
}

void CMenuElementUI::SetLineType()
{
	m_bDrawLine = true;
	if (m_cxyFixed.cy == 0 || m_cxyFixed.cy == ITEM_DEFAULT_HEIGHT)
		SetFixedHeight(DEFAULT_LINE_HEIGHT);

	SetMouseChildEnabled(false);
	SetMouseEnabled(false);
	SetEnabled(false);
}

void CMenuElementUI::SetLineColor(CDuiColor color)
{
	m_dwLineColor = color;
}

CDuiColor CMenuElementUI::GetLineColor() const
{
	return m_dwLineColor;
}
void CMenuElementUI::SetLinePadding(CDuiRect rcInset)
{
	m_rcLinePadding = rcInset;
}

CDuiRect CMenuElementUI::GetLinePadding() const
{
	return LogicalToPixelThickness(m_rcLinePadding);
}

void CMenuElementUI::SetIcon(LPCTSTR strIcon)
{
	SetImageAttr(m_pIcon, strIcon);
}

void CMenuElementUI::SetUnCheckIcon(LPCTSTR strIcon)
{
	SetImageAttr(m_pUnCheckIcon, strIcon);
}

void CMenuElementUI::SetIconSize(LONG cx, LONG cy)
{
	m_szIconSize.SetSize(cx, cy);
}

void CMenuElementUI::SetChecked(bool bCheck/* = true*/)
{
	m_bCheck = bCheck;
}

bool CMenuElementUI::GetChecked()
{
	return m_bCheck;
}

void CMenuElementUI::SetCheckItem(bool bCheckItem/* = false*/)
{
	m_bCheckItem = bCheckItem;
}

bool CMenuElementUI::GetCheckItem() const
{
	return m_bCheckItem;
}

void CMenuElementUI::SetShowExplandIcon(bool bShow)
{
	m_bShowExplandIcon = bShow;
}

void CMenuElementUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("icon")) == 0){
		SetIcon(pstrValue);
	}
	else if (_tcsicmp(pstrName, _T("uncheckicon")) == 0) {
		SetUnCheckIcon(pstrValue);
	}
	else if (_tcsicmp(pstrName, _T("iconsize")) == 0) {
		CDuiSize sz(pstrValue);
		SetIconSize(sz.cx, sz.cy);
	}
	else if (_tcsicmp(pstrName, _T("checkitem")) == 0) {
		SetCheckItem(_tcsicmp(pstrValue, _T("true")) == 0 ? true : false);
	}
	else if (_tcsicmp(pstrName, _T("linetype")) == 0) 
	{
		if (_tcsicmp(pstrValue, _T("true")) == 0)
			SetLineType();
	}
	else if (_tcsicmp(pstrName, _T("expland")) == 0) {
		SetShowExplandIcon(_tcsicmp(pstrValue, _T("true")) == 0 ? true : false);
	}
	else if (_tcsicmp(pstrName, _T("linecolor")) == 0) SetLineColor(pstrValue);
	else if (_tcsicmp(pstrName, _T("linepadding")) == 0) SetLinePadding(pstrValue);
	else if	( _tcsicmp(pstrName, _T("height")) == 0){
		SetFixedHeight(_ttoi(pstrValue));
	}
	else
		CListContainerElementUI::SetAttribute(pstrName, pstrValue);
}

void CMenuElementUI::OnCommandUI()
{
	// 菜单项被点击：通知父窗口执行命令
	if (GetManager() == NULL || !GetManager()->IsWindow())
		return;

	CPaintManagerUI* pMainPM = CMenuManager::Instance().GetMainManager();
	if (pMainPM == NULL)
		return;

	MenuCmd* pMenuCmd = new MenuCmd();
	pMenuCmd->szName = GetName();
	pMenuCmd->szUserData = GetUserData();
	pMenuCmd->szText = GetText();
	pMenuCmd->tag = GetTag();
	pMenuCmd->bChecked = GetChecked();

	if (!pMainPM->PostMessage(UIMSG_MENUCLICK, (WPARAM)pMenuCmd, (LPARAM)this))
	{
		delete pMenuCmd;
		pMenuCmd = NULL;
	}
}

void CMenuElementUI::OnUpdateCommandUI()
{
	//发消息给父窗口，返回check状态
	if (!GetManager()->IsWindow())
		return;

	CPaintManagerUI* pMainPM = CMenuManager::Instance().GetMainManager();
	if (pMainPM == NULL)
		return;

	//if(!GetCheckItem())
	//	return;

	CMenuCmdUI cmdUI(this);
	LRESULT lRet = pMainPM->SendMessage(UIMSG_MENU_UPDATE_COMMAND_UI, (WPARAM)&cmdUI, (LPARAM)this);
}
//////////////////////////////////////////////////////////////////////////
CMenuCmdUI::CMenuCmdUI(CMenuElementUI *p) : pMenuElement(p)//m_bEnable(true), m_bCheck(false)
{
}

void CMenuCmdUI::Enable(uiBool bEnable)
{
	//m_bEnable = bOn;
	pMenuElement->SetEnabled(bEnable == uiTrue);
}

uiBool CMenuCmdUI::IsEnable()
{
	return pMenuElement->IsEnabled();
}

void CMenuCmdUI::SetCheck(uiBool bCheck)
{
	//m_bCheck = bCheck;
	pMenuElement->SetChecked(bCheck == uiTrue);
	
}

uiBool CMenuCmdUI::IsCheck()
{
	//return m_bCheck;
	return pMenuElement->GetChecked();
}

void CMenuCmdUI::SetText(LPCTSTR lpszText)
{
	//m_sText = lpszText;
	return pMenuElement->SetText(lpszText);
}

CDuiString CMenuCmdUI::GetText()
{
	//return m_sText;
	return pMenuElement->GetText();
}

CDuiString CMenuCmdUI::GetName()
{
	//return m_sName;
	return pMenuElement->GetName();
}

CMenuElementUI *CMenuCmdUI::GetMenuElementUI() const
{
	return pMenuElement;
}

CMenuManager::CMenuManager()
	: m_pMainManager(NULL)
{
}

CMenuManager::~CMenuManager()
{
}

CMenuManager& CMenuManager::Instance()
{
	static CMenuManager s_instance;
	return s_instance;
}

void CMenuManager::SetMainManager(CPaintManagerUI* pManager)
{
	if (pManager != NULL)
		m_pMainManager = pManager;
}

CPaintManagerUI* CMenuManager::GetMainManager() const
{
	return m_pMainManager;
}

void CMenuManager::Register(CMenuWnd* pWnd)
{
	if (pWnd == NULL)
		return;

	std::vector<CMenuWnd*>::iterator it = std::find(m_windows.begin(), m_windows.end(), pWnd);
	if (it == m_windows.end())
		m_windows.push_back(pWnd);
}

void CMenuManager::Unregister(CMenuWnd* pWnd)
{
	if (pWnd == NULL)
		return;

	std::vector<CMenuWnd*>::iterator it = std::find(m_windows.begin(), m_windows.end(), pWnd);
	if (it != m_windows.end())
		m_windows.erase(it);
}

void CMenuManager::CloseAll()
{
	std::vector<CMenuWnd*> snapshot = m_windows;
	for (int i = (int)snapshot.size() - 1; i >= 0; --i)
	{
		if (snapshot[i] != NULL)
			snapshot[i]->Close();
	}
}

void CMenuManager::CloseChildren(UIWND hParent)
{
	std::vector<CMenuWnd*> snapshot;

	for (size_t i = 0; i < m_windows.size(); ++i)
	{
		CMenuWnd* pWnd = m_windows[i];
		if (pWnd == NULL) continue;

		UIWND h = DuiLibWindowWnd::GetParentWindow(pWnd->GetHWND());
		while (h != NULL)
		{
			if (h == hParent)
			{
				snapshot.push_back(pWnd);
				break;
			}
			h = DuiLibWindowWnd::GetParentWindow(h);
		}
	}

	for (size_t i = 0; i < snapshot.size(); ++i)
	{
		if (snapshot[i] != NULL)
			snapshot[i]->Close();
	}
}

bool CMenuManager::IsMenuWindow(UIWND hWnd) const
{
	for (size_t i = 0; i < m_windows.size(); ++i)
	{
		if (m_windows[i] != NULL && m_windows[i]->GetHWND() == hWnd)
			return true;
	}
	return false;
}

const std::vector<CMenuWnd*>& CMenuManager::GetWindows() const
{
	return m_windows;
}
} // namespace DuiLib



