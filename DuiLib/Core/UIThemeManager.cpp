#include "StdAfx.h"
#include "UIThemeManager.h"

namespace DuiLib {
//////////////////////////////////////////////////////////////////////////
//
//
CThemeManager::CThemeManager(void)
{
	m_pTheme = NULL;
}

CThemeManager::~CThemeManager(void)
{
	if(m_pTheme) { delete m_pTheme; m_pTheme = NULL; }
}

CThemeManager& CThemeManager::Instance()
{
	static CThemeManager obj;
	return obj;
}

bool CThemeManager::GetThemesList(CDuiStringArray &arr)
{
	arr.Add(_T("dark"));
	arr.Add(_T("gray"));
	arr.Add(_T("blue"));

	CDuiString sPath;
	sPath.Format(_T("%s/theme/themes.xml"), CResourceManager::Instance().GetResourcePath().GetData());

	CUIFile file;
	if (!file.LoadFile(sPath))
	{
		DUITRACE(_T("CThemeManager::LoadTheme failed: %s"), sPath.GetData());
		return false;
	}

	CDuiXmlDocument xml;
	if (!xml.load_buffer(file.GetData(), file.GetSize()))
		return false;

	CDuiXmlNode root = xml.child(_T("Themes"));
	if (!root) return false;

	for (CDuiXmlNode node = root.child(_T("Theme")); node; node = node.next_sibling(_T("Theme")))
	{
		arr.Add(node.attribute(_T("name")).as_string(), true);
	}
	return true;
}

void CThemeManager::Clear()
{
	if(m_pTheme) { delete m_pTheme; m_pTheme = NULL; }
}

const TThemeFile* CThemeManager::FindThemeFile(LPCTSTR sName) const
{
	if(m_pTheme == NULL) return NULL;
	return m_pTheme->FindThemeFile(sName);
}

const TThemeIcon* CThemeManager::FindThemeIcon(LPCTSTR sName)
{
	if(m_pTheme == NULL) return NULL;
	return m_pTheme->FindThemeIcon(sName);
}

const TThemeColor* CThemeManager::FindThemeColor(LPCTSTR sName)
{
	if(m_pTheme == NULL) return NULL;
	return m_pTheme->FindThemeColor(sName);
}

bool CThemeManager::ResolveThemeColor(LPCTSTR sName, CDuiColor& color)
{
	if(m_pTheme == NULL) return false;
	return m_pTheme->ResolveThemeColor(sName, color);
}

bool CThemeManager::LoadTheme(LPCTSTR pstrName)
{
	Clear();

	if (pstrName == NULL || pstrName[0] == _T('\0'))
		return false;

	if(_tcsicmp(_T("dark"), pstrName) == 0)
		m_pTheme = new CThemeDark;
	else if(_tcsicmp(_T("gray"), pstrName) == 0)
		m_pTheme = new CThemeGray;
	else if(_tcsicmp(_T("blue"), pstrName) == 0)
		m_pTheme = new CThemeBlue;
	
	if(m_pTheme) return uiTrue;

	CDuiString sPath;
	sPath.Format(_T("%s/theme/%s/theme.xml"), CResourceManager::Instance().GetResourcePath().GetData(),pstrName);

	CUIFile file;
	if (!file.LoadFile(sPath))
	{
		DUITRACE(_T("CThemeManager::LoadTheme failed: %s"), sPath.GetData());
		return false;
	}

	m_pTheme = new CThemeBase;
	if(!m_pTheme->Load(pstrName, file))
		return false;

	return true;
}

void CThemeManager::ApplyFont(CPaintManagerUI* pManager)
{
	if(!m_pTheme) return;
	m_pTheme->ApplyFont(pManager);
}

void CThemeManager::ApplyWindow(CPaintManagerUI* pManager)
{
	if(!m_pTheme) return;
	m_pTheme->ApplyWindow(pManager);
}

void CThemeManager::ApplyControls(CControlUI* pControl)
{
	if(!m_pTheme) return;
	m_pTheme->ApplyControls(pControl);
}

} // namespace DuiLib
