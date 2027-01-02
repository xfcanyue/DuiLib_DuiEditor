// DlgSelectFile.cpp : 实现文件
//

#include "stdafx.h"
#include "DuiEditor.h"
#include "DlgSelectFile.h"
#include "afxdialogex.h"


// CDlgSelectFile 对话框

IMPLEMENT_DYNAMIC(CDlgSelectFile, CDialogEx)

CDlgSelectFile::CDlgSelectFile(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDlgSelectFile::IDD, pParent)
{

}

CDlgSelectFile::~CDlgSelectFile()
{
}

void CDlgSelectFile::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_fileList);
}


BEGIN_MESSAGE_MAP(CDlgSelectFile, CDialogEx)
	ON_BN_CLICKED(IDOK, &CDlgSelectFile::OnBnClickedOk)
END_MESSAGE_MAP()


// CDlgSelectFile 消息处理程序


BOOL CDlgSelectFile::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	CString strTile;
	GetWindowText(strTile);
	if(m_eWorkType == eWORK_EXPORT_RES)
	{
		SetWindowText(strTile += _T(" （Res.xml）"));
		m_fileTitle = _T("Res.xml");
	}
	else if(m_eWorkType == eWORK_EXPORT_LANG)
	{
		SetWindowText(strTile += _T(" （语言包）"));
		m_fileTitle = _T("lan_");
	}
	else if(m_eWorkType == eWORK_EXPORT_NAME)
	{
		SetWindowText(strTile += _T(" （name属性）"));
		m_fileTitle = _T("ui_control_name");
	}


	m_fileList.SetFont(GetFont());
	LoadList(g_proj.GetProjectPath());
	return TRUE;  // return TRUE unless you set the focus to a control
	// 异常: OCX 属性页应返回 FALSE
}

void CDlgSelectFile::LoadList(LPCTSTR pstrPath)
{
	CDC *pDC = GetDC();
	TEXTMETRIC tm;
	pDC->GetTextMetrics(&tm);
	ReleaseDC(pDC);

	CString strPath = pstrPath;
	if(strPath.GetAt(strPath.GetLength()-1) != _T('\\'))
		strPath += _T("\\");
	CFileFind finder;
	BOOL bFind = finder.FindFile(strPath + _T("*.*"));
	while (bFind)
	{
		bFind = finder.FindNextFile();
		if(finder.IsDots()) continue;
		if(finder.IsDirectory())
		{
			LoadList(finder.GetFilePath());
		}
		else 
		{
			if(IsNeedLoadToList(finder))
			{
				int n = m_fileList.AddString(finder.GetFilePath());
				m_fileList.SetItemHeight(n, tm.tmHeight + 8);
				m_fileList.SetCheck(n, TRUE);
			}
			/*
			CString fileName = finder.GetFilePath();
			int nFind = fileName.ReverseFind(_T('.'));
			if(nFind >= 0)
			{
				fileName = fileName.Right(fileName.GetLength() - nFind - 1);
				if(fileName.CompareNoCase(_T("xml")) == 0)
				{
					int n = m_fileList.AddString(finder.GetFilePath());
					m_fileList.SetItemHeight(n, tm.tmHeight + 8);

					if(finder.GetFileTitle() != _T("config"))
						m_fileList.SetCheck(n, TRUE);
				}
			}
			*/
		}
	}
}

BOOL CDlgSelectFile::IsNeedLoadToList(CFileFind &finder)
{
	CString fileName = finder.GetFilePath();
	int nFind = fileName.ReverseFind(_T('.'));
	if(nFind < 0) return FALSE;

	CString fileExtName = fileName.Right(fileName.GetLength() - nFind - 1);

	if(m_eWorkType == eWORK_EXPORT_RES)
	{
		if(fileExtName.CompareNoCase(_T("xml")) == 0)
			return TRUE;
		if((fileExtName.CompareNoCase(_T("jpg")) == 0)  ||
			(fileExtName.CompareNoCase(_T("bmp")) == 0) ||
			(fileExtName.CompareNoCase(_T("png")) == 0) ||
			(fileExtName.CompareNoCase(_T("gif")) == 0) ||
			(fileExtName.CompareNoCase(_T("ico")) == 0) ||
			(fileExtName.CompareNoCase(_T("svg")) == 0) )
			return TRUE;
	}
	else if(m_eWorkType == eWORK_EXPORT_LANG)
	{
		if(fileExtName.CompareNoCase(_T("xml")) == 0)
			return TRUE;
	}
	else if(m_eWorkType == eWORK_EXPORT_NAME)
	{
		if(fileExtName.CompareNoCase(_T("xml")) == 0)
			return TRUE;
	}

	return FALSE;
}

void CDlgSelectFile::OnBnClickedOk()
{
	if(m_eWorkType == eWORK_EXPORT_RES)
	{
		OnExportRes();
	}
	else if(m_eWorkType == eWORK_EXPORT_LANG)
	{
		OnExportLang();
	}
	else if(m_eWorkType == eWORK_EXPORT_NAME)
	{
		OnExportName();
	}

	AfxMessageBox(_T("导出结束"));	
	CDialogEx::OnOK();
}

void CDlgSelectFile::OnExportRes()
{
	TCHAR BASED_CODE szFilter[] = _T("xml(*.xml)|*.xml||");
	CFileDialog fileDlg(FALSE,_T("xml"), g_proj.GetProjectPath() + m_fileTitle, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
	fileDlg.m_ofn.lStructSize = 88;
	if(fileDlg.DoModal() != IDOK)	return;

	CDuiXmlDocument xmlRes;
	CDuiXmlNode rootRes = xmlRes.child_auto("Res");

	//第一次写入Xml文件名，这其实是给所有Xml文件定义别名
	int rows = m_fileList.GetCount();
	for (int i=0; i<rows; i++)
	{
		CString fileName;
		m_fileList.GetText(i, fileName);

		int nFind = fileName.ReverseFind(_T('.'));
		CString fileExtName;
		if(nFind > 0)
		{
			fileExtName = fileName.Right(fileName.GetLength() - nFind - 1);
		}

		if(fileExtName.CompareNoCase(_T("xml")) == 0)
		{
			int nFind = fileName.Find(g_proj.GetProjectPath());
			if(nFind == 0)
			{
				fileName.Delete(0, g_proj.GetProjectPath().GetLength());
			}

			CString idName = fileName;
			CString pathName = fileName;

			CDuiXmlNode nodeXml = rootRes.append_child("Xml");
			nodeXml.attribute_auto("id").set_value(idName);
			nodeXml.attribute_auto("path").set_value(pathName);
		}	
	}

	//第二次写入Image资源，这其实是给所有图片文件定义别名
	rows = m_fileList.GetCount();
	for (int i=0; i<rows; i++)
	{
		CString fileName;
		m_fileList.GetText(i, fileName);

		int nFind = fileName.ReverseFind(_T('.'));
		CString fileExtName;
		if(nFind > 0)
		{
			fileExtName = fileName.Right(fileName.GetLength() - nFind - 1);
		}

		if((fileExtName.CompareNoCase(_T("jpg")) == 0)  ||
			(fileExtName.CompareNoCase(_T("bmp")) == 0) ||
			(fileExtName.CompareNoCase(_T("png")) == 0) ||
			(fileExtName.CompareNoCase(_T("gif")) == 0) ||
			(fileExtName.CompareNoCase(_T("ico")) == 0) ||
			(fileExtName.CompareNoCase(_T("svg")) == 0) )
		{
			int nFind = fileName.Find(g_proj.GetProjectPath());
			if(nFind == 0)
			{
				fileName.Delete(0, g_proj.GetProjectPath().GetLength());
			}

			CString idName = fileName;
			CString pathName = fileName;

			CDuiXmlNode nodeXml = rootRes.append_child("Image");
			nodeXml.attribute_auto("id").set_value(idName);
			nodeXml.attribute_auto("value").set_value(pathName);
		}	
	}

	xmlRes.save_file(fileDlg.GetPathName());
}

void CDlgSelectFile::OnExportLang()
{
	TCHAR BASED_CODE szFilter[] = _T("xml(*.xml)|*.xml||");
	CFileDialog fileDlg(FALSE,_T("xml"), g_proj.GetProjectPath() + m_fileTitle, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
	fileDlg.m_ofn.lStructSize = 88;
	if(fileDlg.DoModal() != IDOK)	return;

	CDuiXmlDocument xmlLang;
	CDuiXmlNode rootLang = xmlLang.child_auto("Res");

	int rows = m_fileList.GetCount();
	for (int i=0; i<rows; i++)
	{
		CString fileName;
		m_fileList.GetText(i, fileName);

		CDuiXmlDocument xml;
		CDuiXmlParseResult ret = xml.load_file(fileName);
		if(ret.status != CDuiXmlParseResult::status_ok)
		{
			AfxMessageBox(fileName + _T(" 读取文件失败"));
			continue;
		}
		_buildLangPackage(rootLang, xml.root());
	}

	xmlLang.save_file(fileDlg.GetPathName());
}

void CDlgSelectFile::_buildLangPackage(CDuiXmlNode rootLang, CDuiXmlNode nodeSkin)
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
				nodeLang.attribute_auto("value").set_value(text);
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
				nodeLang.attribute_auto("value").set_value(tooltip);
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
				nodeLang.attribute_auto("value").set_value(tipvalue);
			}		
		}
	}

	for (CDuiXmlNode node = nodeSkin.first_child(); node; node=node.next_sibling())
	{
		_buildLangPackage(rootLang, node);
	}	
}

void CDlgSelectFile::OnExportName()
{
	TCHAR BASED_CODE szFilter[] = _T("c++ header file|*.h||");
	CFileDialog fileDlg(FALSE,_T("h"), g_proj.GetProjectPath() + m_fileTitle, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,szFilter);
	fileDlg.m_ofn.lStructSize = 88;
	if(fileDlg.DoModal() != IDOK)	return;

	CFile f;
	if(!f.Open(fileDlg.GetPathName(), CFile::modeReadWrite|CFile::modeCreate|CFile::typeBinary))
	{
		AfxMessageBox(fileDlg.GetPathName() + _T(" 创建文件失败"));
		return;
	}

	CStringA sTitle = "//项目中的Name属性定义\r\n//\r\n\r\n\r\n";
	f.Write(sTitle, sTitle.GetLength());

	m_arrMacroName.RemoveAll();
	int rows = m_fileList.GetCount();
	for (int i=0; i<rows; i++)
	{
		CString fileName;
		m_fileList.GetText(i, fileName);

		CDuiXmlDocument xml;
		CDuiXmlParseResult ret = xml.load_file(fileName);
		if(ret.status != CDuiXmlParseResult::status_ok)
		{
			AfxMessageBox(fileName + _T(" 读取文件失败"));
			continue;
		}
		
		//导出文件名
		int nFind = fileName.Find(g_proj.GetProjectPath());
		if(nFind == 0)
		{
			fileName.Delete(0, g_proj.GetProjectPath().GetLength()); //转为项目相对路径
		}

		CString fileTitleName;
		nFind = fileName.ReverseFind(_T('.'));
		if(nFind > 0)
		{
			fileTitleName = fileName.Left(nFind); //去掉扩展名
		}

		CString sName = fileName;
		CString sMacroName = fileTitleName;
		sMacroName.Replace(_T('\\'), _T('_')); //路径里面的斜杠转为下划线“_”
		sMacroName.MakeUpper();
		sMacroName = _T("UIF_") + sMacroName; //加个一个前缀
		if(m_arrMacroName.Find(sMacroName))
		{
			AfxMessageBox(sMacroName + _T(" 宏名字重复")); //给文件定义宏名不能重复的。
			return;
		}
		_WriteNameMacroFile(f, sMacroName, sName);

		//导出控件名
		_buildNameMacroFile(f, xml.root());

		//每写完一个文件，加入一个换行，用于区分每个文件自身的控件
		//当控件的宏名重复时，区分的不会准确了。
		f.Write("\r\n", 2);
	}

	f.Close();
}

void CDlgSelectFile::_buildNameMacroFile(CFile &f, CDuiXmlNode nodeSkin)
{
	//Font不要导出
	if(CompareString(nodeSkin.name(), "Font"))
		return;

	//Default不要导出
	if(CompareString(nodeSkin.name(), "Default"))
		return;

	CDuiXmlAttribute attr = nodeSkin.attribute("name");
	if(attr)
	{
		CString sName = attr.as_string().GetData();
		if(!sName.IsEmpty())
		{
			CString sMacroName = sName;
			sMacroName.MakeUpper();

			//加个一个前缀
			sMacroName = _T("UIS_") + sMacroName;

			_WriteNameMacroFile(f, sMacroName, sName);
		}
	}

	for (CDuiXmlNode node = nodeSkin.first_child(); node; node=node.next_sibling())
	{
		_buildNameMacroFile(f, node);
	}	
}


void CDlgSelectFile::_WriteNameMacroFile(CFile &f, CString &sMacroName, CString &sName)
{
	//已经存在的不要写入
	if(m_arrMacroName.Find(sMacroName))
		return;
	m_arrMacroName.Add(sMacroName, true);

	CStringA sWrite;
	sWrite.Format("#define %s", CDuiStringA((LPCTSTR)(sMacroName)).GetData());

	//加入一些制表符，让文件好看点
	int tTimes = 12 - sWrite.GetLength()/4;
	if(tTimes <= 0)
		sWrite += " ";
	else
	{
		for(int i=0; i<tTimes; i++) 
			sWrite += "\t";
	}
	sWrite += "_T(\"";
	sWrite += CDuiStringA((LPCTSTR)(sName)).GetData();
	sWrite += "\")";
	sWrite += "\r\n";
	f.Write(sWrite, sWrite.GetLength());
}