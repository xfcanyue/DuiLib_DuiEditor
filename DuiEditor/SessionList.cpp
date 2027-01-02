#include "StdAfx.h"
#include "DuiEditor.h"
#include "SessionList.h"

CSessionList g_session;

CSessionList::CSessionList(void)
{
}

CSessionList::~CSessionList(void)
{
}

void CSessionList::Init()
{
	xml.load_file(g_strAppPath + _T("session.xml"));
}

BOOL CSessionList::Save()
{
	return xml.save_to_default_file();
}

CDuiXmlNode CSessionList::GetSession(LPCTSTR lpszPathName)
{
	if(!lpszPathName || *lpszPathName=='\0') return CDuiXmlNode();
	CDuiXmlNode nodeFile;

	CDuiXmlNode nodeSession = xml.child_auto("Session");
	for (CDuiXmlNode node = nodeSession.child("File"); node; node=node.next_sibling("File"))
	{
		if(CompareString(node.attribute("filename").as_string(), lpszPathName))
		{
			nodeFile = node;
		}
	}

	if(!nodeFile)
	{
		nodeFile = nodeSession.append_child("File");
		nodeFile.attribute_auto("filename").set_value(lpszPathName);
		Save();
	}

	CDuiXmlAttribute attrBackup = nodeFile.attribute_auto("backup");
	CString backupfile = attrBackup.as_string().GetData();
	if(backupfile.IsEmpty())
	{
		// always capture the complete file name including extension (if present)
		LPTSTR lpszTemp = (LPTSTR)lpszPathName;
		for (LPCTSTR lpsz = lpszPathName; *lpsz != '\0'; lpsz = _tcsinc(lpsz))
		{
			// remember last directory/drive separator
			if (*lpsz == '\\' || *lpsz == '/' || *lpsz == ':')
				lpszTemp = (LPTSTR)_tcsinc(lpsz);
		}
		CString fileTitle = lpszTemp;

		SYSTEMTIME st;
		GetLocalTime(&st);
		CString file;
		file.Format(_T("%s %04d-%02d-%02d %02d.%02d.%02d.%03d.xml"), fileTitle, 
			st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
		backupfile = g_strAppPath + _T("backup\\");
		CreateDirectory(backupfile,NULL);
		backupfile += file;

		attrBackup.set_value(backupfile);
		Save();
	}

	return nodeFile;
}

CString CSessionList::GetSessionFile(LPCTSTR lpszPathName)
{
	CString strFileName = lpszPathName;
	CDuiXmlNode fileSession = GetSession(lpszPathName);

	//对比时间戳，判断是否载入备份文件
	BOOL bModify = fileSession.attribute("ismodify").as_bool();
	BOOL bSafeClose = fileSession.attribute_auto("safeclose").as_bool();
	CString backup = fileSession.attribute("backup").as_string().GetData();
	if(!backup.IsEmpty() && PathFileExists(backup))
	{
		CFileStatus sta1;
		CFileStatus sta2;
		if(CFile::GetStatus(lpszPathName, sta1, NULL) && CFile::GetStatus(backup, sta2, NULL) && bModify && !bSafeClose)
		{
			if(sta1.m_mtime > sta2.m_mtime)
			{
				CString temp;
				temp.Format(_T("%s\r\n\r\n上次关闭软件没有保存文件，但是当前文件比备份新。 点\"是\"载入备份文件，点\"否\"载入当前文件。"), lpszPathName);
				if(AfxMessageBox(temp, MB_OKCANCEL) == IDOK)
				{
					strFileName = backup;
				}
				else //如果不载入备份文件，备份文件留着，创建新的
				{
					fileSession.attribute("ismodify").set_value(false);
					fileSession.attribute("backup").set_value("");
					Save();
				}
			}
			else if(sta1.m_mtime < sta2.m_mtime)
			{
				CString temp;
				temp.Format(_T("%s\r\n\r\n由于上次关闭软件没有保存文件，是否选择从备份载入？"), lpszPathName);
				if(AfxMessageBox(temp, MB_OKCANCEL) == IDOK)
				{
					strFileName = backup;
				}
				else //如果不载入备份文件，备份文件留着，创建新的
				{
					fileSession.attribute("ismodify").set_value(false);
					fileSession.attribute("backup").set_value("");
					Save();
				}
			}
		}
	}

	return strFileName;
}

CString CSessionList::GetSessionBackup(LPCTSTR lpszPathName)
{
	CDuiXmlNode node = GetSession(lpszPathName);
	if(!node) return _T("");

	if(node.attribute("ismodify").as_bool() == false)
	{
		node.attribute_auto("ismodify").set_value(true);
		Save();
	}
	return node.attribute("backup").as_string().GetData();
}

void CSessionList::DeleteSession(LPCTSTR lpszPathName)
{
	if(!lpszPathName || *lpszPathName=='\0') return;

	CDuiXmlNode nodeSession = xml.child_auto("Session");
	for (CDuiXmlNode node = nodeSession.child("File"); node; node=node.next_sibling("File"))
	{
		if(CompareString(node.attribute("filename").as_string(), lpszPathName))
		{
			//删除备份文件
			CString backup = node.attribute("backup").as_string().GetData();
			if(!backup.IsEmpty()) 
				::DeleteFile(backup);
			int err = GetLastError();

			//删除File节点
			nodeSession.remove_child(node);
			Save();
			return;
		}
	}
}

void CSessionList::OpenSession(LPCTSTR lpszPathName)
{
	CDuiXmlNode fileSession = GetSession(lpszPathName);
	if(fileSession)
	{
		fileSession.attribute_auto("safeclose").set_value(false);
		fileSession.attribute_auto("ismodify").set_value(false);
		Save();
	}
}

//正常关闭文件
void CSessionList::CloseSession(LPCTSTR lpszPathName)
{
	CDuiXmlNode fileSession = GetSession(lpszPathName);
	if(fileSession)
	{
		fileSession.attribute_auto("safeclose").set_value(true);
		Save();
	}
}

void CSessionList::ProcessSessionFileList()
{
	CDuiXmlNode nodeSession = xml.child_auto("Session");

	BOOL bMoveNext = TRUE;
	CDuiXmlNode node=nodeSession.child("File");
	while (node)
	{
		CString filename = node.attribute("filename").as_string().GetData();
		if(PathFileExists(filename))
		{		
			CDocTemplate* pTemplate;
			POSITION pos = AfxGetApp()->m_pDocManager->GetFirstDocTemplatePosition();
			while(pos != NULL)
			{
				pTemplate = AfxGetApp()->m_pDocManager->GetNextDocTemplate(pos);
				CDocument *pDocument = NULL;
				CDocTemplate::Confidence match = pTemplate->MatchDocType(filename, pDocument);
				if(match == CDocTemplate::yesAlreadyOpen) 
				{
					//这个文件已经打开了，可能双击打开的，可能出错了。
					break;
				}
				if(match == CDocTemplate::yesAttemptNative)
				{
					pTemplate->OpenDocumentFile(filename, TRUE, TRUE);
					break;
				}
			}
		}
		else
		{
			//文件不存在，删除这个节点
			CDuiXmlNode nodeTemp = node.next_sibling("File");
			nodeSession.remove_child(node);
			bMoveNext = FALSE;
			node = nodeTemp;
			Save();
		}

		if(bMoveNext)
			node=node.next_sibling("File");
		bMoveNext = TRUE;
	}
}