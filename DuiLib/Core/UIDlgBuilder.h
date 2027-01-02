#ifndef __UIDLGBUILDER_H__
#define __UIDLGBUILDER_H__

#pragma once

namespace DuiLib {

class UILIB_API CDialogBuilder
{
public:
	CDialogBuilder();
	CControlUI* Create(const CUIFile &f,CPaintManagerUI* pManager = NULL, CControlUI* pParent = NULL);

	void ApplyWindowAttribute(CDuiXmlAttribute attr, CPaintManagerUI* pManager);
private:
	CControlUI* Build(CPaintManagerUI* pManager = NULL,
		CControlUI* pParent = NULL, CLangPackageUI* pkg = NULL);

	void ParseFont(CDuiXmlNode root, CPaintManagerUI* pManager);
	void ParseDefault(CDuiXmlNode root, CPaintManagerUI* pManager);
	void ParseStyle(CDuiXmlNode root, CPaintManagerUI* pManager);
	void ParseWindow(CDuiXmlNode root, CPaintManagerUI* pManager);

	CControlUI* ParseControls(CDuiXmlNode root, CControlUI* pParent = NULL, CPaintManagerUI* pManager = NULL, CLangPackageUI *pkg = NULL);

	CDuiXmlDocument m_xml;
};

} // namespace DuiLib

#endif // __UIDLGBUILDER_H__

