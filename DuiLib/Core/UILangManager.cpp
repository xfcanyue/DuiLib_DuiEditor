#include "StdAfx.h"
#include "UILangManager.h"

namespace DuiLib {

CLangPackageUI::CLangPackageUI()
{

}

CLangPackageUI::~CLangPackageUI()
{
	ResetResource();
}

void CLangPackageUI::SetSkinFile(LPCTSTR lpstrSkinFile)
{
	m_sSkinFile = lpstrSkinFile;
}

CDuiString CLangPackageUI::GetSkinFile()
{
	return m_sSkinFile;
}

uiBool CLangPackageUI::LoadResource(CDuiString xml)
{
	CDuiXmlDocument xmlMarkup;
	if( !xmlMarkup.load_file(xml) ) 
		return uiFalse;
	return LoadResource(xmlMarkup.root());
}

uiBool CLangPackageUI::LoadResource(CDuiXmlNode root)
{	
	if( !root ) return uiFalse;

	CDuiXmlNode nodeLanguage = root.child(_T("Language"));
	if(!nodeLanguage) return uiFalse;

	//加载资源
	for( CDuiXmlNode node = nodeLanguage.first_child(); node; node = node.next_sibling() ) 
	{
		CDuiString pstrClass = node.name();
		if ((_tcsicmp(pstrClass,_T("Text")) == 0))
		{
			CDuiXmlAttribute attrId = node.attribute(_T("id"));
			if(!attrId) continue;
			CDuiXmlAttribute attrText = node.attribute(_T("text"));
			CDuiXmlAttribute attrToolTip = node.attribute(_T("tooltip"));
			CDuiXmlAttribute attrTipValue = node.attribute(_T("tipvalue"));

			int id = attrId.as_int();
			if(attrText != NULL)
				AddText(id, attrText.value());
			if(attrToolTip != NULL)
				AddToolTip(id, attrToolTip.value());
			if(attrTipValue != NULL)
				AddTipValue(id, attrTipValue.value());
		}
	}
	return uiTrue;
}

void CLangPackageUI::ResetResource()
{
	CDuiString* lpStr;
	for (std::map<int, CDuiString *>::iterator it=m_mText.begin(); it!=m_mText.end(); it++)
	{
		lpStr = it->second; delete lpStr;
	}
	m_mText.clear();

	for (std::map<int, CDuiString *>::iterator it=m_mToolTip.begin(); it!=m_mToolTip.end(); it++)
	{
		lpStr = it->second; delete lpStr;
	}
	m_mToolTip.clear();

	for (std::map<int, CDuiString *>::iterator it=m_mTipValue.begin(); it!=m_mTipValue.end(); it++)
	{
		lpStr = it->second; delete lpStr;
	}
	m_mTipValue.clear();
}

uiBool CLangPackageUI::AddText(int resid, LPCTSTR lpstrText)
{
// 		if(resid == 39)
// 		{
// 			int x= 0; x++;
// 		}
	std::map<int, CDuiString *>::iterator it = m_mText.find(resid);
	if(it != m_mText.end())
	{
		return uiFalse;
	}
	m_mText[resid] = new CDuiString(lpstrText);
	return uiTrue;
}

CDuiString CLangPackageUI::GetText(int resid)
{
	std::map<int, CDuiString *>::iterator it = m_mText.find(resid);
	if(it != m_mText.end())
	{
		return *it->second;
	}
	return _T("");
}	

uiBool CLangPackageUI::AddToolTip(int resid, LPCTSTR lpstrText)
{
	std::map<int, CDuiString *>::iterator it = m_mToolTip.find(resid);
	if(it != m_mToolTip.end())
	{
		return uiFalse;
	}
	m_mToolTip[resid] = new CDuiString(lpstrText);
	return uiTrue;
}

CDuiString CLangPackageUI::GetToolTip(int resid)
{
	std::map<int, CDuiString *>::iterator it = m_mToolTip.find(resid);
	if(it != m_mToolTip.end())
	{
		return *it->second;
	}
	return _T("");
}

uiBool CLangPackageUI::AddTipValue(int resid, LPCTSTR lpstrText)
{
	std::map<int, CDuiString *>::iterator it = m_mTipValue.find(resid);
	if(it != m_mTipValue.end())
	{
		return uiFalse;
	}
	m_mTipValue[resid] = new CDuiString(lpstrText);
	return uiTrue;
}

CDuiString CLangPackageUI::GetTipValue(int resid)
{
	std::map<int, CDuiString *>::iterator it = m_mTipValue.find(resid);
	if(it != m_mTipValue.end())
	{
		return *it->second;
	}
	return _T("");
}

//////////////////////////////////////////////////////////////////////////
CDuiString CLangManagerUI::s_sLangPath;
CDuiString CLangManagerUI::s_sLangName;
std::map<int, CLangManagerUI::tagStringTable *> CLangManagerUI::m_mStringTable;

std::map<CDuiString, CDuiString> CLangManagerUI::m_mStringResource;
CDuiXmlDocument CLangManagerUI::m_xmlStringRecource;
uiBool CLangManagerUI::m_bNeedSaveStringRecource = uiFalse;

CLangManagerUI::CLangManagerUI(void)
{
	
}

CLangManagerUI::~CLangManagerUI(void)
{
	ResetPackage();

	CDuiString *pstr;
	for( int i = 0; i< m_mSkinFile.GetSize(); i++ )
	{
		CDuiString key = m_mSkinFile.GetAt(i);
		if(!key.IsEmpty())
		{
			pstr = static_cast<CDuiString *>(m_mSkinFile.Find(key));
			delete pstr; pstr = NULL;
		}
	}
	m_mSkinFile.RemoveAll();
}

void CLangManagerUI::ResetPackage()
{
	for( int i = 0; i< m_mLangPackage.GetSize(); i++ )
	{
		CDuiString key = m_mLangPackage.GetAt(i);
		if(!key.IsEmpty())
		{
			CLangPackageUI *pkg = static_cast<CLangPackageUI *>(m_mLangPackage.Find(key));
			delete pkg; pkg = NULL;
		}
	}
	m_mLangPackage.RemoveAll();	
}

CLangPackageUI *CLangManagerUI::_addPackage(LPCTSTR lpstrSkinFile)
{
	CLangPackageUI *pkg = static_cast<CLangPackageUI *>(m_mLangPackage.Find(lpstrSkinFile));
	if(pkg) return uiFalse;

	pkg = new CLangPackageUI;
	pkg->SetSkinFile(lpstrSkinFile);

	CDuiString sPath = CLangManagerUI::GetLangPath();
	if(sPath.GetAt(sPath.GetLength()-1) != _T('\\'))	
		sPath += _T('\\');
	CDuiString sFile = lpstrSkinFile;
	if(sFile.ReverseFind('.') >= 0)
	{
		sFile = sFile.Left(sFile.ReverseFind('.'));
		sFile += _T(".lng");
	}
	sPath += sFile;

	pkg->LoadResource(sPath);
	if(!m_mLangPackage.Insert(lpstrSkinFile, pkg))
	{
		delete pkg;
		return NULL;
	}
	return pkg;
}

void CLangManagerUI::ReloadLanguage()
{
	ResetPackage();

	for( int i = 0; i< m_mSkinFile.GetSize(); i++ )
	{
		CDuiString key = m_mSkinFile.GetAt(i);
		if(!key.IsEmpty())
		{
			CDuiString *pstr = static_cast<CDuiString *>(m_mSkinFile.Find(key));
			_addPackage(pstr->GetData());
		}
	}
}

CLangPackageUI *CLangManagerUI::AddPackage(LPCTSTR lpstrSkinFile)
{
	CDuiString *pstr = static_cast<CDuiString *>(m_mSkinFile.Find(lpstrSkinFile));
	if(pstr) return uiFalse;
	m_mSkinFile.Insert(lpstrSkinFile, new CDuiString(lpstrSkinFile));

	return _addPackage(lpstrSkinFile);
}

CLangPackageUI *CLangManagerUI::GetPackage(LPCTSTR lpstrSkinFile)
{
	return static_cast<CLangPackageUI *>(m_mLangPackage.Find(lpstrSkinFile));
}

void CLangManagerUI::SetLanguage(LPCTSTR lpstrPath, LPCTSTR lpstrname) //设置语言包文件夹
{
	s_sLangPath = lpstrPath;
	s_sLangName = lpstrname;
	LoadStringTable();
	InitStringReource();
}

CDuiString CLangManagerUI::GetLangPath()
{
	return s_sLangPath;
}

CDuiString CLangManagerUI::GetLangName()
{
	return s_sLangName;
}

uiBool CLangManagerUI::LoadStringTable()
{
	ReleaseStringTable();
	CDuiString sPath = CLangManagerUI::GetLangPath();
	if(sPath.GetAt(sPath.GetLength()-1) != _T('\\'))	sPath += _T('\\');
	sPath += _T("StringTable.lng");

	return LoadStringTableResource(sPath);
}

uiBool CLangManagerUI::LoadStringTableResource(CDuiString xml)
{
	CDuiXmlDocument xmlMarkup;
	if( !xmlMarkup.load_file(xml) ) return NULL;
	return LoadStringTableResource(xmlMarkup.root());
}

uiBool CLangManagerUI::LoadStringTableResource(CDuiXmlNode root)
{
	if( !root ) return uiFalse;

	CDuiXmlNode nodeLanguage = root.child(_T("Language"));
	if(!nodeLanguage) return uiFalse;

	//加载StringTable
	for( CDuiXmlNode node = nodeLanguage.first_child() ; node; node = node.next_sibling() ) 
	{
		CDuiString pstrClass = node.name();
		if ((_tcsicmp(pstrClass,_T("String")) == 0))
		{
			CDuiXmlAttribute attrId = node.attribute(_T("id"));
			CDuiXmlAttribute attrText1 = node.attribute(_T("text1"));
			CDuiXmlAttribute attrText2 = node.attribute(_T("text2"));

			if( !attrId ) continue;

			int id = attrId.as_int();
			std::map<int, tagStringTable *>::iterator it = m_mStringTable.find(id);
			if(it == m_mStringTable.end())
			{
				tagStringTable *st = new tagStringTable;
				st->id = id;
				st->text1 = attrText1.value();
				st->text2 = attrText2.value();
				m_mStringTable[id] = st;
			}
		}
	}
	return uiTrue;
}

void CLangManagerUI::ReleaseStringTable()
{
	if(m_mStringTable.size() == 0) return;
	for (std::map<int, tagStringTable *>::iterator it=m_mStringTable.begin(); it!=m_mStringTable.end(); it++)
	{
		tagStringTable *lpStr = it->second; 
		delete lpStr;
	}
	m_mStringTable.clear();
}

CDuiString CLangManagerUI::GetString(int id, LPCTSTR defaultstring)
{
	if(m_mStringTable.size() == 0) return _T("");
	std::map<int, tagStringTable *>::iterator it = m_mStringTable.find(id);
	if(it == m_mStringTable.end()) return _T("");
	return it->second->text1;
}

CDuiString CLangManagerUI::GetStringExtra(int id, LPCTSTR defaultstring)
{
	if(m_mStringTable.size() == 0) return _T("");
	std::map<int, tagStringTable *>::iterator it = m_mStringTable.find(id);
	if(it == m_mStringTable.end()) return _T("");
	return it->second->text2;
}

void CLangManagerUI::InitStringReource()
{
	m_bNeedSaveStringRecource = uiFalse;
	m_mStringResource.clear();

	CDuiString sPath = CLangManagerUI::GetLangPath();
	if (sPath.GetAt(sPath.GetLength() - 1) != _T('\\'))	sPath += _T('\\');
	sPath += _T("StringResource.lng");

	m_xmlStringRecource.load_file(sPath);

	CDuiXmlNode root = m_xmlStringRecource.child(_T("Language"));
	for (CDuiXmlNode node = root.child(_T("String")); node; node = node.next_sibling(_T("String")))
	{
		CDuiString id = node.attribute(_T("id")).as_string();
		CDuiString text = node.attribute(_T("text")).as_string();
		if (id.IsEmpty()) continue;;
		m_mStringResource[id] = text;
	}
}

CDuiString CLangManagerUI::LoadString(LPCTSTR defaultString)
{
	std::map<CDuiString, CDuiString>::iterator it = m_mStringResource.find(defaultString);
	if (it != m_mStringResource.end())
	{
		return it->second;
	}

	CDuiString id = defaultString;
	CDuiString text = defaultString;

	CDuiXmlNode node = m_xmlStringRecource.child_auto(_T("Language")).append_child(_T("String"));
	node.attribute_auto(_T("id")).set_value(id);
	node.attribute_auto(_T("text")).set_value(text);

	m_mStringResource[id] = text;

	m_bNeedSaveStringRecource = uiTrue;
	return text;
}

void CLangManagerUI::SaveStrings(LPCTSTR filePathName)
{
	if(m_bNeedSaveStringRecource)
		m_xmlStringRecource.save_file(filePathName);
}
} // namespace DuiLib

