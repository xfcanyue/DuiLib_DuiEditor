#pragma once

//XML编辑器的设置参数
struct tagEditorConfig 
{
	CString strXmlFontName;			//xml编辑，字体名称
	int		nXmlFontSize;			//xml编辑，字体大小
	int		nXmlLineSpace;			//xml编辑，行间距
	COLORREF crXmlBkColor;			//xml编辑，背景色
	COLORREF crXmlSelBkColor;		//xml编辑，选中文本背景色
	COLORREF crXmlCaretLineBkColor;	//xml编辑，焦点行背景色
	BOOL	bAutoWrapLine;			//xml编辑，自动换行

	COLORREF crDesignerBkColor;		//设计界面的背景色
	BOOL bDesignerShowShadow;		//设计界面的duilib窗口阴影
	CString strPropertyFile;		//指定duilib.xml的路径，这个设置允许设置其他目录的duilib.xml，必须是绝对路径。
	CString strAttachTestCommand;	//附加测试窗体的程序，可以把项目中的执行程序引进来
	int nControlTreeDeep;			//载入控件树时，默认展开的层数。
	BOOL bFilterPosWidthHeight;		//是否过滤掉pos属性

	int nFormatInsert;		//插入模式, 0=自动定位，1=绝对定位，2=相对定位
	BOOL bViewUiPreview;	//是否在编辑界面显示UI效果
	BOOL bViewRuleBar;		//是否显示标尺
	BOOL bViewGrid;			//是否显示网格
	BOOL bViewMouse;		//是否显示鼠标线

	BOOL bLangManager;		//是否自动管理语言包
	CString strLangPath;	//语言包路径

	void CopyFrom(const tagEditorConfig &cfg)
	{
		strXmlFontName = cfg.strXmlFontName;
		nXmlFontSize = cfg.nXmlFontSize;
		nXmlLineSpace = cfg.nXmlLineSpace;
		crXmlBkColor = cfg.crXmlBkColor;
		crXmlSelBkColor = cfg.crXmlSelBkColor;
		crXmlCaretLineBkColor = cfg.crXmlCaretLineBkColor;
		bAutoWrapLine = cfg.bAutoWrapLine;

		crDesignerBkColor = cfg.crDesignerBkColor;
		bDesignerShowShadow = cfg.bDesignerShowShadow;
		strPropertyFile = cfg.strPropertyFile;
		strAttachTestCommand = cfg.strAttachTestCommand;
		nControlTreeDeep = cfg.nControlTreeDeep;
		bFilterPosWidthHeight = cfg.bFilterPosWidthHeight;

		nFormatInsert = cfg.nFormatInsert;
		bViewUiPreview = cfg.bViewUiPreview;
		bViewRuleBar = cfg.bViewRuleBar;
		bViewGrid = cfg.bViewGrid;
		bViewMouse = cfg.bViewMouse;

		bLangManager = cfg.bLangManager;
		strLangPath = cfg.strLangPath;
	}

	void LoadConfig(LPCTSTR filename)
	{
		xml.load_file(filename);
		CDuiXmlNode root = xml.child("DuiEditor");

		strXmlFontName = root.child("XmlFontName").text().as_string("Courier New").GetData();
		nXmlFontSize = root.child("XmlFontSize").text().as_int(14);
		nXmlLineSpace = root.child("XmlLineSpace").text().as_int(1);
		crXmlBkColor = root.child("XmlBkColor").text().as_int(RGB(255,255,255));
		crXmlSelBkColor = root.child("XmlSelBkColor").text().as_int(RGB(0xA0,0xCA,0xF0));
		crXmlCaretLineBkColor = root.child("XmlCaretLineBkColor").text().as_int(RGB(215,215,247));
		bAutoWrapLine = root.child("AutoWrapLine").text().as_bool();

		crDesignerBkColor = root.child("DesignerBkColor").text().as_int(RGB(0xF0, 0xF0, 0xF0));
		bDesignerShowShadow = root.child("DesignerShowShadow").text().as_bool();
		strPropertyFile = root.child("PropertyFile").text().as_string().GetData();
		strAttachTestCommand = root.child("AttachTestCommand").text().as_string().GetData();
		nControlTreeDeep = root.child("ControlTreeDeep").text().as_int(10);
		bFilterPosWidthHeight = root.child("FilterPosWidthHeight").text().as_bool();

		nFormatInsert = root.child("FormatInsert").text().as_int(0);
		bViewUiPreview = root.child("ViewUiPreview").text().as_bool();
		bViewRuleBar = root.child("ViewRuleBar").text().as_bool();
		bViewGrid = root.child("ViewGrid").text().as_bool();
		bViewMouse = root.child("ViewMouse").text().as_bool();

		bLangManager = root.child("LangManager").text().as_bool();
		strLangPath = root.child("LangPath").text().as_string().GetData();
	}

	void SaveConfig(LPCTSTR filename=NULL)
	{
		CDuiXmlNode root = xml.child_auto("DuiEditor");

		root.child_auto("XmlFontName").text().set(strXmlFontName);
		root.child_auto("XmlFontSize").text().set(nXmlFontSize);
		root.child_auto("XmlLineSpace").text().set(nXmlLineSpace);
		root.child_auto("XmlBkColor").text().set((int)crXmlBkColor);
		root.child_auto("XmlSelBkColor").text().set((int)crXmlSelBkColor);
		root.child_auto("XmlCaretLineBkColor").text().set((int)crXmlCaretLineBkColor);
		root.child_auto("AutoWrapLine").text().set(bAutoWrapLine);

		root.child_auto("DesignerBkColor").text().set((int)crDesignerBkColor);
		root.child_auto("DesignerShowShadow").text().set(bDesignerShowShadow);
		root.child_auto("PropertyFile").text().set(strPropertyFile);
		root.child_auto("AttachTestCommand").text().set(strAttachTestCommand);
		root.child_auto("ControlTreeDeep").text().set(nControlTreeDeep);
		root.child_auto("FilterPosWidthHeight").text().set(bFilterPosWidthHeight);

		root.child_auto("FormatInsert").text().set(nFormatInsert);
		root.child_auto("ViewUiPreview").text().set(bViewUiPreview);
		root.child_auto("ViewRuleBar").text().set(bViewRuleBar);
		root.child_auto("ViewGrid").text().set(bViewGrid);
		root.child_auto("ViewMouse").text().set(bViewMouse);

		root.child_auto("LangManager").text().set(bLangManager);
		root.child_auto("LangPath").text().set(strLangPath);

		if(filename == NULL)
			xml.save_to_default_file();
		else
			xml.save_file(filename);
	}
public:
	CDuiXmlDocument xml;
};