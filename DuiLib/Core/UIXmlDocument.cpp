#include "StdAfx.h"

namespace DuiLib {
///////////////////////////////////////////////////////////////////////////////////////
//
//
//

CDuiXmlParseResult::CDuiXmlParseResult() : status(0), offset(0), desc("")
{
}

CDuiXmlParseResult::CDuiXmlParseResult(int status_, ptrdiff_t offset_, const char* desc_)
	: status(status_), offset(offset_), desc(desc_ ? desc_ : "")
{
}

const char* CDuiXmlParseResult::description() const
{
	return desc ? desc : "";
}

CDuiXmlParseResult::operator bool() const
{
	return status == 0;
}

CDuiXmlDocument::CDuiXmlDocument()
	: _xml_document(new ui_pugi::xml_document)
{
	_root = _xml_document->internal_object();
}

CDuiXmlDocument::~CDuiXmlDocument()
{
}

CDuiXmlParseResult CDuiXmlDocument::_LoadBuffer(const void* contents, size_t size, unsigned int options)
{
	if(contents == NULL || size == 0)
	{
		static const char kInvalidBuffer[] = "Invalid buffer";
		m_parseResult = CDuiXmlParseResult((int)ui_pugi::status_io_error, 0, kInvalidBuffer);
		m_sErrorMsg = kInvalidBuffer;
		_root = _xml_document->internal_object();
		return m_parseResult;
	}

	unsigned int parseOptions = options ? options : (unsigned int)ui_pugi::parse_full;
	ui_pugi::xml_parse_result ret = _xml_document->load_buffer(contents, size, parseOptions);
	_root = _xml_document->internal_object();
	m_parseResult = CDuiXmlParseResult((int)ret.status, ret.offset, ret.description());
	if(ret.status != ui_pugi::status_ok)
	{
		m_sErrorMsg = CDuiString(CDuiStringUtf8(ret.description()));
	}
	else
	{
		m_sErrorMsg.Empty();
	}
	return m_parseResult;
}

CDuiXmlParseResult CDuiXmlDocument::load_string(LPCTSTR pstrXML, unsigned int options)
{
	m_sFileName.Empty();
	CDuiStringUtf8 u = CDuiString(pstrXML).convert_to_utf8();
	unsigned int parseOptions = options ? options : (unsigned int)ui_pugi::parse_full;
	ui_pugi::xml_parse_result ret = _xml_document->load_string(u, parseOptions);
	_root = _xml_document->internal_object();
	m_parseResult = CDuiXmlParseResult((int)ret.status, ret.offset, ret.description());
	if(ret.status != ui_pugi::status_ok)
	{
		m_sErrorMsg = CDuiString(CDuiStringUtf8(ret.description()));
	}
	else
	{
		m_sErrorMsg.Empty();
	}
	return m_parseResult;
}

CDuiXmlParseResult CDuiXmlDocument::load(LPCTSTR pstrXML, unsigned int options)
{
	return load_string(pstrXML, options);
}

CDuiXmlParseResult CDuiXmlDocument::load_buffer(const void* contents, size_t size, unsigned int options)
{
	m_sFileName.Empty();
	return _LoadBuffer(contents, size, options);
}

CDuiXmlParseResult CDuiXmlDocument::load_file(LPCTSTR pstrFilename, unsigned int options)
{
	if(pstrFilename == NULL || pstrFilename[0] == 0)
	{
		static const char kFileNotFound[] = "File not found";
		m_sFileName.Empty();
		m_parseResult = CDuiXmlParseResult((int)ui_pugi::status_file_not_found, 0, kFileNotFound);
		m_sErrorMsg = kFileNotFound;
		_root = _xml_document->internal_object();
		return m_parseResult;
	}

	m_sFileName = pstrFilename;

	CUIFile file;
	if(!file.LoadFile(pstrFilename) || file.GetData() == NULL)
	{
		static const char kFileNotFound[] = "File not found";
		m_parseResult = CDuiXmlParseResult((int)ui_pugi::status_file_not_found, 0, kFileNotFound);
		m_sErrorMsg = kFileNotFound;
		_root = _xml_document->internal_object();
		return m_parseResult;
	}

	return _LoadBuffer(file.GetData(), file.GetSize(), options);
}

static bool SaveXmlDocumentFile(ui_pugi::xml_document* doc, LPCTSTR path, unsigned int flags)
{
#ifdef WIN32
#	ifdef _UNICODE
	return doc->save_file(path, "\t", flags, ui_pugi::encoding_utf8);
#	else
	StringConverterUI conv;
	LPCWSTR wpath = conv.T_to_W(path);
	return wpath ? doc->save_file(wpath, "\t", flags, ui_pugi::encoding_utf8) : false;
#	endif
#else
	CDuiStringUtf8 u = CDuiString(path).convert_to_utf8();
	return doc->save_file(u, "\t", flags, ui_pugi::encoding_utf8);
#endif
}

bool CDuiXmlDocument::save_file(LPCTSTR path)
{
	if(path == NULL || path[0] == 0) return false;
	return SaveXmlDocumentFile(_xml_document.get(), path,
		ui_pugi::format_default | ui_pugi::format_save_file_text);
}

bool CDuiXmlDocument::save_to_default_file()
{
	if(m_sFileName.IsEmpty()) return false;
	return SaveXmlDocumentFile(_xml_document.get(), m_sFileName,
		ui_pugi::format_indent | ui_pugi::format_save_file_text | ui_pugi::format_default);
}

CDuiString CDuiXmlDocument::GetError()
{
	return m_sErrorMsg;
}

bool CDuiXmlDocument::_Failed(LPCTSTR pstrError)
{
	m_sErrorMsg = pstrError;
	return false;
}

} // namespace DuiLib