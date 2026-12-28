// UIMenuWnd.cpp
#include "StdAfx.h"
#include "UIMenuWnd.h"

namespace DuiLib {

CMenuWnd::CMenuWnd()
    : m_pOwner(NULL), m_pLayout(NULL)
    , m_dwAlignment(eMenuAlignment_Left | eMenuAlignment_Top)
    , isClosing(false)
{}

CMenuWnd::~CMenuWnd() {}

CMenuWnd* CMenuWnd::CreateMenu(CMenuElementUI* pOwner, CDuiString xml, CDuiPoint point,
    CPaintManagerUI* pMainPaintManager, DWORD dwAlignment)
{
    CMenuWnd* pMenu = new DuiLibMenuWnd();
    pMenu->Init(pOwner, xml, point, pMainPaintManager, dwAlignment);
	if (pMenu->GetHWND() == NULL) 
    {
		delete pMenu;
		return NULL;
	}
    return pMenu;
}

void CMenuWnd::Init(CMenuElementUI* pOwner, CDuiString xml, CDuiPoint point,
    CPaintManagerUI* pMainPaintManager, DWORD dwAlignment)
{
    m_BasedPoint = point;
    m_pOwner = pOwner;
    m_pLayout = NULL;
    m_xml = xml;
    m_dwAlignment = dwAlignment;

	if (pOwner == NULL)
	{
		ASSERT(pMainPaintManager != NULL);
		CMenuManager::Instance().SetMainManager(pMainPaintManager);
	}

	CMenuManager::Instance().Register(this);
	DoCreate(pMainPaintManager);
	if (GetHWND() == NULL)
	{
		CMenuManager::Instance().Unregister(this);
	}
}

void CMenuWnd::OnMenuFinalMessage(UIWND hWnd)
{
    CMenuManager::Instance().Unregister(this);
    if (m_pOwner != NULL) 
    {
        for (int i = 0; i < m_pOwner->GetCount(); i++) 
        {
			CMenuElementUI* pElem = static_cast<CMenuElementUI*>(
				m_pOwner->GetItemAt(i)->GetInterface(_T("MenuElement")));
			if (pElem) 
            { 
                pElem->SetOwner(m_pOwner->GetParent());
                pElem->SetVisible(false);
                pElem->SetInternVisible(false);
            }
        }
        m_pOwner->m_pWindow = NULL;
        m_pOwner->SetPushedState(false);
        m_pOwner->Invalidate();
	}

	delete this;
}

void CMenuWnd::Notify(TNotifyUI& msg)
{
	CPaintManagerUI* pMainPM = CMenuManager::Instance().GetMainManager();
	if (pMainPM != NULL) {
		if (msg.sType == _T("click") || msg.sType == _T("valuechanged")) {
			pMainPM->SendNotify(msg, false);
		}
	}
}

CMenuUI* CMenuWnd::GetMenuUI()
{
    return dynamic_cast<CMenuUI*>(GetPaintManager()->GetRoot());
}

void CMenuWnd::setDPI(int DPI)
{
    GetPaintManager()->SetDPI(DPI);
}

void CMenuWnd::InitializePaintManager(bool& bShowShadow)
{
    CPaintManagerUI* pPM = GetPaintManager();
    bShowShadow = false;

    if (m_pOwner != NULL) {
        CPaintManagerUI* pOwnerManager = m_pOwner->GetManager();
        pPM->Init(GetHWND(), NULL, GetWindowWnd());
		pPM->GetDPIObj()->SetScale(pOwnerManager->GetDPIObj()->GetScale());

        m_pLayout = new CMenuUI();
        pPM->SetForceUseSharedRes(true);
        m_pLayout->SetManager(pPM, NULL, true);
        CThemeManager::Instance().ApplyControls(m_pLayout);
        CDuiString sDefaultAttributes = pOwnerManager->GetDefaultAttributeList(_T("Menu"));
        if (!sDefaultAttributes.IsEmpty()) m_pLayout->ApplyAttributeList(sDefaultAttributes);
        m_pLayout->GetList()->SetAutoDestroy(false);

        for (int i = 0; i < m_pOwner->GetCount(); i++) {
            if (m_pOwner->GetItemAt(i)->GetInterface(_T("MenuElement")) != NULL) {
                CMenuElementUI* pElementUI = static_cast<CMenuElementUI*>(m_pOwner->GetItemAt(i));
                pElementUI->SetOwner(m_pLayout);
                m_pLayout->Add(static_cast<CControlUI*>(pElementUI));
                pElementUI->OnUpdateCommandUI();
            }
        }

        CShadowUI* pShadow = pOwnerManager->GetShadow();
        pShadow->CopyShadow(pPM->GetShadow());
        bShowShadow = pPM->GetShadow()->IsShowShadow();
        pPM->GetShadow()->ShowShadow(false);
        pPM->SetLayered(pOwnerManager->IsLayered());
        pPM->AttachDialog(m_pLayout);
        pPM->AddNotifier(this);

        ResizeSubMenu();
    } 
    else 
    {
        pPM->Init(GetHWND(), NULL, GetWindowWnd());
        pPM->GetDPIObj()->SetScale(CMenuManager::Instance().GetMainManager()->GetDPIObj()->GetScale());
        CDialogBuilder builder;
        
        CUIFile f;
        f.LoadFile(m_xml);
        CControlUI* pRoot = builder.Create(f, pPM);
        bShowShadow = pPM->GetShadow()->IsShowShadow();
        pPM->GetShadow()->ShowShadow(false);
        if (pRoot)
        {
            pPM->AttachDialog(pRoot);
            pPM->AddNotifier(this);
        }

        if (GetMenuUI()) {
            for (int i = 0; i < GetMenuUI()->GetCount(); i++) {
                CMenuElementUI* pElementUI = static_cast<CMenuElementUI*>(GetMenuUI()->GetItemAt(i));
                pElementUI->OnUpdateCommandUI();
            }
        }

        ResizeMenu();
    }

	CMenuUI* pMenuUI = GetMenuUI();
	if (pMenuUI != NULL)
	{
		pMenuUI->m_pWindow = this;
	}
    pPM->GetShadow()->ShowShadow(bShowShadow);
    pPM->GetShadow()->Create(pPM);
}

void CMenuWnd::CloseToOwner()
{
    if (m_pOwner != NULL) {
        m_pOwner->SetManager(m_pOwner->GetManager(), m_pOwner->GetParent(), false);
        m_pOwner->SetPos(m_pOwner->GetPos());
        m_pOwner->SetFocus();
    }
}

uiBool CMenuWnd::IsFocusInMenuWindowList(UIWND hFocusWnd)
{
    return CMenuManager::Instance().IsMenuWindow(hFocusWnd);
}

} // namespace DuiLib