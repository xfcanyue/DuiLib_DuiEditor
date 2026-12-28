#ifndef __UIDLGBUILDER_H__
#define __UIDLGBUILDER_H__

#pragma once

namespace DuiLib {

class UILIB_API CDialogBuilder
{
public:
	CDialogBuilder();
	CControlUI* Create(const CUIFile &f,CPaintManagerUI* pManager = NULL, CControlUI* pParent = NULL);

	void ApplyWindowAttribute(CXmlAttributeUI attr, CPaintManagerUI* pManager);
private:
	CControlUI* Build(CPaintManagerUI* pManager = NULL,
		CControlUI* pParent = NULL, CLangPackageUI* pkg = NULL);

	void ParseFont(CXmlNodeUI root, CPaintManagerUI* pManager);
	void ParseDefault(CXmlNodeUI root, CPaintManagerUI* pManager);
	void ParseStyle(CXmlNodeUI root, CPaintManagerUI* pManager);
	void ParseWindow(CXmlNodeUI root, CPaintManagerUI* pManager);

	CControlUI* ParseControls(CXmlNodeUI root, CControlUI* pParent = NULL, CPaintManagerUI* pManager = NULL, CLangPackageUI *pkg = NULL);

	CXmlDocumentUI m_xml;
};

} // namespace DuiLib

#endif // __UIDLGBUILDER_H__

