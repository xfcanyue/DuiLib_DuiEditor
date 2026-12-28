#include "StdAfx.h"
#include "UIChildLayout.h"

namespace DuiLib
{
IMPLEMENT_DUICONTROL(CChildLayoutUI)

CChildLayoutUI::CChildLayoutUI()
{

}

void CChildLayoutUI::Init()
{
	if (!m_pstrXMLFile.IsEmpty())
	{
		CDialogBuilder builder; 
		CUIFile f;
		f.LoadFile(m_pstrXMLFile);
		CContainerUI* pChildWindow = static_cast<CContainerUI*>(builder.Create(f, m_pManager));
		if (pChildWindow)
		{
			this->Add(pChildWindow);
		}
		else
		{
			this->RemoveAll();
		}
	}
}

void CChildLayoutUI::SetAttribute( LPCTSTR pstrName, LPCTSTR pstrValue )
{
	if( _tcsicmp(pstrName, _T("xmlfile")) == 0 )
		SetChildLayoutXML(pstrValue);
	else
		CContainerUI::SetAttribute(pstrName,pstrValue);
}

void CChildLayoutUI::SetChildLayoutXML(CDuiString pXML )
{
	m_pstrXMLFile=pXML;
}

CDuiString CChildLayoutUI::GetChildLayoutXML()
{
	return m_pstrXMLFile;
}

LPVOID CChildLayoutUI::GetInterface( LPCTSTR pstrName )
{
	if( _tcsicmp(pstrName, DUI_CTR_CHILDLAYOUT) == 0 ) return static_cast<CChildLayoutUI*>(this);
	return CContainerUI::GetInterface(pstrName);
}

LPCTSTR CChildLayoutUI::GetClass() const
{
	return _T("ChildLayout");
}
} // namespace DuiLib


