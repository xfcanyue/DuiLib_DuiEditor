#pragma once

// DuiLib removed IDialogBuilderCallback; keep design-time custom control creation here
class IUIBuilderCallback
{
public:
	virtual ~IUIBuilderCallback() {}
	virtual CControlUI* CreateControl(LPCTSTR pstrClass) = 0;
};

class CUIBuilder
{
public:
	CUIBuilder();
	virtual ~CUIBuilder(void);

	CControlUI* Create(CDuiXmlNode xmlnode, IUIBuilderCallback* pCallback, CPaintManagerUI* pManager = NULL, CControlUI* pParent = NULL);

	CControlUI* _Parse(CDuiXmlNode root, CControlUI* pParent = NULL, CPaintManagerUI* pManager = NULL);

	static CControlUI* CreateControl(LPCTSTR pstrClass);
	static CControlUI* CreateControl(CDuiXmlNode node);
	static void DeleteControl(CControlUI *pControl);

public:
	void SetWindowAttribute(CPaintManagerUI *pManager, CDuiXmlNode node);

public:
	CDuiXmlDocument m_xml;
	IUIBuilderCallback* m_pCallback;
	LPCTSTR m_pstrtype;
	HINSTANCE m_instance;

	bool m_bOpenConfigFile;
private:
};
