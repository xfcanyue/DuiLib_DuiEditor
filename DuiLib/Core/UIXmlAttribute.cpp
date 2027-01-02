#include "StdAfx.h"

namespace DuiLib {
///////////////////////////////////////////////////////////////////////////////////////
//
//
//

inline static ui_pugi::xml_attribute AsAttr(ui_pugi::xml_attribute_struct* attr_struct)
{
	return ui_pugi::xml_attribute(attr_struct);
}

CDuiXmlAttribute::CDuiXmlAttribute() : _attr(0)
{
}

CDuiXmlAttribute::CDuiXmlAttribute(ui_pugi::xml_attribute_struct* attr_struct) : _attr(attr_struct)
{
}

static void unspecified_bool_xml_attribute(CDuiXmlAttribute***)
{
}

CDuiXmlAttribute::operator CDuiXmlAttribute::unspecified_bool_type() const
{
	return _attr ? unspecified_bool_xml_attribute : 0;
}

bool CDuiXmlAttribute::operator!() const
{
	return !_attr;
}

bool CDuiXmlAttribute::operator==(const CDuiXmlAttribute& r) const
{
	return reinterpret_cast<UINT_PTR>(_attr) == reinterpret_cast<UINT_PTR>(r._attr);
}

bool CDuiXmlAttribute::operator!=(const CDuiXmlAttribute& r) const
{
	return reinterpret_cast<UINT_PTR>(_attr) != reinterpret_cast<UINT_PTR>(r._attr);
}

bool CDuiXmlAttribute::operator<(const CDuiXmlAttribute& r) const
{
	return reinterpret_cast<UINT_PTR>(_attr) < reinterpret_cast<UINT_PTR>(r._attr);
}

bool CDuiXmlAttribute::operator>(const CDuiXmlAttribute& r) const
{
	return reinterpret_cast<UINT_PTR>(_attr) > reinterpret_cast<UINT_PTR>(r._attr);
}

bool CDuiXmlAttribute::operator<=(const CDuiXmlAttribute& r) const
{
	return reinterpret_cast<UINT_PTR>(_attr) <= reinterpret_cast<UINT_PTR>(r._attr);
}

bool CDuiXmlAttribute::operator>=(const CDuiXmlAttribute& r) const
{
	return reinterpret_cast<UINT_PTR>(_attr) >= reinterpret_cast<UINT_PTR>(r._attr);
}

bool CDuiXmlAttribute::empty() const
{
	return AsAttr(_attr).empty();
}

CDuiString CDuiXmlAttribute::name() const
{
	return CDuiString(CDuiStringUtf8(AsAttr(_attr).name()));
}

CDuiString CDuiXmlAttribute::value() const
{
	return CDuiString(CDuiStringUtf8(AsAttr(_attr).value()));
}

CDuiString CDuiXmlAttribute::as_string(LPCTSTR def) const
{
	CDuiStringUtf8 u = CDuiString(def).convert_to_utf8();
	return CDuiString(CDuiStringUtf8(AsAttr(_attr).as_string(u)));
}

#ifdef _UNICODE
CDuiString CDuiXmlAttribute::as_string(LPCSTR def) const
{
	CDuiStringUtf8 u = CDuiString(def).convert_to_utf8();
	return CDuiString(CDuiStringUtf8(AsAttr(_attr).as_string(u)));
}
#endif

int CDuiXmlAttribute::as_int(int def) const
{
	return AsAttr(_attr).as_int(def);
}

unsigned int CDuiXmlAttribute::as_uint(unsigned int def) const
{
	return AsAttr(_attr).as_uint(def);
}

double CDuiXmlAttribute::as_double(double def) const
{
	return AsAttr(_attr).as_double(def);
}

float CDuiXmlAttribute::as_float(float def) const
{
	return AsAttr(_attr).as_float(def);
}

bool CDuiXmlAttribute::as_bool(bool def) const
{
	return AsAttr(_attr).as_bool(def);
}

CDuiPoint CDuiXmlAttribute::as_point(int def_x, int def_y) const
{
	CDuiPoint pt;
	if(!pt.FromString(as_string()))
	{
		pt.SetPoint(def_x, def_y);
	}
	return pt;
}

CDuiSize CDuiXmlAttribute::as_size(int def_cx, int def_cy) const
{
	CDuiSize sz;
	if(!sz.FromString(as_string()))
	{
		sz.SetSize(def_cx, def_cy);
	}
	return sz;
}

CDuiRect CDuiXmlAttribute::as_rect(int def_left, int def_top, int def_right, int def_bottom) const
{
	CDuiRect rc;
	if(!rc.FromString(as_string()))
	{
		rc.SetRect(def_left, def_top, def_right, def_bottom);
	}
	return rc;
}

CDuiColor CDuiXmlAttribute::as_uicolor(CDuiColor def_color) const
{
	CDuiColor clr;
	if (!clr.FromString(as_string()))
		clr = def_color;
	return clr;
}

bool CDuiXmlAttribute::set_name(LPCSTR rhs)
{
	return AsAttr(_attr).set_name(CDuiString(rhs).convert_to_utf8());
}

bool CDuiXmlAttribute::set_name(LPCWSTR rhs)
{
	CDuiStringUtf8 u(rhs);
	return AsAttr(_attr).set_name(u);
}

bool CDuiXmlAttribute::set_value(LPCTSTR rhs)
{
	CDuiStringUtf8 u = CDuiString(rhs).convert_to_utf8();
	return AsAttr(_attr).set_value(u);
}

#ifdef _UNICODE
bool CDuiXmlAttribute::set_value(LPCSTR rhs)
{
	CDuiStringUtf8 u = CDuiString(rhs).convert_to_utf8();
	return AsAttr(_attr).set_value(u);
}
#endif

bool CDuiXmlAttribute::set_value(int rhs)
{
	return AsAttr(_attr).set_value(rhs);
}

bool CDuiXmlAttribute::set_value(unsigned int rhs)
{
	return AsAttr(_attr).set_value(rhs);
}

bool CDuiXmlAttribute::set_value(long rhs)
{
	return AsAttr(_attr).set_value(rhs);
}

bool CDuiXmlAttribute::set_value(unsigned long rhs)
{
	return AsAttr(_attr).set_value(rhs);
}

bool CDuiXmlAttribute::set_value(double rhs)
{
	return AsAttr(_attr).set_value(rhs);
}

bool CDuiXmlAttribute::set_value(double rhs, int precision)
{
	return AsAttr(_attr).set_value(rhs, precision);
}

bool CDuiXmlAttribute::set_value(float rhs)
{
	return AsAttr(_attr).set_value(rhs);
}

bool CDuiXmlAttribute::set_value(float rhs, int precision)
{
	return AsAttr(_attr).set_value(rhs, precision);
}

bool CDuiXmlAttribute::set_value(bool rhs)
{
	return AsAttr(_attr).set_value(rhs);
}

bool CDuiXmlAttribute::set_value(CDuiPoint rhs)
{
	CDuiPoint pt(rhs);
	return set_value(pt.ToString());
}

bool CDuiXmlAttribute::set_value(CDuiSize rhs)
{
	CDuiSize sz(rhs);
	return set_value(sz.ToString());
}

bool CDuiXmlAttribute::set_value(CDuiRect rhs)
{
	CDuiRect rc(rhs);
	return set_value(rc.ToString());
}

bool CDuiXmlAttribute::set_uicolor(CDuiColor rhs)
{
	CDuiString s;
	s.Format(_T("0x%08X"), rhs);
	return set_value(s);
}

bool CDuiXmlAttribute::set_tag(UINT_PTR uptr)
{
	return AsAttr(_attr).set_tag((uintptr_t)uptr);
}

UINT_PTR CDuiXmlAttribute::get_tag()
{
	return (UINT_PTR)AsAttr(_attr).get_tag();
}

bool CDuiXmlAttribute::set_pos(const CDuiXmlAttribute& attr)
{
	return AsAttr(_attr).set_pos(AsAttr(attr.internal_object()));
}

bool CDuiXmlAttribute::set_name_start_pos(int pos)
{
	return AsAttr(_attr).set_name_start_pos(pos);
}

int CDuiXmlAttribute::get_name_start_pos()
{
	return AsAttr(_attr).get_name_start_pos();
}

bool CDuiXmlAttribute::set_name_end_pos(int pos)
{
	return AsAttr(_attr).set_name_end_pos(pos);
}

int CDuiXmlAttribute::get_name_end_pos()
{
	return AsAttr(_attr).get_name_end_pos();
}

bool CDuiXmlAttribute::set_value_start_pos(int pos)
{
	return AsAttr(_attr).set_value_start_pos(pos);
}

int CDuiXmlAttribute::get_value_start_pos()
{
	return AsAttr(_attr).get_value_start_pos();
}

bool CDuiXmlAttribute::set_value_end_pos(int pos)
{
	return AsAttr(_attr).set_value_end_pos(pos);
}

int CDuiXmlAttribute::get_value_end_pos()
{
	return AsAttr(_attr).get_value_end_pos();
}

CDuiXmlAttribute CDuiXmlAttribute::next_attribute() const
{
	return CDuiXmlAttribute(AsAttr(_attr).next_attribute().internal_object());
}

CDuiXmlAttribute CDuiXmlAttribute::previous_attribute() const
{
	return CDuiXmlAttribute(AsAttr(_attr).previous_attribute().internal_object());
}

ui_pugi::xml_attribute_struct* CDuiXmlAttribute::internal_object() const
{
	return _attr;
}

} // namespace DuiLib