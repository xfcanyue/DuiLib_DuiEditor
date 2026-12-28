#ifndef __UITHEMEMANAGER_H__
#define __UITHEMEMANAGER_H__
#pragma once

namespace DuiLib {

// 主题管理器（全局单例）
// 主题文件位于资源目录：theme/<主题名>/theme.xml
// XML 文档常驻内存，控件创建时按节点名临时查询属性
class UILIB_API CThemeManager
{
private:
	CThemeManager(void);
	~CThemeManager(void);

public:
	static CThemeManager& Instance();

	//获取当前系统存在的主题列表
	bool GetThemesList(CDuiStringArray &arr);

	// 加载主题，pstrName 如 "dark"，对应 theme/dark/theme.xml
	bool LoadTheme(LPCTSTR pstrName);

	CThemeBase *GetCurrentTheme() const { return m_pTheme; }

	const TThemeFile* FindThemeFile(LPCTSTR sName) const;
	const TThemeIcon* FindThemeIcon(LPCTSTR sName);
	const TThemeColor* FindThemeColor(LPCTSTR sName);
	bool ResolveThemeColor(LPCTSTR sName, CDuiColor& color);

	void Clear();

	void ApplyFont(CPaintManagerUI* pManager);
	void ApplyWindow(CPaintManagerUI* pManager);
	void ApplyControls(CControlUI* pControl);

private:
	CThemeBase *m_pTheme;
};

} // namespace DuiLib

#endif // __UITHEMEMANAGER_H__
