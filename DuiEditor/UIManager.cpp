#include "StdAfx.h"
#include "UIManager.h"

#include "DuiEditor.h"

CUIManager::CUIManager(void)
{
	m_nSplitterMode = SPLIT_UPDOWN;

	m_pDoc			= NULL;
	m_pDesignView	= NULL;
	m_pManager		= NULL;
	m_pUiWindow		= NULL;
	m_pUiTracker	= NULL;
	m_pTreeView		= NULL;
}


CUIManager::~CUIManager(void)
{
	
}

BOOL CUIManager::IsUiWindow(CDuiXmlNode node)
{
	if(CompareString(node.name(), "Window"))
		return TRUE;
	return FALSE;
}

CDuiXmlNode CUIManager::FindContainer(CDuiXmlNode node) //获取控件对应的容器
{
	CDuiXmlNode nodeContainner = node.parent();
	while (nodeContainner)
	{
		if(g_duiProp.IsContainerUI(nodeContainner))
		{
			return nodeContainner;
		}
		nodeContainner = nodeContainner.parent();
	}
	
	return CDuiXmlNode(GetUiFrom()->GetTag());
}

BOOL CUIManager::SelectItem(CDuiXmlNode node)
{
	CControlUI *pControlUI = (CControlUI *)node.get_tag();
//	if(!pControlUI)	return FALSE;
	return SelectItem(pControlUI);
}

BOOL CUIManager::SelectItem(CControlUI *pControl)
{
	if(!pControl)	
	{
		GetUiTracker()->RemoveAll();
		GetUiWindow()->InvalidateEx();
		return FALSE;
	}
	
	//往上回溯，碰到TabLayout都切换过来
	CControlUI *pControlTemp = pControl;
	CControlUI *pParent = pControl->GetParent();
	while(pParent)
	{
		CTabLayoutUI *pTabLayout = static_cast<CTabLayoutUI*>(pParent->GetInterface(DUI_CTR_TABLAYOUT));
		if(pTabLayout)
		{
			pTabLayout->SelectItem(pControlTemp);
		}
		pControlTemp = pParent;
		pParent = pParent->GetParent();
	}

	//判断当前按钮是否绑定了TabLayout 和 BindTabIndex
	if(pControl->GetInterface(DUI_CTR_BUTTON))
	{
		CButtonUI *pButton = static_cast<CButtonUI*>(pControl->GetInterface(DUI_CTR_BUTTON));
		CString strTabLayoutName = pButton->GetBindTabLayoutName().GetData();
		if(!strTabLayoutName.IsEmpty())
		{
			pButton->BindTriggerTabSel();
		}
// 		int nBindIndex = pButton->GetBindTabLayoutIndex();
// 		if(!strTabLayoutName.IsEmpty() && nBindIndex >= 0)
// 		{
// 			CTabLayoutUI *pTabLayout = dynamic_cast<CTabLayoutUI *>(GetManager()->FindControl(strTabLayoutName));
// 			if(pTabLayout)
// 			{
// 				pTabLayout->SelectItem(nBindIndex);
// 			}
// 		}
	}

	if(::GetKeyState(VK_CONTROL)>=0) //没有按下Ctrl键
	{	
		if(!GetUiTracker()->IsSelected(pControl))//当前点击的控件是未选中的
			GetUiTracker()->RemoveAll();
		else if(GetUiTracker()->m_pFocused == NULL || GetUiTracker()->m_pFocused->m_pControl != pControl) //当前点击的控件不是焦点控件
			GetUiTracker()->RemoveAll();
	}
	
	GetUiTracker()->Add(CDuiXmlNode(pControl->GetTag()), pControl->GetPos());
	
	GetUiWindow()->InvalidateEx();
	return TRUE;
}

void CUIManager::EnsureVisible(CDuiXmlNode node)
{
	CControlUI *pControlUI = (CControlUI *)node.get_tag();
	return EnsureVisible(pControlUI);
}

void CUIManager::EnsureVisible(CControlUI *pControl)
{
	if(!pControl) return;
	CDuiEditorViewDesign *pDesign = GetDesignView();
	if(!pDesign) return;

	CSize czSize = pDesign->GetTotalSize();
	CPoint ptScroll = pDesign->GetScrollPosition();
	CRect rcControl = pControl->GetPos();
	CRect rcClient;
	pDesign->GetClientRect(rcClient);
	rcClient += ptScroll;

//	InsertMsgV(_T("ScrollPosition.x=%d, ScrollPosition.y=%d, rcControl.left=%d, rcControl.top=%d, rcControl.right=%d, rcControl.bottom=%d, rcClient.left=%d, rcClient.top=%d, rcClient.right=%d, rcClient.bottom=%d"), 
//		ptScroll.x, ptScroll.y, rcControl.left, rcControl.top, rcControl.right, rcControl.bottom, rcClient.left, rcClient.top, rcClient.right, rcClient.bottom);

	CRect rcx;
	if(rcx.IntersectRect(rcControl, rcClient))
		return;

	if(rcControl.bottom <= rcClient.top)
	{
		int offset = rcClient.top - rcControl.bottom;
		ptScroll.y -= offset;
		ptScroll.y -= rcControl.Height();
		if(pDesign->IsViewRuleBar()) ptScroll.y -= RULEBAR_SIZE_Y;
		if(ptScroll.y < 0) ptScroll.y = 0;
	}
	else if(rcControl.top >= rcClient.bottom)
	{
		int offset = rcControl.top - rcClient.bottom;
		ptScroll.y += offset;
		ptScroll.y += rcControl.Height();
		if(pDesign->IsViewRuleBar()) ptScroll.y += RULEBAR_SIZE_Y;
		if(ptScroll.y > czSize.cy) ptScroll.y = czSize.cy;
	}

	if(rcControl.right <= rcClient.left)
	{
		int offset = rcClient.left - rcControl.right;
		ptScroll.x -= offset;
		ptScroll.x -= rcControl.Width();
		if(pDesign->IsViewRuleBar()) ptScroll.x -= RULEBAR_SIZE_X;
		if(ptScroll.x < 0) ptScroll.x = 0;
	}
	else if(rcControl.left >= rcClient.right)
	{
		int offset = rcControl.left - rcClient.right;
		ptScroll.x += offset;
		ptScroll.x += rcControl.Width();
		if(pDesign->IsViewRuleBar()) ptScroll.x += RULEBAR_SIZE_X;
		if(ptScroll.x > czSize.cy) ptScroll.x = czSize.cx;
	}

	pDesign->ScrollToPosition(ptScroll);
}

BOOL CUIManager::UpdateControlUI(CControlUI *pControl)
{
	CDuiXmlNode nodeControl(pControl->GetTag());

	CDuiXmlNode nodeContainer = FindContainer(nodeControl);
	CContainerUI *pContainerUI = (CContainerUI *)nodeContainer.get_tag();
	if(pContainerUI != NULL)
	{
		pContainerUI->SetPos(pContainerUI->GetPos());
		pContainerUI->NeedUpdate();
	}
	else
	{
		pControl->SetPos(pControl->GetPos());
		pControl->NeedUpdate();
	}
	GetUiTracker()->UpdateRect(nodeControl);
	GetUiWindow()->InvalidateEx();

	//改动属性之后，即时刷新xml
	/*
	if(GetCodeView())
	{
		CLockWindowUpdate lock(GetCodeView());
		GetCodeView()->LoadDocument();
		GetCodeView()->SelectXmlNode(pControl);
	}
	*/
	return TRUE;
}

//从xml中获取pos参数，由于dpi的原因，这类数值直接从xml中获得
//按照CContolUI::SetAttribute()解析顺序, pos先解析, 然后width,height。也就是width,height会覆盖pos大小。
CDuiRect CUIManager::GetRectFromXml(CDuiXmlNode node)
{
	CDuiXmlAttribute attrPos = node.attribute("pos");
	CDuiXmlAttribute attrWidth = node.attribute("width");
	CDuiXmlAttribute attrHeight = node.attribute("height");

	CDuiRect rc = CDuiRect(attrPos.as_string("0,0,0,0"));
	if(attrWidth)
	{
		rc.right = rc.left + attrWidth.as_int();
	}
	if(attrHeight)
	{
		rc.bottom = rc.top + attrHeight.as_int();
	}
	return rc;
}

BOOL CUIManager::UpdateControlPos(CDuiXmlNode node, CRect rect, BOOL bUpdateWithHeight)
{
	CControlUI *pControl = (CControlUI *)node.get_tag();
	if(!pControl)	return FALSE;

	//改变主窗口大小
	if(pControl == GetUiFrom()) 
	{
		SetUIFormWindowSize(rect.Width(), rect.Height());

		CString temp;
		temp.Format(_T("%d,%d"), rect.Width(), rect.Height());
		g_duiProp.AddAttribute(node, _T("size"), temp, this);
		return TRUE;
	}

	CDuiRect rc = rect;
	//float控件
	if(pControl->IsFloat())
	{
// 		CRect rcParent = pControl->GetParent()->GetPos();
// 		CRect rcControl;
// 		rcControl.left = rect.left - rcParent.left;
// 		rcControl.right = rcControl.left + rect.Width();
// 		rcControl.top = rect.top - rcParent.top;//rcParent.top - rect.top;//rect.top - rcParent.top;
// 		rcControl.bottom = rcControl.top + rect.Height();

		CRect rcParent = pControl->GetParent()->GetPos();
		pControl->GetManager()->GetDPIObj()->ScaleRectBack(rcParent);
		rc.left = rect.left - rcParent.left;
		rc.right = rc.left + rect.Width();
		rc.top = rect.top - rcParent.top;//rcParent.top - rect.top;//rect.top - rcParent.top;
		rc.bottom = rc.top + rect.Height();
	}
	else
	{
		rc.ResetOffset();
	}
	/*
	//float控件
	if(pControl->IsFloat())
	{
		if(!pControl->GetParent())	return FALSE;

		CRect rcParent = pControl->GetParent()->GetPos();
		CRect rcControl;
		rcControl.left = rect.left - rcParent.left;
		rcControl.right = rcControl.left + rect.Width();
		rcControl.top = rect.top - rcParent.top;//rcParent.top - rect.top;//rect.top - rcParent.top;
		rcControl.bottom = rcControl.top + rect.Height();

		pControl->SetAttribute(_T("pos"), RectToString(rcControl)); //不能调用pControl->SetPos();
		UpdateControlUI(pControl);

		CRect rcNewPos = rcControl; //pControl->GetPos();
		g_duiProp.AddAttribute(node, _T("pos"), rcNewPos, this);
		if(bUpdateWithHeight)
		{
			g_duiProp.AddAttribute(node, _T("width"), rcNewPos.Width(), this);
			g_duiProp.AddAttribute(node, _T("height"), rcNewPos.Height(), this);
		}

		return TRUE;
	}

	//非float控件比较特殊, UI库自动布局.
	CDuiRect rcDoc(node.attribute("pos").as_string("0,0,0,0"));
	rcDoc.left = 0;
	rcDoc.right = rect.Width();
	rcDoc.top = 0;
	rcDoc.bottom = rect.Height();
	*/
	pControl->SetAttribute(_T("pos"), rc.ToString());	//不能调用pControl->SetPos();
	UpdateControlUI(pControl);

	if(bUpdateWithHeight)
	{
		g_duiProp.AddAttribute(node, _T("pos"), rc, this);
		g_duiProp.AddAttribute(node, _T("width"), rc.GetWidth(), this);
		g_duiProp.AddAttribute(node, _T("height"), rc.GetHeight(), this);
	}
	return TRUE;
}


BOOL CUIManager::UpdateControlWidth(CDuiXmlNode node, int width)
{
	CControlUI *pControl = (CControlUI *)node.get_tag();
	if(!pControl)	return FALSE;

	//改变主窗口大小
	if(pControl == GetUiFrom()) 
	{
		SIZE szForm = GetUiFrom()->GetInitSize();
		szForm.cx = width;
		SetUIFormWindowSize(szForm.cx, szForm.cy);

		CString temp;
		temp.Format(_T("%d,%d"), szForm.cx, szForm.cy);
		g_duiProp.AddAttribute(node, _T("size"), temp, this);
		return TRUE;
	}


	CDuiRect rc = GetRectFromXml(node);
	rc.right = rc.left + width;
	/*
	if(pControl->IsFloat())
	{
		CRect rc = pControl->GetPos();
		rc.right = rc.left + width;
		return UpdateControlPos(node, rc);
	}

	//非float控件比较特殊, UI库自动布局.
	CDuiRect rcDoc;
	CDuiXmlAttribute attrPos = node.attribute("pos");
	CDuiXmlAttribute attrWidth = node.attribute("width");
	CDuiXmlAttribute attrHeight = node.attribute("height");
	if(attrPos)
	{
		rcDoc = CDuiRect(attrPos.as_string("0,0,0,0"));
		rcDoc.right = width;
	}
	else
	{
		rcDoc.left = 0; rcDoc.right = width;
		//rcDoc.top = 0;	rcDoc.bottom = pControl->GetFixedHeight();
		rcDoc.top = 0;	rcDoc.bottom = attrHeight.as_int();
	}
	*/
	pControl->SetAttribute(_T("pos"), rc.ToString());	//不能调用pControl->SetPos();
	UpdateControlUI(pControl);

	g_duiProp.AddAttribute(node, _T("pos"), rc, this);
	g_duiProp.AddAttribute(node, _T("width"), rc.GetWidth(), this);
	g_duiProp.AddAttribute(node, _T("height"), rc.GetHeight(), this);
	return TRUE;
}

BOOL CUIManager::UpdateControlHeight(CDuiXmlNode node, int height)
{
	CControlUI *pControl = (CControlUI *)node.get_tag();
	if(!pControl)	return FALSE;

	//改变主窗口大小
	if(pControl == GetUiFrom()) 
	{
		SIZE szForm = GetUiFrom()->GetInitSize();
		szForm.cy = height;
		SetUIFormWindowSize(szForm.cx, szForm.cy);

		CString temp;
		temp.Format(_T("%d,%d"), szForm.cx, szForm.cy);
		g_duiProp.AddAttribute(node, _T("size"), temp, this);
		return TRUE;
	}

	CDuiRect rc = GetRectFromXml(node);
	rc.bottom = rc.top + height;

/*
	if(pControl->IsFloat())
	{
		CRect rc = pControl->GetPos();
		rc.bottom = rc.top + height;
		return UpdateControlPos(node, rc);
	}

	//非float控件比较特殊, UI库自动布局.
	CDuiRect rcDoc;
	CDuiXmlAttribute attrPos = node.attribute("pos");
	CDuiXmlAttribute attrWidth = node.attribute("width");
	CDuiXmlAttribute attrHeight = node.attribute("height");
	if(attrPos)
	{
		rcDoc = CDuiRect(attrPos.as_string("0,0,0,0"));
		rcDoc.bottom = height;
	}
	else
	{
		rcDoc.left = 0; rcDoc.right = attrWidth.as_int();
		rcDoc.top = 0;	rcDoc.bottom = height;
	}
	*/

	pControl->SetAttribute(_T("pos"), rc.ToString());	//不能调用pControl->SetPos();
	UpdateControlUI(pControl);

	g_duiProp.AddAttribute(node, _T("pos"), rc, this);
	g_duiProp.AddAttribute(node, _T("width"), rc.GetWidth(),	this);
	g_duiProp.AddAttribute(node, _T("height"), rc.GetHeight(),	this);
	return TRUE;
}

BOOL CUIManager::UpdateControlUI(CDuiXmlNode node)
{
	CControlUI *pControl = (CControlUI *)node.get_tag();
	if(pControl)
	{
		for (CDuiXmlAttribute attr=node.first_attribute(); attr; attr=attr.next_attribute())
		{
			pControl->SetAttribute(attr.name(), attr.value());
		}

		return UpdateControlUI(pControl);
	}
	return FALSE;
}

BOOL CUIManager::UpdateControlUI(CDuiXmlNode node, CDuiXmlAttribute attr)
{
	//更新Style属性
	if(CompareString(node.name(), "Style"))
	{
		CString strStyleName = node.attribute("name").as_string().GetData();
		CString strStyleValue = node.attribute("value").as_string().GetData();
		bool bShared = node.attribute("shared").as_bool();
		GetManager()->AddStyle(strStyleName, strStyleValue, bShared);
		return TRUE;
	}

	//更新Font属性
	if( CompareString(node.name(), "Font") )
	{
		CString id			= node.attribute("id").as_string().GetData();
		CString FontName = node.attribute("name").value().GetData();
		int size		= node.attribute("size").as_int(0);
		bool bold		= node.attribute("bold").as_bool();
		bool underline	= node.attribute("underline").as_bool();
		bool italic		= node.attribute("italic").as_bool();
		bool defaultfont = node.attribute("default").as_bool();
		bool shared		= node.attribute("shared").as_bool();

		if( !id.IsEmpty() && id != _T("-1") ) {
			TFontInfo info;
			info.id = id;
			info.sFontName = FontName;
			info.iSize = size;
			info.bBold = bold;
			info.bUnderline = underline;
			info.bItalic = italic;
			GetManager()->AddFontInfo(info, defaultfont, shared);
		}
	}


	CControlUI *pControl = (CControlUI *)node.get_tag();
	if(pControl)
	{
		if(pControl == GetUiFrom()) //改变窗口大小
		{
			if(CompareString(attr.name(), "size"))
			{
				CDuiSize sz(attr.value());
				SetUIFormWindowSize(sz.cx, sz.cy);
			}
			else if(CompareString(attr.name(), "renderengine") ) 
			{
				if( CompareString(attr.as_string(), "gdi") )
					CPaintManagerUI::SetRenderEngineType(DuiLib_Render_Default);
				else if( CompareString(attr.as_string(), "gdiplus") )
					CPaintManagerUI::SetRenderEngineType(DuiLib_Render_GdiPlus);
			} 
			else if(CompareString(attr.name(), "forcehsl"))
			{
				GetManager()->SetForceHSL(attr.as_bool());
			}
			else if(CompareString(attr.name(), "hsl"))
			{
				CString strValue = attr.value().GetData();
				LPCTSTR pstrValue = (LPCTSTR)strValue;

				int h = 180, s=100, l=100;
				LPTSTR pstr = NULL;
				h = _tcstol(pstrValue, &pstr, 10);  ASSERT(pstr);    
				s = _tcstol(pstr + 1, &pstr, 10);    ASSERT(pstr);    
				l = _tcstol(pstr + 1, &pstr, 10);  ASSERT(pstr); 
				GetManager()->SetHSL(h, s, l);
			}

		}
		else if(CompareString(attr.name(), "pos"))
		{
			CDuiRect rc(attr.value());
			return UpdateControlPos(node, rc, TRUE);
		}
		else if(CompareString(attr.name(), "width"))
		{
			return UpdateControlWidth(node, attr.as_int());
		}
		else if(CompareString(attr.name(), "height"))
		{
			return UpdateControlHeight(node, attr.as_int());
		}
		else
			pControl->SetAttribute(attr.name(), attr.value());

		return UpdateControlUI(pControl);
	}

	return FALSE;
}

BOOL CUIManager::DeleteControl(CDuiXmlNode node)
{
	if(!node) return FALSE;
	if(g_duiProp.IsWindowForm(node))
		return FALSE;

	CControlUI *pControl = (CControlUI *)node.get_tag();
	CDuiXmlNode nodeContainer = node.parent();

	// Drop this node (and any tracked descendants) from the selection
	// tracker before its control is destroyed.
	if(GetUiTracker())
		GetUiTracker()->RemoveSubtree(node);

	//有没有语言包要删除的，如果有，做出提示
	BOOL bDeleteLangText = FALSE;
	if(IsNeedDeleteLangText(node))
	{
		if(AfxMessageBox(_T("是否删除相关的语言包内容？\r\n此内容删除无法撤销。"), MB_OKCANCEL) == IDOK)
			bDeleteLangText = TRUE;
	}

	GetCodeView()->DeleteNode(node);
	GetTreeView()->DeleteXmlNode(node);

	if(bDeleteLangText)
	{
		DeleteLangText(node);
	}

	if(nodeContainer)
	{
		nodeContainer.remove_child(node);
	}

	if(g_duiProp.IsContainerUI(nodeContainer) || g_duiProp.IsWindowForm(nodeContainer))
	{
		CContainerUI *pContainer = (CContainerUI *)nodeContainer.get_tag();
		if(pContainer)
		{
			pContainer->Remove(pControl);
			pContainer->NeedUpdate();
		}
	}

	
	return TRUE;
}

BOOL CUIManager::IsNeedDeleteLangText(CDuiXmlNode node)
{
	if(node.attribute("resourceid").as_int() > 0)
		return TRUE;
	
	for (CDuiXmlNode node1=node.first_child(); node1; node1=node1.next_sibling())
	{
		if(IsNeedDeleteLangText(node1))
			return TRUE;
	}
	return FALSE;
}

void CUIManager::DeleteLangText(CDuiXmlNode node)
{
	for (CDuiXmlNode node1=node.first_child(); node1; node1=node1.next_sibling())
	{
		DeleteLangText(node1);
	}

	int resID = node.attribute("resourceid").as_int();
	if(resID > 0)
	{
		for (int i=0; i<GetDocument()->m_mLangPackage.GetSize(); i++)
		{
			LPCTSTR key = GetDocument()->m_mLangPackage.GetAt(i);
			CDuiXmlDocument *xml = (CDuiXmlDocument *)GetDocument()->m_mLangPackage.Find(key);
			if(!xml) continue;
			for (CDuiXmlNode xmlText=xml->child("Language").first_child(); xmlText; xmlText=xmlText.next_sibling())
			{
				if(xmlText.attribute("id").as_int() == resID)
				{
					xml->child("Language").remove_child(xmlText);
					break;
				}
			}
		}
	}

}

void CUIManager::SetScrollSize()
{
	CSize szForm = GetManager()->GetInitSize();
	GetManager()->GetDPIObj()->ScaleSize(&szForm);

	if(GetDesignView()->m_bViewRuleBar)
	{
		szForm.cx += RULEBAR_SIZE_X;
		szForm.cy += RULEBAR_SIZE_Y;
	}
	if(szForm.cx < 0) szForm.cx = 0;
	if(szForm.cy < 0) szForm.cy = 0;
	m_pDesignView->SetScrollSizes(MM_TEXT, szForm);
	m_pDesignView->GetParent()->SendMessage(WM_SIZE);
}

void CUIManager::SetZoom(int zoom)
{
	GetManager()->SetDPI(zoom);
	GetManager()->ResetDPIAssets();

	CRect rc;
	GetUiWindow()->GetWindowRect(rc);
	CPoint point = GetDesignView()->GetScrollPosition();

	if(GetDesignView()->m_bViewRuleBar)
		GetUiWindow()->MoveWindow(RULEBAR_SIZE_X-point.x, RULEBAR_SIZE_Y-point.y, rc.Width(), rc.Height(), TRUE);
	else
		GetUiWindow()->MoveWindow(-point.x, -point.y, rc.Width(), rc.Height(), TRUE);

	//SetUIFormWindowSize(rc.Width(), rc.Height());

	SetScrollSize();
}

void CUIManager::SetSplitterMode(int nMode)
{
	m_nSplitterMode = nMode;
}

int  CUIManager::GetSplitterMode() const
{
	return m_nSplitterMode;
}

void CUIManager::SetUIFormWindowSize(int cx, int cy)
{
	CDuiSize szForm(cx, cy);
	if(szForm.cx <= 0 || szForm.cy <= 0)
	{
		CRect rcClient;
		GetDesignView()->GetClientRect(rcClient);
		if(szForm.cx <= 0) 
		{
			szForm.cx = rcClient.Width();
			if(GetDesignView()->IsViewRuleBar()) szForm.cx -= RULEBAR_SIZE_X;
		}
		if(szForm.cy <= 0) 
		{
			szForm.cy = rcClient.Height();
			if(GetDesignView()->IsViewRuleBar()) szForm.cy -= RULEBAR_SIZE_Y;
		}
	}
	//GetManager()->GetDPIObj()->ScaleSize(&szForm);
	GetUiFrom()->SetInitSize(szForm.cx, szForm.cy);
	SetScrollSize();
}