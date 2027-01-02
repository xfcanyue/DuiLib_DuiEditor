#ifndef __UILANGUAGEMANAGER_H__
#define __UILANGUAGEMANAGER_H__
#pragma once

namespace DuiLib {
class UILIB_API CLangPackageUI
{
public:
	CLangPackageUI();
	~CLangPackageUI();

public:
	void SetSkinFile(LPCTSTR lpstrSkinFile);
	CDuiString GetSkinFile();
	uiBool LoadResource(CDuiString xml);
	uiBool LoadResource(CDuiXmlNode Root);
	void ResetResource();

	uiBool AddText(int resid, LPCTSTR lpstrText);
	CDuiString GetText(int resid);

	uiBool AddToolTip(int resid, LPCTSTR lpstrText);
	CDuiString GetToolTip(int resid);

	uiBool AddTipValue(int resid, LPCTSTR lpstrText);
	CDuiString GetTipValue(int resid);
private:
	CDuiString m_sSkinFile;
	std::map<int, CDuiString *> m_mText;
	std::map<int, CDuiString *> m_mToolTip;
	std::map<int, CDuiString *> m_mTipValue;
private:
};

class UILIB_API CLangManagerUI
{
protected:
	struct tagStringTable 
	{
		int id;
		CDuiString text1;
		CDuiString text2;
	};
public:
	CLangManagerUI(void);
	~CLangManagerUI(void);

	void ReloadLanguage();
	CLangPackageUI *AddPackage(LPCTSTR lpstrSkinFile);
	CLangPackageUI *GetPackage(LPCTSTR lpstrSkinFile);

	static void SetLanguage(LPCTSTR lpstrPath, LPCTSTR lpstrname); //设置语言包文件夹
	static CDuiString GetLangPath();
	static CDuiString GetLangName();

	static void ReleaseStringTable();
	static CDuiString GetString(int id, LPCTSTR defaultstring = NULL);
	static CDuiString GetStringExtra(int id, LPCTSTR defaultstring = NULL);

	// 另外一个字符串管理器，不同于 GetString 和 GetStringExtra
	// 首先以defaultString关键字查找字符串，
	// 如果存在，返回 defaltString 对应 的字符串
	// 如果不存在，建立新的对应表，如：<String id="defaultString" text="defaultString" />
	// 调试阶段软件退出时，应该调用SaveStrings()，从而保存新创建的字符串对应表。注意无法保存资源内部文件。
	// 上面的字符串管理方式不要再用了，太麻烦了 ！！！！！！
	static CDuiString LoadString(LPCTSTR defaultString);
	static void SaveStrings(LPCTSTR filePathName);
protected:
	void ResetPackage();
	CLangPackageUI *_addPackage(LPCTSTR lpstrSkinFile);
	static uiBool LoadStringTable();
	static uiBool LoadStringTableResource(CDuiString xml);
	static uiBool LoadStringTableResource(CDuiXmlNode root);

	static void InitStringReource();
private:
	CStdStringPtrMap m_mLangPackage;	//LangPackage
	CStdStringPtrMap m_mSkinFile;		//所有已加载的xml
	static CDuiString s_sLangPath;
	static CDuiString s_sLangName;
	static std::map<int, tagStringTable *> m_mStringTable;

	static std::map<CDuiString, CDuiString> m_mStringResource;
	static CDuiXmlDocument m_xmlStringRecource;
	static uiBool m_bNeedSaveStringRecource;
};

} // namespace DuiLib

#endif // __UILANGUAGEMANAGER_H__
