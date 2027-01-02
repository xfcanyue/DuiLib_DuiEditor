#ifndef __UIXMLATTRIBUTE_H__
#define __UIXMLATTRIBUTE_H__

#pragma once

namespace ui_pugi {
	struct xml_attribute_struct;
}

namespace DuiLib {

class UILIB_API CDuiXmlAttribute
{
	
public:
	CDuiXmlAttribute();
	explicit CDuiXmlAttribute(ui_pugi::xml_attribute_struct* attr_struct);

	typedef void (*unspecified_bool_type)(CDuiXmlAttribute***);
	// Safe bool conversion operator
	operator unspecified_bool_type() const;

	bool operator!() const;

	bool operator==(const CDuiXmlAttribute& r) const;
	bool operator!=(const CDuiXmlAttribute& r) const;
	bool operator<(const CDuiXmlAttribute& r) const;
	bool operator>(const CDuiXmlAttribute& r) const;
	bool operator<=(const CDuiXmlAttribute& r) const;
	bool operator>=(const CDuiXmlAttribute& r) const;

	bool empty() const;

	CDuiString name() const;
	CDuiString value() const;

	CDuiString	as_string(LPCTSTR def = _T("")) const;
#ifdef _UNICODE
	CDuiString	as_string(LPCSTR def) const;
#endif
	int			as_int(int def = 0) const;
	unsigned int as_uint(unsigned int def = 0) const;
	double		as_double(double def = 0) const;
	float		as_float(float def = 0) const;
	bool		as_bool(bool def = false) const;

	CDuiPoint		as_point(int def_x=0, int def_y=0) const;
	CDuiSize		as_size(int defc_x=0, int def_cy=0) const;
	CDuiRect		as_rect(int def_left=0, int def_top=0, int def_right=0, int def_bottom=0) const;
	CDuiColor		as_uicolor(CDuiColor def_color = 0) const;

	bool set_name(LPCSTR rhs);
	bool set_name(LPCWSTR rhs);

	bool set_value(LPCTSTR rhs);
#ifdef _UNICODE
	bool set_value(LPCSTR rhs);
#endif
	bool set_value(int rhs);
	bool set_value(unsigned int rhs);
	bool set_value(long rhs);
	bool set_value(unsigned long rhs);
	bool set_value(double rhs);
	bool set_value(double rhs, int precision);
	bool set_value(float rhs);
	bool set_value(float rhs, int precision);
	bool set_value(bool rhs);

	// Editor metadata (DuiEditor extension)
	bool set_tag(UINT_PTR uptr);
	UINT_PTR get_tag();
	bool set_pos(const CDuiXmlAttribute& attr);
	bool set_name_start_pos(int pos);
	int get_name_start_pos();
	bool set_name_end_pos(int pos);
	int get_name_end_pos();
	bool set_value_start_pos(int pos);
	int get_value_start_pos();
	bool set_value_end_pos(int pos);
	int get_value_end_pos();
	bool set_value(CDuiPoint rhs);
	bool set_value(CDuiSize rhs);
	bool set_value(CDuiRect rhs);
	bool set_uicolor(CDuiColor rhs);

	// Get next/previous attribute in the attribute list of the parent node
	CDuiXmlAttribute next_attribute() const;
	CDuiXmlAttribute previous_attribute() const;

	// Get internal pointer
	ui_pugi::xml_attribute_struct* internal_object() const;
protected:
	ui_pugi::xml_attribute_struct* _attr;
};

typedef CDuiXmlAttribute CXmlAttributeUI;

} // namespace DuiLib

#endif // __UIXMLATTRIBUTE_H__

