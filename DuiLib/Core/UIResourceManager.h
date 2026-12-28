#ifndef __UIRESOURCEMANAGER_H__
#define __UIRESOURCEMANAGER_H__
#pragma once

namespace DuiLib {

class UILIB_API CResourceManager
{
private:
	CResourceManager(void);
	~CResourceManager(void);

public:
	static CResourceManager& Instance()
	{
		static CResourceManager obj;
		return obj;
	};

	void SetAppInstance(HINSTANCE hInst);
	HINSTANCE GetAppInstance();

	void SetResourcePath(LPCTSTR pStrPath);
	CDuiString GetResourcePath();

	HANDLE GetZipHandle();

	uiBool SetZipResource(UINT resID, LPCTSTR type, LPCTSTR password = NULL);
	uiBool SetZipFile(LPCTSTR strZipFileName, LPCTSTR password = NULL);
	
private:
	HINSTANCE m_hInstance;              // 应用实例（SetAppInstance 设置）
	CDuiString m_strResourcePath;       // 资源路径
	HANDLE m_hZipHandle;                // zip句柄
	CUIFile m_zipfile;					// zip文件操作
};

} // namespace DuiLib

#endif // __UIRESOURCEMANAGER_H__
