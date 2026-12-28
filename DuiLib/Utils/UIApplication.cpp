#include "StdAfx.h"

namespace DuiLib{

CUIApplicationBase *g_pApplication = NULL;
UILIB_API CUIApplicationBase * __stdcall UIGetApp()
{
	return g_pApplication;
}

CUIApplicationBase::CUIApplicationBase(void)
{
	g_pApplication = this;
	m_pMainWnd = NULL;
}

CUIApplicationBase::~CUIApplicationBase(void)
{

}

void CUIApplicationBase::SetAppPath(LPCTSTR sAppPath)
{
	m_strAppPath = sAppPath;
}

CDuiString CUIApplicationBase::GetAppPath()
{
	return m_strAppPath;
}

void CUIApplicationBase::SetAppName(LPCTSTR pstrName) 
{ 
	m_strAppName = pstrName; 
}

CDuiString CUIApplicationBase::GetAppName() 
{ 
	return m_strAppName;
} 

} // namespace DuiLib

