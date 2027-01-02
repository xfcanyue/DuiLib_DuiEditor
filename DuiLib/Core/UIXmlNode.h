#ifndef __UIXMLNODE_H__
#define __UIXMLNODE_H__

#pragma once

namespace ui_pugi {
	struct xml_node_struct;
}

namespace DuiLib {

enum xml_node_type_ui
{
	ui_node_null,			// Empty (null) node handle
	ui_node_document,		// A document tree's absolute root
	ui_node_element,		// Element tag, i.e. '<node/>'
	ui_node_pcdata,			// Plain character data, i.e. 'text'
	ui_node_cdata,			// Character data, i.e. '<![CDATA[text]]>'
	ui_node_comment,		// Comment tag, i.e. '<!-- text -->'
	ui_node_pi,				// Processing instruction, i.e. '<?name?>'
	ui_node_declaration,	// Document declaration, i.e. '<?xml version="1.0"?>'
	ui_node_doctype			// Document type declaration, i.e. '<!DOCTYPE doc>'
};

class UILIB_API CDuiXmlText
{
public:
	CDuiXmlText();
	explicit CDuiXmlText(ui_pugi::xml_node_struct* node_struct);

	CDuiString get() const;
	CDuiString as_string(LPCTSTR def = _T("")) const;
#ifdef _UNICODE
	CDuiString as_string(LPCSTR def) const;
#endif
	int as_int(int def = 0) const;
	unsigned int as_uint(unsigned int def = 0) const;
	double as_double(double def = 0) const;
	float as_float(float def = 0) const;
	bool as_bool(bool def = false) const;

	bool set(LPCTSTR rhs);
#ifdef _UNICODE
	bool set(LPCSTR rhs);
#endif
	bool set(int rhs);
	bool set(unsigned int rhs);
	bool set(long rhs);
	bool set(unsigned long rhs);
	bool set(double rhs);
	bool set(double rhs, int precision);
	bool set(float rhs);
	bool set(float rhs, int precision);
	bool set(bool rhs);
private:
	ui_pugi::xml_node_struct* _node;
};

class UILIB_API CDuiXmlNode
{
public:
	CDuiXmlNode();
	explicit CDuiXmlNode(ui_pugi::xml_node_struct* node_struct);
	explicit CDuiXmlNode(UINT_PTR node_struct); // stored raw handle (e.g. control tag)

	typedef void (*unspecified_bool_type)(CDuiXmlNode***);
	// Safe bool conversion operator
	operator unspecified_bool_type() const;

	bool operator!() const;

	bool operator==(const CDuiXmlNode& r) const;
	bool operator!=(const CDuiXmlNode& r) const;
	bool operator<(const CDuiXmlNode& r) const;
	bool operator>(const CDuiXmlNode& r) const;
	bool operator<=(const CDuiXmlNode& r) const;
	bool operator>=(const CDuiXmlNode& r) const;

	// Check if node is empty.
	bool empty() const;

	// Get node type
	xml_node_type_ui type() const;

	CDuiString name() const;
	CDuiString value() const;

	// Get attribute list
	CDuiXmlAttribute first_attribute() const;
	CDuiXmlAttribute last_attribute() const;

	// Get children list
	CDuiXmlNode first_child() const;
	CDuiXmlNode last_child() const;

	// Get next/previous sibling in the children list of the parent node
	CDuiXmlNode next_sibling() const;
	CDuiXmlNode previous_sibling() const;

	// Get parent node
	CDuiXmlNode parent() const;

	// Get root of DOM tree this node belongs to
	CDuiXmlNode root() const;

	// Get child, attribute or next/previous sibling with the specified name
	CDuiXmlNode child(LPCSTR name) const;
	CDuiXmlNode child(LPCWSTR name) const;
	CDuiXmlAttribute attribute(LPCSTR name) const;
	CDuiXmlAttribute attribute(LPCWSTR name) const;
	CDuiXmlNode next_sibling(LPCSTR name) const;
	CDuiXmlNode next_sibling(LPCWSTR name) const;
	CDuiXmlNode previous_sibling(LPCSTR name) const;
	CDuiXmlNode previous_sibling(LPCWSTR name) const;

	//child不存在时，自动插入新的并且返回
	CDuiXmlNode child_auto(LPCSTR name);
	CDuiXmlNode child_auto(LPCWSTR name);

	//attr不存在时，自动插入新的并且返回
	CDuiXmlAttribute attribute_auto(LPCSTR name);
	CDuiXmlAttribute attribute_auto(LPCWSTR name);

	CDuiXmlText text() const;

	// Set node name/value (returns false if node is empty, there is not enough memory, or node can not have name/value)
	bool set_name(LPCSTR rhs);
	bool set_name(LPCWSTR rhs);
	bool set_value(LPCTSTR rhs);
#ifdef _UNICODE
	bool set_value(LPCSTR rhs);
#endif

	// Editor metadata (DuiEditor extension)
	void set_tag(UINT_PTR uptr);
	UINT_PTR get_tag();
	void set_pos(const CDuiXmlNode& node);
	void set_open_start_pos(int pos);
	int get_open_start_pos();
	void set_open_end_pos(int pos);
	int get_open_end_pos();
	void set_close_start_pos(int pos);
	int get_close_start_pos();
	void set_close_end_pos(int pos);
	int get_close_end_pos();


	// Add attribute with specified name. Returns added attribute, or empty attribute on errors.
	CDuiXmlAttribute append_attribute(LPCSTR name);
	CDuiXmlAttribute append_attribute(LPCWSTR name);
	CDuiXmlAttribute prepend_attribute(LPCSTR name);
	CDuiXmlAttribute prepend_attribute(LPCWSTR name);
	CDuiXmlAttribute insert_attribute_after(LPCSTR name, const CDuiXmlAttribute& attr);
	CDuiXmlAttribute insert_attribute_after(LPCWSTR name, const CDuiXmlAttribute& attr);
	CDuiXmlAttribute insert_attribute_before(LPCSTR name, const CDuiXmlAttribute& attr);
	CDuiXmlAttribute insert_attribute_before(LPCWSTR name, const CDuiXmlAttribute& attr);

	// Add a copy of the specified attribute. Returns added attribute, or empty attribute on errors.
	CDuiXmlAttribute append_copy(const CDuiXmlAttribute& proto);
	CDuiXmlAttribute prepend_copy(const CDuiXmlAttribute& proto);
	CDuiXmlAttribute insert_copy_after(const CDuiXmlAttribute& proto, const CDuiXmlAttribute& attr);
	CDuiXmlAttribute insert_copy_before(const CDuiXmlAttribute& proto, const CDuiXmlAttribute& attr);

	// Add child node with specified type. Returns added node, or empty node on errors.
	CDuiXmlNode append_child(xml_node_type_ui type = ui_node_element);
	CDuiXmlNode prepend_child(xml_node_type_ui type = ui_node_element);
	CDuiXmlNode insert_child_after(xml_node_type_ui type, const CDuiXmlNode& node);
	CDuiXmlNode insert_child_before(xml_node_type_ui type, const CDuiXmlNode& node);

	// Add child element with specified name. Returns added node, or empty node on errors.
	CDuiXmlNode append_child(LPCSTR name);
	CDuiXmlNode append_child(LPCWSTR name);
	CDuiXmlNode prepend_child(LPCSTR name);
	CDuiXmlNode prepend_child(LPCWSTR name);
	CDuiXmlNode insert_child_after(LPCSTR name, const CDuiXmlNode& node);
	CDuiXmlNode insert_child_after(LPCWSTR name, const CDuiXmlNode& node);
	CDuiXmlNode insert_child_before(LPCSTR name, const CDuiXmlNode& node);
	CDuiXmlNode insert_child_before(LPCWSTR name, const CDuiXmlNode& node);

	// Add a copy of the specified node as a child. Returns added node, or empty node on errors.
	CDuiXmlNode append_copy(const CDuiXmlNode& proto);
	CDuiXmlNode prepend_copy(const CDuiXmlNode& proto);
	CDuiXmlNode insert_copy_after(const CDuiXmlNode& proto, const CDuiXmlNode& node);
	CDuiXmlNode insert_copy_before(const CDuiXmlNode& proto, const CDuiXmlNode& node);

	// Move the specified node to become a child of this node. Returns moved node, or empty node on errors.
	CDuiXmlNode append_move(const CDuiXmlNode& moved);
	CDuiXmlNode prepend_move(const CDuiXmlNode& moved);
	CDuiXmlNode insert_move_after(const CDuiXmlNode& moved, const CDuiXmlNode& node);
	CDuiXmlNode insert_move_before(const CDuiXmlNode& moved, const CDuiXmlNode& node);

	// Remove specified attribute
	bool remove_attribute(const CDuiXmlAttribute& a);
	bool remove_attribute(LPCSTR name);
	bool remove_attribute(LPCWSTR name);

	// Remove all attributes
	bool remove_attributes();

	// Remove specified child
	bool remove_child(const CDuiXmlNode& n);
	bool remove_child(LPCSTR name);
	bool remove_child(LPCWSTR name);

	// Remove all children
	bool remove_children();

	//根据子节点属性值查询子节点
	CDuiXmlNode find_child_by_attribute(LPCSTR name, LPCSTR attr_name, LPCTSTR attr_value);
	CDuiXmlNode find_child_by_attribute(LPCWSTR name, LPCWSTR attr_name, LPCTSTR attr_value);
	CDuiXmlNode find_child_by_attribute(LPCSTR attr_name, LPCTSTR attr_value);
	CDuiXmlNode find_child_by_attribute(LPCWSTR attr_name, LPCTSTR attr_value);

	// Get internal pointer
	ui_pugi::xml_node_struct* internal_object() const;

	//格式化为字符串
	CDuiString ToString();
	CDuiStringUtf8 ToStringUtf8();
protected:
	ui_pugi::xml_node_struct* _root;
};

typedef CDuiXmlNode CXmlNodeUI;

} // namespace DuiLib

#endif // __UIXMLNODE_H__

