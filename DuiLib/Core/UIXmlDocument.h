#ifndef __UIXMLDOCUMENT_H__
#define __UIXMLDOCUMENT_H__

#pragma once

#include <memory>

namespace ui_pugi {
	class xml_document;
}

namespace DuiLib {

class UILIB_API CDuiXmlParseResult
{
public:
	enum Status
	{
		status_ok = 0,
		status_file_not_found = 1
	};

	int status;
	ptrdiff_t offset;
	const char* desc;

	CDuiXmlParseResult();
	CDuiXmlParseResult(int status_, ptrdiff_t offset_, const char* desc_);

	const char* description() const;
	operator bool() const;
};

class UILIB_API CDuiXmlDocument : public CDuiXmlNode
{
public:
	CDuiXmlDocument();
	~CDuiXmlDocument();

	CDuiXmlParseResult load_string(LPCTSTR pstrXML, unsigned int options = 0);
	CDuiXmlParseResult load(LPCTSTR pstrXML, unsigned int options = 0);
	CDuiXmlParseResult load_buffer(const void* contents, size_t size, unsigned int options = 0);
	CDuiXmlParseResult load_file(LPCTSTR pstrFilename, unsigned int options = 0);

	bool save_file(LPCTSTR path);
	bool save_to_default_file();

	CDuiString GetError();
protected:
	bool _Failed(LPCTSTR pstrError);

private:
	CDuiXmlDocument(const CDuiXmlDocument&);
	CDuiXmlDocument& operator=(const CDuiXmlDocument&);

	CDuiXmlParseResult _LoadBuffer(const void* contents, size_t size, unsigned int options);

	std::unique_ptr<ui_pugi::xml_document> _xml_document;
	CDuiString m_sFileName;
	CDuiString m_sErrorMsg;
	CDuiXmlParseResult m_parseResult;
};

typedef CDuiXmlDocument CXmlDocumentUI;

} // namespace DuiLib

#endif // __XMLDOCUMENT_H__

