#include "StdAfx.h"
#include "DuiEditor.h"
#include "DuiPropertyFile.h"
#include "DuiEditorDoc.h"
#include "UIManager.h"

#include <typeinfo>

CDuiPropertyFile::tagToolboxIco s_toolbox_ico [] = 
{
	{	_T("ActiveX"),				TREENODETYPE_ACTIVE				},
	{	_T("Button"),				TREENODETYPE_BUTTON				},
	{	_T("ButtonLayout"),			TREENODETYPE_BUTTON				},
	{	_T("FadeButton"),			TREENODETYPE_BUTTON				},
	{	_T("IconButton"),			TREENODETYPE_BUTTON				},
	{	_T("Combo"),				TREENODETYPE_COMBO				},
	{	_T("ComboEx"),				TREENODETYPE_COMBO				},
	{	_T("Container"),			TREENODETYPE_CONTAINER			},
	{	_T("Control"),				TREENODETYPE_CONTROL			},
	{	_T("Default"),				TREENODETYPE_DEFAULT			},
	{	_T("Edit"),					TREENODETYPE_EDIT				},
	{	_T("Font"),					TREENODETYPE_FONT				},
	{	_T("HorizontalLayout"),		TREENODETYPE_HORIZONTALLAYOUT	},
	{	_T("Label"),				TREENODETYPE_LABEL				},
	{	_T("LabelLayout"),			TREENODETYPE_LABEL				},
	{	_T("Option"),				TREENODETYPE_OPTION				},
	{	_T("OptionLayout"),			TREENODETYPE_OPTION				},
	{	_T("Pointer"),				TREENODETYPE_POINTER			},
	{	_T("Progress"),				TREENODETYPE_PROGRESS			},
	{	_T("ScrollBar"),			TREENODETYPE_SCROLLBAR			},
	{	_T("HScrollBar"),			TREENODETYPE_SCROLLBAR			},
	{	_T("VScrollBar"),			TREENODETYPE_SCROLLBAR			},
	{	_T("Slider"),				TREENODETYPE_SLIDER				},
	{	_T("TabCtrl"),				TREENODETYPE_TABLAYOUT			},
	{	_T("TabLayout"),			TREENODETYPE_TABLAYOUT			},
	{	_T("AnimationTabLayout"),	TREENODETYPE_TABLAYOUT			},
	{	_T("Text"),					TREENODETYPE_TEXT				},
	{	_T("TileLayout"),			TREENODETYPE_TILELAYOUT			},
	{	_T("VerticalLayout"),		TREENODETYPE_VERTICALLAYOUT		},
	{	_T("Window"),				TREENODETYPE_WINDOW				},
	{	_T("ChildWindow"),			TREENODETYPE_WINDOW				},
	{	_T("List"),					TREENODETYPE_LIST				},
	{	_T("RichEdit"),				TREENODETYPE_RICHEDIT			},
	{	_T("CheckBox"),				TREENODETYPE_CHECKBOX			},
	{	_T("GridCtrl"),				TREENODETYPE_GRIDCTRL			},
	{	_T("WebBrowser"),			TREENODETYPE_IEXPLORER			},
	{	_T("WebKitCef"),			TREENODETYPE_LIBCEF				},
	{	_T("TreeView"),				TREENODETYPE_TREEVIEW			},
	{	_T("TreeNode"),				TREENODETYPE_TREENODE			},
	{	_T("DateTime"),				TREENODETYPE_DATETIME			},
	{	_T("DateTimeEx"),				TREENODETYPE_DATETIME		},
	{	_T("CustomControl"),			TREENODETYPE_CUSTOMCONTROL	},
	{	_T("ChildLayout"),				TREENODETYPE_CHILDLAYOUT	},
	{	_T("PictureBox"),				TREENODETYPE_PICTUREBOX		},
	{	_T("GroupBox"),					TREENODETYPE_GROUPBOX		},
	{	_T("Menu"),						TREENODETYPE_MENU			},
	{	_T("MenuElement"),				TREENODETYPE_MENU			},
	{	_T("GifAnim"),					TREENODETYPE_GIFANIM		},
	{	_T("Style"),					TREENODETYPE_STYLE			},
	{	_T("ColorPalette"),				TREENODETYPE_COLOR_PALETTE	},
	{	_T("IPAddress"),				TREENODETYPE_IPADDRESS		},
	{	_T("KeyBoard"),					TREENODETYPE_KEYBOARD		},
	{	_T("KeyBoardNumber"),			TREENODETYPE_KEYBOARD		},
	{	_T("KeyBoardSimple"),			TREENODETYPE_KEYBOARD		},
	{	_T("Picture"),					TREENODETYPE_PICTURE		},
	{	_T("AccordionPane"),			TREENODETYPE_WINDOW			},
	{	_T("ListHeader"),				TREENODETYPE_LISTITEM		},
	{	_T("ListHeaderItem"),			TREENODETYPE_LISTITEM		},
	{	_T("ListLabelElement"),			TREENODETYPE_LISTITEM		},
	{	_T("ListTextElement"),			TREENODETYPE_LISTITEM		},
	{	_T("ListContainerHeaderItem"),	TREENODETYPE_LISTITEM		},
	{	_T("ListContainerElement"),		TREENODETYPE_LISTITEM		},
	{	_T("MsgWnd"),					TREENODETYPE_MSGWND			}
};

CDuiPropertyFile::CDuiPropertyFile(void)
{
}

CDuiPropertyFile::~CDuiPropertyFile(void)
{
}

BOOL CDuiPropertyFile::LoadPropertyFile()
{
	CDuiXmlParseResult ret = xml.load_file(g_strAppPath + _T("DuiLib.xml"));
	if(ret.status != CDuiXmlParseResult::status_ok)
	{
		CString temp;
		temp.Format(_T("载入DuiLib属性文件失败!\r\n\r\n解析错误: \r\n位置: %d \r\n错误信息: %s"), 
			ret.offset, 
			CDuiString(ret.description()).GetData());
		AfxMessageBox(temp);
		return FALSE;
	}

	InitToolBoxIcon();
	return TRUE;
}

CDuiXmlNode CDuiPropertyFile::GetRoot()
{
	return xml.child("Controls");
}
/*
BOOL CDuiPropertyFile::IsControlUI(LPCTSTR className)
{
	if(CompareString(className, "Control"))
		return TRUE;

	CDuiXmlNode nodeFind = FindControl(className);
	CDuiXmlAttribute attr = nodeFind.attribute("parent");
	if(attr)
	{
		CDuiXmlNode nodeFind = FindControl(attr.value());
		if(nodeFind)
		{
			return IsControlUI(nodeFind.name());
		}
	}
	return FALSE;
}


BOOL CDuiPropertyFile::IsContainerUI(LPCTSTR className)
{
	if(CompareString(className, "Container"))
		return TRUE;

	CDuiXmlNode nodeFind = FindControl(className);
	CDuiXmlAttribute attr = nodeFind.attribute("parent");
	if(attr)
	{
		return IsContainerUI(attr.value());
	}
	return FALSE;
}


BOOL CDuiPropertyFile::IsWindowForm(LPCTSTR className)
{
	if(CompareString(className, "Window"))
		return TRUE;
	return FALSE;
}
*/
BOOL CDuiPropertyFile::IsControlUI(CDuiXmlNode node)
{
	if(CompareString(node.name(), "Control"))
		return TRUE;

	CDuiXmlNode nodeFind = FindControl(node.name());
	CDuiXmlAttribute attr = nodeFind.attribute("parent");
	if(attr)
	{
		CDuiXmlNode nodeFind = FindControl(attr.value());
		if(nodeFind)
		{
			return IsControlUI(nodeFind);
		}
	}
	return FALSE;
}


BOOL CDuiPropertyFile::IsContainerUI(CDuiXmlNode node)
{
	if(CompareString(node.name(), "Container"))
		return TRUE;

	CDuiXmlNode nodeFind = FindControl(node.name());
	CDuiXmlAttribute attr = nodeFind.attribute("parent");
	if(attr)
	{
		CDuiXmlNode nodeFind2 = FindControl(attr.value());
		if(nodeFind2)
		{
			return IsContainerUI(nodeFind2);
		}
	}
	return FALSE;
}


BOOL CDuiPropertyFile::IsWindowForm(CDuiXmlNode node)
{
	if(CompareString(node.name(), "Window"))
		return TRUE;
	return FALSE;
}

BOOL CDuiPropertyFile::IsFontNode(CDuiXmlNode nodeNode)
{
	if(CompareString(nodeNode.name(), "Font"))
		return TRUE;
	return FALSE;
}

BOOL CDuiPropertyFile::IsDefaultNode(CDuiXmlNode node)
{
	if(CompareString(node.name(), "Default"))
		return TRUE;
	return FALSE;
}

BOOL CDuiPropertyFile::IsStyleNode(CDuiXmlNode node)
{
	if(CompareString(node.name(), "Style"))
		return TRUE;
	return FALSE;
}

BOOL CDuiPropertyFile::IsNeedInputText(CDuiXmlNode node)
{
	if(IsWindowForm(node))
		return FALSE;

	return TRUE;
}

CDuiXmlNode CDuiPropertyFile::FindControl(LPCTSTR className)
{
	CDuiXmlNode retnode;

	CDuiXmlNode root = g_duiProp.GetRoot();
	for (CDuiXmlNode node = root.first_child(); node; node = node.next_sibling())
	{
		if(CompareString(node.name(), className))
		{
			retnode = node;
			break;
		}
	}
	return retnode;
}

CDuiXmlNode CDuiPropertyFile::FindAttribute(LPCTSTR className, LPCTSTR attrName)
{
	CDuiXmlNode node;
	node = FindControl(className);
	
	for (;;)
	{
		if(!node) return CDuiXmlNode();

		CDuiXmlNode nodeAttr = node.find_child_by_attribute("name", attrName);
		if(nodeAttr)
		{
			return nodeAttr;
		}
		else
		{
			CString parentName = node.attribute("parent").value().GetData();
			if(parentName.IsEmpty())
			{
				return CDuiXmlNode();
			}
			else
			{
				node = FindControl(parentName);
			}
		}
	}	
}

CDuiXmlNode CDuiPropertyFile::FindAttribute(CDuiXmlNode node, LPCTSTR attrName) //查找控件定义的属性
{
	CDuiXmlNode nodeAttr = FindAttribute(node.name(), attrName);
	if(nodeAttr)
		return nodeAttr;

	//是不是自定义控件？
	CString sBaseClass = node.attribute("custombasedfrom").as_string().GetData();
	if(sBaseClass.IsEmpty())
		return nodeAttr;

	return FindAttribute(sBaseClass, attrName);
}

void CDuiPropertyFile::InitToolBoxIcon()
{
	HINSTANCE hInstance = AfxGetApp()->m_hInstance;
	m_ImageList.Create(16,   16,   ILC_COLORDDB|ILC_MASK,   2,2);  
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_ACTIVE)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_BUTTON)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_COMBO)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_CONTAINER)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_CONTROL)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_DEFAULT)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_EDIT)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_FONT)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_HORIZONTALLAYOUT)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_LABEL)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_OPTION)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_POINTER)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_PROGRESS)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_SCROLLBAR)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_SLIDER)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_TABLAYOUT)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_TEXT)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_TILELAYOUT)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_UNKNOW)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_VERTICALLAYOUT)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_WINDOW)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_LIST)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_RICHEDIT)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_CHECKBOX)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_GRID)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_IE)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_CEF)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_TREECTRL)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_TREENODE)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_DATETIME)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_CUSTOMCONTROL)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_CHILDLAYOUT)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_IMAGEBOX)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_GROUPBOX)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_MENU)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_GIFANIM)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_STYLE)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_COLOR_PALETTE)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_IPADDRESS)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_KEYBOARD)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_PICTURE)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_LISTITEM)));
	m_ImageList.Add(::LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLBOX_MSGWND)));
}

UINT CDuiPropertyFile::GetControlIconIndex(CDuiXmlNode nodeDoc)
{
	if(nodeDoc.attribute("custombasedfrom"))
	{
		return TREENODETYPE_CUSTOMCONTROL;
	}

	CString nodeName = nodeDoc.name().GetData();

	int size = sizeof(s_toolbox_ico) / sizeof(tagToolboxIco);
	for (int i=0; i<size; i++)
	{
		if(s_toolbox_ico[i].ControlName == nodeName)
			return s_toolbox_ico[i].index;
	}

	return TREENODETYPE_UNKNOW;
}

void CDuiPropertyFile::FilterDefaultValue(CDuiXmlNode nodeDoc, CUIManager *pUIManager)
{
	CDuiXmlNode nodeDuiProp = g_duiProp.FindControl(nodeDoc.name());
	if(!nodeDuiProp)
	{
		//找不到, 会不会是自定义控件
		CDuiXmlAttribute attrCustom = nodeDoc.attribute("custombasedfrom");
		if(attrCustom)
		{
			nodeDuiProp = g_duiProp.FindControl(attrCustom.value());
		}
	}

	CDuiXmlAttribute attr=nodeDoc.first_attribute();
	while (attr)
	{
		CDuiXmlAttribute attr2 = attr.next_attribute();

		CString pstrValue = attr.value().GetData();
		if(pstrValue.IsEmpty())
		{
			if(pUIManager) pUIManager->GetCodeView()->DeleteAttribute(nodeDoc, attr);
			nodeDoc.remove_attribute(attr);
		}
		else
			_FilterDefaultValue(nodeDoc, attr, nodeDuiProp, pUIManager);

		attr = attr2;
	}
}

void CDuiPropertyFile::_FilterDefaultValue(CDuiXmlNode nodeDoc, CDuiXmlAttribute attr, CDuiXmlNode nodeDuiProp, CUIManager *pUIManager)
{
	CDuiXmlNode nodeAttr = nodeDuiProp.find_child_by_attribute("name", attr.name());//nodeDuiProp.child(attr.name());
	if(nodeAttr)
	{
		if(CompareString(attr.value(), nodeAttr.attribute("default").value()))
		{
			if(pUIManager) pUIManager->GetCodeView()->DeleteAttribute(nodeDoc, attr);
			nodeDoc.remove_attribute(attr);
			return;
		}
		return;
	}

	CString pstrParent = nodeDuiProp.attribute("parent").value().GetData();
	if(pstrParent.IsEmpty())	return;

	CDuiXmlNode nodeParentDuiProp = FindControl(pstrParent);
	if(nodeParentDuiProp)
	{
		_FilterDefaultValue(nodeDoc, attr, nodeParentDuiProp, pUIManager);
	}
}

void CDuiPropertyFile::FilterPosWidthHeight(CDuiXmlNode nodeDoc, CUIManager *pUIManager)
{
	if(!g_cfg.bFilterPosWidthHeight) return;

	//float控件不处理
	if(!nodeDoc.attribute("float").as_bool())
	{
		//如果没有pos属性，不处理。
		CDuiXmlAttribute attrPos = nodeDoc.attribute("pos");
		if(attrPos) 
		{
			CDuiXmlAttribute attrWidth = nodeDoc.attribute("width");
			CDuiXmlAttribute attrHeight = nodeDoc.attribute("height");

			//pos属性无法转换成rect，不处理
			CDuiRect rc;
			if(rc.FromString(attrPos.as_string()))
			{
				//pos属性的大小 不等于 width或height属性，不处理。 因为手写的同学可能写错了，不要擅自处理。
				if(rc.GetWidth() == attrWidth.as_int() && rc.GetHeight() == attrHeight.as_int())
				{
					//好了，把pos属性去掉吧
					if(pUIManager) pUIManager->GetCodeView()->DeleteAttribute(nodeDoc, attrPos);
					nodeDoc.remove_attribute(attrPos);
				}	
			}	
		}
	}
}

CDuiXmlAttribute CDuiPropertyFile::AddAttribute(CDuiXmlNode nodeControl, LPCTSTR attrName, RECT rc, CUIManager *pUIManager)
{
	CString strValue;
	strValue.Format(_T("%d,%d,%d,%d"), rc.left, rc.top, rc.right, rc.bottom);
	return AddAttribute(nodeControl, attrName, strValue, pUIManager);
}

CDuiXmlAttribute CDuiPropertyFile::AddAttribute(CDuiXmlNode nodeControl, LPCTSTR attrName, int attrValue, CUIManager *pUIManager)
{
	CString strValue;
	strValue.Format(_T("%d"), attrValue);
	return AddAttribute(nodeControl, attrName, strValue, pUIManager);
}

CDuiXmlAttribute CDuiPropertyFile::AddAttribute(CDuiXmlNode nodeControl, LPCTSTR attrName, bool attrValue, CUIManager *pUIManager)
{
	if(attrValue)
	{
		return AddAttribute(nodeControl, attrName, _T("true"), pUIManager);
	}
	return AddAttribute(nodeControl, attrName, _T("false"), pUIManager);
}

CDuiXmlAttribute CDuiPropertyFile::AddAttribute(CDuiXmlNode nodeControl, LPCTSTR attrName, LPCTSTR attrValue, CUIManager *pUIManager)
{		
	if(pUIManager)
	{
		//pView->GetUIManager()->GetCmdHistory()->AddModifyControl(nodeControl);
		//pUIManager->GetDocument()->SetModifiedFlag(TRUE);
	}

	CDuiXmlAttribute attr = _addAttribute(nodeControl, attrName, attrValue);
	
	if(pUIManager)
	{
		//实时更新到XML页面
		pUIManager->GetCodeView()->AddAttribute(nodeControl, attr);
	}

	return attr;
}

CDuiXmlAttribute CDuiPropertyFile::_addAttribute(CDuiXmlNode nodeControl, LPCTSTR attrName, LPCTSTR attrValue)
{	
	CString ControlName = nodeControl.name().GetData();
	
	{	//attribute已经存在, 写入attribute
		CDuiXmlAttribute attr = nodeControl.attribute(attrName);
		if(attr)
		{
			attr.set_value(attrValue);
			return attr;
		}
	}

	if(!nodeControl.last_attribute()) //没有一个属性, 直接插入
	{
		CDuiXmlAttribute attr = nodeControl.append_attribute(attrName);
		attr.set_value(attrValue);
		return attr;
	}

	for (CDuiXmlAttribute attr=nodeControl.last_attribute(); attr; attr=attr.previous_attribute())
	{
		if(IsCorrectOrder(ControlName, attrName, attr.name())) //attrName在attr后面, 这插入到attr后面
		{
			CDuiXmlAttribute attr2 = nodeControl.insert_attribute_after(attrName, attr);
			attr2.set_value(attrValue);
			return attr2;
		}
	}

	CDuiXmlAttribute attr = nodeControl.prepend_attribute(attrName);
	attr.set_value(attrValue);
	return attr;
}


BOOL CDuiPropertyFile::IsCorrectOrder(LPCTSTR controlName, LPCTSTR attrNameAppend, LPCTSTR attrName)
{
	CDuiXmlNode nodeprop = FindControl(controlName);
	if(!nodeprop)
	{
		return TRUE;
	}

	BOOL bAppendFind = FALSE;
	BOOL bAttrFind = FALSE;
	for (CDuiXmlNode node=nodeprop.child("Attribute"); node; node=node.next_sibling("Attribute"))
	{
		CString a = node.attribute("name").value().GetData();
		if(CompareString(attrNameAppend, a))
		{
			bAppendFind = TRUE;
		}
		if(CompareString(attrName, a))
		{
			bAttrFind = TRUE;
		}

		if(bAppendFind || bAttrFind)
		{
			if(bAttrFind)			//先找到attrName
				return TRUE;

			if(bAppendFind)			//先找到attrNameAppend
				return FALSE;
		}
	}

	//如果都没找到, 回溯到父控件定义
	return IsCorrectOrder(nodeprop.attribute("parent").value(), attrNameAppend, attrName);
}