#include "StdAfx.h"
#include "UIResourceManager.h"

namespace DuiLib {

CResourceManager::CResourceManager(void) : m_hInstance(NULL), m_hZipHandle(NULL)
{
}

CResourceManager::~CResourceManager(void)
{
#ifdef WIN32
	if( m_hZipHandle != NULL ) 
	{
		CloseZip((HZIP)m_hZipHandle);
		m_hZipHandle = NULL;
	}
#endif
}

void CResourceManager::SetAppInstance(HINSTANCE hInst)
{
	m_hInstance = hInst;
}

HINSTANCE CResourceManager::GetAppInstance()
{
	return m_hInstance;
}

CDuiString CResourceManager::GetResourcePath()
{
	return m_strResourcePath;
}

HANDLE CResourceManager::GetZipHandle()
{
	return m_hZipHandle;
}

void CResourceManager::SetResourcePath(LPCTSTR pStrPath)
{
	m_strResourcePath = pStrPath;
	if( m_strResourcePath.IsEmpty() ) return;
	TCHAR cEnd = m_strResourcePath.GetAt(m_strResourcePath.GetLength() - 1);
	if( cEnd != _T('\\') && cEnd != _T('/') ) m_strResourcePath += _T('/');
}

uiBool CResourceManager::SetZipResource(UINT resID, LPCTSTR type, LPCTSTR password)
{
#ifdef WIN32
	if( m_hZipHandle != NULL ) 
	{
		CloseZip((HZIP)m_hZipHandle);
		m_hZipHandle = NULL;
	}

	if(!m_zipfile.LoadResource(MAKEINTRESOURCE(resID), type, m_hInstance))
		return uiFalse;

	UISTRING_CONVERSION;
	m_hZipHandle = (HANDLE)OpenZip(m_zipfile.GetData(), m_zipfile.GetSize(), UIT2A(password));
	return m_hZipHandle != NULL;
#endif
	return uiFalse;
}

uiBool CResourceManager::SetZipFile(LPCTSTR strZipFileName, LPCTSTR password)
{
#ifdef WIN32
	if( m_hZipHandle != NULL ) 
	{
		CloseZip((HZIP)m_hZipHandle);
		m_hZipHandle = NULL;
	}

	CDuiString sFile = m_strResourcePath + strZipFileName;
	UISTRING_CONVERSION;
	m_hZipHandle = (HANDLE)OpenZip(sFile.GetData(), UIT2A(password));
	return m_hZipHandle != NULL;
#endif
	return uiFalse;
}

} // namespace DuiLib
