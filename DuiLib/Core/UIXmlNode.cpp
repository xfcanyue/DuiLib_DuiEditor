#include "StdAfx.h"
#include <string>

namespace DuiLib {
///////////////////////////////////////////////////////////////////////////////////////
//
//
//

inline static ui_pugi::xml_node AsNode(ui_pugi::xml_node_struct* node_struct)
{
	return ui_pugi::xml_node(node_struct);
}

inline static ui_pugi::xml_attribute AsAttr(ui_pugi::xml_attribute_struct* attr_struct)
{
	return ui_pugi::xml_attribute(attr_struct);
}

inline static ui_pugi::xml_node_type impnodetype(xml_node_type_ui type)
{
	if(type == ui_node_null)		return ui_pugi::node_null;
	if(type == ui_node_document)	return ui_pugi::node_document;
	if(type == ui_node_element)		return ui_pugi::node_element;
	if(type == ui_node_pcdata)		return ui_pugi::node_pcdata;
	if(type == ui_node_cdata)		return ui_pugi::node_cdata;
	if(type == ui_node_comment)		return ui_pugi::node_comment;
	if(type == ui_node_pi)			return ui_pugi::node_pi;
	if(type == ui_node_declaration)	return ui_pugi::node_declaration;
	if(type == ui_node_doctype)		return ui_pugi::node_doctype;
	return ui_pugi::node_null;
}

inline static xml_node_type_ui impnodetype(ui_pugi::xml_node_type type)
{
	if(type == ui_pugi::node_null)			return ui_node_null;
	if(type == ui_pugi::node_document)		return ui_node_document;
	if(type == ui_pugi::node_element)		return ui_node_element;
	if(type == ui_pugi::node_pcdata)		return ui_node_pcdata;
	if(type == ui_pugi::node_cdata)		return ui_node_cdata;
	if(type == ui_pugi::node_comment)		return ui_node_comment;
	if(type == ui_pugi::node_pi)			return ui_node_pi;
	if(type == ui_pugi::node_declaration)	return ui_node_declaration;
	if(type == ui_pugi::node_doctype)		return ui_node_doctype;
	return ui_node_null;
}

///////////////////////////////////////////////////////////////////////////////////////
// CDuiXmlText

CDuiXmlText::CDuiXmlText() : _node(0)
{
}

CDuiXmlText::CDuiXmlText(ui_pugi::xml_node_struct* node_struct) : _node(node_struct)
{
}

CDuiString CDuiXmlText::get() const
{
	return CDuiString(CDuiStringUtf8(AsNode(_node).text().get()));
}

CDuiString CDuiXmlText::as_string(LPCTSTR def) const
{
	CDuiStringUtf8 u = CDuiString(def).convert_to_utf8();
	return CDuiString(CDuiStringUtf8(AsNode(_node).text().as_string(u)));
}

#ifdef _UNICODE
CDuiString CDuiXmlText::as_string(LPCSTR def) const
{
	CDuiStringUtf8 u = CDuiString(def).convert_to_utf8();
	return CDuiString(CDuiStringUtf8(AsNode(_node).text().as_string(u)));
}
#endif

int CDuiXmlText::as_int(int def) const
{
	return AsNode(_node).text().as_int(def);
}

unsigned int CDuiXmlText::as_uint(unsigned int def) const
{
	return AsNode(_node).text().as_uint(def);
}

double CDuiXmlText::as_double(double def) const
{
	return AsNode(_node).text().as_double(def);
}

float CDuiXmlText::as_float(float def) const
{
	return AsNode(_node).text().as_float(def);
}

bool CDuiXmlText::as_bool(bool def) const
{
	return AsNode(_node).text().as_bool(def);
}

bool CDuiXmlText::set(LPCTSTR rhs)
{
	CDuiStringUtf8 u = CDuiString(rhs).convert_to_utf8();
	return AsNode(_node).text().set(u);
}

#ifdef _UNICODE
bool CDuiXmlText::set(LPCSTR rhs)
{
	CDuiStringUtf8 u = CDuiString(rhs).convert_to_utf8();
	return AsNode(_node).text().set(u);
}
#endif

bool CDuiXmlText::set(int rhs)
{
	return AsNode(_node).text().set(rhs);
}

bool CDuiXmlText::set(unsigned int rhs)
{
	return AsNode(_node).text().set(rhs);
}

bool CDuiXmlText::set(long rhs)
{
	return AsNode(_node).text().set(rhs);
}

bool CDuiXmlText::set(unsigned long rhs)
{
	return AsNode(_node).text().set(rhs);
}

bool CDuiXmlText::set(double rhs)
{
	return AsNode(_node).text().set(rhs);
}

bool CDuiXmlText::set(double rhs, int precision)
{
	return AsNode(_node).text().set(rhs, precision);
}

bool CDuiXmlText::set(float rhs)
{
	return AsNode(_node).text().set(rhs);
}

bool CDuiXmlText::set(float rhs, int precision)
{
	return AsNode(_node).text().set(rhs, precision);
}

bool CDuiXmlText::set(bool rhs)
{
	return AsNode(_node).text().set(rhs);
}

///////////////////////////////////////////////////////////////////////////////////////
// CDuiXmlNode

CDuiXmlNode::CDuiXmlNode() : _root(0)
{
}

CDuiXmlNode::CDuiXmlNode(ui_pugi::xml_node_struct* node_struct) : _root(node_struct)
{

}

CDuiXmlNode::CDuiXmlNode(UINT_PTR node_struct) : _root(reinterpret_cast<ui_pugi::xml_node_struct*>(node_struct))
{

}

void unspecified_bool_xml_node(CDuiXmlNode***)
{
}

CDuiXmlNode::operator CDuiXmlNode::unspecified_bool_type() const
{
	return _root ? unspecified_bool_xml_node : 0;
}

bool CDuiXmlNode::operator!() const
{
	return !_root;
}

bool CDuiXmlNode::operator==(const CDuiXmlNode& r) const
{
	return reinterpret_cast<UINT_PTR>(_root) == reinterpret_cast<UINT_PTR>(r._root);
}

bool CDuiXmlNode::operator!=(const CDuiXmlNode& r) const
{
	return reinterpret_cast<UINT_PTR>(_root) != reinterpret_cast<UINT_PTR>(r._root);
}

bool CDuiXmlNode::operator<(const CDuiXmlNode& r) const
{
	return reinterpret_cast<UINT_PTR>(_root) < reinterpret_cast<UINT_PTR>(r._root);
}

bool CDuiXmlNode::operator>(const CDuiXmlNode& r) const
{
	return reinterpret_cast<UINT_PTR>(_root) > reinterpret_cast<UINT_PTR>(r._root);
}

bool CDuiXmlNode::operator<=(const CDuiXmlNode& r) const
{
	return reinterpret_cast<UINT_PTR>(_root) <= reinterpret_cast<UINT_PTR>(r._root);
}

bool CDuiXmlNode::operator>=(const CDuiXmlNode& r) const
{
	return reinterpret_cast<UINT_PTR>(_root) >= reinterpret_cast<UINT_PTR>(r._root);
}

bool CDuiXmlNode::empty() const
{
	return !_root;
}

xml_node_type_ui CDuiXmlNode::type() const
{
	return impnodetype(AsNode(_root).type());
}

CDuiString CDuiXmlNode::name() const
{
	return CDuiString(CDuiStringUtf8(AsNode(_root).name()));
}

CDuiString CDuiXmlNode::value() const
{
	return CDuiString(CDuiStringUtf8(AsNode(_root).value()));
}

CDuiXmlAttribute CDuiXmlNode::first_attribute() const
{
	return CDuiXmlAttribute(AsNode(_root).first_attribute().internal_object());
}

CDuiXmlAttribute CDuiXmlNode::last_attribute() const
{
	return CDuiXmlAttribute(AsNode(_root).last_attribute().internal_object());
}

CDuiXmlNode CDuiXmlNode::first_child() const
{
	return CDuiXmlNode(AsNode(_root).first_child().internal_object());
}

CDuiXmlNode CDuiXmlNode::last_child() const
{
	return CDuiXmlNode(AsNode(_root).last_child().internal_object());
}

CDuiXmlNode CDuiXmlNode::next_sibling() const
{
	return CDuiXmlNode(AsNode(_root).next_sibling().internal_object());
}

CDuiXmlNode CDuiXmlNode::previous_sibling() const
{
	return CDuiXmlNode(AsNode(_root).previous_sibling().internal_object());
}

CDuiXmlNode CDuiXmlNode::parent() const
{
	return CDuiXmlNode(AsNode(_root).parent().internal_object());
}

CDuiXmlNode CDuiXmlNode::root() const
{
	return CDuiXmlNode(AsNode(_root).root().internal_object());
}

CDuiXmlNode CDuiXmlNode::child(LPCSTR name) const
{
	return CDuiXmlNode(AsNode(_root).child(CDuiString(name).convert_to_utf8()).internal_object());
}

CDuiXmlNode CDuiXmlNode::child(LPCWSTR name) const
{
	return CDuiXmlNode(AsNode(_root).child(CDuiStringUtf8(name)).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::attribute(LPCSTR name) const
{
	return CDuiXmlAttribute(AsNode(_root).attribute(CDuiString(name).convert_to_utf8()).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::attribute(LPCWSTR name) const
{
	return CDuiXmlAttribute(AsNode(_root).attribute(CDuiStringUtf8(name)).internal_object());
}

CDuiXmlNode CDuiXmlNode::next_sibling(LPCSTR name) const
{
	return CDuiXmlNode(AsNode(_root).next_sibling(CDuiString(name).convert_to_utf8()).internal_object());
}

CDuiXmlNode CDuiXmlNode::next_sibling(LPCWSTR name) const
{
	return CDuiXmlNode(AsNode(_root).next_sibling(CDuiStringUtf8(name)).internal_object());
}

CDuiXmlNode CDuiXmlNode::previous_sibling(LPCSTR name) const
{
	return CDuiXmlNode(AsNode(_root).previous_sibling(CDuiString(name).convert_to_utf8()).internal_object());
}

CDuiXmlNode CDuiXmlNode::previous_sibling(LPCWSTR name) const
{
	return CDuiXmlNode(AsNode(_root).previous_sibling(CDuiStringUtf8(name)).internal_object());
}

CDuiXmlText CDuiXmlNode::text() const
{
	return CDuiXmlText(_root);
}

CDuiXmlNode CDuiXmlNode::child_auto(LPCSTR name)
{
	CDuiXmlNode node = child(name);
	if(!node)
		node = append_child(name);
	return node;
}

CDuiXmlNode CDuiXmlNode::child_auto(LPCWSTR name)
{
	CDuiXmlNode node = child(name);
	if(!node)
		node = append_child(name);
	return node;
}

CDuiXmlAttribute CDuiXmlNode::attribute_auto(LPCSTR name)
{
	CDuiXmlAttribute attr = attribute(name);
	if(!attr)
		attr = append_attribute(name);
	return attr;
}

CDuiXmlAttribute CDuiXmlNode::attribute_auto(LPCWSTR name)
{
	CDuiXmlAttribute attr = attribute(name);
	if(!attr)
		attr = append_attribute(name);
	return attr;
}

bool CDuiXmlNode::set_name(LPCSTR rhs)
{
	return AsNode(_root).set_name(CDuiString(rhs).convert_to_utf8());
}

bool CDuiXmlNode::set_name(LPCWSTR rhs)
{
	CDuiStringUtf8 u(rhs);
	return AsNode(_root).set_name(u);
}

bool CDuiXmlNode::set_value(LPCTSTR rhs)
{
	CDuiStringUtf8 u = CDuiString(rhs).convert_to_utf8();
	return AsNode(_root).set_value(u);
}

#ifdef _UNICODE
bool CDuiXmlNode::set_value(LPCSTR rhs)
{
	CDuiStringUtf8 u = CDuiString(rhs).convert_to_utf8();
	return AsNode(_root).set_value(u);
}
#endif

CDuiXmlAttribute CDuiXmlNode::append_attribute(LPCSTR name)
{
	return CDuiXmlAttribute(AsNode(_root).append_attribute(CDuiString(name).convert_to_utf8()).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::append_attribute(LPCWSTR name)
{
	return CDuiXmlAttribute(AsNode(_root).append_attribute(CDuiStringUtf8(name)).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::prepend_attribute(LPCSTR name)
{
	return CDuiXmlAttribute(AsNode(_root).prepend_attribute(CDuiString(name).convert_to_utf8()).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::prepend_attribute(LPCWSTR name)
{
	return CDuiXmlAttribute(AsNode(_root).prepend_attribute(CDuiStringUtf8(name)).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::insert_attribute_after(LPCSTR name, const CDuiXmlAttribute& attr)
{
	return CDuiXmlAttribute(AsNode(_root).insert_attribute_after(CDuiString(name).convert_to_utf8(), AsAttr(attr.internal_object())).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::insert_attribute_after(LPCWSTR name, const CDuiXmlAttribute& attr)
{
	return CDuiXmlAttribute(AsNode(_root).insert_attribute_after(CDuiStringUtf8(name), AsAttr(attr.internal_object())).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::insert_attribute_before(LPCSTR name, const CDuiXmlAttribute& attr)
{
	return CDuiXmlAttribute(AsNode(_root).insert_attribute_before(CDuiString(name).convert_to_utf8(), AsAttr(attr.internal_object())).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::insert_attribute_before(LPCWSTR name, const CDuiXmlAttribute& attr)
{
	return CDuiXmlAttribute(AsNode(_root).insert_attribute_before(CDuiStringUtf8(name), AsAttr(attr.internal_object())).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::append_copy(const CDuiXmlAttribute& proto)
{
	return CDuiXmlAttribute(AsNode(_root).append_copy(AsAttr(proto.internal_object())).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::prepend_copy(const CDuiXmlAttribute& proto)
{
	return CDuiXmlAttribute(AsNode(_root).prepend_copy(AsAttr(proto.internal_object())).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::insert_copy_after(const CDuiXmlAttribute& proto, const CDuiXmlAttribute& attr)
{
	return CDuiXmlAttribute(AsNode(_root).insert_copy_after(AsAttr(proto.internal_object()), AsAttr(attr.internal_object())).internal_object());
}

CDuiXmlAttribute CDuiXmlNode::insert_copy_before(const CDuiXmlAttribute& proto, const CDuiXmlAttribute& attr)
{
	return CDuiXmlAttribute(AsNode(_root).insert_copy_before(AsAttr(proto.internal_object()), AsAttr(attr.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::append_child(xml_node_type_ui type)
{
	return CDuiXmlNode(AsNode(_root).append_child(impnodetype(type)).internal_object());
}

CDuiXmlNode CDuiXmlNode::prepend_child(xml_node_type_ui type)
{
	return CDuiXmlNode(AsNode(_root).prepend_child(impnodetype(type)).internal_object());
}

CDuiXmlNode CDuiXmlNode::insert_child_after(xml_node_type_ui type, const CDuiXmlNode& node)
{
	return CDuiXmlNode(AsNode(_root).insert_child_after(impnodetype(type), AsNode(node.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::insert_child_before(xml_node_type_ui type, const CDuiXmlNode& node)
{
	return CDuiXmlNode(AsNode(_root).insert_child_before(impnodetype(type), AsNode(node.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::append_child(LPCSTR name)
{
	return CDuiXmlNode(AsNode(_root).append_child(CDuiString(name).convert_to_utf8()).internal_object());
}

CDuiXmlNode CDuiXmlNode::append_child(LPCWSTR name)
{
	return CDuiXmlNode(AsNode(_root).append_child(CDuiStringUtf8(name)).internal_object());
}

CDuiXmlNode CDuiXmlNode::prepend_child(LPCSTR name)
{
	return CDuiXmlNode(AsNode(_root).prepend_child(CDuiString(name).convert_to_utf8()).internal_object());
}

CDuiXmlNode CDuiXmlNode::prepend_child(LPCWSTR name)
{
	return CDuiXmlNode(AsNode(_root).prepend_child(CDuiStringUtf8(name)).internal_object());
}

CDuiXmlNode CDuiXmlNode::insert_child_after(LPCSTR name, const CDuiXmlNode& node)
{
	return CDuiXmlNode(AsNode(_root).insert_child_after(CDuiString(name).convert_to_utf8(), AsNode(node.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::insert_child_after(LPCWSTR name, const CDuiXmlNode& node)
{
	return CDuiXmlNode(AsNode(_root).insert_child_after(CDuiStringUtf8(name), AsNode(node.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::insert_child_before(LPCSTR name, const CDuiXmlNode& node)
{
	return CDuiXmlNode(AsNode(_root).insert_child_before(CDuiString(name).convert_to_utf8(), AsNode(node.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::insert_child_before(LPCWSTR name, const CDuiXmlNode& node)
{
	return CDuiXmlNode(AsNode(_root).insert_child_before(CDuiStringUtf8(name), AsNode(node.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::append_copy(const CDuiXmlNode& proto)
{
	return CDuiXmlNode(AsNode(_root).append_copy(AsNode(proto.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::prepend_copy(const CDuiXmlNode& proto)
{
	return CDuiXmlNode(AsNode(_root).prepend_copy(AsNode(proto.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::insert_copy_after(const CDuiXmlNode& proto, const CDuiXmlNode& node)
{
	return CDuiXmlNode(AsNode(_root).insert_copy_after(AsNode(proto.internal_object()), AsNode(node.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::insert_copy_before(const CDuiXmlNode& proto, const CDuiXmlNode& node)
{
	return CDuiXmlNode(AsNode(_root).insert_copy_before(AsNode(proto.internal_object()), AsNode(node.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::append_move(const CDuiXmlNode& moved)
{
	return CDuiXmlNode(AsNode(_root).append_move(AsNode(moved.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::prepend_move(const CDuiXmlNode& moved)
{
	return CDuiXmlNode(AsNode(_root).prepend_move(AsNode(moved.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::insert_move_after(const CDuiXmlNode& moved, const CDuiXmlNode& node)
{
	return CDuiXmlNode(AsNode(_root).insert_move_after(AsNode(moved.internal_object()), AsNode(node.internal_object())).internal_object());
}

CDuiXmlNode CDuiXmlNode::insert_move_before(const CDuiXmlNode& moved, const CDuiXmlNode& node)
{
	return CDuiXmlNode(AsNode(_root).insert_move_before(AsNode(moved.internal_object()), AsNode(node.internal_object())).internal_object());
}

bool CDuiXmlNode::remove_attribute(const CDuiXmlAttribute& a)
{
	return AsNode(_root).remove_attribute(AsAttr(a.internal_object()));
}

bool CDuiXmlNode::remove_attribute(LPCSTR name)
{
	return AsNode(_root).remove_attribute(CDuiString(name).convert_to_utf8());
}

bool CDuiXmlNode::remove_attribute(LPCWSTR name)
{
	return AsNode(_root).remove_attribute(CDuiStringUtf8(name));
}

bool CDuiXmlNode::remove_attributes()
{
	return AsNode(_root).remove_attributes();
}

bool CDuiXmlNode::remove_child(const CDuiXmlNode& n)
{
	return AsNode(_root).remove_child(AsNode(n.internal_object()));
}

bool CDuiXmlNode::remove_child(LPCSTR name)
{
	return AsNode(_root).remove_child(CDuiString(name).convert_to_utf8());
}

bool CDuiXmlNode::remove_child(LPCWSTR name)
{
	return AsNode(_root).remove_child(CDuiStringUtf8(name));
}

bool CDuiXmlNode::remove_children()
{
	return AsNode(_root).remove_children();
}

CDuiXmlNode CDuiXmlNode::find_child_by_attribute(LPCSTR name, LPCSTR attr_name, LPCTSTR attr_value)
{
	CDuiStringUtf8 un = CDuiString(name).convert_to_utf8();
	CDuiStringUtf8 ua = CDuiString(attr_name).convert_to_utf8();
	CDuiStringUtf8 uv = CDuiString(attr_value).convert_to_utf8();
	return CDuiXmlNode(AsNode(_root).find_child_by_attribute(un, ua, uv).internal_object());
}

CDuiXmlNode CDuiXmlNode::find_child_by_attribute(LPCWSTR name, LPCWSTR attr_name, LPCTSTR attr_value)
{
	CDuiStringUtf8 un(name);
	CDuiStringUtf8 ua(attr_name);
	CDuiStringUtf8 uv = CDuiString(attr_value).convert_to_utf8();
	return CDuiXmlNode(AsNode(_root).find_child_by_attribute(un, ua, uv).internal_object());
}

CDuiXmlNode CDuiXmlNode::find_child_by_attribute(LPCSTR attr_name, LPCTSTR attr_value)
{
	CDuiStringUtf8 ua = CDuiString(attr_name).convert_to_utf8();
	CDuiStringUtf8 uv = CDuiString(attr_value).convert_to_utf8();
	return CDuiXmlNode(AsNode(_root).find_child_by_attribute(ua, uv).internal_object());
}

CDuiXmlNode CDuiXmlNode::find_child_by_attribute(LPCWSTR attr_name, LPCTSTR attr_value)
{
	CDuiStringUtf8 ua(attr_name);
	CDuiStringUtf8 uv = CDuiString(attr_value).convert_to_utf8();
	return CDuiXmlNode(AsNode(_root).find_child_by_attribute(ua, uv).internal_object());
}

void CDuiXmlNode::set_tag(UINT_PTR uptr)
{
	AsNode(_root).set_tag((uintptr_t)uptr);
}

UINT_PTR CDuiXmlNode::get_tag()
{
	return (UINT_PTR)AsNode(_root).get_tag();
}

void CDuiXmlNode::set_pos(const CDuiXmlNode& node)
{
	AsNode(_root).set_pos(AsNode(node.internal_object()));
}

void CDuiXmlNode::set_open_start_pos(int pos)
{
	AsNode(_root).set_open_start_pos(pos);
}

int CDuiXmlNode::get_open_start_pos()
{
	return AsNode(_root).get_open_start_pos();
}

void CDuiXmlNode::set_open_end_pos(int pos)
{
	AsNode(_root).set_open_end_pos(pos);
}

int CDuiXmlNode::get_open_end_pos()
{
	return AsNode(_root).get_open_end_pos();
}

void CDuiXmlNode::set_close_start_pos(int pos)
{
	AsNode(_root).set_close_start_pos(pos);
}

int CDuiXmlNode::get_close_start_pos()
{
	return AsNode(_root).get_close_start_pos();
}

void CDuiXmlNode::set_close_end_pos(int pos)
{
	AsNode(_root).set_close_end_pos(pos);
}

int CDuiXmlNode::get_close_end_pos()
{
	return AsNode(_root).get_close_end_pos();
}

ui_pugi::xml_node_struct* CDuiXmlNode::internal_object() const
{
	return _root;
}

struct ui_xml_string_writer : ui_pugi::xml_writer
{
	virtual void write(const void* data, size_t size) override
	{
		m_str += std::string((const char *)data, size);
	}
	std::string m_str;
};

CDuiString CDuiXmlNode::ToString()
{
	return CDuiString(ToStringUtf8());
}

CDuiStringUtf8 CDuiXmlNode::ToStringUtf8()
{
	ui_xml_string_writer wt;
	AsNode(_root).print(wt);
	return CDuiStringUtf8(wt.m_str.c_str());
}

} // namespace DuiLib