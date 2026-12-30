#include "StdAfx.h"

#include "UIComboWndWin32.h"
#include "UIComboWndSdl.h"

#include "UIEditWndWin32.h"
#include "UIEditWndSdl.h"
namespace DuiLib {

/////////////////////////////////////////////////////////////////////////////////////
//
//
IMPLEMENT_DUICONTROL(CComboUI)

CComboUI::CComboUI()
	: m_pWindow(NULL)
	, m_iCurSel(-1)
{
	m_uTextStyle = DT_VCENTER | DT_SINGLELINE;
	m_szDropBox = CDuiSize(0, 150);
	m_rcTextPadding.left = 5;
	m_rcTextPadding.right = 5;

	m_dwTipValueColor = 0xFFBAC0C5;
	m_pEditWindow = NULL;
	m_type = CBS_DROPDOWNLIST;	
	m_szDropButtonSize.SetSize(16, 16);
}

CComboUI::~CComboUI()
{
	//if (m_pWindow) { delete m_pWindow; m_pWindow = NULL; }
}

LPCTSTR CComboUI::GetClass() const
{
	return _T("Combo");
}

LPVOID CComboUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_COMBO) == 0 ) return static_cast<CComboUI*>(this);
	if( _tcsicmp(pstrName, _T("IListOwner")) == 0 ) return static_cast<IListOwnerUI*>(this);
	return CContainerUI::GetInterface(pstrName);
}

UINT CComboUI::GetControlFlags() const
{
	return UIFLAG_TABSTOP | UIFLAG_SETCURSOR;
}

void CComboUI::DoInit()
{
}

UINT CComboUI::GetListType()
{
	return LT_COMBO;
}

TListInfoUI* CComboUI::GetListInfo()
{
	return &m_ListInfo;
}

int CComboUI::GetCurSel() const
{
	return m_iCurSel;
}

bool CComboUI::SelectItem(LPCTSTR pstrText, bool bTriggerEvent)
{
	for( int it = 0; it < GetCount(); it++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(GetItemAt(it));
		//if( !pControl->IsVisible() ) continue;

		if(pControl->GetText() == pstrText)
		{
			SelectItem(it, false, bTriggerEvent);
			return true;
		}
	}
	return false;
}

bool CComboUI::SelectItem(int iIndex, bool bTakeFocus, bool bTriggerEvent)
{
	if( iIndex == m_iCurSel ) return true;
	int iOldSel = m_iCurSel;
	if( m_iCurSel >= 0 ) {
		CControlUI* pControl = static_cast<CControlUI*>(m_items[m_iCurSel]);
		if( !pControl ) return false;
		IListItemUI* pListItem = static_cast<IListItemUI*>(pControl->GetInterface(_T("ListItem")));
		if( pListItem != NULL ) pListItem->Select(false);
		m_iCurSel = -1;
	}
	if( iIndex < 0 ) return false;
	if( m_items.GetSize() == 0 ) return false;
	if( iIndex >= m_items.GetSize() ) iIndex = m_items.GetSize() - 1;
	CControlUI* pControl = static_cast<CControlUI*>(m_items[iIndex]);
	//if( !pControl || !pControl->IsEnabled() ) return false;
	if( !pControl ) return false; //禁用状态必须是可以选择的
	IListItemUI* pListItem = static_cast<IListItemUI*>(pControl->GetInterface(_T("ListItem")));
	if( pListItem == NULL ) return false;
	m_iCurSel = iIndex;
	if( m_pWindow != NULL || bTakeFocus ) pControl->SetFocus();
	pListItem->Select(true);

	//modify by liqs99
	SetText(pControl->GetText());

	if( m_pManager != NULL && bTriggerEvent) 
	{
		m_pManager->SendNotify(this, DUI_MSGTYPE_ITEMSELECT, m_iCurSel, iOldSel, true);
	}
	Invalidate();


	return true;
}

bool CComboUI::SelectMultiItem(int iIndex, bool bTakeFocus)
{
	return SelectItem(iIndex, bTakeFocus);
}

bool CComboUI::UnSelectItem(int iIndex, bool bOthers)
{
	return false;
}
	
bool CComboUI::SetItemIndex(CControlUI* pControl, int iIndex)
{
	int iOrginIndex = GetItemIndex(pControl);
	if( iOrginIndex == -1 ) return false;
	if( iOrginIndex == iIndex ) return true;

	IListItemUI* pSelectedListItem = NULL;
	if( m_iCurSel >= 0 ) pSelectedListItem = 
		static_cast<IListItemUI*>(GetItemAt(m_iCurSel)->GetInterface(_T("ListItem")));
	if( !CContainerUI::SetItemIndex(pControl, iIndex) ) return false;
	int iMinIndex = min(iOrginIndex, iIndex);
	int iMaxIndex = max(iOrginIndex, iIndex);
	for(int i = iMinIndex; i < iMaxIndex + 1; ++i) {
		CControlUI* p = GetItemAt(i);
		IListItemUI* pListItem = static_cast<IListItemUI*>(p->GetInterface(_T("ListItem")));
		if( pListItem != NULL ) {
			pListItem->SetIndex(i);
		}
	}
	if( m_iCurSel >= 0 && pSelectedListItem != NULL ) m_iCurSel = pSelectedListItem->GetIndex();
	return true;
}

bool CComboUI::Add(CControlUI* pControl)
{
	IListItemUI* pListItem = static_cast<IListItemUI*>(pControl->GetInterface(_T("ListItem")));
	if( pListItem != NULL ) 
	{
		pListItem->SetOwner(this);
		pListItem->SetIndex(m_items.GetSize());
		pControl->SetAutoCalcWidth(false);
	}
	return CContainerUI::Add(pControl);
}

bool CComboUI::AddAt(CControlUI* pControl, int iIndex)
{
	if (!CContainerUI::AddAt(pControl, iIndex)) return false;

	// The list items should know about us
	IListItemUI* pListItem = static_cast<IListItemUI*>(pControl->GetInterface(_T("ListItem")));
	if( pListItem != NULL ) {
		pListItem->SetOwner(this);
		pListItem->SetIndex(iIndex);
		pControl->SetAutoCalcWidth(false);
	}

	for(int i = iIndex + 1; i < GetCount(); ++i) {
		CControlUI* p = GetItemAt(i);
		pListItem = static_cast<IListItemUI*>(p->GetInterface(_T("ListItem")));
		if( pListItem != NULL ) {
			pListItem->SetIndex(i);
		}
	}
	if( m_iCurSel >= iIndex ) m_iCurSel += 1;
	return true;
}

bool CComboUI::Remove(CControlUI* pControl, bool bDoNotDestroy )
{
	int iIndex = GetItemIndex(pControl);
	if (iIndex == -1) return false;

	if (!CContainerUI::RemoveAt(iIndex)) return false;

	for(int i = iIndex; i < GetCount(); ++i) {
		CControlUI* p = GetItemAt(i);
		IListItemUI* pListItem = static_cast<IListItemUI*>(p->GetInterface(_T("ListItem")));
		if( pListItem != NULL ) {
			pListItem->SetIndex(i);
		}
	}

	if( iIndex == m_iCurSel && m_iCurSel >= 0 ) {
		int iSel = m_iCurSel;
		m_iCurSel = -1;
		SelectItem(FindSelectable(iSel, false));
	}
	else if( iIndex < m_iCurSel ) m_iCurSel -= 1;
	return true;
}

bool CComboUI::RemoveAt(int iIndex, bool bDoNotDestroy )
{
	if (!CContainerUI::RemoveAt(iIndex)) return false;

	for(int i = iIndex; i < GetCount(); ++i) {
		CControlUI* p = GetItemAt(i);
		IListItemUI* pListItem = static_cast<IListItemUI*>(p->GetInterface(_T("ListItem")));
		if( pListItem != NULL ) pListItem->SetIndex(i);
	}

	if( iIndex == m_iCurSel && m_iCurSel >= 0 ) {
		int iSel = m_iCurSel;
		m_iCurSel = -1;
		SelectItem(FindSelectable(iSel, false));
	}
	else if( iIndex < m_iCurSel ) m_iCurSel -= 1;
	return true;
}

void CComboUI::RemoveAll()
{
	m_iCurSel = -1;
	CContainerUI::RemoveAll();
}

void CComboUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pParent != NULL ) m_pParent->DoEvent(event);
		else CContainerUI::DoEvent(event);
		return;
	}

	if( event.Type == UIEVENT_SETFOCUS ) 
	{
		Invalidate();
	}
	if( event.Type == UIEVENT_KILLFOCUS ) 
	{
		Invalidate();
	}

	if( event.Type == UIEVENT_BUTTONDOWN )
	{
		if( IsEnabled() ) 
		{
			CDuiRect rcButton = GetDropButtonRect();
			if(GetDropType() != CBS_DROPDOWN || rcButton.PtInRect(event.ptMouse))
			{
				Activate();
				SetCaptureState(true);
				SetPushedState(true);
			}
			else
			{
				if (m_pEditWindow == NULL)
				{
					m_pEditWindow = new DuiLibEditWnd(this);
					ASSERT(m_pEditWindow);
					m_pEditWindow->Init();
				}
				else
				{
					// 貌似不可能发生。
					// 已存在 → 把点击转发给编辑框内部定位光标
					CDuiRect rcTextPadding = GetTextPadding();
					CDuiPoint pt = event.ptMouse;
					pt.Offset(-m_rcItem.left - rcTextPadding.left,
						-m_rcItem.top - rcTextPadding.top);
					UIWND hWnd = m_pEditWindow->GetHWND();
					DuiLibWindowWnd::SendMessage(hWnd, WM_LBUTTONDOWN, event.wParam, MAKELPARAM(pt.x, pt.y));
				}
			}
		}
		return;
	}

	if( event.Type == UIEVENT_BUTTONUP )
	{
		CDuiRect rcButton = GetDropButtonRect();
		if(GetDropType() != CBS_DROPDOWN || rcButton.PtInRect(event.ptMouse))
		{
			if( IsCaptureState() ) 
			{
				SetCaptureState(false);
				Invalidate();
			}
		}
		return;
	}

	if( event.Type == UIEVENT_MOUSEMOVE )
	{
		return;
	}
	if( event.Type == UIEVENT_KEYDOWN )
	{
		switch( event.chKey ) {
		case VK_F4:
			Activate();
			return;
		case VK_UP:
			SelectItem(FindSelectable(m_iCurSel - 1, false));
			return;
		case VK_DOWN:
			SelectItem(FindSelectable(m_iCurSel + 1, true));
			return;
		case VK_PRIOR:
			SelectItem(FindSelectable(m_iCurSel - 1, false));
			return;
		case VK_NEXT:
			SelectItem(FindSelectable(m_iCurSel + 1, true));
			return;
		case VK_HOME:
			SelectItem(FindSelectable(0, false));
			return;
		case VK_END:
			SelectItem(FindSelectable(GetCount() - 1, true));
			return;
		}
	}
	if( event.Type == UIEVENT_SCROLLWHEEL )
	{
		if(m_ListInfo.IsScrollSelect()) {
			bool bDownward = LOWORD(event.wParam) == SB_LINEDOWN;
			SelectItem(FindSelectable(m_iCurSel + (bDownward ? 1 : -1), bDownward));
		}
		return;
	}
	if( event.Type == UIEVENT_CONTEXTMENU )
	{
		return;
	}
	if( event.Type == UIEVENT_MOUSEENTER )
	{
		if( m_rcItem.PtInRect(event.ptMouse ) ) {
			if( !IsHotState()  )
				SetHotState(true);
			Invalidate();
		}
		return;
	}
	if( event.Type == UIEVENT_MOUSELEAVE )
	{
		if( IsHotState() ) {
			SetHotState(false);
			Invalidate();
		}
		return;
	}
	CControlUI::DoEvent(event);
}

CDuiSize CComboUI::EstimateSize(CDuiSize szAvailable)
{
	if( IsAutoCalcHeight() ) return CDuiSize(GetFixedWidth(), GetFontHeight() + LogicalToPixel(12));
	return CControlUI::EstimateSize(szAvailable);
}

bool CComboUI::Activate()
{
	if( !CControlUI::Activate() ) return false;

	if (m_pWindow) 
	{
		// 再次点击下拉按钮 = 收起
		m_pWindow->Close();
		return true;
	}

	if( m_pManager != NULL ) m_pManager->SendNotify(this, DUI_MSGTYPE_PREDROPDOWN);
	m_pWindow = new DuiLibComboWnd(this);
	ASSERT(m_pWindow);
	m_pWindow->Init();
	if( m_pManager != NULL ) m_pManager->SendNotify(this, DUI_MSGTYPE_DROPDOWN);
	Invalidate();
	return true;
}


//modify by liqs99
// 	CDuiString CComboUI::GetText() const
// 	{
// 		if( m_iCurSel < 0 ) return _T("");
// 		CControlUI* pControl = static_cast<CControlUI*>(m_items[m_iCurSel]);
// 		return pControl->GetText();
// 	}

CDuiString CComboUI::GetDropBoxAttributeList()
{
	return m_sDropBoxAttributes;
}

void CComboUI::SetDropBoxAttributeList(LPCTSTR pstrList)
{
	m_sDropBoxAttributes = pstrList;
}

CDuiSize CComboUI::GetDropBoxSize() const
{
	return m_szDropBox;
}

void CComboUI::SetDropBoxSize(CDuiSize szDropBox)
{
	m_szDropBox = szDropBox;
}

bool CComboUI::IsShowShadow()
{
	return m_bShowShadow;
}

void CComboUI::SetShowShadow(bool bShow)
{
	if( m_bShowShadow == bShow ) return;

	m_bShowShadow = bShow;
	Invalidate();
}

void CComboUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	CDuiRect rcPos = rc;

	if(!rcPos.EqualRect(m_rcItem)) 
	{
		// 隐藏下拉窗口
		if(m_pWindow) m_pWindow->Close();
		// 所有元素大小置为0
		CDuiRect rcNull;
		for( int i = 0; i < m_items.GetSize(); i++ ) static_cast<CControlUI*>(m_items[i])->SetPos(rcNull);
		// 调整位置
		CControlUI::SetPos(rc, bNeedInvalidate);
	}

	if( m_pEditWindow != NULL ) 
	{
		CDuiRect rcPos = m_pEditWindow->CalPos();
		m_pEditWindow->SetWindowPos(rcPos.left, rcPos.top, rcPos.GetWidth(), rcPos.GetHeight(), SWP_NOZORDER | SWP_NOACTIVATE);        
	}
}

void CComboUI::Move(CDuiSize szOffset, bool bNeedInvalidate)
{
	CControlUI::Move(szOffset, bNeedInvalidate);
	if( m_pEditWindow != NULL ) 
	{
		CDuiRect rcPos = m_pEditWindow->CalPos();
		m_pEditWindow->SetWindowPos(rcPos.left, rcPos.top, rcPos.GetWidth(), rcPos.GetHeight(), SWP_NOZORDER | SWP_NOACTIVATE);        
	}
}

void CComboUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if(m_ListInfo.SetAttribute(pstrName, pstrValue)) 
		return;

	if( _tcsicmp(pstrName, _T("showshadow")) == 0 ) SetShowShadow(_tcsicmp(pstrValue, _T("true")) == 0);
	else if( _tcsicmp(pstrName, _T("dropbox")) == 0 ) SetDropBoxAttributeList(pstrValue);
	else if( _tcsicmp(pstrName, _T("dropboxsize")) == 0)
	{
		SetDropBoxSize(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("dropbuttonsize")) == 0 )
	{
		m_szDropButtonSize = CDuiSize(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("dropbuttonnormalimage")) == 0 ) SetdbNormalImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("dropbuttonhotimage")) == 0 ) SetdbHotImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("dropbuttonpushedimage")) == 0 ) SetdbPushedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("dropbuttonfocusedimage")) == 0 ) SetdbFocusedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("dropbuttondisabledimage")) == 0 ) SetdbDisabledImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("type")) == 0 ) 
	{
		if( _tcsicmp(pstrValue , _T("dropdown")) == 0)
			SetDropType(CBS_DROPDOWN);
		else
			SetDropType(CBS_DROPDOWNLIST);
	}
	else if( _tcsicmp(pstrName, _T("tipvalue")) == 0 ) SetTipValue(pstrValue);
	else if( _tcsicmp(pstrName, _T("tipvaluecolor")) == 0 ) SetTipValueColor(pstrValue);
	else CContainerUI::SetAttribute(pstrName, pstrValue);
}

bool CComboUI::DoPaint(UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl)
{
	if(!CControlUI::DoPaint(pRender, rcPaint, pStopControl))
		return false;

	if( !IsEnabled() ) {
		if( m_dbDisabledImage != NULL ) {
			if( DrawDropButtonImage(pRender, m_dbDisabledImage) )
				return true;
		}
	}
	else if( IsPushedState() ) {
		if( m_dbPushedImage != NULL ) {
			if( DrawDropButtonImage(pRender, m_dbPushedImage) )
				return true;
		}
	}
	else if( IsHotState() ) {
		if( m_dbHotImage != NULL ) {
			if( DrawDropButtonImage(pRender, m_dbHotImage) ) 
				return true;
		}
	}
	else if( IsFocused() ) {
		if( m_dbFocusedImage != NULL ) {
			if( DrawDropButtonImage(pRender, m_dbFocusedImage) )
				return true;
		}
	}

	if( m_dbNormalImage != NULL ) {
		if( DrawDropButtonImage(pRender, m_dbNormalImage) )
			return true;
	}

	return true;
}

bool CComboUI::DrawDropButtonImage(UIRender *pRender, UIImageAttr* pAttr)
{
	CDuiRect rcButton = GetDropButtonRect();
	return pRender->DrawImage(rcButton, rcButton, pAttr);
}

void CComboUI::PaintText(UIRender *pRender)
{
	if(m_pEditWindow)
		return;

	CDuiString sText = GetText();
	if(sText.IsEmpty()) return;

	CDuiRect rcText = m_rcItem;
	CDuiColor dwColor = GetRuntimeTextColor();
	RefUIFont pFont = GetRuntimeFont();
	CDuiRect rcTextPadding = GetTextPadding();

	if(IsPushedState())
	{
		CDuiRect rc = GetPushedTextPadding();
		if(!rc.IsNull()) rcTextPadding = rc;
	}

	pRender->DrawText(rcText, rcTextPadding, sText, dwColor, pFont, GetTextStyle());
}

void CComboUI::SetText(LPCTSTR pstrText)
{
	if( m_sText == pstrText ) return;
	m_sText = pstrText;

	for( int it = 0; it < GetCount(); it++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(GetItemAt(it));
		//if( !pControl->IsVisible() ) continue;

		if(pControl->GetText() == pstrText)
		{
			SelectItem(it);
			return;
		}
	}
	SelectItem(-1);
}

CDuiRect CComboUI::GetClientPos()
{
	CDuiRect rcPos = m_rcItem;
	rcPos.SetInset(GetInset());
	CDuiRect rcButton = GetDropButtonRect();
	rcPos.right = rcButton.left;
	rcPos.right -= 1;
	return rcPos;
}

CControlUI *CComboUI::AddString(LPCTSTR pstrText, UINT_PTR pItemData)
{
	CListLabelElementUI *pLabel = new CListLabelElementUI;
	pLabel->SetTag(pItemData);
	pLabel->SetText(pstrText);
	if(!Add(pLabel))
	{
		delete pLabel;
		return NULL;
	}
	pLabel->SetFixedWidth(m_rcItem.GetWidth());
	return pLabel;
}

bool CComboUI::DeleteString(LPCTSTR pstrText)
{
	for( int it = 0; it < GetCount(); it++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(GetItemAt(it));
		//if( !pControl->IsVisible() ) continue;

		if(pControl->GetText() == pstrText)
		{
			if(m_iCurSel  == it)
			{
				SetCurSel(-1);
				SetText(_T(""));
			}
			Remove(pControl);
			return true;
		}
	}
	return false;
}

bool CComboUI::DeleteString_byItemData(UINT_PTR pItemData)
{
	for( int it = 0; it < GetCount(); it++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(GetItemAt(it));
		//if( !pControl->IsVisible() ) continue;

		if(pControl->GetTag() == pItemData)
		{
			if(m_iCurSel  == it)
			{
				SetCurSel(-1);
				SetText(_T(""));
			}
			Remove(pControl);
			return true;
		}
	}
	return false;
}

bool CComboUI::SelectString(LPCTSTR pstrText)
{
	return SelectItem(pstrText);
}

bool CComboUI::SetCurSel(int iIndex, bool bTakeFocus)
{
	bool bRet = SelectItem(iIndex, bTakeFocus);
	if(!bRet)
	{
		m_sText.Empty();
	}
	return bRet;
}

bool CComboUI::SetCurSelFromItemData(UINT_PTR ptrItemData)
{
	for( int it = 0; it < GetCount(); it++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(GetItemAt(it));
		//if( !pControl->IsVisible() ) continue;

		if(pControl->GetTag() == ptrItemData)
		{
			SelectItem(it);
			return true;
		}
	}
	return false;
}

bool CComboUI::SetItemData(CControlUI *pControl, UINT_PTR ptrItemData)
{
	pControl->SetTag(ptrItemData);
	return true;
}

UINT_PTR CComboUI::GetCurSelItemData()
{
	if(m_iCurSel < 0) return 0;
	CControlUI* pControl = static_cast<CControlUI*>(m_items[m_iCurSel]);
	return pControl->GetTag();
}

CDuiString CComboUI::GetdbNormalImage() const
{
	return m_dbNormalImage != NULL ? m_dbNormalImage->GetAttrString() : CDuiString();
}

void CComboUI::SetdbNormalImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_dbNormalImage, pStrImage);
}

CDuiString CComboUI::GetdbHotImage() const
{
	return m_dbHotImage != NULL ? m_dbHotImage->GetAttrString() : CDuiString();
}

void CComboUI::SetdbHotImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_dbHotImage, pStrImage);
}

CDuiString CComboUI::GetdbPushedImage() const
{
	return m_dbPushedImage != NULL ? m_dbPushedImage->GetAttrString() : CDuiString();
}

void CComboUI::SetdbPushedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_dbPushedImage, pStrImage);
}

CDuiString CComboUI::GetdbFocusedImage() const
{
	return m_dbFocusedImage != NULL ? m_dbFocusedImage->GetAttrString() : CDuiString();
}

void CComboUI::SetdbFocusedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_dbFocusedImage, pStrImage);
}

CDuiString CComboUI::GetdbDisabledImage() const
{
	return m_dbDisabledImage != NULL ? m_dbDisabledImage->GetAttrString() : CDuiString();
}

void CComboUI::SetdbDisabledImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_dbDisabledImage, pStrImage);
}

int CComboUI::GetDropType() const
{
	return m_type;
}

void CComboUI::SetDropType(int type)
{
	m_type = type;
}

void CComboUI::SetTipValue( LPCTSTR pStrTipValue )
{
	m_sTipValue	= pStrTipValue;
}

CDuiString CComboUI::GetTipValue()
{
	CLangPackageUI *pkg = GetLangPackage();
	if(pkg && GetResourceID() > 0)
	{
		CDuiString s = pkg->GetTipValue(GetResourceID());
		if(!s.IsEmpty()) return s; 
	}
	else if (IsResourceText())
	{
		CDuiString s = CLangManagerUI::LoadString(m_sTipValue);
		if(!s.IsEmpty()) return s;
	}
	return m_sTipValue;
}

void CComboUI::SetTipValueColor(CDuiColor dwColor )
{
	m_dwTipValueColor = dwColor;
}

CDuiColor CComboUI::GetTipValueColor()
{
	return m_dwTipValueColor;
}

CDuiRect CComboUI::GetDropButtonRect()
{
	CDuiRect rc = m_rcItem;
	rc.top++;
	rc.bottom--;
	rc.right--;
	rc.left = rc.right - rc.GetHeight();

	CDuiSize sz = m_szDropButtonSize;
	CDuiRect rcButton;
	int left = rc.left + (rc.GetWidth() - sz.cx) / 2;
	int top = rc.top + (rc.GetHeight() - sz.cy) / 2;
	rcButton.SetRect(left, top, left + sz.cx, top + sz.cy);

	return rcButton;
}

//////////////////////////////////////////////////////////////////////////
void CComboWnd::BuildLayout(CPaintManagerUI* pManager)
{
	m_pLayout = new CVerticalLayoutUI;
	m_pLayout->SetManager(pManager, NULL, true);

	CDuiString sDefault = m_pOwner->GetManager()->GetDefaultAttributeList(_T("VerticalLayout"));
	if (!sDefault.IsEmpty()) m_pLayout->ApplyAttributeList(sDefault);

	m_pLayout->SetInset(CDuiRect(2, 1, 2, 1));
	// 继承 Combo 主控件的背景/边框/边框尺寸，保持视觉一致
	m_pLayout->SetBkColor(m_pOwner->GetBkColor());
	m_pLayout->SetBorderColor(m_pOwner->GetBorderColor());
	m_pLayout->SetBorderSize(m_pOwner->GetBorderSize());
	m_pLayout->SetAutoDestroy(false);   // 关键：items 属于 owner
	m_pLayout->EnableScrollBar();
	m_pLayout->ApplyAttributeList(m_pOwner->GetDropBoxAttributeList());

	for (int i = 0; i < m_pOwner->GetCount(); ++i)
		m_pLayout->Add(static_cast<CControlUI*>(m_pOwner->GetItemAt(i)));
}

CDuiRect CComboWnd::CalcDropRect() const
{
	CDPI* pDPI = m_pOwner->GetManager()->GetDPIObj();
	const CDuiSize szDrop = pDPI->LogicalToPixel(m_pOwner->GetDropBoxSize());
	const CDuiRect rcOwner = m_pOwner->GetPos();
	CDuiRect rc = rcOwner;
	rc.top = rcOwner.bottom;
	rc.bottom = rc.top + szDrop.cy;
	if (szDrop.cx > 0) rc.right = rc.left + szDrop.cx;
	
	int cyFixed = pDPI->LogicalToPixel(4);
	const CDuiSize szAvail(rc.GetWidth(), szDrop.cy);
	for (int i = 0; i < m_pOwner->GetCount(); ++i) {
		CControlUI* p = static_cast<CControlUI*>(m_pOwner->GetItemAt(i));
		if (!p->IsVisible()) continue;
		cyFixed += p->EstimateSize(szAvail).cy;
	}
	rc.bottom = rc.top + MIN(cyFixed, szDrop.cy);
	return rc;
}

void CComboWnd::EnsureVisible(int iIndex)
{
	if (!m_pLayout || iIndex < 0) return;

	const int n = m_pLayout->GetCount();
	if (iIndex >= n) return;

	CControlUI* pItem = m_pLayout->GetItemAt(iIndex);
	if (pItem == NULL) return;

	CDuiRect rcItem = pItem->GetPos();
	CDuiRect rcList = m_pLayout->GetPos();

	CScrollBarUI* pHSB = m_pLayout->GetHorizontalScrollBar();
	if (pHSB && pHSB->IsVisible())
		rcList.bottom -= pHSB->GetFixedHeight();

	if (rcItem.top >= rcList.top && rcItem.bottom < rcList.bottom) return;

	int dx = 0;
	if (rcItem.top < rcList.top)    dx = rcItem.top - rcList.top;
	if (rcItem.bottom > rcList.bottom) dx = rcItem.bottom - rcList.bottom;
	Scroll(0, dx);
}

void CComboWnd::Scroll(int dx, int dy)
{
	if (!m_pLayout || (dx == 0 && dy == 0)) return;
	CDuiSize sz = m_pLayout->GetScrollPos();
	sz.Inflate(dx, dy);
	m_pLayout->SetScrollPos(sz);
}

void CComboWnd::Notify(TNotifyUI& msg)
{
	if (msg.sType == _T("windowinit"))
		EnsureVisible(m_iOldSel);
}

bool CComboWnd::ProcessKeyDown(WPARAM wParam)
{
	switch (wParam) 
	{
		case VK_ESCAPE:
			if (m_iOldSel >= 0) {
				m_pOwner->SelectItem(m_iOldSel, true);
				EnsureVisible(m_iOldSel);
			}
			Close();
			return true;

		case VK_RETURN:
			Close();
			return true;

		case VK_UP:
		case VK_DOWN:
		case VK_PRIOR:
		case VK_NEXT:
		case VK_HOME:
		case VK_END: 
			{
				TEventUI event = { 0 };
				event.Type = UIEVENT_KEYDOWN;
				event.chKey = (TCHAR)wParam;
				m_pOwner->DoEvent(event);
				EnsureVisible(m_pOwner->GetCurSel());
				return true;
			}

		default:
			return false;   // Tab / 字母 / 等交回系统
	}
}

// UICombo.cpp（CComboWnd 基类实现区）

bool CComboWnd::IsHitItem(CDuiPoint ptMouse)
{
	if (!m_pLayout || !m_pLayout->GetManager())
		return false;

	// m_pLayout 通过 AttachDialog 成为 root，
	// m_pLayout->GetManager() 即子类的 m_pm，与原先 m_pm.FindControl 等价
	CControlUI* pControl = m_pLayout->GetManager()->FindControl(ptMouse);
	if (pControl == NULL)
		return false;

	// 滚动条上的点击不算命中 listItem
	if (pControl->GetInterface(DUI_CTR_SCROLLBAR))
		return false;

	// 从命中控件向上回溯，找最近的 ListItem
	while (pControl != NULL) {
		if (pControl->GetInterface(DUI_CTR_LISTITEM) != NULL)
			return true;
		pControl = pControl->GetParent();
	}
	return false;
}

void CComboWnd::DetachLayout()
{
	if (!m_pOwner)
		return;

	// 1) 把 owner 的 manager / parent 恢复原状
	//    （BuildLayout 里 m_pLayout->Add(items) 会把 items 的 manager
	//     切到 combownd 的 m_pm，这里恢复回去）
	m_pOwner->SetManager(m_pOwner->GetManager(), m_pOwner->GetParent(), false);

	// 2) items 在 popup 里被 layout 过，pos 是 popup 坐标系，
	//    关闭时统一清零，避免下次打开时残留旧位置
	CDuiRect rcNull;
	for (int i = 0; i < m_pOwner->GetCount(); ++i)
		static_cast<CControlUI*>(m_pOwner->GetItemAt(i))->SetPos(rcNull);
}
} // namespace DuiLib


