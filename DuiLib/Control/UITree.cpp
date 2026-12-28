#include "StdAfx.h"
#include "UITree.h"

namespace DuiLib
{

//////////////////////////////////////////////////////////////////////////
IMPLEMENT_DUICONTROL(CTreeBodyUI)

CTreeBodyUI::CTreeBodyUI(void) : m_pOwner(NULL)
{
	EnableScrollBar(false,false);
	SetAutoCalcWidth(true);
	m_nCxNeeded = 0;
	m_nCyNeeded = 0;
}

CTreeBodyUI::~CTreeBodyUI(void)
{

}

LPCTSTR CTreeBodyUI::GetClass() const
{
	return _T("TreeBody");
}

LPVOID CTreeBodyUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, DUI_CTR_TREEBODY) == 0 ) return static_cast<CTreeBodyUI*>(this);
	return CVerticalLayoutUI::GetInterface(pstrName);
}

void CTreeBodyUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	CControlUI::SetPos(rc, bNeedInvalidate);
	if(!GetOwner()) return;

	CTreeUI *pTree = (CTreeUI *)GetOwner();
	pTree->BuildRows(rc, bNeedInvalidate);
}

void CTreeBodyUI::LineUp()
{
	if(!GetOwner()) return CVerticalLayoutUI::LineUp();
	CTreeUI *pTree = (CTreeUI *)GetOwner();
	pTree->LineUp();
}

void CTreeBodyUI::LineDown()
{
	if(!GetOwner()) return CVerticalLayoutUI::LineDown();
	CTreeUI *pTree = (CTreeUI *)GetOwner();
	pTree->LineDown();
}

void CTreeBodyUI::PageUp()
{
	if(!GetOwner()) return CVerticalLayoutUI::PageUp();
	CTreeUI *pTree = (CTreeUI *)GetOwner();
	pTree->PageUp();
}

void CTreeBodyUI::PageDown()
{
	if(!GetOwner()) return CVerticalLayoutUI::PageDown();
	CTreeUI *pTree = (CTreeUI *)GetOwner();
	pTree->PageDown();
}

void CTreeBodyUI::HomeUp()
{
	if(!GetOwner()) return CVerticalLayoutUI::HomeUp();
	CTreeUI *pTree = (CTreeUI *)GetOwner();
	pTree->HomeUp();
}

void CTreeBodyUI::EndDown()
{
	if(!GetOwner()) return CVerticalLayoutUI::EndDown();
	CTreeUI *pTree = (CTreeUI *)GetOwner();
	pTree->EndDown();
}

//////////////////////////////////////////////////////////////////////////
/************************************************************************/
IMPLEMENT_DUICONTROL(CTreeUI)

CTreeUI::CTreeUI( void )
{
	Add(m_pBody = new CTreeBodyUI);
	m_pBody->SetOwner(this);
}

CTreeUI::~CTreeUI( void )
{

}


LPCTSTR CTreeUI::GetClass() const
{
	return _T("Tree");
}

LPVOID CTreeUI::GetInterface( LPCTSTR pstrName )
{
	if( _tcsicmp(pstrName, DUI_CTR_TREE) == 0 ) return static_cast<CTreeUI*>(this);
	return CContainerUI::GetInterface(pstrName);
}

UINT CTreeUI::GetControlFlags() const
{
	return UIFLAG_TABSTOP;
}

void CTreeUI::Refresh(bool bNeedUpdate)
{
	if(bNeedUpdate) NeedUpdate();
	else Invalidate();
}

void CTreeUI::SendNotify(LPCTSTR pstrMessage, WPARAM wParam, LPARAM lParam, bool bAsync)
{
	if(GetManager())
		GetManager()->SendNotify(this, pstrMessage, wParam, lParam, bAsync);
}

void CTreeUI::OnDeleteNode(TNodeData *pNodeData)
{

}

void CTreeUI::OnExpandItem(TNodeData *pNodeData)
{
	SendNotify(DUI_MSGTYPE_ITEMEXPAND, (WPARAM)pNodeData, 1);
}

void CTreeUI::OnCollapseItem(TNodeData *pNodeData)
{
	SendNotify(DUI_MSGTYPE_ITEMEXPAND, (WPARAM)pNodeData, 0);
}

bool CTreeUI::OnPaintItemBkColor(UIRender *pRender, CControlUI *pItem)
{
	return false;
}

bool CTreeUI::OnPaintItemBkImage(UIRender *pRender, CControlUI *pItem)
{
	return false;
}

bool CTreeUI::OnPaintItemStatusImage(UIRender *pRender, CControlUI *pItem)
{
	return false;
}

bool CTreeUI::OnPaintItemForeColor(UIRender *pRender, CControlUI *pItem)
{
	return false;
}

bool CTreeUI::OnPaintItemForeImage(UIRender *pRender, CControlUI *pItem)
{
	return false;
}

bool CTreeUI::OnPaintItemText(UIRender *pRender, CControlUI *pItem)
{
	return false;
}

bool CTreeUI::OnPaintItemBorder(UIRender *pRender, CControlUI *pItem)
{
	return false;
}

void CTreeUI::DoInit()
{
	EnableScrollBar(true, true);
	m_pVerticalScrollBar->SetVisible(false);
	m_pHorizontalScrollBar->SetVisible(false);
}

void CTreeUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pParent != NULL ) m_pParent->DoEvent(event);
		else CContainerUI::DoEvent(event);
		return;
	}

	if( event.Type == UIEVENT_BUTTONDOWN ) 
	{
		if( IsEnabled() ) 
		{
			ClearSeletedNodes();
		}
		return;
	}

	CContainerUI::DoEvent(event);
}

void CTreeUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	//return CContainerUI::SetPos(rc, bNeedInvalidate);
	CControlUI::SetPos(rc, bNeedInvalidate);
	rc = m_rcItem;

	// Adjust for inset
	CDuiRect rcInset = GetInset();
	rc.SetInset(rcInset);
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) rc.right -= m_pVerticalScrollBar->GetFixedWidth();
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) rc.bottom -= m_pHorizontalScrollBar->GetFixedHeight();

	if( m_items.GetSize() == 0) {
		ProcessScrollBar(rc, 0, 0);
		return;
	}

	CDuiSize szAvailable = rc;
	int iPosX = rc.left;
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible()) 
	{
		szAvailable.Inflate(m_pHorizontalScrollBar->GetScrollRange(), 0);
		iPosX -= m_pHorizontalScrollBar->GetScrollPos();
	}

	CDuiRect rcBody(iPosX, rc.top, iPosX + m_pBody->GetCxNeeded(), rc.bottom);
	m_pBody->SetPos(rcBody);

	if(m_pBody->GetCxNeeded() < rc.GetWidth())
	{
		rcBody.left = iPosX;
		rcBody.right = iPosX + rc.GetWidth();
		m_pBody->SetPos(rcBody);
	}

	//CMsgWndUI::InsertMsgV(_T("CxNeeded: %d"), m_pBody->GetCxNeeded());
	int cxNeeded = m_pBody->GetCxNeeded();
	int cyNeeded = m_pBody->GetCyNeeded();
	ProcessScrollBar(rc, cxNeeded, cyNeeded);
}

void CTreeUI::BuildRows(CDuiRect rc, bool bNeedInvalidate)
{
	int iPosX = rc.left;
	int iPosY = rc.top;
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible()) 
	{
		iPosX -= m_pHorizontalScrollBar->GetScrollPos();
	}
	if(GetVerticalScrollBar() && GetVerticalScrollBar()->IsVisible())
	{
		iPosY -= GetVerticalScrollBar()->GetScrollPos();
	}

	//显示的第一行是哪个？
	int cyNeeded = 0;
	int nNodeCount = 0;  //总共可能需要绘制几行
	uiBool bFindBeginRow = uiFalse;
	TNodeData *pNode = GetRootNode();
	TNodeData *pBeginNode = pNode; //从哪一行开始绘制
	while (pNode)
	{
		if(!bFindBeginRow)
		{
			if(iPosY + GetNodeHeight() + GetChildPadding() > rc.top)
			{
				pBeginNode = pNode;
				bFindBeginRow = uiTrue;
			}
			else
			{
				iPosY += GetNodeHeight() + GetChildPadding();
			}
		}
		cyNeeded += GetNodeHeight() + GetChildPadding();
		nNodeCount++;
		pNode = GetNextNode(pNode,true);
	}
	cyNeeded -= GetChildPadding();

	//可以显示几行？
	int nNeedRows = 0;
	int iTempPosY = iPosY;
	pNode = pBeginNode;
	while (iTempPosY < rc.bottom && pNode)
	{
		nNeedRows++;

		iTempPosY += GetNodeHeight() + GetChildPadding();
		pNode = GetNextNode(pNode,true);
	}

	//创建实际的TreeNodeUI
	int addedRows = nNeedRows - m_pBody->GetCount();
	if(addedRows > 0)
	{
		while(m_pBody->GetCount() < nNeedRows) 
		{
			CTreeItemUI *pRow = new CTreeItemUI();
			pRow->SetOwner(this);
			CThemeManager::Instance().ApplyControls(pRow);
			m_pBody->Add(pRow);
			pRow->ApplyAttributeList(GetStyleNode());
		}
	}
	else
	{
		while(m_pBody->GetCount() > 0 && m_pBody->GetCount() > nNeedRows) 
		{
			m_pBody->RemoveAt(GetCount()-1);
		}
	}

	//子项SetPos并填充数据
	int cxNeeded = 0;
	pNode = pBeginNode;
	for (int i=0; i<m_pBody->GetCount(); i++)
	{
		CTreeItemUI *pRowUI = (CTreeItemUI *)m_pBody->GetItemAt(i);
		pRowUI->SetNodeData(pNode);

		//pRowUI->GetFolderButton()->SetVisible(pNode->NodeHasChildren());

		int nNodeWidth = pRowUI->GetCxNeeded(CDuiSize(rc.GetWidth(), GetNodeHeight()));
		cxNeeded = MAX(cxNeeded, nNodeWidth);

		CDuiRect rcRow( rc.left, iPosY, rc.right, iPosY + GetNodeHeight() );
		pRowUI->SetPos(rcRow, bNeedInvalidate);

		iPosY += GetNodeHeight() + GetChildPadding();
		pNode = GetNextNode(pNode,true);
	}
	
	m_pBody->SetCxNeeded(cxNeeded);
	m_pBody->SetCyNeeded(cyNeeded);
}

void CTreeUI::SetScrollPos(CDuiSize szPos, bool bMsg)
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

	CDuiRect rcPos;
	for( int it2 = 0; it2 < m_items.GetSize(); it2++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(m_items[it2]);
		if( !pControl->IsVisible() ) continue;
		if( pControl->IsFloat() ) continue;

		rcPos = pControl->GetPos();
		rcPos.Offset(-cx, 0);
		pControl->SetPos(rcPos);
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
void CTreeUI::ProcessScrollBar(CDuiRect rc, int cxRequired, int cyRequired)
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
			CDuiRect rcScrollBarPos(rc.left, rc.bottom, rc.right, rc.bottom + m_pHorizontalScrollBar->GetFixedHeight() );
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

	CDuiRect rcBody = m_pBody->GetPos();
	int nBodyHeight = rcBody.GetHeight();
	while (m_pVerticalScrollBar)
	{
		// Scroll needed
		if (cyRequired > nBodyHeight && !m_pVerticalScrollBar->IsVisible()) 
		{
			m_pVerticalScrollBar->SetVisible(true);
			m_pVerticalScrollBar->SetScrollRange(cyRequired - nBodyHeight);
			m_pVerticalScrollBar->SetScrollPos(0);
			SetPos(m_rcItem);
			break;
		}

		// No scrollbar required
		if (!m_pVerticalScrollBar->IsVisible()) break;

		// Scroll not needed anymore?
		int cyScroll = cyRequired - nBodyHeight;
		if (cyScroll <= 0) 
		{
			m_pVerticalScrollBar->SetVisible(false);
			m_pVerticalScrollBar->SetScrollPos(0);
			m_pVerticalScrollBar->SetScrollRange(0);
			SetPos(m_rcItem);
			break;
		}

		CDuiRect rcTree = GetPos();
		CDuiRect rcScrollBarPos(rcTree.right-m_pVerticalScrollBar->GetFixedWidth(), rcTree.top, rcTree.right, rcTree.bottom);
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


void CTreeUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("indentwidth")) == 0 )
	{
		SetIndentWidth(_ttoi(pstrValue));
	}
	else if(_tcsicmp(pstrName,_T("viewline")) == 0)
		SetViewLine(_tcsicmp(pstrValue,_T("true")) == 0);
	else if( _tcsicmp(pstrName, _T("nodeheight")) == 0 )
	{
		SetNodeHeight(_ttoi(pstrValue));
	}
	else if( _tcsicmp(pstrName, _T("multiselect")) == 0 )
	{
		SetMultiSelect(_tcsicmp(pstrValue,_T("true")) == 0);
	}
	else if( _tcsicmp(pstrName, _T("horizattr")) == 0 )
	{
		SetStyleNode(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("folderattr")) == 0 )
	{
		SetStyleFolderBtn(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("checkboxattr")) == 0 )
	{
		SetStyleCheckBoxBtn(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("iconattr")) == 0 )
	{
		SetStyleIconBtn(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("textattr")) == 0 )
	{
		SetStyleTextBtn(pstrValue);
	}
	else
		CContainerUI::SetAttribute(pstrName, pstrValue);
}


} // namespace DuiLib

