// DlgBuildLanguagePackage.cpp : 实现文件
//

#include "stdafx.h"
#include "DuiEditor.h"
#include "DlgBuildLanguagePackage.h"
#include "afxdialogex.h"

#include "UIManager.h"
// CDlgBuildLanguagePackage 对话框

IMPLEMENT_DYNAMIC(CDlgBuildLanguagePackage, CDialogEx)

CDlgBuildLanguagePackage::CDlgBuildLanguagePackage(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgBuildLanguagePackage::IDD, pParent)
{

}

CDlgBuildLanguagePackage::~CDlgBuildLanguagePackage()
{
}

void CDlgBuildLanguagePackage::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDlgBuildLanguagePackage, CDialogEx)
	ON_BN_CLICKED(IDOK, &CDlgBuildLanguagePackage::OnBnClickedOk)
END_MESSAGE_MAP()


// CDlgBuildLanguagePackage 消息处理程序


BOOL CDlgBuildLanguagePackage::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	CRect rectDummy;
	if (!sci.Create(0, WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_CLIPCHILDREN, rectDummy, this, ID_SCI_WND))
	{
		AfxMessageBox(_T("create SciLexer window error."));
		return -1;      // 未能创建
	}
	sci.InitXML();
	sci.sci_SetMargins(0);
	sci.sci_UsePopup(FALSE);

	CRect rcClient, rc;
	GetClientRect(rcClient);
	GetDlgItem(IDC_STATIC_WND)->GetWindowRect(rc);
	sci.MoveWindow(0,0,rcClient.Width(), rc.Height());

	CDuiXmlDocument xml;
	xml.append_child(ui_node_comment).set_value(" 这个接口生成的语言包的类型如下 ");
	xml.append_child(ui_node_comment).set_value(" id属性对应于控件上的文本 ");
	xml.append_child(ui_node_comment).set_value(" value属性对应语言相关的文本 ");
	xml.append_child(ui_node_comment).set_value(" 简单的说，就是以控件text为关键字建立的一张表。 ");
	xml.append_child(ui_node_comment).set_value(" 这个操作是打开语言包文件进行更新写入 ");
	xml.append_child(ui_node_comment).set_value(" 多个语言包的同步维护建议使用NodePad++的Compare插件 ");
	xml.append_child(ui_node_comment).set_value(" 请做好备份！ ");

	CDuiXmlNode nodeRes = xml.child_auto("Res");
	CDuiXmlNode nodeText = nodeRes.append_child("Text");
	nodeText.attribute_auto("id").set_value("简体中文");
	nodeText.attribute_auto("value").set_value("繁體中文");

	nodeText = nodeRes.append_child("Text");
	nodeText.attribute_auto("id").set_value("DuiEditor");
	nodeText.attribute_auto("value").set_value("DuiLib設計器");

	sci.sci_SetText(xml.ToStringUtf8());
	sci.sci_SetReadOnly(TRUE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}


void CDlgBuildLanguagePackage::OnBnClickedOk()
{
	CDuiXmlNode root = GetUIManager()->GetDocument()->m_doc.child("Window");
	if(!root)
	{
		root = GetUIManager()->GetDocument()->m_doc.child("Menu");
		if(!root)
		{
			AfxMessageBox(_T("只有根节点为Window或Menu才能生成语言包！"));
			return;
		}
	}

	static TCHAR BASED_CODE szFilter[] = _T("xml(*.xml)|*.xml||");
	//CFileDialog fileDlg(FALSE,_T("xml"), GetUIManager()->GetManager()->GetResourcePath() + _T("lang"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
	CFileDialog fileDlg(FALSE,_T("xml"), g_proj.GetProjectPath() + _T("lang"), OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
	fileDlg.m_ofn.lStructSize = 88;
	if(fileDlg.DoModal() != IDOK)	return;

	CDuiXmlDocument xml;
	CDuiXmlParseResult ret = xml.load_file(fileDlg.GetPathName());

	CDuiXmlNode rootLang = xml.child_auto("Res");
	_buildLangPackage(rootLang, root);
	xml.save_file(fileDlg.GetPathName());

	CDialogEx::OnOK();
}

void CDlgBuildLanguagePackage::_buildLangPackage(CDuiXmlNode rootLang, CDuiXmlNode nodeSkin)
{
	CString text = nodeSkin.attribute("text").as_string().GetData();
	CString tooltip = nodeSkin.attribute("tooltip").as_string().GetData();
	CString tipvalue = nodeSkin.attribute("tipvalue").as_string().GetData();
	BOOL bResourceText = nodeSkin.attribute("resourcetext").as_bool();
	if(bResourceText)
	{
		if(!text.IsEmpty())
		{
			//已经存在的文本不要重复写入
			CDuiXmlNode nodeFind = rootLang.find_child_by_attribute("Text", "id", text);
			if(!nodeFind)
			{
				CDuiXmlNode nodeLang = rootLang.append_child("Text");
				nodeLang.attribute_auto("id").set_value(text);
				nodeLang.attribute_auto("value").set_value("");
			}		
		}

		if(!tooltip.IsEmpty())
		{
			//已经存在的文本不要重复写入
			CDuiXmlNode nodeFind = rootLang.find_child_by_attribute("Text", "id", tooltip);
			if(!nodeFind)
			{
				CDuiXmlNode nodeLang = rootLang.append_child("Text");
				nodeLang.attribute_auto("id").set_value(tooltip);
				nodeLang.attribute_auto("value").set_value("");
			}		
		}

		if(!tipvalue.IsEmpty())
		{
			//已经存在的文本不要重复写入
			CDuiXmlNode nodeFind = rootLang.find_child_by_attribute("Text", "id", tipvalue);
			if(!nodeFind)
			{
				CDuiXmlNode nodeLang = rootLang.append_child("Text");
				nodeLang.attribute_auto("id").set_value(tipvalue);
				nodeLang.attribute_auto("value").set_value("");
			}		
		}
	}

	for (CDuiXmlNode node = nodeSkin.first_child(); node; node=node.next_sibling())
	{
		_buildLangPackage(rootLang, node);
	}	
}