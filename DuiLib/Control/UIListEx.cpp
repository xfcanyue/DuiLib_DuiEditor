#include "StdAfx.h"
#include "UIListEx.h"

namespace DuiLib {

/////////////////////////////////////////////////////////////////////////////////////
//
//
IMPLEMENT_DUICONTROL(CListExUI)

CListExUI::CListExUI() : m_pEditUI(NULL), m_pComboBoxUI(NULL), m_bAddMessageFilter(uiFalse),m_nRow(-1),m_nColum(-1),m_pXCallback(NULL)
{
}

LPCTSTR CListExUI::GetClass() const
{
	return _T("XList");
}

UINT CListExUI::GetControlFlags() const
{
	return UIFLAG_TABSTOP;
}

LPVOID CListExUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, _T("ListEx")) == 0 ) return static_cast<IListOwnerUI*>(this);
	return CListUI::GetInterface(pstrName);
}
uiBool CListExUI::CheckColumEditable(int nColum)
{
	CListContainerHeaderItemUI* pHItem = static_cast<CListContainerHeaderItemUI*>(m_pHeader->GetItemAt(nColum));
	return pHItem != NULL? pHItem->GetColumeEditable() : uiFalse;
}
void CListExUI::InitListCtrl()
{
	if (!m_bAddMessageFilter)
	{
		GetManager()->AddNotifier(this);
		m_bAddMessageFilter = uiTrue;
	}
}
CEditUI* CListExUI::GetEditUI()
{
	if (m_pEditUI == NULL)
	{
		m_pEditUI = new CEditUI;
		m_pEditUI->SetName(_T("ListEx_Edit"));
		CDuiString sDefaultAttributes = GetManager()->GetDefaultAttributeList(_T("Edit"));
		if( !sDefaultAttributes.IsEmpty() ) {
			m_pEditUI->ApplyAttributeList(sDefaultAttributes);
		}

		Add(m_pEditUI);
	}
	if (m_pComboBoxUI)
	{
		CDuiRect rc;
		m_pComboBoxUI->SetPos(rc);
	}

	return m_pEditUI;
}

uiBool CListExUI::CheckColumComboBoxable(int nColum)
{
	CListContainerHeaderItemUI* pHItem = static_cast<CListContainerHeaderItemUI*>(m_pHeader->GetItemAt(nColum));
	return pHItem != NULL? pHItem->GetColumeComboable() : uiFalse;
}

CComboUI* CListExUI::GetComboBoxUI()
{
	if (m_pComboBoxUI == NULL)
	{
		m_pComboBoxUI = new CComboUI;
		m_pComboBoxUI->SetName(_T("ListEx_Combo"));
		CDuiString sDefaultAttributes = GetManager()->GetDefaultAttributeList(_T("Combo"));
		if( !sDefaultAttributes.IsEmpty() ) {
			m_pComboBoxUI->ApplyAttributeList(sDefaultAttributes);
		}

		Add(m_pComboBoxUI);
	}
	if (m_pEditUI)
	{
		CDuiRect rc;
		m_pEditUI->SetPos(rc);
	}

	return m_pComboBoxUI;
}

uiBool CListExUI::CheckColumCheckBoxable(int nColum)
{
	CControlUI* p = m_pHeader->GetItemAt(nColum);
	CListContainerHeaderItemUI* pHItem = static_cast<CListContainerHeaderItemUI*>(p->GetInterface(_T("ListContainerHeaderItem")));
	return pHItem != NULL? pHItem->GetColumeCheckable() : uiFalse;
}

void CListExUI::Notify(TNotifyUI& msg)
{	
	CDuiString strName = msg.pSender->GetName();

	//复选框
	if(_tcsicmp(msg.sType, _T("listheaditemchecked")) == 0)
	{
		uiBool bCheck = (uiBool)msg.lParam;
		//判断是否是本LIST发送的notify
		CListHeaderUI* pHeader = GetHeader();
		for (int i = 0; i < pHeader->GetCount(); i++)
		{
			if (pHeader->GetItemAt(i) == msg.pSender)
			{
				for (int i = 0; i < GetCount(); ++i) {
					CControlUI* p = GetItemAt(i);
					CListTextExtElementUI* pLItem = static_cast<CListTextExtElementUI*>(p->GetInterface(_T("ListTextExElement")));
					if (pLItem != NULL) {
						pLItem->SetCheck(bCheck);
					}
				}
				break;
			}
		}
	}
	else if (_tcsicmp(msg.sType, DUI_MSGTYPE_LISTITEMCHECKED) == 0)
	{
		for (int i = 0; i < GetCount(); ++i) {
			CControlUI* p = GetItemAt(i);
			CListTextExtElementUI* pLItem = static_cast<CListTextExtElementUI*>(p->GetInterface(_T("ListTextExElement")));
			if (pLItem != NULL && pLItem == msg.pSender)
			{
				OnListItemChecked(static_cast<int>(LOWORD(msg.wParam)), static_cast<int>(HIWORD(msg.wParam)), msg.lParam);
				break;
			}
		}
	}

	//编辑框、组合框
	if (_tcsicmp(strName, _T("ListEx_Edit")) == 0 && m_pEditUI && m_nRow >= 0 && m_nColum >= 0)
	{
		if(_tcsicmp(msg.sType, DUI_MSGTYPE_SETFOCUS) == 0)
		{

		}
		else if(_tcsicmp(msg.sType, DUI_MSGTYPE_KILLFOCUS) == 0)
		{
			CDuiString sText = m_pEditUI->GetText();
			CListTextExtElementUI* pRowCtrl = (CListTextExtElementUI*)GetItemAt(m_nRow);
			if (pRowCtrl)
			{
				pRowCtrl->SetText(m_nColum, sText);
			}

			//重置当前行列
			SetEditRowAndColum(-1, -1);

			//隐藏编辑框
			CDuiRect rc;
			m_pEditUI->SetPos(rc);

		}
	}
	else if (_tcsicmp(strName, _T("ListEx_Combo")) == 0 && m_pComboBoxUI && m_nRow >= 0 && m_nColum >= 0)
	{
		//int iCurSel = msg.wParam;
		int iOldSel = msg.lParam;

		if(_tcsicmp(msg.sType, DUI_MSGTYPE_SETFOCUS) == 0)
		{

		}
		else if(_tcsicmp(msg.sType, DUI_MSGTYPE_KILLFOCUS) == 0)
		{
		}
		else if(_tcsicmp(msg.sType, DUI_MSGTYPE_LISTITEMSELECT) == 0 && iOldSel >= 0)
		{
			CListTextExtElementUI* pRowCtrl = (CListTextExtElementUI*)GetItemAt(m_nRow);
			if (pRowCtrl)
			{
				pRowCtrl->SetText(m_nColum, m_pComboBoxUI->GetText());
			}

			//隐藏组合框
			CDuiRect rc;
			m_pComboBoxUI->SetPos(rc);
		}
	}
	else if(_tcsicmp(msg.sType, _T("scroll")) == 0 && (m_pComboBoxUI || m_pEditUI) && m_nRow >= 0 && m_nColum >= 0)
	{
		HideEditAndComboCtrl();
	}
}
void CListExUI::HideEditAndComboCtrl()
{
	//隐藏编辑框
	CDuiRect rc;
	if(m_pEditUI)
	{	
		m_pEditUI->SetPos(rc);
	}

	if(m_pComboBoxUI)
	{	
		m_pComboBoxUI->SetPos(rc);
	}
}
IListComboCallbackUI* CListExUI::GetTextArrayCallback() const
{
	return m_pXCallback;
}

void CListExUI::SetTextArrayCallback(IListComboCallbackUI* pCallback)
{
	m_pXCallback = pCallback;
}
void CListExUI::OnListItemClicked(int nIndex, int nColum, CDuiRect* lpRCColum, LPCTSTR lpstrText)
{
	CDuiRect rc;
	if (nColum < 0)
	{
		if (m_pEditUI)
		{
			m_pEditUI->SetPos(rc);
		}
		if (m_pComboBoxUI)
		{
			m_pComboBoxUI->SetPos(rc);
		}
	}
	else
	{
		if (CheckColumEditable(nColum) && GetEditUI())
		{
			//保存当前行列
			SetEditRowAndColum(nIndex, nColum);

			//设置文字
			m_pEditUI->SetText(lpstrText);

			//移动位置
			m_pEditUI->SetVisible(uiTrue);
			m_pEditUI->SetPos(*lpRCColum);
		}
		else if(CheckColumComboBoxable(nColum) && GetComboBoxUI())
		{
			//重置组合框
			m_pComboBoxUI->RemoveAll();

			//保存当前行列
			SetEditRowAndColum(nIndex, nColum);

			//设置文字
			m_pComboBoxUI->SetText(lpstrText);

			//获取
			if (m_pXCallback)
			{
				m_pXCallback->GetItemComboTextArray(m_pComboBoxUI, nIndex, nColum);
			}

			//移动位置
			m_pComboBoxUI->SetPos(*lpRCColum);
			m_pComboBoxUI->SetVisible(uiTrue);
		}
		else
		{
			if (m_pEditUI)
			{
				m_pEditUI->SetPos(rc);
			}
			if (m_pComboBoxUI)
			{
				m_pComboBoxUI->SetPos(rc);
			}
		}
	}
}
void CListExUI::OnListItemChecked(int nIndex, int nColum, uiBool bChecked)
{
	CControlUI* p = m_pHeader->GetItemAt(nColum);
	CListContainerHeaderItemUI* pHItem = static_cast<CListContainerHeaderItemUI*>(p->GetInterface(_T("ListContainerHeaderItem")));
	if (pHItem == NULL)
	{
		return;
	}

	//如果选中，那么检查是否全部都处于选中状态
	if (bChecked)
	{
		uiBool bCheckAll = uiTrue;
		for(int i = 0; i < GetCount(); i++) 
		{
			CControlUI* p = GetItemAt(i);
			CListTextExtElementUI* pLItem = static_cast<CListTextExtElementUI*>(p->GetInterface(_T("ListTextExElement")));
			if( pLItem != NULL && !pLItem->GetCheck()) 
			{
				bCheckAll = uiFalse;
				break;
			}
		}
		if (bCheckAll)
		{
			pHItem->SetCheck(uiTrue);
		}
		else
		{
			pHItem->SetCheck(uiFalse);
		}
	}
	else
	{
		pHItem->SetCheck(uiFalse);
	}
}
void CListExUI::DoEvent(TEventUI& event)
{
	if (event.Type == UIEVENT_BUTTONDOWN)
	{
		HideEditAndComboCtrl();
	}

	CListUI::DoEvent(event);
}
void CListExUI::SetColumItemColor(int nIndex, int nColum, CDuiColor iBKColor)
{
	CControlUI* p = GetItemAt(nIndex);
	CListTextExtElementUI* pLItem = static_cast<CListTextExtElementUI*>(p->GetInterface(_T("ListTextExElement")));
	if( pLItem != NULL) 
	{
		CDuiColor iTextBkColor = iBKColor;
		pLItem->SetColumItemColor(nColum, iTextBkColor);
	}
}

uiBool CListExUI::GetColumItemColor(int nIndex, int nColum, CDuiColor& iBKColor)
{
	CControlUI* p = GetItemAt(nIndex);
	CListTextExtElementUI* pLItem = static_cast<CListTextExtElementUI*>(p->GetInterface(_T("ListTextExElement")));
	if( pLItem == NULL) 
	{
		return uiFalse;
	}
	pLItem->GetColumItemColor(nColum, iBKColor);
	return uiTrue;
}

/////////////////////////////////////////////////////////////////////////////////////
//
//
IMPLEMENT_DUICONTROL(CListContainerHeaderItemUI)

CListContainerHeaderItemUI::CListContainerHeaderItemUI() : 
	m_bEditable(uiFalse),m_bComboable(uiFalse),m_bCheckBoxable(uiFalse),m_bChecked(uiFalse),m_pOwner(NULL)
{
	m_bDragable = true;
	m_iSepWidth = 4;
	m_uTextStyle = DT_VCENTER | DT_CENTER | DT_SINGLELINE;
	SetTextPadding(CDuiRect(2, 0, 2, 0));
	SetMinWidth(16);
}

LPCTSTR CListContainerHeaderItemUI::GetClass() const
{
	return _T("ListContainerHeaderItem");
}

LPVOID CListContainerHeaderItemUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, _T("ListContainerHeaderItem")) == 0 ) return this;
	return CContainerUI::GetInterface(pstrName);
}

UINT CListContainerHeaderItemUI::GetControlFlags() const
{
	if( IsEnabled() && m_iSepWidth != 0 ) return UIFLAG_SETCURSOR;
	else return 0;
}

bool CListContainerHeaderItemUI::IsHeaderDragEnable() const
{
	return m_bDragable;
}

void CListContainerHeaderItemUI::SetHeaderDragEnable(bool bDragable)
{
	m_bDragable = bDragable;
	if ( !m_bDragable ) SetCaptureState(false);
}

CDuiString CListContainerHeaderItemUI::GetSepImage() const
{
	return GetImageString(m_pSepImage);
}

void CListContainerHeaderItemUI::SetSepImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pSepImage, pStrImage);
}

void CListContainerHeaderItemUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("dragable")) == 0 ) SetHeaderDragEnable(_tcsicmp(pstrValue, _T("true")) == 0);
	else if( _tcsicmp(pstrName, _T("sepwidth")) == 0 ) SetSepWidth(_ttoi(pstrValue));		
	else if( _tcsicmp(pstrName, _T("sepimage")) == 0 ) SetSepImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("editable")) == 0 ) SetColumeEditable(_tcsicmp(pstrValue, _T("true")) == 0);
	else if( _tcsicmp(pstrName, _T("comboable")) == 0 ) SetColumeComboable(_tcsicmp(pstrValue, _T("true")) == 0);
	else if( _tcsicmp(pstrName, _T("checkable")) == 0 ) SetColumeCheckable(_tcsicmp(pstrValue, _T("true")) == 0);
	else if( _tcsicmp(pstrName, _T("checkboxwidth")) == 0 ) SetCheckBoxWidth(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("checkboxheight")) == 0 ) SetCheckBoxHeight(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("checkboxnormalimage")) == 0 ) SetCheckBoxNormalImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("checkboxhotimage")) == 0 ) SetCheckBoxHotImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("checkboxpushedimage")) == 0 ) SetCheckBoxPushedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("checkboxfocusedimage")) == 0 ) SetCheckBoxFocusedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("checkboxdisabledimage")) == 0 ) SetCheckBoxDisabledImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("checkboxselectedimage")) == 0 ) SetCheckBoxSelectedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("checkboxforeimage")) == 0 ) SetCheckBoxForeImage(pstrValue);

	else CContainerUI::SetAttribute(pstrName, pstrValue);
}

void CListContainerHeaderItemUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pParent != NULL ) m_pParent->DoEvent(event);
		else CContainerUI::DoEvent(event);
		return;
	}

	//CheckBoxAble
	if (m_bCheckBoxable)
	{
		CDuiRect rcCheckBox;
		GetCheckBoxRect(rcCheckBox);

		if( event.Type == UIEVENT_BUTTONDOWN || event.Type == UIEVENT_DBLCLICK )
		{
			if( rcCheckBox.PtInRect(event.ptMouse)) 
			{
				SetCaptureState(true);
				SetPushedState(true);
				Invalidate();
			}
		}
		else if( event.Type == UIEVENT_MOUSEMOVE )
		{
			if( m_uCheckBoxState.IsCapture() ) 
			{
				if( rcCheckBox.PtInRect(event.ptMouse)) 
					m_uCheckBoxState.SetPushed(true);
				else 
					m_uCheckBoxState.SetPushed(false);
				Invalidate();
			}
			else if( rcCheckBox.PtInRect(event.ptMouse)) 
			{
				m_uCheckBoxState.SetHot(true);
				Invalidate();
			}
			else
			{
				m_uCheckBoxState.SetHot(false);
				Invalidate();
			}
		}
		else if( event.Type == UIEVENT_BUTTONUP )
		{
			if( m_uCheckBoxState.IsCapture() )
			{
				if( rcCheckBox.PtInRect(event.ptMouse)) 
				{
					SetCheck(!GetCheck());
					CContainerUI* pOwner = (CContainerUI*)m_pParent;
					if (pOwner)
					{
						m_pManager->SendNotify(this, DUI_MSGTYPE_LISTHEADITEMCHECKED, pOwner->GetItemIndex(this), m_bChecked);
					}

				}
				m_uCheckBoxState.SetPushed(false);
				m_uCheckBoxState.SetCapture(false);
				Invalidate();
			}
			else if( rcCheckBox.PtInRect(event.ptMouse)) 
			{

			}
		}
		else if( event.Type == UIEVENT_MOUSEENTER )
		{
			if( rcCheckBox.PtInRect(event.ptMouse)) 
			{
				m_uCheckBoxState.SetHot(true);
				Invalidate();
			}
		}
		else if( event.Type == UIEVENT_MOUSELEAVE )
		{
			m_uCheckBoxState.SetHot(false);
			Invalidate();
		}
	}

	if( event.Type == UIEVENT_SETFOCUS ) 
	{
		Invalidate();
	}
	if( event.Type == UIEVENT_KILLFOCUS ) 
	{
		Invalidate();
	}
	if( event.Type == UIEVENT_BUTTONDOWN || event.Type == UIEVENT_DBLCLICK )
	{
		if( !IsEnabled() ) return;
		CDuiRect rcSeparator = GetThumbRect();
		if (m_iSepWidth>=0)
			rcSeparator.Inflate(4, 0, 0, 0);
		else
			rcSeparator.Inflate(0, 0, 4, 0);
		if( rcSeparator.PtInRect(event.ptMouse)) 
		{
			if( IsHeaderDragEnable() ) {
				SetCaptureState(true);
				m_ptLastMouse = event.ptMouse;
			}
		}
		else {
			SetCaptureState(true);
			m_pManager->SendNotify(this, DUI_MSGTYPE_LISTHEADERCLICK);
			Invalidate();
		}
		return;
	}
	if( event.Type == UIEVENT_BUTTONUP )
	{
		if( IsCaptureState() ) {
			SetCaptureState(false);
			if( GetParent() ) 
				GetParent()->NeedParentUpdate();
		}
		else if( IsPushedState() ) {
			SetPushedState(false);
			Invalidate();
		}
		return;
	}
	if( event.Type == UIEVENT_MOUSEMOVE )
	{
		if( IsCaptureState() ) {
			CDuiRect rc = m_rcItem;
			if( m_iSepWidth >= 0 ) {
				rc.right -= m_ptLastMouse.x - event.ptMouse.x;
			}
			else {
				rc.left -= m_ptLastMouse.x - event.ptMouse.x;
			}

			if( rc.GetWidth() > GetMinWidth() ) {
				m_cxyFixed.cx = rc.GetWidth();
				m_ptLastMouse = event.ptMouse;
				if( GetParent() ) 
					GetParent()->NeedParentUpdate();
			}
		}
		return;
	}
	if( event.Type == UIEVENT_SETCURSOR )
	{
		CDuiRect rcSeparator = GetThumbRect();
		if (m_iSepWidth>=0)
			rcSeparator.Inflate(4, 0, 0, 0);
		else
			rcSeparator.Inflate(0, 0, 4, 0);
		if( IsEnabled() && IsHeaderDragEnable() && rcSeparator.PtInRect(event.ptMouse) ) {
			GetManager()->SetCursor(DUI_SIZEWE);
			return;
		}
	}
	if( event.Type == UIEVENT_MOUSEENTER )
	{
		if( IsEnabled() ) {
			SetHotState(true);
			Invalidate();
		}
		return;
	}
	if( event.Type == UIEVENT_MOUSELEAVE )
	{
		if( IsEnabled() ) {
			SetHotState(false);
			Invalidate();
		}
		return;
	}
	CContainerUI::DoEvent(event);
}

CDuiSize CListContainerHeaderItemUI::EstimateSize(CDuiSize szAvailable)
{
	if( GetFixedHeight() == 0 ) return CDuiSize(GetFixedWidth(), GetFontHeight() + LogicalToPixel(14));
	return CContainerUI::EstimateSize(szAvailable);
}

CDuiRect CListContainerHeaderItemUI::GetThumbRect(bool bUseNew) const
{
	if( m_iSepWidth >= 0 ) return CDuiRect(m_rcItem.right - m_iSepWidth, m_rcItem.top, m_rcItem.right, m_rcItem.bottom);
	else return CDuiRect(m_rcItem.left, m_rcItem.top, m_rcItem.left - m_iSepWidth, m_rcItem.bottom);
}

void CListContainerHeaderItemUI::PaintStatusImage(UIRender *pRender)
{
	CControlUI::PaintStatusImage(pRender);

	if( m_pSepImage != NULL ) 
	{
		CDuiRect rcThumb = GetThumbRect();
		rcThumb.Offset(-m_rcItem.left, -m_rcItem.top);
		m_pSepImage->SetDest(rcThumb);
		DrawImage(pRender, m_pSepImage);
	}

	if(m_bCheckBoxable)
	{
		if( m_uCheckBoxState.IsSelected() ) {
			if( m_pCheckBoxSelectedImage != NULL ) {
				if( !DrawCheckBoxImage(pRender, m_pCheckBoxSelectedImage) ) {}
				else goto Label_ForeImage;
			}
		}

		if( !IsEnabled() ) {
			if( m_pCheckBoxDisabledImage != NULL ) {
				if( !DrawCheckBoxImage(pRender, m_pCheckBoxDisabledImage) ) {}
				else return;
			}
		}
		else if( m_uCheckBoxState.IsPushed() ) {
			if( m_pCheckBoxPushedImage != NULL ) {
				if( !DrawCheckBoxImage(pRender, m_pCheckBoxPushedImage) ) {}
				else return;
			}
		}
		else if( m_uCheckBoxState.IsHot()  ) {
			if( m_pCheckBoxHotImage != NULL ) {
				if( !DrawCheckBoxImage(pRender, m_pCheckBoxHotImage) ) {}
				else return;
			}
		}
		else if( IsFocused()  ) {
			if( m_pCheckBoxFocusedImage != NULL ) {
				if( !DrawCheckBoxImage(pRender, m_pCheckBoxFocusedImage) ) {}
				else return;
			}
		}

		if( m_pCheckBoxNormalImage != NULL ) {
			if( !DrawCheckBoxImage(pRender, m_pCheckBoxNormalImage) ) {}
			else return;
		}

Label_ForeImage:
		if( m_pCheckBoxForeImage != NULL ) {
			if( !DrawCheckBoxImage(pRender, m_pCheckBoxForeImage) ) {}
		}
	}
}

void CListContainerHeaderItemUI::PaintText(UIRender *pRender)
{
	if( m_dwTextColor.IsTransparent() ) m_dwTextColor = m_pManager->GetDefaultFontColor();

	CDuiRect rcText = m_rcItem;
	rcText.SetPadding(m_rcTextPadding);
	if (m_bCheckBoxable) {
		CDuiRect rcCheck;
		GetCheckBoxRect(rcCheck);
		rcText.left += rcCheck.GetWidth();
	}

	CDuiString sText = GetText();
	if( sText.IsEmpty() ) return;

	
		pRender->DrawText(rcText, GetTextPadding(), sText, m_dwTextColor, \
		GetRuntimeFont(), DT_SINGLELINE | m_uTextStyle);
}

uiBool CListContainerHeaderItemUI::GetColumeEditable()
{
	return m_bEditable;
}

void CListContainerHeaderItemUI::SetColumeEditable(uiBool bEnable)
{
	m_bEditable = bEnable;
}

uiBool CListContainerHeaderItemUI::GetColumeComboable()
{
	return m_bComboable;
}

void CListContainerHeaderItemUI::SetColumeComboable(uiBool bEnable)
{
	m_bComboable = bEnable;
}

uiBool CListContainerHeaderItemUI::GetColumeCheckable()
{
	return m_bCheckBoxable;
}
void CListContainerHeaderItemUI::SetColumeCheckable(uiBool bEnable)
{
	m_bCheckBoxable = bEnable;
}
void CListContainerHeaderItemUI::SetCheck(uiBool bCheck)
{
	if( m_bChecked == bCheck ) return;
	m_bChecked = bCheck;
	m_uCheckBoxState.SetSelected(m_bChecked == uiTrue);
	Invalidate();
}

uiBool CListContainerHeaderItemUI::GetCheck()
{
	return m_bChecked;
}
uiBool CListContainerHeaderItemUI::DrawCheckBoxImage(UIRender *pRender, UIImageAttr* pAttr)
{
	CDuiRect rcCheckBox;
	GetCheckBoxRect(rcCheckBox);
	return pRender->DrawImage(rcCheckBox, m_rcPaint, pAttr);
}
CDuiString CListContainerHeaderItemUI::GetCheckBoxNormalImage()
{
	return m_pCheckBoxNormalImage != NULL ? m_pCheckBoxNormalImage->GetAttrString() : CDuiString();
}

void CListContainerHeaderItemUI::SetCheckBoxNormalImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxNormalImage, pStrImage);
}

CDuiString CListContainerHeaderItemUI::GetCheckBoxHotImage()
{
	return m_pCheckBoxHotImage != NULL ? m_pCheckBoxHotImage->GetAttrString() : CDuiString();
}

void CListContainerHeaderItemUI::SetCheckBoxHotImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxHotImage, pStrImage);
}

CDuiString CListContainerHeaderItemUI::GetCheckBoxPushedImage()
{
	return m_pCheckBoxPushedImage != NULL ? m_pCheckBoxPushedImage->GetAttrString() : CDuiString();
}

void CListContainerHeaderItemUI::SetCheckBoxPushedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxPushedImage, pStrImage);
}

CDuiString CListContainerHeaderItemUI::GetCheckBoxFocusedImage()
{
	return m_pCheckBoxFocusedImage != NULL ? m_pCheckBoxFocusedImage->GetAttrString() : CDuiString();
}

void CListContainerHeaderItemUI::SetCheckBoxFocusedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxFocusedImage, pStrImage);
}

CDuiString CListContainerHeaderItemUI::GetCheckBoxDisabledImage()
{
	return m_pCheckBoxDisabledImage != NULL ? m_pCheckBoxDisabledImage->GetAttrString() : CDuiString();
}

void CListContainerHeaderItemUI::SetCheckBoxDisabledImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxDisabledImage, pStrImage);
}
CDuiString CListContainerHeaderItemUI::GetCheckBoxSelectedImage()
{
	return m_pCheckBoxSelectedImage != NULL ? m_pCheckBoxSelectedImage->GetAttrString() : CDuiString();
}

void CListContainerHeaderItemUI::SetCheckBoxSelectedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxSelectedImage, pStrImage);
}
CDuiString CListContainerHeaderItemUI::GetCheckBoxForeImage()
{
	return m_pCheckBoxForeImage != NULL ? m_pCheckBoxForeImage->GetAttrString() : CDuiString();
}

void CListContainerHeaderItemUI::SetCheckBoxForeImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxForeImage, pStrImage);
}
int CListContainerHeaderItemUI::GetCheckBoxWidth() const
{
	return m_cxyCheckBox.cx;
}

void CListContainerHeaderItemUI::SetCheckBoxWidth(int cx)
{
	if( cx < 0 ) return; 
	m_cxyCheckBox.cx = cx;
}

int CListContainerHeaderItemUI::GetCheckBoxHeight()  const 
{
	return m_cxyCheckBox.cy;
}

void CListContainerHeaderItemUI::SetCheckBoxHeight(int cy)
{
	if( cy < 0 ) return; 
	m_cxyCheckBox.cy = cy;
}
void CListContainerHeaderItemUI::GetCheckBoxRect(CDuiRect &rc)
{
	int nItemHeight = m_rcItem.GetHeight();
	int left = m_rcItem.left + 6;
	int top = m_rcItem.top + (nItemHeight - GetCheckBoxHeight()) / 2;
	rc.SetRect(left, top, left + GetCheckBoxWidth(), top + GetCheckBoxHeight());
}

void CListContainerHeaderItemUI::SetOwner(CContainerUI* pOwner)
{
	m_pOwner = pOwner;
}
CContainerUI* CListContainerHeaderItemUI::GetOwner()
{
	return m_pOwner;
}
/////////////////////////////////////////////////////////////////////////////////////
//
//
IMPLEMENT_DUICONTROL(CListTextExtElementUI)

CListTextExtElementUI::CListTextExtElementUI() : 
m_nLinks(0), m_nHoverLink(-1), m_pOwner(NULL),m_uCheckBoxState(0),m_bChecked(uiFalse)
{
	memset(&ColumCorlorArray, 0, sizeof(ColumCorlorArray));
}

CListTextExtElementUI::~CListTextExtElementUI()
{
	CDuiString* pText;
	for( int it = 0; it < m_aTexts.GetSize(); it++ ) {
		pText = static_cast<CDuiString*>(m_aTexts[it]);
		if( pText ) delete pText;
	}
	m_aTexts.Empty();
}

LPCTSTR CListTextExtElementUI::GetClass() const
{
	return _T("ListTextExElement");
}

LPVOID CListTextExtElementUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, _T("ListTextExElement")) == 0 ) return static_cast<CListTextExtElementUI*>(this);
	return CListLabelElementUI::GetInterface(pstrName);
}

UINT CListTextExtElementUI::GetControlFlags() const
{
	return UIFLAG_WANTRETURN | ( (IsEnabled() && m_nLinks > 0) ? UIFLAG_SETCURSOR : 0);
}

CDuiString CListTextExtElementUI::GetText(int iIndex) const
{
	CDuiString* pText = static_cast<CDuiString*>(m_aTexts.GetAt(iIndex));
	if( pText ) return pText->GetData();
	return CDuiString();
}

void CListTextExtElementUI::SetText(int iIndex, LPCTSTR pstrText)
{
	if( m_pOwner == NULL ) return;
	TListInfoUI* pInfo = m_pOwner->GetListInfo();
	if( iIndex < 0 || iIndex >= pInfo->nColumns ) return;
	while( m_aTexts.GetSize() < pInfo->nColumns ) { m_aTexts.Add(NULL); }

	CDuiString* pText = static_cast<CDuiString*>(m_aTexts[iIndex]);
	if( (pText == NULL && pstrText == NULL) || (pText && *pText == pstrText) ) return;

	if ( pText )
		pText->Assign(pstrText);
	else
		m_aTexts.SetAt(iIndex, new CDuiString(pstrText));
	Invalidate();
}

void CListTextExtElementUI::SetOwner(CControlUI* pOwner)
{
	CListElementUI::SetOwner(pOwner);
	m_pOwner = static_cast<CListUI*>(pOwner->GetInterface(_T("List")));
}

CDuiString* CListTextExtElementUI::GetLinkContent(int iIndex)
{
	if( iIndex >= 0 && iIndex < m_nLinks ) return &m_sLinks[iIndex];
	return NULL;
}

void CListTextExtElementUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pOwner != NULL ) m_pOwner->DoEvent(event);
		else CListLabelElementUI::DoEvent(event);
		return;
	}

	// When you hover over a link
	if( event.Type == UIEVENT_SETCURSOR ) {
		for( int i = 0; i < m_nLinks; i++ ) {
			if( m_rcLinks[i].PtInRect(event.ptMouse) ) {
				GetManager()->SetCursor(DUI_HAND);
				return;
			}
		}      
	}
	if( event.Type == UIEVENT_BUTTONUP && IsEnabled() ) {
		for( int i = 0; i < m_nLinks; i++ ) {
			if( m_rcLinks[i].PtInRect(event.ptMouse) ) {
				m_pManager->SendNotify(this, DUI_MSGTYPE_LINK, i);
				return;
			}
		}
	}
	if( m_nLinks > 0 && event.Type == UIEVENT_MOUSEMOVE ) {
		int nHoverLink = -1;
		for( int i = 0; i < m_nLinks; i++ ) {
			if( m_rcLinks[i].PtInRect(event.ptMouse) ) {
				nHoverLink = i;
				break;
			}
		}

		if(m_nHoverLink != nHoverLink) {
			Invalidate();
			m_nHoverLink = nHoverLink;
		}
	}
	if( m_nLinks > 0 && event.Type == UIEVENT_MOUSELEAVE ) {
		if(m_nHoverLink != -1) {
			Invalidate();
			m_nHoverLink = -1;
		}
	}

	//检查是否需要显示编辑框或者组合框	
	CListExUI * pListCtrl = (CListExUI *)m_pOwner;
	int nColum = HitTestColum(event.ptMouse);
	if(event.Type == UIEVENT_BUTTONDOWN && m_pOwner->IsFocused())
	{
		CDuiRect rc;
		if (nColum >= 0)
		{
			GetColumRect(nColum, rc);
			rc.Inflate(-2, -2);
		}

		pListCtrl->OnListItemClicked(GetIndex(), nColum, &rc, GetText(nColum));
	}

	//检查是否需要显示CheckBox
	TListInfoUI* pInfo = m_pOwner->GetListInfo();
	for( int i = 0; i < pInfo->nColumns; i++ )
	{
		if (pListCtrl->CheckColumCheckBoxable(i))
		{
			CDuiRect rcCheckBox;
			GetCheckBoxRect(i, rcCheckBox);

			if( event.Type == UIEVENT_BUTTONDOWN || event.Type == UIEVENT_DBLCLICK )
			{
				if( rcCheckBox.PtInRect(event.ptMouse)) 
				{
					m_uCheckBoxState |= UISTATE_PUSHED | UISTATE_CAPTURED;
					Invalidate();
				}
			}
			else if( event.Type == UIEVENT_MOUSEMOVE )
			{
				if( (m_uCheckBoxState & UISTATE_CAPTURED) != 0 ) 
				{
					if( rcCheckBox.PtInRect(event.ptMouse)) 
						m_uCheckBoxState |= UISTATE_PUSHED;
					else 
						m_uCheckBoxState &= ~UISTATE_PUSHED;
					Invalidate();
				}
			}
			else if( event.Type == UIEVENT_BUTTONUP )
			{
				if( (m_uCheckBoxState & UISTATE_CAPTURED) != 0 )
				{
					if( rcCheckBox.PtInRect(event.ptMouse)) 
					{
						SetCheck(!GetCheck());
						if (m_pManager)
						{
							m_pManager->SendNotify(this, DUI_MSGTYPE_LISTITEMCHECKED, MAKEWPARAM(GetIndex(), 0), m_bChecked);
						}
					}
					m_uCheckBoxState &= ~(UISTATE_PUSHED | UISTATE_CAPTURED);
					Invalidate();
				}
			}
			else if( event.Type == UIEVENT_MOUSEENTER )
			{
				if( rcCheckBox.PtInRect(event.ptMouse)) 
				{
					m_uCheckBoxState |= UISTATE_HOT;
					Invalidate();
				}
			}
			else if( event.Type == UIEVENT_MOUSELEAVE )
			{
				m_uCheckBoxState &= ~UISTATE_HOT;
				Invalidate();
			}
		}
	}

	CListLabelElementUI::DoEvent(event);
}

CDuiSize CListTextExtElementUI::EstimateSize(CDuiSize szAvailable)
{
	TListInfoUI* pInfo = NULL;
	if( m_pOwner ) pInfo = m_pOwner->GetListInfo();

	CDuiSize cXY(GetFixedWidth(), GetFixedHeight());
	if( cXY.cy == 0 && m_pManager != NULL && pInfo != NULL) 
	{
		UIFont* pItemFont = pInfo->pFont->GetFont(m_pManager);
		cXY.cy = (pItemFont ? pItemFont->GetHeight() : LogicalToPixel(12)) + LogicalToPixel(8);
		CDuiRect rcTextPadding = LogicalToPixelThickness(pInfo->rcTextPadding);
		cXY.Inflate(0, rcTextPadding.top + rcTextPadding.bottom);
	}

	return cXY;
}

void CListTextExtElementUI::DrawItemText(UIRender *pRender, const CDuiRect& rcItem)
{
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
	IListCallbackUI* pCallback = m_pOwner->GetTextCallback();
	//DUIASSERT(pCallback);
	//if( pCallback == NULL ) return;

	CListExUI * pListCtrl = (CListExUI *)m_pOwner;
	m_nLinks = 0;
	int nLinks = lengthof(m_rcLinks);
	for( int i = 0; i < pInfo->nColumns; i++ )
	{
		CDuiRect rcItem(pInfo->rcColumn[i].left, m_rcItem.top, pInfo->rcColumn[i].right, m_rcItem.bottom );

		CDuiColor iTextBkColor = 0;
		if (GetColumItemColor(i, iTextBkColor))
		{	
			pRender->DrawColor(rcItem, CDuiSize(0,0), iTextBkColor);
		}

		rcItem.SetPadding(pInfo->rcTextPadding);

		//检查是否需要显示CheckBox
		if (pListCtrl->CheckColumCheckBoxable(i))
		{
			CDuiRect rcCheckBox;
			GetCheckBoxRect(i, rcCheckBox);
			rcItem.left += rcCheckBox.GetWidth();
		}

		CDuiString strText;//不使用LPCTSTR，否则限制太多 by cddjr 2011/10/20
		if( pCallback ) strText = pCallback->GetItemText(this, m_iIndex, i);
		else strText.Assign(GetText(i));
		
		RefUIFont pFont;
		if(pInfo->pFont) pFont = pInfo->pFont->GetFont(GetManager());
		pRender->DrawText(rcItem, pInfo->rcTextPadding, strText.GetData(), iTextColor, \
		pFont, DT_SINGLELINE | pInfo->uTextStyle);

		m_nLinks += nLinks;
		nLinks = static_cast<int>(lengthof(m_rcLinks)) - m_nLinks; 
	}
	for( int i = m_nLinks; i < lengthof(m_rcLinks); i++ ) {
		memset(m_rcLinks + i, 0, sizeof(CDuiRect));
		((CDuiString*)(m_sLinks + i))->Empty();
	}
}
void CListTextExtElementUI::PaintStatusImage(UIRender *pRender)
{
	CListExUI * pListCtrl = (CListExUI *)m_pOwner;
	TListInfoUI* pInfo = m_pOwner->GetListInfo();
	for( int i = 0; i < pInfo->nColumns; i++ )
	{
		if (pListCtrl->CheckColumCheckBoxable(i))
		{
			CDuiRect rcCheckBox;
			GetCheckBoxRect(i, rcCheckBox);

			m_uCheckBoxState &= ~UISTATE_PUSHED;

			if( (m_uCheckBoxState & UISTATE_SELECTED) != 0 ) {
				if( m_pCheckBoxSelectedImage != NULL ) {
					if( !DrawCheckBoxImage(pRender, m_pCheckBoxSelectedImage, rcCheckBox) ) {}
					else goto Label_ForeImage;
				}
			}

			if( IsFocused() ) m_uCheckBoxState |= UISTATE_FOCUSED;
			else m_uCheckBoxState &= ~ UISTATE_FOCUSED;
			if( !IsEnabled() ) m_uCheckBoxState |= UISTATE_DISABLED;
			else m_uCheckBoxState &= ~ UISTATE_DISABLED;

			if( (m_uCheckBoxState & UISTATE_DISABLED) != 0 ) {
				if( m_pCheckBoxDisabledImage != NULL ) {
					if( !DrawCheckBoxImage(pRender, m_pCheckBoxDisabledImage, rcCheckBox) ) {}
					else return;
				}
			}
			else if( (m_uCheckBoxState & UISTATE_PUSHED) != 0 ) {
				if( m_pCheckBoxPushedImage != NULL ) {
					if( !DrawCheckBoxImage(pRender, m_pCheckBoxPushedImage, rcCheckBox) ) {}
					else return;
				}
			}
			else if( IsHotState() ) {
				if( m_pCheckBoxHotImage != NULL ) {
					if( !DrawCheckBoxImage(pRender, m_pCheckBoxHotImage, rcCheckBox) ) {}
					else return;
				}
			}
			else if( (m_uCheckBoxState & UISTATE_FOCUSED) != 0 ) {
				if( m_pCheckBoxFocusedImage != NULL ) {
					if( !DrawCheckBoxImage(pRender, m_pCheckBoxFocusedImage, rcCheckBox) ) {}
					else return;
				}
			}

			if( m_pCheckBoxNormalImage != NULL ) {
				if( !DrawCheckBoxImage(pRender, m_pCheckBoxNormalImage, rcCheckBox) ) {}
				else return;
			}

Label_ForeImage:
			if( m_pCheckBoxForeImage != NULL ) {
				if( !DrawCheckBoxImage(pRender, m_pCheckBoxForeImage, rcCheckBox) ) {}
			}
		}
	}
}
uiBool CListTextExtElementUI::DrawCheckBoxImage(UIRender *pRender, UIImageAttr* pAttr, CDuiRect& rcCheckBox)
{
	return pRender->DrawImage(rcCheckBox, m_rcPaint, pAttr);
}
void CListTextExtElementUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("checkboxwidth")) == 0 ) SetCheckBoxWidth(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("checkboxheight")) == 0 ) SetCheckBoxHeight(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("checkboxnormalimage")) == 0 ) SetCheckBoxNormalImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("checkboxhotimage")) == 0 ) SetCheckBoxHotImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("checkboxpushedimage")) == 0 ) SetCheckBoxPushedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("checkboxfocusedimage")) == 0 ) SetCheckBoxFocusedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("checkboxdisabledimage")) == 0 ) SetCheckBoxDisabledImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("checkboxselectedimage")) == 0 ) SetCheckBoxSelectedImage(pstrValue);
	else if( _tcsicmp(pstrName, _T("checkboxforeimage")) == 0 ) SetCheckBoxForeImage(pstrValue);
	else CListLabelElementUI::SetAttribute(pstrName, pstrValue);
}
CDuiString CListTextExtElementUI::GetCheckBoxNormalImage()
{
	return m_pCheckBoxNormalImage != NULL ? m_pCheckBoxNormalImage->GetAttrString() : CDuiString();
}

void CListTextExtElementUI::SetCheckBoxNormalImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxNormalImage, pStrImage);
}

CDuiString CListTextExtElementUI::GetCheckBoxHotImage()
{
	return m_pCheckBoxHotImage != NULL ? m_pCheckBoxHotImage->GetAttrString() : CDuiString();
}

void CListTextExtElementUI::SetCheckBoxHotImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxHotImage, pStrImage);
}

CDuiString CListTextExtElementUI::GetCheckBoxPushedImage()
{
	return m_pCheckBoxPushedImage != NULL ? m_pCheckBoxPushedImage->GetAttrString() : CDuiString();
}

void CListTextExtElementUI::SetCheckBoxPushedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxPushedImage, pStrImage);
}

CDuiString CListTextExtElementUI::GetCheckBoxFocusedImage()
{
	return m_pCheckBoxFocusedImage != NULL ? m_pCheckBoxFocusedImage->GetAttrString() : CDuiString();
}

void CListTextExtElementUI::SetCheckBoxFocusedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxFocusedImage, pStrImage);
}

CDuiString CListTextExtElementUI::GetCheckBoxDisabledImage()
{
	return m_pCheckBoxDisabledImage != NULL ? m_pCheckBoxDisabledImage->GetAttrString() : CDuiString();
}

void CListTextExtElementUI::SetCheckBoxDisabledImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxDisabledImage, pStrImage);
}
CDuiString CListTextExtElementUI::GetCheckBoxSelectedImage()
{
	return m_pCheckBoxSelectedImage != NULL ? m_pCheckBoxSelectedImage->GetAttrString() : CDuiString();
}

void CListTextExtElementUI::SetCheckBoxSelectedImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxSelectedImage, pStrImage);
}
CDuiString CListTextExtElementUI::GetCheckBoxForeImage()
{
	return m_pCheckBoxForeImage != NULL ? m_pCheckBoxForeImage->GetAttrString() : CDuiString();
}

void CListTextExtElementUI::SetCheckBoxForeImage(LPCTSTR pStrImage)
{
	SetImageAttr(m_pCheckBoxForeImage, pStrImage);
}

bool CListTextExtElementUI::DoPaint(UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl)
{
	if( !m_rcPaint.Intersect(rcPaint, m_rcItem) ) return true;
	DrawItemBk(pRender, m_rcItem);
	PaintStatusImage(pRender);
	DrawItemText(pRender, m_rcItem);
	return true;
}
void CListTextExtElementUI::GetCheckBoxRect(int nIndex, CDuiRect &rc)
{
	int nItemHeight = m_rcItem.GetHeight();
	int left = m_rcItem.left + 6;
	int top = m_rcItem.top + (nItemHeight - GetCheckBoxHeight()) / 2;
	rc.SetRect(left, top, left + GetCheckBoxWidth(), top + GetCheckBoxHeight());
}
int CListTextExtElementUI::GetCheckBoxWidth() const
{
	return m_cxyCheckBox.cx;
}

void CListTextExtElementUI::SetCheckBoxWidth(int cx)
{
	if( cx < 0 ) return; 
	m_cxyCheckBox.cx = cx;
}

int CListTextExtElementUI::GetCheckBoxHeight()  const 
{
	return m_cxyCheckBox.cy;
}

void CListTextExtElementUI::SetCheckBoxHeight(int cy)
{
	if( cy < 0 ) return; 
	m_cxyCheckBox.cy = cy;
}

void CListTextExtElementUI::SetCheck(uiBool bCheck)
{
	if( m_bChecked == bCheck ) return;
	m_bChecked = bCheck;
	if( m_bChecked ) m_uCheckBoxState |= UISTATE_SELECTED;
	else m_uCheckBoxState &= ~UISTATE_SELECTED;
	Invalidate();
}

uiBool  CListTextExtElementUI::GetCheck() const
{
	return m_bChecked;
}

int CListTextExtElementUI::HitTestColum(CDuiPoint ptMouse)
{
	TListInfoUI* pInfo = m_pOwner->GetListInfo();
	for( int i = 0; i < pInfo->nColumns; i++ )
	{
		CDuiRect rcItem(pInfo->rcColumn[i].left, m_rcItem.top, pInfo->rcColumn[i].right, m_rcItem.bottom);
		rcItem.SetPadding(pInfo->rcTextPadding);

		if( rcItem.PtInRect(ptMouse)) 
		{
			return i;
		}
	}
	return -1;
}

uiBool CListTextExtElementUI::CheckColumEditable(int nColum)
{
	return m_pOwner->CheckColumEditable(nColum);
}
void CListTextExtElementUI::GetColumRect(int nColum, CDuiRect &rc)
{
	TListInfoUI* pInfo = m_pOwner->GetListInfo();
	rc.SetRect(pInfo->rcColumn[nColum].left, m_rcItem.top,
		pInfo->rcColumn[nColum].right, m_rcItem.bottom);
}

void CListTextExtElementUI::SetColumItemColor(int nColum, CDuiColor iBKColor)
{
	ColumCorlorArray[nColum].bEnable = uiTrue;
	ColumCorlorArray[nColum].iBKColor = iBKColor;
	Invalidate();
}
uiBool CListTextExtElementUI::GetColumItemColor(int nColum, CDuiColor& iBKColor)
{
	if (!ColumCorlorArray[nColum].bEnable)
	{
		return uiFalse;
	}
	iBKColor = ColumCorlorArray[nColum].iBKColor;
	return uiTrue;
}

} // namespace DuiLib



