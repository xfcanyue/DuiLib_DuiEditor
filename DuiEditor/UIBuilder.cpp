#include "StdAfx.h"
#include "DuiEditor.h"
#include "UIBuilder.h"

#include "DlgCustomControl.h"

CUIBuilder::CUIBuilder()  : m_pCallback(NULL), m_pstrtype(NULL)
{
	m_instance = NULL;
	m_bOpenConfigFile = false;
}


CUIBuilder::~CUIBuilder(void)
{
}
CControlUI* CUIBuilder::Create(CDuiXmlNode xmldoc, IUIBuilderCallback* pCallback, CPaintManagerUI* pManager, CControlUI* pParent)
{
	m_pCallback = pCallback;
	//CDuiXmlNode root = xmldoc.child("Window");
	//if( !root) return NULL;

	CDuiXmlNode root;
	for (CDuiXmlNode node=xmldoc.first_child(); node; node=node.next_sibling())
	{
		if(node.type() == ui_node_element) //找到第一个节点, 而不是找Window节点, 因为手写的Include子窗口不带window节点
		{
			root = node;
			break;
		}
	}
	if( !root) return NULL;

	if(!g_proj.IsLoadedConfig())
	{
		g_proj.LoadConfig(pManager);
	}

	if( pManager ) {
		CString pstrClass = NULL;
		int nAttributes = 0;
		CString pstrName = NULL;
		CString pstrValue = NULL;
		LPTSTR pstr = NULL;
		for( CDuiXmlNode node = root.first_child() ; node; node = node.next_sibling() ) {
			if(node.type() != ui_node_element)	continue;
			pstrClass = node.name().GetData();
			if( _tcsicmp(pstrClass, _T("Font")) == 0 ) {
				CString id;
				CString pFontName = NULL;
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
					info.id = (LPCTSTR)id;
					if( !pFontName.IsEmpty() ) info.sFontName = (LPCTSTR)pFontName;
					info.iSize = size;
					info.bBold = bold;
					info.bUnderline = underline;
					info.bItalic = italic;
					pManager->AddFontInfo(info, defaultfont, shared);
				}
			}
			else if( _tcsicmp(pstrClass, _T("Default")) == 0 ) {
				CString pControlName = NULL;
				CString pControlValue = NULL;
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
				if( pControlName ) {
					pManager->AddDefaultAttributeList(pControlName, pControlValue, shared);
				}
			}
			else if( _tcsicmp(pstrClass, _T("Style")) == 0 ) {
				CString pName = NULL;
				CString pStyle = NULL;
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
				if( pName ) {
					pManager->AddStyle(pName, pStyle, shared);
				}
			}
			else if (_tcsicmp(pstrClass, _T("Import")) == 0) {
				CString pstrPath = NULL;
				for( CDuiXmlAttribute attr = node.first_attribute(); attr; attr=attr.next_attribute() ) {
					pstrName = attr.name().GetData();
					pstrValue = attr.value().GetData();
					if (_tcsicmp(pstrName, _T("fontfile")) == 0) {
						pstrPath = pstrValue;
					}
				}
				if (pstrPath) {
					CPaintManagerUI::ImportFont(pstrPath, _T("")); 
				}
			}
		}

		pstrClass = root.name().GetData();
		if( _tcsicmp(pstrClass, _T("Window")) == 0 ) 
		{
			if( pManager->GetPaintWindow()  && !pManager->IsInitWindowParameter()) //modify by liqs99
			{
				SetWindowAttribute(pManager, root);
				pManager->SetInitWindowParameter(true); //modify by liqs99
			}
		}
	}

	return _Parse(root, pParent, pManager);
}

void CUIBuilder::SetWindowAttribute(CPaintManagerUI *pManager, CDuiXmlNode node)
{
	if( !pManager->GetPaintWindow() ) return;

	for (CDuiXmlAttribute attr=node.first_attribute(); attr; attr=attr.next_attribute())
	{
		CDuiString pstrName = attr.name().GetData();
		CDuiString strValue = attr.value().GetData();

		if( _tcsicmp(pstrName, _T("size")) == 0 ) {
			LPTSTR pstr = NULL;
			int cx = _tcstol(strValue, &pstr, 10);  ASSERT(pstr);    
			int cy = _tcstol(pstr + 1, &pstr, 10);    ASSERT(pstr); 
			pManager->SetInitSize(pManager->GetDPIObj()->ScaleInt(cx), pManager->GetDPIObj()->ScaleInt(cy));
		} 
		else if( _tcsicmp(pstrName, _T("sizebox")) == 0 ) {
			RECT rcSizeBox = { 0 };
			LPTSTR pstr = NULL;
			rcSizeBox.left = _tcstol(strValue, &pstr, 10);  ASSERT(pstr);    
			rcSizeBox.top = _tcstol(pstr + 1, &pstr, 10);    ASSERT(pstr);    
			rcSizeBox.right = _tcstol(pstr + 1, &pstr, 10);  ASSERT(pstr);    
			rcSizeBox.bottom = _tcstol(pstr + 1, &pstr, 10); ASSERT(pstr);    
			pManager->SetSizeBox(rcSizeBox);
		}
		else if( _tcsicmp(pstrName, _T("caption")) == 0 ) {
			RECT rcCaption = { 0 };
			LPTSTR pstr = NULL;
			rcCaption.left = _tcstol(strValue, &pstr, 10);  ASSERT(pstr);    
			rcCaption.top = _tcstol(pstr + 1, &pstr, 10);    ASSERT(pstr);    
			rcCaption.right = _tcstol(pstr + 1, &pstr, 10);  ASSERT(pstr);    
			rcCaption.bottom = _tcstol(pstr + 1, &pstr, 10); ASSERT(pstr);    
			pManager->SetCaptionRect(rcCaption);
		}
		else if( _tcsicmp(pstrName, _T("roundcorner")) == 0 ) {
			LPTSTR pstr = NULL;
			int cx = _tcstol(strValue, &pstr, 10);  ASSERT(pstr);    
			int cy = _tcstol(pstr + 1, &pstr, 10);    ASSERT(pstr); 
			pManager->SetRoundCorner(cx, cy);
		} 
		else if( _tcsicmp(pstrName, _T("mininfo")) == 0 ) {
			LPTSTR pstr = NULL;
			int cx = _tcstol(strValue, &pstr, 10);  ASSERT(pstr);    
			int cy = _tcstol(pstr + 1, &pstr, 10);    ASSERT(pstr); 
			pManager->SetMinInfo(cx, cy);
		}
		else if( _tcsicmp(pstrName, _T("maxinfo")) == 0 ) {
			LPTSTR pstr = NULL;
			int cx = _tcstol(strValue, &pstr, 10);  ASSERT(pstr);    
			int cy = _tcstol(pstr + 1, &pstr, 10);    ASSERT(pstr); 
			pManager->SetMaxInfo(cx, cy);
		}
		else if( _tcsicmp(pstrName, _T("showdirty")) == 0 ) {
			pManager->SetShowUpdateRect(_tcsicmp(strValue, _T("true")) == 0);
		} 
		else if( _tcsicmp(pstrName, _T("opacity")) == 0 || _tcsicmp(pstrName, _T("alpha")) == 0 ) {
			pManager->SetOpacity(_ttoi(strValue));
		} 
		else if( _tcscmp(pstrName, _T("layeredopacity")) == 0 ) {
			pManager->SetLayeredOpacity(_ttoi(strValue));
		} 
		else if( _tcscmp(pstrName, _T("layered")) == 0 || _tcscmp(pstrName, _T("bktrans")) == 0) {
			pManager->SetLayered(_tcsicmp(strValue, _T("true")) == 0);
		}
		else if( _tcscmp(pstrName, _T("layeredimage")) == 0 ) {
			pManager->SetLayered(true);
			pManager->SetLayeredImage(strValue);
		} 
		else if( _tcscmp(pstrName, _T("noactivate")) == 0 ) {
			pManager->SetNoActivate(_tcsicmp(strValue, _T("true")) == 0);
		}
		else if( _tcsicmp(pstrName, _T("disabledfontcolor")) == 0 ) {
			if( *strValue == _T('#')) strValue = ::CharNext(strValue);
			LPTSTR pstr = NULL;
			DWORD clrColor = _tcstoul(strValue, &pstr, 16);
			pManager->SetDefaultDisabledColor(clrColor);
		} 
		else if( _tcsicmp(pstrName, _T("defaultfontcolor")) == 0 ) {
			if( *strValue == _T('#')) strValue = ::CharNext(strValue);
			LPTSTR pstr = NULL;
			DWORD clrColor = _tcstoul(strValue, &pstr, 16);
			pManager->SetDefaultFontColor(clrColor);
		}
		else if( _tcsicmp(pstrName, _T("linkfontcolor")) == 0 ) {
			if( *strValue == _T('#')) strValue = ::CharNext(strValue);
			LPTSTR pstr = NULL;
			DWORD clrColor = _tcstoul(strValue, &pstr, 16);
			pManager->SetDefaultLinkFontColor(clrColor);
		} 
		else if( _tcsicmp(pstrName, _T("linkhoverfontcolor")) == 0 ) {
			if( *strValue == _T('#')) strValue = ::CharNext(strValue);
			LPTSTR pstr = NULL;
			DWORD clrColor = _tcstoul(strValue, &pstr, 16);
			pManager->SetDefaultLinkHoverFontColor(clrColor);
		} 
		else if( _tcsicmp(pstrName, _T("selectedcolor")) == 0 ) {
			if( *strValue == _T('#')) strValue = ::CharNext(strValue);
			LPTSTR pstr = NULL;
			DWORD clrColor = _tcstoul(strValue, &pstr, 16);
			pManager->SetDefaultSelectedBkColor(clrColor);
		} 
		else if( _tcsicmp(pstrName, _T("shadowsize")) == 0 ) {
			pManager->GetShadow()->SetSize(_ttoi(strValue));
		}
		else if( _tcsicmp(pstrName, _T("shadowsharpness")) == 0 ) {
			pManager->GetShadow()->SetSharpness(_ttoi(strValue));
		}
		else if( _tcsicmp(pstrName, _T("shadowdarkness")) == 0 ) {
			pManager->GetShadow()->SetDarkness(_ttoi(strValue));
		}
		else if( _tcsicmp(pstrName, _T("shadowposition")) == 0 ) {
			LPTSTR pstr = NULL;
			int cx = _tcstol(strValue, &pstr, 10);  ASSERT(pstr);    
			int cy = _tcstol(pstr + 1, &pstr, 10);    ASSERT(pstr); 
			pManager->GetShadow()->SetPosition(cx, cy);
		}
		else if( _tcsicmp(pstrName, _T("shadowcolor")) == 0 ) {
			if( *strValue == _T('#')) strValue = ::CharNext(strValue);
			LPTSTR pstr = NULL;
			DWORD clrColor = _tcstoul(strValue, &pstr, 16);
			pManager->GetShadow()->SetColor(clrColor);
		}
		else if( _tcsicmp(pstrName, _T("shadowcorner")) == 0 ) {
			RECT rcCorner = { 0 };
			LPTSTR pstr = NULL;
			rcCorner.left = _tcstol(strValue, &pstr, 10);  ASSERT(pstr);    
			rcCorner.top = _tcstol(pstr + 1, &pstr, 10);    ASSERT(pstr);    
			rcCorner.right = _tcstol(pstr + 1, &pstr, 10);  ASSERT(pstr);    
			rcCorner.bottom = _tcstol(pstr + 1, &pstr, 10); ASSERT(pstr);    
			pManager->GetShadow()->SetShadowCorner(rcCorner);
		}
		else if( _tcsicmp(pstrName, _T("shadowimage")) == 0 ) {
			pManager->GetShadow()->SetImage(strValue);
		}
		else if( _tcsicmp(pstrName, _T("showshadow")) == 0 ) {
			pManager->GetShadow()->ShowShadow(_tcsicmp(strValue, _T("true")) == 0);
		} 
		else if( _tcsicmp(pstrName, _T("gdiplustext")) == 0 ) {
			pManager->SetUseGdiplusText(_tcsicmp(strValue, _T("true")) == 0);
		} 
		else if( _tcsicmp(pstrName, _T("renderengine")) == 0 ) 
		{
			if( _tcsicmp(strValue, _T("gdi")) == 0 )
				pManager->SetRenderEngineType(DuiLib_Render_Default);
			else if( _tcsicmp(strValue, _T("gdiplus")) == 0 )
				pManager->SetRenderEngineType(DuiLib_Render_GdiPlus);
		} 
		else if( _tcsicmp(pstrName, _T("textrenderinghint")) == 0 ) {
			pManager->SetGdiplusTextRenderingHint(_ttoi(strValue));
		} 
		else if( _tcsicmp(pstrName, _T("tooltiphovertime")) == 0 ) {
			pManager->SetTooltipHoverTime(_ttoi(strValue));
		} 
		else if( _tcsicmp(pstrName, _T("forcehsl")) == 0 ) 
		{
			pManager->SetForceHSL(_tcsicmp(strValue, _T("true")) == 0);
		} 
		else if( _tcsicmp(pstrName, _T("hsl")) == 0 ) 
		{
			int h = 180, s=100, l=100;
			LPTSTR pstr = NULL;
			h = _tcstol(strValue, &pstr, 10);  ASSERT(pstr);    
			s = _tcstol(pstr + 1, &pstr, 10);    ASSERT(pstr);    
			l = _tcstol(pstr + 1, &pstr, 10);  ASSERT(pstr); 
			pManager->SetHSL(h, s, l);
		} 
		else if( _tcsicmp(pstrName, _T("theme")) == 0 ) 
		{
			if(strValue.CompareNoCase(_T("none"))  == 0)
				CThemeManager::Instance().Clear();
			else
				CThemeManager::Instance().LoadTheme(strValue);
		}
	}

	// Match CDialogBuilder::ParseWindow so theme window attributes (defaultfontcolor, ...) apply.
	CThemeManager::Instance().ApplyWindow(pManager);
}


CControlUI* CUIBuilder::_Parse(CDuiXmlNode root,  CControlUI* pParent, CPaintManagerUI* pManager)
{
	IContainerUI* pContainer = NULL;
	CControlUI* pReturn = NULL;
	for( CDuiXmlNode node = root.first_child() ; node; node = node.next_sibling() ) 
	{
		if(node.type() != ui_node_element)	
			continue;

		CString pstrClass = node.name().GetData();
		if( _tcsicmp(pstrClass, _T("Image")) == 0 || _tcsicmp(pstrClass, _T("Font")) == 0 \
			|| _tcsicmp(pstrClass, _T("Default")) == 0 || _tcsicmp(pstrClass, _T("Style")) == 0 ) continue;

		CControlUI* pControl = NULL;
		if (_tcsicmp(pstrClass, _T("Import")) == 0) continue;
		if( _tcsicmp(pstrClass, _T("Include")) == 0 ) {			//载入Include必须使用原来的CDialogBuilder
			int count = node.attribute("count").as_int(1);
			for ( int i = 0; i < count; i++ ) {
				CDialogBuilder builder;
				CUIFile f;
				if( m_pstrtype != NULL ) { // 使用资源dll，从资源中读取
					WORD id = node.attribute("source").as_int(); 
					if( f.LoadResource(MAKEINTRESOURCE(id), m_pstrtype) ) {
						pControl = builder.Create(f, pManager, pParent);
					}
				}
				else {
					CString szValue = node.attribute("source").value().GetData();
					if( f.LoadFile(szValue) ) {
						pControl = builder.Create(f, pManager, pParent);
					}
				}
			}

			if(pControl)
			{
				pControl->SetTag((UINT_PTR)node.internal_object());
				node.set_tag((UINT_PTR)pControl);
			}
			continue;
		}
		else {
			//pControl = CreateControl(node);	//放到下面去，优先从回调创建

			// 检查插件
			if( pControl == NULL ) {
				CStdPtrArray* pPlugins = CPaintManagerUI::GetPlugins();
				LPCREATECONTROL lpCreateControl = NULL;
				for( int i = 0; i < pPlugins->GetSize(); ++i ) {
					lpCreateControl = (LPCREATECONTROL)pPlugins->GetAt(i);
					if( lpCreateControl != NULL ) {
						pControl = lpCreateControl(pstrClass);
						if( pControl != NULL ) break;
					}
				}
			}
			// 回掉创建
			if( pControl == NULL && m_pCallback != NULL ) {
				pControl = m_pCallback->CreateControl(pstrClass);
			}

			if(pControl == NULL)
			{
				pControl = CreateControl(node);	//优先从回调创建
			}

		}

		if( pControl == NULL ) {
#ifdef _DEBUG
			DUITRACE(_T("未知控件:%s"), pstrClass);
			continue;
#else
			continue;
#endif
		}

		pControl->SetExtraParent(pParent);
		pControl->SetTag((UINT_PTR)node.internal_object());
		node.set_tag((UINT_PTR)pControl);

		// Add children
		if( node.first_child() ) {
			_Parse(node, pControl, pManager);
		}
		// Attach to parent
		// 因为某些属性和父窗口相关，比如selected，必须先Add到父窗口
		CTreeViewUI* pTreeView = NULL;
		if( pParent != NULL && pControl != NULL ) {
			CTreeNodeUI* pParentTreeNode = static_cast<CTreeNodeUI*>(pParent->GetInterface(_T("TreeNode")));
			CTreeNodeUI* pTreeNode = static_cast<CTreeNodeUI*>(pControl->GetInterface(_T("TreeNode")));
			pTreeView = static_cast<CTreeViewUI*>(pParent->GetInterface(_T("TreeView")));
			// TreeNode子节点
			if(pTreeNode != NULL) {
				if(pParentTreeNode) {
					pTreeView = pParentTreeNode->GetTreeView();
					if(!pParentTreeNode->Add(pTreeNode)) {
						delete pTreeNode;
						pTreeNode = NULL;
						continue;
					}
				}
				else {
					if(pTreeView != NULL) {
						if(!pTreeView->Add(pTreeNode)) {
							delete pTreeNode;
							pTreeNode = NULL;
							continue;
						}
					}
				}
			}
			// TreeNode子控件
			else if(pParentTreeNode != NULL) {
				pParentTreeNode->GetTreeNodeHoriznotal()->Add(pControl);
			}
			// 普通控件
			else {
				if( pContainer == NULL ) pContainer = static_cast<IContainerUI*>(pParent->GetInterface(_T("IContainer")));
				//ASSERT(pContainer);
				if( pContainer == NULL ) return NULL;
				if( !pContainer->Add(pControl) ) 
				{
					delete pControl;
					pControl = NULL;
					continue;
				}
			}
		}
		if( pControl == NULL ) continue;

		// 主题属性最先填充，后续 Default / Style / XML 显式属性可覆盖它
		{
			CDuiXmlAttribute themeAttr = node.attribute("theme");
			if( themeAttr ) {
				pControl->SetTheme(themeAttr.value());
			}
		}	
		CThemeManager::Instance().ApplyControls(pControl);

		// Init default attributes
		if( pManager ) {
			if(pTreeView != NULL) {
				pControl->SetManager(pManager, pTreeView, true);
			}
			else {
				pControl->SetManager(pManager, NULL, false);
			}
			LPCTSTR pDefaultAttributes = pManager->GetDefaultAttributeList(pstrClass);
			if( pDefaultAttributes ) {
				pControl->ApplyAttributeList(pDefaultAttributes);
			}
		}
		// Process attributes
// 		for (CDuiXmlAttribute attr=node.first_attribute(); attr; attr=attr.next_attribute())
// 		{
// 			const char *pValue = attr.value();
// 			if(pValue && *pValue != '\0')
// 				pControl->SetAttribute(attr.name(), attr.value());
// 		}
		if( node.first_attribute() ) 
		{
			//first find style attribute  先设置style属性
			CDuiXmlAttribute attr = node.attribute("style");
			if(attr)
			{
				pControl->SetAttribute(attr.name(), attr.value());
			}

			// Set ordinary attributes， 设置除了style/theme之外的属性
			for( CDuiXmlAttribute attr = node.first_attribute(); attr; attr=attr.next_attribute() ) {
				if(_tcsicmp(attr.name(), _T("style")) != 0 && _tcsicmp(attr.name(), _T("theme")) != 0)
					pControl->SetAttribute(attr.name(), attr.value());
			}
		}

		if( pManager ) {
			if(pTreeView == NULL) {
				pControl->SetManager(NULL, NULL, false);
			}
		}
		// Return first item
		if( pReturn == NULL ) pReturn = pControl;
	}
	return pReturn;
}

CControlUI* CUIBuilder::CreateControl(LPCTSTR pstrClass)
{
	CControlUI *pControl;

// 	if(CompareString(pstrClass, "Menu"))
// 	{
// 		pControl = new CMenuExUI;
// 		return pControl;
// 	}
// 
// 	if(CompareString(pstrClass, "MenuElement"))
// 	{
// 		pControl = new CMenuElementExUI;
// 		return pControl;
// 	}

	CDuiString strClass;
	strClass.Format(_T("C%sUI"), pstrClass);
	pControl = dynamic_cast<CControlUI*>(CControlFactory::GetInstance()->CreateControl(strClass));

	return pControl;
}

CControlUI* CUIBuilder::CreateControl(CDuiXmlNode node)
{
	CControlUI *pControl = NULL;
	pControl = CreateControl(node.name());
	if(!pControl)
	{
		CDuiXmlAttribute attr = node.attribute("custombasedfrom");
		if(attr)
		{
			pControl = CreateControl(attr.value());
		}
// 		else //不认识的控件，直接从CContainner创建, 不能这样子哦
// 		{
// 			pControl = CreateControl(DUI_CTR_CONTROL);
// 		}
	}

	return pControl;
}

void CUIBuilder::DeleteControl(CControlUI *pControl)
{
	delete pControl;
}
//////////////////////////////////////////////////////////////////////////
