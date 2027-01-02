#ifndef __UITHEME_BASE_H__
#define __UITHEME_BASE_H__
#pragma once

namespace DuiLib {

struct UILIB_API TThemeFile
{
	CDuiString sName;
	CDuiString sContent;
};

struct UILIB_API TThemeIcon
{
	CDuiString sName;
	CDuiString sImage;
};

struct UILIB_API TThemeColor
{
	CDuiString sName;
	CDuiColor color;
};

class UILIB_API CThemeBase
{
public:
	CThemeBase();
	virtual ~CThemeBase();

	//从文件载入
	uiBool Load(LPCTSTR sName, CUIFile &f);

	//获取当前主题中包含的节点定义
	bool GetLocalThemeList(CDuiStringArray &arr);

	//主题名字
	void SetName(LPCTSTR);
	CDuiString GetName() const;

	//获取唯一节点，若是不存在，创建新的
	CDuiXmlNode GetNode(LPCTSTR sNodeName);
	//增加新的节点
	CDuiXmlNode AddNode(LPCTSTR sNodeName);

	//设置节点的属性
	void SetAttr(CDuiXmlNode node, LPCTSTR sName, LPCTSTR sValue);

	//应用主题
	void ApplyFont(CPaintManagerUI* pManager);
	void ApplyWindow(CPaintManagerUI* pManager);
	void ApplyControls(CControlUI* pControl);

protected:
	void applyNodeRecursive(CControlUI* pControl, const CDuiString& sNodeName, int nDepth);

private:
	CDuiString m_sName;
	CDuiXmlDocument m_xml;
	bool m_bImageMapBuilt;
	bool m_bColorMapBuilt;

	void BuildImageMap();
	void BuildColorMap();

public:
	// 内置主题共用的 SVG 资源表，key 带 "inner::" 前缀，开启自动释放
	CStdStringPtrMapT<TThemeFile> m_mapSvg;

	// 主题 XML 中 <Icon name="..." image="..."/> 定义的图片资源
	CStdStringPtrMapT<TThemeIcon> m_mapIcon;

	// 主题 XML 中 <Color name="..." clr="..."/> 定义的主题配色
	CStdStringPtrMapT<TThemeColor> m_mapColor;

	// 按名称查找内置 SVG（sName 带 "inner::" 前缀），未找到返回 NULL
	const TThemeFile* FindThemeFile(LPCTSTR sName) const;

	// 按名称查找主题 Icon 定义，未找到返回 NULL
	const TThemeIcon* FindThemeIcon(LPCTSTR sName);

	// 按名称查找主题 Color 定义，未找到返回 NULL
	const TThemeColor* FindThemeColor(LPCTSTR sName);

	// 按名称解析主题颜色，成功写入 color
	bool ResolveThemeColor(LPCTSTR sName, CDuiColor& color);
};

} // namespace DuiLib

#endif // __UITHEME_BASE_H__
