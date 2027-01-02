#include "StdAfx.h"
#include "MainFrame.h"


CMainFrame::CMainFrame(void)
{
}


CMainFrame::~CMainFrame(void)
{

}

CDuiString CMainFrame::GetSkinFile() 			
{ 
	return (LPCTSTR)g_strSkinFile; 
}

void CMainFrame::InitWindow()
{
	
}

//windows原生消息
LRESULT CMainFrame::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
	case WM_CREATE:		
		DuiWriteConsole(_T("WM_CREATE"));
		LoadConfigXml();
		break;
	case WM_CLOSE:		
		DuiWriteConsole(_T("WM_CLOSE"));
		break;
	case WM_DESTROY:	
		DuiWriteConsole(_T("WM_DESTROY"));
		break;
#if defined(WIN32) && !defined(UNDER_CE)
	case WM_NCACTIVATE:		
		break;
	case WM_NCCALCSIZE:		
		break;
	case WM_NCPAINT:		
		break;
	case WM_NCHITTEST:		
		break;
	case WM_GETMINMAXINFO:	
		break;
	case WM_MOUSEWHEEL:		
		break;
#endif
	case WM_SIZE:
		break;
	case WM_CHAR:		
		//DuiWriteConsole(_T("WM_CHAR"));	
		if(VK_ESCAPE == wParam)
			Close();
		break;
	case WM_SYSCOMMAND:		
		break;
	case WM_KEYDOWN:	
		break;
	case WM_KILLFOCUS:		
		break;
	case WM_SETFOCUS:		
		break;
	case WM_LBUTTONUP:		
		DuiWriteConsole(_T("WM_LBUTTONUP"));
		break;
	case WM_LBUTTONDOWN:	
		DuiWriteConsole(_T("WM_LBUTTONDOWN"));
		break;
	case WM_RBUTTONUP:		
		break;
	case WM_RBUTTONDOWN:	
		break;
	case WM_MOUSEMOVE:	
		//DuiWriteConsole(_T("WM_MOUSEMOVE"));
		break;
	case WM_MOUSEHOVER:	
		//DuiWriteConsole(_T("WM_MOUSEHOVER"));
		break;
	default:				
		break;
	}
	return __super::HandleMessage(uMsg, wParam, lParam);
}

void CMainFrame::Notify(TNotifyUI& msg)
{
	CString className = msg.pSender->GetClass();
	CString ControlName = msg.pSender->GetName().GetData();
	CString EventName = msg.sType.GetData();

	if(EventName != _T("timer"))
	{
		CString strText;
		strText.Format(_T("Notify: class='%s' name='%s' msg='%s'"), className, ControlName, EventName);
		DuiWriteConsole(strText);
	}
	__super::Notify(msg);
}

void CMainFrame::LoadConfigXml()
{
	return; //不要默认载入了。
	//load config.xml
	CString sConfigFile = (CResourceManager::Instance().GetResourcePath() + _T("config.xml")).GetData();
	CDuiXmlDocument xml;
	CPaintManagerUI *pManager = &m_pm;
	if(xml.load_file(sConfigFile))
	{
		CDuiXmlNode root = xml.child(_T("Window"));
		CString pstrClass;
		int nAttributes = 0;
		CString pstrName;
		CString pstrValue;
		LPTSTR pstr = NULL;
		for( CDuiXmlNode node = root.first_child() ; node; node = node.next_sibling() ) {
			if(node.type() != ui_node_element)	continue;
			pstrClass = node.name().GetData();
			if( _tcsicmp(pstrClass, _T("Font")) == 0 ) {
				CDuiString id;
				CString pFontName;
				int size = 12;
				bool bold = false;
				bool underline = false;
				bool italic = false;
				bool defaultfont = false;
				bool shared = false;
				for( CDuiXmlAttribute attr = node.first_attribute(); attr; attr=attr.next_attribute() ) {
					pstrName = attr.name().GetData();
					pstrValue = attr.value().GetData();
					if( _tcsicmp(pstrName, _T("id")) == 0 ) {
						id = pstrValue;
					}
					else if( _tcsicmp(pstrName, _T("name")) == 0 ) {
						pFontName = pstrValue;
					}
					else if( _tcsicmp(pstrName, _T("size")) == 0 ) {
						size = _tcstol(pstrValue, &pstr, 10);
					}
					else if( _tcsicmp(pstrName, _T("bold")) == 0 ) {
						bold = (_tcsicmp(pstrValue, _T("true")) == 0);
					}
					else if( _tcsicmp(pstrName, _T("underline")) == 0 ) {
						underline = (_tcsicmp(pstrValue, _T("true")) == 0);
					}
					else if( _tcsicmp(pstrName, _T("italic")) == 0 ) {
						italic = (_tcsicmp(pstrValue, _T("true")) == 0);
					}
					else if( _tcsicmp(pstrName, _T("default")) == 0 ) {
						defaultfont = (_tcsicmp(pstrValue, _T("true")) == 0);
					}
					else if( _tcsicmp(pstrName, _T("shared")) == 0 ) {
						shared = (_tcsicmp(pstrValue, _T("true")) == 0);
					}
				}
				if( !id.IsEmpty() && id != _T("-1") ) {
					TFontInfo info;
					info.id = id;
					if( !pFontName.IsEmpty() ) info.sFontName = pFontName;
					info.iSize = size;
					info.bBold = bold;
					info.bUnderline = underline;
					info.bItalic = italic;
					pManager->AddFontInfo(info, defaultfont, shared);
				}
			}
			else if( _tcsicmp(pstrClass, _T("Default")) == 0 ) {
				CString pControlName;
				CString pControlValue;
				bool shared = false;
				for( CDuiXmlAttribute attr = node.first_attribute(); attr; attr=attr.next_attribute() ) {
					pstrName = attr.name().GetData();
					pstrValue = attr.value().GetData();
					if( _tcsicmp(pstrName, _T("name")) == 0 ) {
						pControlName = pstrValue;
					}
					else if( _tcsicmp(pstrName, _T("value")) == 0 ) {
						pControlValue = pstrValue;
					}
					else if( _tcsicmp(pstrName, _T("shared")) == 0 ) {
						shared = (_tcsicmp(pstrValue, _T("true")) == 0);
					}
				}
				if( !pControlName.IsEmpty() ) {
					pManager->AddDefaultAttributeList(pControlName, pControlValue, shared);
				}
			}
			else if( _tcsicmp(pstrClass, _T("Style")) == 0 ) {
				CString pName;
				CString pStyle;
				bool shared = false;
				for( CDuiXmlAttribute attr = node.first_attribute(); attr; attr=attr.next_attribute() ) {
					pstrName = attr.name().GetData();
					pstrValue = attr.value().GetData();
					if( _tcsicmp(pstrName, _T("name")) == 0 ) {
						pName = pstrValue;
					}
					else if( _tcsicmp(pstrName, _T("value")) == 0 ) {
						pStyle = pstrValue;
					}
					else if( _tcsicmp(pstrName, _T("shared")) == 0 ) {
						shared = (_tcsicmp(pstrValue, _T("true")) == 0);
					}
				}
				if( !pName.IsEmpty() ) {
					pManager->AddStyle(pName, pStyle, shared);
				}
			}
			else if (_tcsicmp(pstrClass, _T("Import")) == 0) {
				CString pstrPath;
				for( CDuiXmlAttribute attr = node.first_attribute(); attr; attr=attr.next_attribute() ) {
					pstrName = attr.name().GetData();
					pstrValue = attr.value().GetData();
					if (_tcsicmp(pstrName, _T("fontfile")) == 0) {
						pstrPath = pstrValue;
					}
				}
				if (!pstrPath.IsEmpty()) {
					CPaintManagerUI::ImportFont(pstrPath, _T("")); 
				}
			}
		}
	}
}