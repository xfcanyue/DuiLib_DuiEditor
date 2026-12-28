#include "StdAfx.h"

namespace DuiLib {

CDialogBuilder::CDialogBuilder()
{
}

CControlUI* CDialogBuilder::Create(const CUIFile &f, CPaintManagerUI* pManager, CControlUI* pParent)
{
	if (f.GetSize() <= 0)
		return NULL;

	if (!m_xml.load_buffer(f.GetData(), f.GetSize()))
		return NULL;

	CLangPackageUI* pkg = NULL;
	if(!f.GetFileName().IsEmpty())
		pkg = pManager->GetLangManager()->AddPackage(f.GetFileName());

	return Build(pManager, pParent, pkg);
}

CControlUI* CDialogBuilder::Build(CPaintManagerUI* pManager, CControlUI* pParent, CLangPackageUI *pkg)
{
	CXmlNodeUI root;
	for (CXmlNodeUI node= m_xml.first_child(); node; node=node.next_sibling())
	{
		if(node.type() == ui_node_element)
		{
			root = node;
			break;
		}
	}
	if(!root) return NULL;

	if (pManager)
	{
		ParseWindow(root, pManager);
		ParseFont(root, pManager);
		ParseDefault(root, pManager);
		ParseStyle(root, pManager);
	}
	return ParseControls(root, pParent, pManager, pkg);
}

void CDialogBuilder::ParseFont(CXmlNodeUI root, CPaintManagerUI* pManager)
{
	for (CXmlNodeUI node = root.child(_T("Font")); node; node = node.next_sibling(_T("Font")))
	{
		CDuiString id = node.attribute(_T("id")).as_string();
		CDuiString pFontName = node.attribute(_T("name")).as_string();
		int size = node.attribute(_T("size")).as_int(12);
		bool bold = node.attribute(_T("bold")).as_bool();
		bool underline = node.attribute(_T("underline")).as_bool();
		bool italic = node.attribute(_T("italic")).as_bool();
		bool defaultfont = node.attribute(_T("default")).as_bool();
		bool shared = node.attribute(_T("shared")).as_bool();

		if (!id.IsEmpty() && id != _T("-1"))
		{
			TFontInfo info;
			info.id = id;
			info.sFontName = pFontName;
			info.iSize = size;
			info.bBold = bold;
			info.bUnderline = underline;
			info.bItalic = italic;
			pManager->AddFontInfo(info, defaultfont, shared);
		}
	}
	CThemeManager::Instance().ApplyFont(pManager);
}

void CDialogBuilder::ParseDefault(CXmlNodeUI root, CPaintManagerUI* pManager)
{
	for (CXmlNodeUI node = root.child(_T("Default")); node; node = node.next_sibling(_T("Default")))
	{
		CDuiString pControlName = node.attribute(_T("name")).as_string();
		CDuiString pControlValue = node.attribute(_T("value")).as_string();
		bool shared = node.attribute(_T("shared")).as_bool();

		if (!pControlName.IsEmpty()) {
			pManager->AddDefaultAttributeList(pControlName.GetData(), pControlValue, shared);
		}
	}
}

void CDialogBuilder::ParseStyle(CXmlNodeUI root, CPaintManagerUI* pManager)
{
	for (CXmlNodeUI node = root.child(_T("Style")); node; node = node.next_sibling(_T("Style")))
	{
		CDuiString pName = node.attribute(_T("name")).as_string();
		CDuiString pStyle = node.attribute(_T("value")).as_string();
		bool shared = node.attribute(_T("shared")).as_bool();

		if (!pName.IsEmpty()) {
			pManager->AddStyle(pName.GetData(), pStyle, shared);
		}
	}
}

void CDialogBuilder::ParseWindow(CXmlNodeUI root, CPaintManagerUI* pManager)
{
	if (_tcsicmp(root.name(), _T("Window")) != 0)
		return;

	//防止Include等重入覆盖窗口属性
	if (pManager->IsInitWindowParameter())
		return;

	CXmlAttributeUI attrTheme = root.attribute(_T("theme"));
	if (attrTheme)
	{
		CDuiString strValue = attrTheme.value();
		if(strValue.CompareNoCase(_T("none"))  == 0)
			CThemeManager::Instance().Clear();
		else
			CThemeManager::Instance().LoadTheme(strValue);
	}
	CThemeManager::Instance().ApplyWindow(pManager);

	for (CXmlAttributeUI attr = root.first_attribute(); attr; attr = attr.next_attribute())
	{
		ApplyWindowAttribute(attr, pManager);
	}

	pManager->SetInitWindowParameter(true);
}

void CDialogBuilder::ApplyWindowAttribute(CXmlAttributeUI attr, CPaintManagerUI* pManager)
{
	CDuiString strName = attr.name();
	CDuiString strValue = attr.value();
	if (_tcsicmp(strName, _T("size")) == 0)
	{
		CDuiSize sz = attr.as_size();
		pManager->SetInitSize(sz.cx, sz.cy);
	}
	else if (_tcsicmp(strName, _T("sizebox")) == 0)
	{
		CDuiRect rcSizeBox = attr.as_rect();
		pManager->SetSizeBox(rcSizeBox);
	}
	else if (_tcsicmp(strName, _T("caption")) == 0)
	{
		CDuiRect rcCaption = attr.as_rect();
		pManager->SetCaptionRect(rcCaption);
	}
	else if (_tcsicmp(strName, _T("roundcorner")) == 0)
	{
		CDuiSize sz = attr.as_size();
		pManager->SetRoundCorner(sz.cx, sz.cy);
	}
	else if (_tcsicmp(strName, _T("mininfo")) == 0)
	{
		CDuiSize sz = attr.as_size();
		pManager->SetMinInfo(sz.cx, sz.cy);
	}
	else if (_tcsicmp(strName, _T("maxinfo")) == 0)
	{
		CDuiSize sz = attr.as_size();
		pManager->SetMaxInfo(sz.cx, sz.cy);
	}
	else if (_tcsicmp(strName, _T("showdirty")) == 0) {
		pManager->SetShowUpdateRect(attr.as_bool());
	}
	else if (_tcsicmp(strName, _T("opacity")) == 0 || _tcsicmp(strName, _T("alpha")) == 0)
	{
		pManager->SetOpacity(attr.as_int());
	}
	else if (_tcscmp(strName, _T("layeredopacity")) == 0)
	{
		pManager->SetLayeredOpacity(attr.as_int());
	}
	else if (_tcscmp(strName, _T("layered")) == 0 || _tcscmp(strName, _T("bktrans")) == 0)
	{
		pManager->SetLayered(attr.as_bool());
	}
	else if (_tcscmp(strName, _T("layeredimage")) == 0)
	{
		pManager->SetLayered(true);
		pManager->SetLayeredImage(attr.as_string());
	}
	else if (_tcscmp(strName, _T("noactivate")) == 0)
	{
		pManager->SetNoActivate(attr.as_bool());
	}
	else if (_tcsicmp(strName, _T("disabledfontcolor")) == 0)
	{
		CDuiColor clrColor = attr.as_uicolor();
		pManager->SetDefaultDisabledColor(clrColor);
	}
	else if (_tcsicmp(strName, _T("defaultfontcolor")) == 0)
	{
		CDuiColor clrColor = attr.as_uicolor();
		pManager->SetDefaultFontColor(clrColor);
	}
	else if (_tcsicmp(strName, _T("linkfontcolor")) == 0)
	{
		CDuiColor clrColor = attr.as_uicolor();
		pManager->SetDefaultLinkFontColor(clrColor);
	}
	else if (_tcsicmp(strName, _T("linkhoverfontcolor")) == 0)
	{
		CDuiColor clrColor = attr.as_uicolor();
		pManager->SetDefaultLinkHoverFontColor(clrColor);
	}
	else if (_tcsicmp(strName, _T("selectedcolor")) == 0)
	{
		CDuiColor clrColor = attr.as_uicolor();
		pManager->SetDefaultSelectedBkColor(clrColor);
	}
	else if (_tcsicmp(strName, _T("shadowsize")) == 0)
	{
		pManager->GetShadow()->SetSize(attr.as_int());
	}
	else if (_tcsicmp(strName, _T("shadowsharpness")) == 0)
	{
		pManager->GetShadow()->SetSharpness(attr.as_int());
	}
	else if (_tcsicmp(strName, _T("shadowdarkness")) == 0)
	{
		pManager->GetShadow()->SetDarkness(attr.as_int());
	}
	else if (_tcsicmp(strName, _T("shadowposition")) == 0)
	{
		CDuiSize sz = attr.as_size();
		pManager->GetShadow()->SetPosition(sz.cx, sz.cy);
	}
	else if (_tcsicmp(strName, _T("shadowcolor")) == 0)
	{
		CDuiColor clrColor = attr.as_uicolor();
		pManager->GetShadow()->SetColor(clrColor.ToCOLORREF());
	}
	else if (_tcsicmp(strName, _T("shadowcorner")) == 0)
	{
		CDuiRect rcCorner = attr.as_rect();
		pManager->GetShadow()->SetShadowCorner(rcCorner);
	}
	else if (_tcsicmp(strName, _T("shadowimage")) == 0)
	{
		pManager->GetShadow()->SetImage(attr.as_string());
	}
	else if (_tcsicmp(strName, _T("showshadow")) == 0)
	{
		pManager->GetShadow()->ShowShadow(attr.as_bool());
	}
	else if (_tcsicmp(strName, _T("gdiplustext")) == 0)
	{
		pManager->SetUseGdiplusText(attr.as_bool());
	}
	else if (_tcsicmp(strName, _T("renderengine")) == 0)
	{
		if (_tcsicmp(attr.as_string(), _T("gdi")) == 0)
			pManager->SetRenderEngineType(DuiLib_Render_Default);
		else if (_tcsicmp(attr.as_string(), _T("gdiplus")) == 0)
			pManager->SetRenderEngineType(DuiLib_Render_GdiPlus);
		else if (_tcsicmp(attr.as_string(), _T("cairo")) == 0)
			pManager->SetRenderEngineType(DuiLib_Render_Cairo);
	}
	else if (_tcsicmp(strName, _T("textrenderinghint")) == 0)
	{
		pManager->SetGdiplusTextRenderingHint(attr.as_int());
	}
	else if (_tcsicmp(strName, _T("tooltiphovertime")) == 0)
	{
		pManager->SetTooltipHoverTime(attr.as_int());
	}
	else if (_tcsicmp(strName, _T("forcehsl")) == 0)
	{
		pManager->SetForceHSL(attr.as_bool());
	}
	else if (_tcsicmp(strName, _T("hsl")) == 0)
	{
		int h = 180, s = 100, l = 100;
		LPTSTR pstr = NULL;
		h = _tcstol(strValue, &pstr, 10);  ASSERT(pstr);
		s = _tcstol(pstr + 1, &pstr, 10);    ASSERT(pstr);
		l = _tcstol(pstr + 1, &pstr, 10);  ASSERT(pstr);
		pManager->SetHSL(h, s, l);
	}
}

CControlUI* CDialogBuilder::ParseControls(CXmlNodeUI root, CControlUI* pParent, CPaintManagerUI* pManager, CLangPackageUI *pkg)
{
	IContainerUI* pContainer = NULL;
	CControlUI* pReturn = NULL;
	for( CXmlNodeUI node = root.first_child(); node; node = node.next_sibling() ) 
	{
		if(node.type() != ui_node_element) continue;

		CDuiString pstrClass = node.name();
		if( _tcsicmp(pstrClass, _T("Image")) == 0 || _tcsicmp(pstrClass, _T("Font")) == 0 \
			|| _tcsicmp(pstrClass, _T("Default")) == 0 || _tcsicmp(pstrClass, _T("Style")) == 0 \
			|| _tcsicmp(pstrClass, _T("Script")) == 0) continue;

		CControlUI* pControl = NULL;
		if (_tcsicmp(pstrClass, _T("Import")) == 0) continue;
		if( _tcsicmp(pstrClass, _T("Include")) == 0 ) 
		{
			CXmlAttributeUI attrSource = node.attribute(_T("source"));
			if(!attrSource) continue;

			CXmlAttributeUI attrCount = node.attribute(_T("count"));
			int count = attrCount.as_int(1);

			for ( int i = 0; i < count; i++ ) 
			{
				CDialogBuilder builder;
				CUIFile fileInclude;
				if (fileInclude.LoadFile(attrSource.as_string()))
				{
					pControl = builder.Create(fileInclude, pManager, pParent);
				}
			}
			continue;
		}
		else 
		{
			CDuiString strClass;
			strClass.Format(_T("C%sUI"), pstrClass.GetData());
			pControl = dynamic_cast<CControlUI*>(CControlFactory::GetInstance()->CreateControl(strClass));

			#ifdef _DEBUG
			//OutputDebugString(strClass + _T("\r\n"));
			#endif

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
		}

		//设计器模式创建自定义控件
		if(pControl == NULL && (CPaintManagerUI::UIDESIGNMODE || CPaintManagerUI::UIDESIGNPREVIEW))
		{
			CXmlAttributeUI attr = node.attribute(_T("custombasedfrom"));
			if(attr)
			{
				CDuiString strClass;
				strClass.Format(_T("C%sUI"), attr.value().GetData());
				pControl = dynamic_cast<CControlUI*>(CControlFactory::GetInstance()->CreateControl(strClass));
			}
		}

		if( pControl == NULL ) {
			CDuiString sMsg;
			CDuiString sSkinFile = pkg ? pkg->GetSkinFile() : CDuiString(_T("res"));
			sMsg.Format(_T("CDialogBuilder::_Parse Error\r\nFile: %s\r\nControl: %s"), sSkinFile.GetData(), pstrClass.GetData());
			//MessageBox(NULL, sMsg, _T("Create Control Failed"), MB_OK);
			DUI__Trace(sMsg);
			continue;
		}

		//因为duilib有大量的if(!GetParent())逻辑判断，额外设置一个GetExtraParent接口，方便子控件访问父控件
		pControl->SetExtraParent(pParent);

		if(pkg)
		{
			//记住pControl是从哪个文件创建的
			pControl->SetSkinFile(pkg->GetSkinFile());
		}

		// Add children
		if( node.first_child() ) {
			ParseControls(node, pControl, pManager, pkg);
		}

		// Attach to parent
		if( pParent != NULL && pControl != NULL ) 
		{
			if( pContainer == NULL ) pContainer = static_cast<IContainerUI*>(pParent->GetInterface(_T("IContainer")));
			ASSERT(pContainer);
			if( pContainer == NULL ) return NULL;
			if( !pContainer->Add(pControl) ) 
			{
				delete pControl;
				continue;
			}
		}
		if( pControl == NULL ) continue;

		// Init default attributes
		if( pManager ) 
		{
			pControl->SetManager(pManager, NULL, false);

			// 主题属性最先填充，后续 Default / Style / XML 显式属性可覆盖它
			// 注意：必须在 ApplyControls 之前从 XML 节点读取 theme 属性，
			// 因为普通属性解析在后面，届时控件的 SetTheme 才会被调用。
			{
				CXmlAttributeUI themeAttr = node.attribute(_T("theme"));
				if( themeAttr ) {
					pControl->SetTheme(themeAttr.as_string());
				}
			}
			CThemeManager::Instance().ApplyControls(pControl);

			CDuiString sDefaultAttributes = pManager->GetDefaultAttributeList(pstrClass);
			if( !sDefaultAttributes.IsEmpty() ) 
			{
				pControl->ApplyAttributeList(sDefaultAttributes);
			}
		}

		// Process attributes
		if( node.first_attribute() ) 
		{
			//first find style attribute  先设置style属性
			CXmlAttributeUI attr = node.attribute(_T("style"));
			if(attr)
			{
				pControl->SetAttribute(attr.name(), attr.value());
			}

			// Set ordinary attributes， 设置除了style之外的属性
			for( CXmlAttributeUI attr = node.first_attribute(); attr; attr=attr.next_attribute() ) {
				if(_tcsicmp(attr.name(), _T("style")) != 0 && _tcsicmp(attr.name(), _T("theme")) != 0)
					pControl->SetAttribute(attr.name(), attr.value());
			}
		}

		if( pManager ) 
		{
				pControl->SetManager(NULL, NULL, false);
		}

		// Return first item
		if( pReturn == NULL ) pReturn = pControl;
	}
	return pReturn;
}

} // namespace DuiLib

