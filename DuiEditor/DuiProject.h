#pragma once

class CDuiProject
{
public:
	CDuiProject(void);
	~CDuiProject(void);

	void InitProject(LPCTSTR lpszPathName);
	void Save();

	CString GetProjectPath();
	CString GetStartupFile();

	void SetStartupFile(LPCTSTR fileName);

	void LoadConfig(CPaintManagerUI* pManager);
	BOOL IsLoadedConfig();

private:
	CDuiXmlDocument m_projFile;
	BOOL m_bHasLoadConfig;
};

