#include "StdAfx.h"
#include "IRender.h"
#include "UIRender_gdi.h"
#include "UIRender_gdiplus.h"

namespace DuiLib {

CStdStringPtrMap UIFont::m_sCashFont;

//////////////////////////////////////////////////////////////////////////
//
//
UIFont::UIFont()
{
	m_bBindCash = uiFalse;
}

void UIFont::OnFinalRelease()
{
	if (m_bBindCash)
	{
		if (!RemoveCachedFont(GetKey()))
		{
			RemoveCachedFont(this);
			m_bBindCash = uiFalse;
		}
	}
	delete this;
}

CDuiString UIFont::GetKey()
{
	return BuildKey(m_info);
}

CDuiString UIFont::BuildKey(const TFontInfo &info)
{
	CDuiString sKey;
	sKey.Format(_T("%s|%d|%d|%d|%d"),
		info.sFontName.GetData(), 
		info.iSize,
		info.bBold ? 1 : 0, 
		info.bUnderline ? 1 : 0, 
		info.bItalic ? 1 : 0);
	return sKey;
}

CStdRefPtr<UIFont> UIFont::GetCachedFont(LPCTSTR id)
{
	UIFont *pFont = static_cast<UIFont*>(m_sCashFont.Find(id));
	return pFont;
}

uiBool UIFont::AddCachedFont(LPCTSTR key, UIFont *pFont)
{
	if (key == NULL || *key == _T('\0') || pFont == NULL)
		return uiFalse;
	if (m_sCashFont.Find(key, false) != NULL)
		return uiFalse;
	if (!m_sCashFont.Insert(key, pFont))
		return uiFalse;

	pFont->m_bBindCash = uiTrue;
	return uiTrue;
}

uiBool UIFont::RemoveCachedFont(const UIFont *pFont)
{
	if (pFont == NULL)
		return uiFalse;

	for (int i = 0; i < m_sCashFont.GetSize(); ++i)
	{
		CDuiString key = m_sCashFont.GetAt(i);
		if (key.IsEmpty())
			continue;

		UIFont* pCachedFont = static_cast<UIFont*>(m_sCashFont.Find(key, false));
		if (pCachedFont == pFont)
			return m_sCashFont.Remove(key) ? uiTrue : uiFalse;
	}
	return uiFalse;
}

uiBool UIFont::RemoveCachedFont(LPCTSTR id)
{
	if (id == NULL || *id == _T('\0'))
		return uiFalse;
	return m_sCashFont.Remove(id) ? uiTrue : uiFalse;
}

//////////////////////////////////////////////////////////////////////////
//
//
UIFontAttr::UIFontAttr()
{
	Clear();
}

UIFontAttr::UIFontAttr(const UIFontAttr& src)
{
	Clear();
	CopyFrom(src);
}

UIFontAttr& UIFontAttr::operator=(const UIFontAttr& src)
{
	if (this != &src)
	{
		CopyFrom(src);
	}
	return *this;
}

UIFontAttr::~UIFontAttr()
{

}

void UIFontAttr::SetId(LPCTSTR id)
{
	if(m_info.id == id)
		return;

	m_info.id = id;
	m_bParsed = uiFalse;
	m_sKey.Empty();
	m_pFont = NULL;
}

CDuiString UIFontAttr::GetId() const
{
	return m_info.id;
}

void UIFontAttr::SetFontInfo(const TFontInfo &info)
{
	if (m_info.sFontName == info.sFontName &&
		m_info.iSize == info.iSize &&
		m_info.bBold == info.bBold &&
		m_info.bUnderline == info.bUnderline &&
		m_info.bItalic == info.bItalic)
	{
		m_info.id = info.id;
		return;
	}

	m_info = info;
	m_pFont = NULL;
	m_sKey.Empty();
	m_bParsed = uiTrue;   // 显式设置字体信息，无需再按 id 解析
}

// 与UIImage的区别
// 对于图像来说, dpi变化图像可能需要完全失效.
// 但是dpi变化,字体变化的只是尺寸, 可能还有存在意义.
RefUIFont UIFontAttr::GetFont(CPaintManagerUI* pManager)
{
	if (!pManager) return m_pFont;

	if(!m_bParsed)
	{
		if(!Parse(pManager)) 
			return CPaintManagerUI::GetDefaultFont(pManager);
	}

	//根据dpi计算实际iSize
	TFontInfo info = m_info;
	if(pManager)
	{
		info.iSize = pManager->GetDPIObj()->LogicalToPixel(info.iSize);
	}

	CDuiString sKey = UIFont::BuildKey(info);
	if(m_pFont && m_sKey == sKey)
		return m_pFont;

	m_pFont = UIFont::GetCachedFont(sKey);
	if(m_pFont)
	{
		m_sKey = sKey;
		return m_pFont;
	}

	// 释放旧的UIFont，不需要主动释放. 
	m_pFont = MakeRefPtr<UIFont>(UIGlobal::CreateFont());
	if (!m_pFont || !m_pFont->CreateFont(info)) {
		m_pFont = NULL;
		return RefUIFont();
	}

	UIFont::AddCachedFont(sKey, m_pFont);
	m_sKey = sKey;
	return m_pFont;
}

void UIFontAttr::Clear()
{
	m_info = TFontInfo();
	m_pFont = NULL;
	m_bParsed = uiFalse;
	m_sKey.Empty();
}

void UIFontAttr::CopyFrom(const UIFontAttr& src)
{
	m_info = src.m_info;
	m_pFont = src.m_pFont;
	m_bParsed = src.m_bParsed;
	m_sKey = src.m_sKey;
}

uiBool UIFontAttr::Parse(CPaintManagerUI *pManager)
{
	if(m_bParsed)
		return uiTrue;

	const TFontInfo *pInfo = pManager != NULL ? pManager->GetFontInfo(m_info.id) : NULL;
	if(!pInfo)
	{
		return uiFalse;
	}

	CDuiString sId = m_info.id;   // 保存配置的原始 ID
	m_info = *pInfo;              // 复制字体参数
	m_info.id = sId;              // 恢复原始 ID
	m_bParsed = uiTrue;
	return uiTrue;
}
//////////////////////////////////////////////////////////////////////////
//
//
UIPen::UIPen()
{
	m_nStyle = 0;
	m_nWidth = 0;
}

bool UIPen::operator == (UIPen &obj) const
{
	return obj.m_nStyle == m_nStyle && 
		obj.m_nWidth == m_nWidth && 
		obj.m_dwColor == m_dwColor;
}

//////////////////////////////////////////////////////////////////////////
//
//
} // namespace DuiLib

// Keep standard headers and the single-header implementations at global scope.
#ifdef WIN32
#	ifndef strtoll
#		define strtoll _strtoi64
#	endif
#	if _MSC_VER <= 1600
double roundf(double r){ return (r > 0.0) ? floor(r + 0.5) : ceil(r - 0.5);}
#	endif
#endif
#define STB_IMAGE_IMPLEMENTATION
#include "../Utils/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../Utils/stb_image_write.h"
#define NANOSVG_IMPLEMENTATION
#include "../Utils/nanosvg.h"
#define NANOSVGRAST_IMPLEMENTATION
#include "../Utils/nanosvgrast.h"
#include <string>
#include <vector>
#include <math.h>

namespace DuiLib {
// Append one gradient stop using plain ASCII/hex formatting (no CRT format dependency).
static void svg_append_gradient_stop(std::string& out, CDuiColor color, int stopIndex, int stopCount)
{
	static const char* kHex = "0123456789ABCDEF";
	static const char* kOffset3[3] = { "0", "0.5", "1" };
	static const char* kOffset2[2] = { "0", "1" };
	const DWORD argb = color.ToARGB();
	const DWORD rgb = argb & 0x00FFFFFF;
	const DWORD alpha = (argb >> 24) & 0xFF;

	out += "<stop offset=\"";
	out += (stopCount == 3) ? kOffset3[stopIndex] : kOffset2[stopIndex];
	out += "\" stop-color=\"#";
	for (int shift = 20; shift >= 0; shift -= 4)
		out += kHex[(rgb >> shift) & 0xF];
	out += "\"";
	if (alpha < 255)
	{
		const int v = (int)(alpha * 100 / 255);
		out += " stop-opacity=\"0.";
		if (v < 10) out += '0';
		out += (char)('0' + (v / 10));
		out += (char)('0' + (v % 10));
		out += "\"";
	}
	out += "/>";
}

// Build one <linearGradient> element from 2 or 3 stop colors.
static void svg_build_linear_gradient(std::string& defs, const char* pszId, CDuiColor c1, CDuiColor c2, CDuiColor c3, const CDuiString& sDir)
{
	const char* x2 = "0%";
	const char* y2 = "100%"; // ver by default
	if (sDir.CompareNoCase(_T("hor")) == 0) { x2 = "100%"; y2 = "0%"; }
	else if (sDir.CompareNoCase(_T("diag")) == 0) { x2 = "100%"; y2 = "100%"; }

	const bool threeStops = !c3.IsTransparent();
	const int stopCount = threeStops ? 3 : 2;

	defs += "<linearGradient id=\"";
	defs += pszId;
	defs += "\" x1=\"0%\" y1=\"0%\" x2=\"";
	defs += x2;
	defs += "\" y2=\"";
	defs += y2;
	defs += "\">";
	svg_append_gradient_stop(defs, c1, 0, stopCount);
	svg_append_gradient_stop(defs, c2, 1, stopCount);
	if (threeStops) svg_append_gradient_stop(defs, c3, 2, stopCount);
	defs += "</linearGradient>";
}

// Redirect every solid paint of the given attribute (fill/stroke) to a gradient reference.
// Values "none" and existing url() references are left untouched.
static void svg_redirect_paint(std::string& xml, const char* pszAttr, const std::string& ref)
{
	const std::string tag = std::string(pszAttr) + "=\"";
	size_t pos = 0;
	while ((pos = xml.find(tag, pos)) != std::string::npos)
	{
		const size_t valBegin = pos + tag.length();
		const size_t valEnd = xml.find('"', valBegin);
		if (valEnd == std::string::npos) break;
		const std::string val = xml.substr(valBegin, valEnd - valBegin);
		if (val != "none" && val.compare(0, 4, "url(") != 0)
		{
			xml.replace(valBegin, valEnd - valBegin, ref);
			pos = valBegin + ref.length();
		}
		else
		{
			pos = valEnd + 1;
		}
	}
}

// Inject fill/stroke gradients into the SVG source, letting nanosvg parse them itself.
static bool svg_inject_gradient(std::string& xml, const TSvgImage* svgImg)
{
	const bool fillGrad = !svgImg->fillcolor2.IsTransparent();
	const bool strokeGrad = !svgImg->strokecolor2.IsTransparent();
	if (!fillGrad && !strokeGrad) return false;

	std::string defs = "<defs>";
	if (fillGrad)
		svg_build_linear_gradient(defs, "duiFillGrad", svgImg->fillcolor, svgImg->fillcolor2, svgImg->fillcolor3, svgImg->fillgradient);
	if (strokeGrad)
		svg_build_linear_gradient(defs, "duiStrokeGrad", svgImg->strokecolor, svgImg->strokecolor2, svgImg->strokecolor3, svgImg->strokegradient);
	defs += "</defs>";

	if (fillGrad) svg_redirect_paint(xml, "fill", "url(#duiFillGrad)");
	if (strokeGrad) svg_redirect_paint(xml, "stroke", "url(#duiStrokeGrad)");

	const size_t svgPos = xml.find("<svg");
	if (svgPos == std::string::npos) return false;
	const size_t tagEnd = xml.find('>', svgPos);
	if (tagEnd == std::string::npos) return false;
	xml.insert(tagEnd + 1, defs);
	return true;
}

static void svg_append_int(std::string& out, int v)
{
	char buf[32];
	int n = 0;
	unsigned int u = (v < 0) ? (unsigned int)(-v) : (unsigned int)v;
	if (v < 0) out += '-';
	do { buf[n++] = (char)('0' + (u % 10)); u /= 10; } while (u > 0);
	while (n > 0) out += buf[--n];
}

static void svg_append_fixed3(std::string& out, float v)
{
	if (v < 0.0f)
	{
		out += '-';
		v = -v;
	}
	const int scaled = (int)(v * 1000.0f + 0.5f);
	svg_append_int(out, scaled / 1000);
	out += '.';
	int frac = scaled % 1000;
	out += (char)('0' + frac / 100);
	frac %= 100;
	out += (char)('0' + frac / 10);
	frac %= 10;
	out += (char)('0' + frac);
}

static bool svg_read_float(const char*& p, const char* end, float& value)
{
	while (p < end && (*p == ' ' || *p == ',' || *p == '\t' || *p == '\r' || *p == '\n')) ++p;
	if (p >= end) return false;

	bool neg = false;
	if (*p == '-' || *p == '+')
	{
		neg = (*p == '-');
		++p;
	}

	double v = 0.0;
	bool any = false;
	while (p < end && *p >= '0' && *p <= '9')
	{
		v = v * 10.0 + (*p - '0');
		any = true;
		++p;
	}
	if (p < end && *p == '.')
	{
		++p;
		double scale = 0.1;
		while (p < end && *p >= '0' && *p <= '9')
		{
			v += (*p - '0') * scale;
			scale *= 0.1;
			any = true;
			++p;
		}
	}
	if (!any) return false;

	value = (float)(neg ? -v : v);
	return true;
}

static bool svg_get_viewbox_size(const std::string& xml, float& vbW, float& vbH)
{
	const size_t svgPos = xml.find("<svg");
	if (svgPos == std::string::npos) return false;
	const size_t tagEnd = xml.find('>', svgPos);
	if (tagEnd == std::string::npos) return false;

	const size_t vbPos = xml.find("viewBox", svgPos);
	if (vbPos == std::string::npos || vbPos > tagEnd) return false;

	const size_t eq = xml.find('=', vbPos);
	if (eq == std::string::npos || eq > tagEnd) return false;
	const size_t q1 = xml.find_first_of("\"'", eq);
	if (q1 == std::string::npos || q1 > tagEnd) return false;
	const char quote = xml[q1];
	const size_t q2 = xml.find(quote, q1 + 1);
	if (q2 == std::string::npos || q2 > tagEnd) return false;

	const char* p = xml.c_str() + q1 + 1;
	const char* end = xml.c_str() + q2;
	float v[4];
	for (int i = 0; i < 4; ++i)
	{
		if (!svg_read_float(p, end, v[i])) return false;
	}
	if (v[2] <= 0.0f || v[3] <= 0.0f) return false;
	vbW = v[2];
	vbH = v[3];
	return true;
}

static bool svg_is_space(char c)
{
	return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

static bool svg_tag_get_attr(const std::string& tag, const char* name, std::string& value)
{
	const size_t nameLen = strlen(name);
	size_t pos = 0;
	while ((pos = tag.find(name, pos)) != std::string::npos)
	{
		const bool leftOk = (pos == 0 || svg_is_space(tag[pos - 1]));
		size_t after = pos + nameLen;
		while (after < tag.size() && svg_is_space(tag[after])) ++after;
		if (leftOk && after < tag.size() && tag[after] == '=')
		{
			size_t p = after + 1;
			while (p < tag.size() && svg_is_space(tag[p])) ++p;
			if (p >= tag.size()) return false;
			const char quote = tag[p];
			if (quote != '"' && quote != '\'') return false;
			const size_t end = tag.find(quote, p + 1);
			if (end == std::string::npos) return false;
			value.assign(tag, p + 1, end - p - 1);
			return true;
		}
		pos += nameLen;
	}
	return false;
}

static bool svg_tag_get_float(const std::string& tag, const char* name, float& value)
{
	std::string s;
	if (!svg_tag_get_attr(tag, name, s)) return false;
	const char* p = s.c_str();
	return svg_read_float(p, p + s.size(), value);
}

static bool svg_is_optional_stroke(const std::string& tag)
{
	std::string fill;
	std::string stroke;
	if (!svg_tag_get_attr(tag, "fill", fill) || fill != "none") return false;
	if (!svg_tag_get_attr(tag, "stroke", stroke) || stroke == "none") return false;
	float opacity = 1.0f;
	if (!svg_tag_get_float(tag, "stroke-opacity", opacity)) return false;
	return opacity <= 0.0001f;
}

static void svg_append_attr_fixed3(std::string& out, const char* name, float v)
{
	out += ' ';
	out += name;
	out += "=\"";
	svg_append_fixed3(out, v);
	out += '"';
}

// Geometry override for SVG primitives before parsing:
// - round: turn <rect> corners into real rounded geometry so fill/stroke stay aligned
// - optional transparent strokes: center the stroke on the target edge so non-uniform
//   stretching produces the same border thickness on every side.
static bool svg_update_shape_geometry(std::string& xml, int round, int outW, int outH,
	bool bStretchTarget, float dpiScale, bool& bRoundInjected)
{
	bRoundInjected = false;
	if (outW <= 0 || outH <= 0) return false;
	if (!bStretchTarget && round <= 0) return false;

	float vbW = 0.0f, vbH = 0.0f;
	if (!svg_get_viewbox_size(xml, vbW, vbH)) return false;

	const float sx = (float)outW / vbW;
	const float sy = (float)outH / vbH;
	const float avgScale = (sx + sy) * 0.5f;
	if (avgScale <= 0.0f) return false;

	bool bModified = false;

	size_t pos = 0;
	while ((pos = xml.find("<rect", pos)) != std::string::npos)
	{
		const size_t nameEnd = pos + 5;
		if (nameEnd < xml.size())
		{
			const char c = xml[nameEnd];
			if (!(svg_is_space(c) || c == '/' || c == '>'))
			{
				pos = nameEnd;
				continue;
			}
		}
		const size_t tagEnd = xml.find('>', nameEnd);
		if (tagEnd == std::string::npos) break;

		const std::string tag = xml.substr(pos, tagEnd - pos + 1);
		std::string attrs;
		if (bStretchTarget && svg_is_optional_stroke(tag))
		{
			float strokeUser = 1.0f;
			if (!svg_tag_get_float(tag, "stroke-width", strokeUser) || strokeUser <= 0.0f)
				strokeUser = 1.0f;
			const float strokePx = strokeUser * dpiScale;
			svg_append_attr_fixed3(attrs, "x", strokePx * vbW / (2.0f * outW));
			svg_append_attr_fixed3(attrs, "y", strokePx * vbH / (2.0f * outH));
			svg_append_attr_fixed3(attrs, "width", vbW - strokePx * vbW / outW);
			svg_append_attr_fixed3(attrs, "height", vbH - strokePx * vbH / outH);
			svg_append_attr_fixed3(attrs, "stroke-width", strokePx / avgScale);
			if (round > 0)
			{
				float r = (float)round - strokePx * 0.5f;
				if (r < 0.0f) r = 0.0f;
				svg_append_attr_fixed3(attrs, "rx", r * vbW / outW);
				svg_append_attr_fixed3(attrs, "ry", r * vbH / outH);
				bRoundInjected = true;
			}
		}
		else if (round > 0)
		{
			svg_append_attr_fixed3(attrs, "rx", (float)round * vbW / outW);
			svg_append_attr_fixed3(attrs, "ry", (float)round * vbH / outH);
			bRoundInjected = true;
		}

		if (!attrs.empty())
		{
			size_t insertPos = tagEnd;
			if (tagEnd > nameEnd && xml[tagEnd - 1] == '/') insertPos = tagEnd - 1;
			xml.insert(insertPos, attrs);
			pos = insertPos + attrs.size();
			bModified = true;
		}
		else
		{
			pos = nameEnd;
		}
	}

	pos = 0;
	while ((pos = xml.find("<circle", pos)) != std::string::npos)
	{
		const size_t nameEnd = pos + 7;
		if (nameEnd < xml.size())
		{
			const char c = xml[nameEnd];
			if (!(svg_is_space(c) || c == '/' || c == '>'))
			{
				pos = nameEnd;
				continue;
			}
		}
		size_t tagEnd = xml.find('>', nameEnd);
		if (tagEnd == std::string::npos) break;

		const std::string tag = xml.substr(pos, tagEnd - pos + 1);
		if (!bStretchTarget || !svg_is_optional_stroke(tag))
		{
			pos = nameEnd;
			continue;
		}

		float radius = 0.0f;
		if (!svg_tag_get_float(tag, "r", radius) || radius <= 0.0f)
		{
			pos = nameEnd;
			continue;
		}
		float strokeUser = 1.0f;
		if (!svg_tag_get_float(tag, "stroke-width", strokeUser) || strokeUser <= 0.0f)
			strokeUser = 1.0f;
		const float strokePx = strokeUser * dpiScale;
		const float outerRadius = radius + strokeUser * 0.5f;
		float rx = outerRadius - strokePx * vbW / (2.0f * outW);
		float ry = outerRadius - strokePx * vbH / (2.0f * outH);
		if (rx < 0.0f) rx = 0.0f;
		if (ry < 0.0f) ry = 0.0f;

		std::string attrs;
		svg_append_attr_fixed3(attrs, "rx", rx);
		svg_append_attr_fixed3(attrs, "ry", ry);
		svg_append_attr_fixed3(attrs, "stroke-width", strokePx / avgScale);

		// nanosvg supports <ellipse>; keep cx/cy and override radius per axis.
		xml.replace(pos, 7, "<ellipse");
		tagEnd = xml.find('>', pos + 8);
		if (tagEnd == std::string::npos) break;
		size_t insertPos = tagEnd;
		if (tagEnd > nameEnd && xml[tagEnd - 1] == '/') insertPos = tagEnd - 1;
		xml.insert(insertPos, attrs);
		pos = insertPos + attrs.size();
		bModified = true;
	}

	return bModified;
}

// 改写根 <svg> 的目标像素宽高并强制非等比缩放（preserveAspectRatio="none"），
// 让 nanosvg 解析时直接把路径变换到目标像素坐标系，再由 nsvgRasterize(scale=1) 输出。
// 需要根节点带 viewBox 才能按目标尺寸缩放。
static bool svg_inject_target_size(std::string& xml, int width, int height)
{
	if (width <= 0 || height <= 0) return false;

	const size_t svgPos = xml.find("<svg");
	if (svgPos == std::string::npos) return false;
	const size_t tagEnd = xml.find('>', svgPos);
	if (tagEnd == std::string::npos) return false;
	if (xml.find("viewBox", svgPos) >= tagEnd) return false;

	std::string attrs = " width=\"";
	svg_append_int(attrs, width);
	attrs += "\" height=\"";
	svg_append_int(attrs, height);
	attrs += "\" preserveAspectRatio=\"none\"";
	// 放在根标签末尾，后出现的同名属性会覆盖 SVG 里原有的 width/height/preserveAspectRatio
	size_t insertPos = tagEnd;
	if (tagEnd > svgPos && xml[tagEnd - 1] == '/') insertPos = tagEnd - 1;
	xml.insert(insertPos, attrs);
	return true;
}

// Anti-aliased rounded-corner mask: scale alpha only in the four corner arcs of
// a rasterized RGBA image (nanosvg outputs straight alpha, not premultiplied).
// Uses a 0.5px soft edge.
static void svg_apply_round_corners(LPBYTE pImage, int w, int h, int r)
{
	if (pImage == NULL || r <= 0 || w <= 0 || h <= 0) return;
	if (r * 2 > w) r = w / 2;
	if (r * 2 > h) r = h / 2;
	if (r <= 0) return;

	const float rf = (float)r;
	for (int y = 0; y < h; ++y)
	{
		const bool top = (y < r);
		const bool bottom = (y >= h - r);
		if (!top && !bottom) continue;

		for (int x = 0; x < w; ++x)
		{
			float cx;
			if (x < r) cx = rf;
			else if (x >= w - r) cx = (float)(w - r);
			else continue;

			const float cy = top ? rf : (float)(h - r);
			const float ddx = (float)x + 0.5f - cx;
			const float ddy = (float)y + 0.5f - cy;
			const float dist = sqrtf(ddx * ddx + ddy * ddy);
			float cover = rf - dist + 0.5f;
			if (cover >= 1.0f) continue;
			if (cover < 0.0f) cover = 0.0f;

			LPBYTE px = pImage + ((size_t)y * w + x) * 4;
			// 只衰减 alpha，保留原本的 RGB；否则边缘颜色会向黑色偏移，形成明显色差/黑边
			px[3] = (BYTE)(px[3] * cover);
		}
	}
}

static LPBYTE svg_load_from_memory(const LPBYTE buffer, int &out_width, int &out_height, const TSvgImage *svgImg, CPaintManagerUI* pManager)
{
	// 解析 SVG（96 DPI 作为逻辑单位基准，与显示 DPI 无关，只影响 pt/mm 等物理单位换算）
	const int hopeW = svgImg ? svgImg->width : 0;
	const int hopeH = svgImg ? svgImg->height : 0;
	const bool bNeedGradient = svgImg && (!svgImg->fillcolor2.IsTransparent() || !svgImg->strokecolor2.IsTransparent());
	const bool bHasTarget = (hopeW > 0 && hopeH > 0);

	NSVGimage* svg = NULL;
	bool bTargetApplied = false;
	std::string xml;
	bool bUseXml = false;
	if (svgImg)
	{
		if (bNeedGradient || bHasTarget || svgImg->round > 0)
			xml.assign((const char*)(const void*)buffer);
		if (bNeedGradient && svg_inject_gradient(xml, svgImg))
			bUseXml = true;
		if (bHasTarget && svg_inject_target_size(xml, hopeW, hopeH))
		{
			bUseXml = true;
			bTargetApplied = true;
		}
		if (bUseXml)
		{
			std::vector<char> text(xml.begin(), xml.end());
			text.push_back('\0');
			svg = nsvgParse(&text[0], "px", 96.0f);
		}
	}
	if (svg == NULL)
	{
		bTargetApplied = false;
		bUseXml = false;
		if (svgImg && svgImg->round > 0)
			xml.assign((const char*)(const void*)buffer);
		svg = nsvgParse((LPSTR)(LPVOID)buffer, "px", 96.0f);
	}
	if (svg == NULL) return NULL;

	// SVG 声明的尺寸（逻辑单位）
	const int srcW = (int)svg->width;
	const int srcH = (int)svg->height;
	if (srcW <= 0 || srcH <= 0) {
		nsvgDelete(svg);
		return NULL;
	}

	// 如果设置了期望尺寸，直接按目标像素尺寸栅格化
	if (bHasTarget)
	{
		out_width = hopeW;
		out_height = hopeH;
	}
	else if (pManager) // 直接按DPI缩放
	{
		out_width = pManager->GetDPIObj()->LogicalToPixel(srcW);
		out_height = pManager->GetDPIObj()->LogicalToPixel(srcH);
	}
	else
	{
		out_width = srcW;
		out_height = srcH;
	}

	if (out_width <= 0) out_width = 1;
	if (out_height <= 0) out_height = 1;

	// Update rect/circle geometry before rasterizing:
	// - rounded rect fill and stroke share the same corner outline
	// - optional strokes stay centered on the stretched target bounds
	// Keep the alpha mask only as a fallback for SVGs without rect geometry.
	bool bRoundApplied = false;
	if (svgImg && (svgImg->round > 0 || bTargetApplied))
	{
		float dpiScale = 1.0f;
		if (pManager) dpiScale = (float)pManager->GetDPIObj()->GetScale() / 100.0f;
		bool bRoundInjected = false;
		if (svg_update_shape_geometry(xml, svgImg->round, out_width, out_height,
			bTargetApplied, dpiScale, bRoundInjected))
		{
			std::vector<char> text(xml.begin(), xml.end());
			text.push_back('\0');
			NSVGimage* adjustedSvg = nsvgParse(&text[0], "px", 96.0f);
			if (adjustedSvg)
			{
				nsvgDelete(svg);
				svg = adjustedSvg;
				if (bRoundInjected) bRoundApplied = true;
			}
		}
	}

	// Apply theme fill/stroke colors to the final parsed shapes.
	if (svgImg)
	{
		if (!svgImg->fillcolor.IsTransparent())
		{
			const DWORD fillABGR = svgImg->fillcolor.ToABGR();
			for (NSVGshape* shape = svg->shapes; shape; shape = shape->next)
			{
				if (shape->fill.type == NSVG_PAINT_COLOR && shape->fill.color != 0)
					shape->fill.color = fillABGR;
			}
		}
		if (!svgImg->strokecolor.IsTransparent())
		{
			const DWORD strokeABGR = svgImg->strokecolor.ToABGR();
			for (NSVGshape* shape = svg->shapes; shape; shape = shape->next)
			{
				if (shape->stroke.type == NSVG_PAINT_COLOR && shape->stroke.color != 0)
					shape->stroke.color = strokeABGR;
			}
		}
	}

	// 栅格化
	NSVGrasterizer* rast = nsvgCreateRasterizer();
	if (rast == NULL)
	{
		nsvgDelete(svg);
		return NULL;
	}

	LPBYTE pImage = (LPBYTE)malloc((out_width + 1) * (out_height + 1) * 4);
	if (!pImage)
	{
		nsvgDeleteRasterizer(rast);
		nsvgDelete(svg);
		return NULL;
	}

	// 目标尺寸已通过改写根节点宽高 + preserveAspectRatio="none" 烘进路径坐标，
	// 直接按 scale=1 输出；未改写时（无 viewBox 或未指定目标尺寸）沿用等比缩放。
	float rasterScale = 1.0f;
	if (!bTargetApplied)
	{
		const float fx = (float)out_width / srcW;
		const float fy = (float)out_height / srcH;
		rasterScale = (fx < fy ? fx : fy);
	}
	nsvgRasterize(rast, svg, 0, 0, rasterScale,
		pImage, out_width, out_height, out_width * 4);

	if (svgImg && svgImg->round > 0 && !bRoundApplied)
		svg_apply_round_corners(pImage, out_width, out_height, svgImg->round);

	nsvgDeleteRasterizer(rast);
	nsvgDelete(svg);
	return pImage;
}

void UIImage::OnFinalRelease()
{
	if (bBindCash)
	{
		if (!key.IsEmpty())
			CPaintManagerUI::RemoveImage(key);
		else
			CPaintManagerUI::RemoveImage(this);
	}
	delete this;
}

uiBool UIImage::LoadImage(const CUIFile& f, const TSvgImage *svgImg, CDuiColor mask, CPaintManagerUI* pManager)
{
	if (f.GetSize() <= 0)
		return false;
	return LoadImageFromMemory(f.GetData(), f.GetSize(), svgImg, mask, pManager);
}

void UIImage::AdjustHslImage(bool bHSL, short H, short S, short L)
{
	if( (bUseHSL == false && !CPaintManagerUI::IsForceHSL()) || bitmap == NULL || pBits == NULL || bitmap->GetHandle() == NULL) 
		return;

	if(pSrcBits == NULL)
	{
		pSrcBits = new BYTE[nWidth * nHeight * 4];
		memcpy(pSrcBits, pBits, nWidth * nHeight * 4);
	}

	if( bHSL == false || (H == 180 && S == 100 && L == 100)) {
		memcpy(pBits, pSrcBits, nWidth * nHeight * 4);
		return;
	}

	float fH, fS, fL;
	float S1 = S / 100.0f;
	float L1 = L / 100.0f;
	for( int i = 0; i < nWidth * nHeight; i++ ) {
		UIGlobal::RGBtoHSL(*(DWORD*)(pSrcBits + i*4), &fH, &fS, &fL);
		fH += (H - 180);
		fH = fH > 0 ? fH : fH + 360; 
		fS *= S1;
		fL *= L1;
		UIGlobal::HSLtoRGB((DWORD*)(pBits + i*4), fH, fS, fL);
	}
}

uiBool UIImage::LoadImageFromMemory(const LPBYTE pData, DWORD dwSize, const TSvgImage *svgImg, CDuiColor mask, CPaintManagerUI* pManager)
{
	DeleteObject();

	LPBYTE pImage = NULL;
	bool bBlendAlpha = false;
	int x,y,comp;
	pImage = stbi_load_from_memory(pData, dwSize, &x, &y, &comp, 4);	
	if( !pImage ) 
	{
		pImage = svg_load_from_memory(pData, x, y, svgImg, pManager);
		if(pImage)
		{
			bBlendAlpha = true;
		}
	}
	if(!pImage) return uiFalse;

	bitmap->CreateFromData(pImage, x, y, mask);

	pBits = bitmap->GetBits();
	pSrcBits = NULL;
	nWidth = x;
	nHeight = y;
	bAlpha = bitmap->IsAlpha() == uiTrue;
	if(bBlendAlpha) bAlpha = bBlendAlpha;
	delay = delay;

	stbi_image_free(pImage);
	return uiTrue;
}

bool UIImage::LoadGifImageFromMemory(const LPBYTE pData, DWORD dwSize, std::vector<CStdRefPtr<UIImage>>& arrImageInfo)
{
	LPBYTE pImage = NULL;
	int x,y,comp;
	int layers = 0;
	int *delays = 0;
	pImage = stbi_load_gif_from_memory(pData, dwSize, &delays, &x, &y, &layers, &comp, 4);
	if(!pImage) return false;

	for (int f=0; f<layers; f++)
	{
		LPBYTE pFrame = pImage + x * y * f * 4;
		RefUIImage data = MakeRefPtr<UIImage>(UIGlobal::CreateImage());
		data->bitmap->CreateFromData(pFrame, x, y, CDuiColor());
		data->pBits = data->bitmap->GetBits();
		data->pSrcBits = NULL;
		data->nWidth = x;
		data->nHeight = y;
		data->bAlpha = data->bitmap->IsAlpha() == uiTrue;
		data->delay = delays[f];
		arrImageInfo.push_back(data);
	}
	stbi_image_free(delays);
	stbi_image_free(pImage);
	return true;
}

//////////////////////////////////////////////////////////////////////////
//
//
UIImageAttr::UIImageAttr()
{
	Clear();
}

UIImageAttr::UIImageAttr(const UIImageAttr& src)
{
	Clear();
	CopyFrom(src);
}

UIImageAttr& UIImageAttr::operator=(const UIImageAttr& src)
{
	if (this != &src)
	{
		CopyFrom(src);
	}
	return *this;
}

UIImageAttr::~UIImageAttr()
{
}

void UIImageAttr::Clear()
{
	m_sAttrString.Empty();
	m_sAttrModify.Empty();

	m_sKey.Empty();
	m_sFileName.Empty();
	m_dwMask = 0;
	m_svg = TSvgImage();
	m_bHSL = false;

	m_rcDest = CDuiRect();
	m_rcSource = CDuiRect();
	m_rcCorner = CDuiRect();
	m_rcPadding = CDuiRect();
	m_uFade = 255;
	m_bHole = false;
	m_bTiledX = false;
	m_bTiledY = false;
	m_uAlign = DT_LEFT;

	m_pImage = NULL;
	m_dpi = 96;
}

void UIImageAttr::CopyFrom(const UIImageAttr& src)
{
	m_sAttrString			= src.m_sAttrString;
	m_sAttrModify		= src.m_sAttrModify;

	m_sKey			= src.m_sKey;
	m_sFileName		= src.m_sFileName;
	m_dwMask		= src.m_dwMask;
	m_svg			= src.m_svg;
	m_bHSL			= src.m_bHSL;

	m_rcDest		= src.m_rcDest;
	m_rcSource		= src.m_rcSource;
	m_rcCorner		= src.m_rcCorner;
	m_rcPadding		= src.m_rcPadding;
	m_uFade			= src.m_uFade;
	m_bHole			= src.m_bHole;
	m_bTiledX		= src.m_bTiledX;
	m_bTiledY		= src.m_bTiledY;
	m_uAlign		= src.m_uAlign;

	m_pImage		= src.m_pImage;
	m_dpi			= src.m_dpi;
}

CDuiString UIImageAttr::BuildKey(CPaintManagerUI* pManager, const CDuiRect *rcTarget)
{
	CDuiString sKey;
	const bool bUseTarget = IsSvgImg() && (m_svg.width == 0 || m_svg.height == 0);
	if (!m_sFileName.IsEmpty())
	{
		sKey.Format(_T("%s|%d|%d|%d|%08X|%08X|%08X|%s|%08X|%08X|%08X|%s|%08X|%d|%d|%d,%d"),
			m_sFileName.toString(),
			m_svg.width, m_svg.height, m_svg.round,
			m_svg.fillcolor.ToARGB(), m_svg.fillcolor2.ToARGB(), m_svg.fillcolor3.ToARGB(), m_svg.fillgradient.toString(),
			m_svg.strokecolor.ToARGB(), m_svg.strokecolor2.ToARGB(), m_svg.strokecolor3.ToARGB(), m_svg.strokegradient.toString(),
			m_dwMask.ToARGB(), m_bHSL ? 1 : 0,
			pManager->GetDPIObj()->GetDPI(),
			bUseTarget && rcTarget ? rcTarget->GetWidth() : 0,
			bUseTarget && rcTarget ? rcTarget->GetHeight() : 0);
	}
	else
	{
		sKey.Format(_T("mem=%p|%d"), (UIImage*)m_pImage, pManager->GetDPIObj()->GetDPI());
	}
	return sKey;
}

void UIImageAttr::SetAttrString(LPCTSTR sAttr, CPaintManagerUI *pManager)
{
	Clear();
	m_sAttrString = sAttr != NULL ? sAttr : _T("");
	Parse(m_sAttrString, pManager);
}

CDuiString UIImageAttr::GetAttrString() const
{ 
	return m_sAttrString; 
}

void UIImageAttr::EnsureParsed(CPaintManagerUI* pManager)
{
	if (pManager == NULL) return;

	const int nDpi = pManager->GetDPIObj()->GetDPI();
	if (m_dpi == nDpi) return;

	Parse(m_sAttrString.GetData(), pManager);
	Parse(m_sAttrModify.GetData(), pManager);
	m_dpi = nDpi;
}

void UIImageAttr::AppendModifyString(LPCTSTR sAttr, CPaintManagerUI *pManager)
{
	if (!m_sAttrModify.IsEmpty())
		m_sAttrModify.Append(_T(" "));
	m_sAttrModify += sAttr;
	Parse(m_sAttrModify, pManager);
}

CDuiString UIImageAttr::GetModifyString() const
{
	return m_sAttrModify;
}

UIImage* UIImageAttr::GetImage(CPaintManagerUI* pManager, const CDuiRect *rcTarget)
{
	if (!pManager) return m_pImage;
	
	CDuiString sKey;

	//未命中缓存（首载 / DPI 变化 / 换肤）：按当前 DPI 重解析，
	//避免沿用上一次 DPI 解析出的文件名（如上一轮的 xxx@120.png）
	EnsureParsed(pManager);

	if (m_pImage)
	{
		sKey = BuildKey(pManager, rcTarget);
		if (sKey == GetKey() && !m_pImage->IsDirty())
			return m_pImage;
	}

	sKey = BuildKey(pManager, rcTarget);
	m_pImage = pManager->GetImage(sKey);
	if (m_pImage)
	{
		m_sKey = sKey;
		return m_pImage;
	}

	// 自释放旧的UIImage，不需要主动释放
	m_pImage = MakeRefPtr<UIImage>(UIGlobal::CreateImage());
	if (!m_pImage)
	{
		m_pImage = NULL;
		return NULL;
	}

	TSvgImage svgTemp = m_svg;
	if(rcTarget && IsSvgImg() && (m_svg.width == 0 || m_svg.height == 0))
	{
		svgTemp.width = rcTarget->GetWidth();
		svgTemp.height = rcTarget->GetHeight();
	}

	// 内置主题资源：inner:: 前缀走内置 SVG 表，不读磁盘
	const TThemeFile* pSvg = NULL;
	if (m_sFileName.Find(_T("inner::")) == 0)
		pSvg = CThemeManager::Instance().FindThemeFile(m_sFileName.GetData());
	if (pSvg)
	{
		CDuiStringUtf8 utf8 = pSvg->sContent;
		if (!m_pImage->LoadImageFromMemory((LPBYTE)utf8.GetData(), (DWORD)utf8.GetLength(), &svgTemp, m_dwMask, pManager))
		{
			m_pImage = NULL;
			return NULL;
		}
	}
	else
	{
		CUIFile f;
		if (!f.LoadFile(m_sFileName))
		{
			m_pImage = NULL;
			return NULL;
		}

		if (!m_pImage->LoadImage(f, &svgTemp, m_dwMask, pManager))
		{
			m_pImage = NULL;
			return NULL;
		}
	}
	
	if (pManager->IsUseHSL() && (m_bHSL || pManager->IsForceHSL()))
	{
		short h, s, l;
		pManager->GetHSL(&h,&s,&l);
		m_pImage->AdjustHslImage(true, h, s, l);
	}

	m_sKey = sKey;

	if (pManager->AddImage(m_sKey, (UIImage*)m_pImage))
	{
		m_pImage->SetKey(m_sKey);
	}

	DUITRACE(_T("UIImageAttr Load Image %s"), m_sFileName.toString());
	return m_pImage;
}

void UIImageAttr::SetImage(RefUIImage pImage, CPaintManagerUI* pManager)
{
	m_pImage = pImage;

	m_sKey.Format(_T("mem=%p|%d"), (UIImage*)m_pImage, pManager->GetDPIObj()->GetDPI());
	if(pManager->AddImage(m_sKey, pImage))
	{
		m_pImage->SetKey(m_sKey);
	}
}

void UIImageAttr::Parse(LPCTSTR pStrImage, CPaintManagerUI* pManager)
{
	m_dpi = pManager ? pManager->GetDPIObj()->GetDPI() : 0;

	// 1、aaa.jpg
	// 2、file='aaa.jpg' res='' restype='0' dest='0,0,0,0' source='0,0,0,0' corner='0,0,0,0' 
	// mask='#FF0000' fade='255' hole='false' xtiled='false' ytiled='false'

	if (!pStrImage || *pStrImage == _T('\0'))
		return;

	// 支持直接按主题 Image 名称引用，如 normalimage="icon:add.normal"
	LPCTSTR pResolved = pStrImage;
	if (_tcsstr(pResolved, _T("=")) == NULL)
	{
		const TThemeIcon* pThemeIcon = CThemeManager::Instance().FindThemeIcon(pResolved);
		if (pThemeIcon != NULL && !pThemeIcon->sImage.IsEmpty())
			pResolved = pThemeIcon->sImage.GetData();
	}

	CDuiString sFileName;

	CXmlDocumentUI xml;
	CDuiString sxml = _T("<Item ");
	sxml += pResolved;
	sxml += _T("/>");
	bool ret = xml.load_string(sxml.toString());
	if (!ret)
	{
		sFileName = pResolved;
	}
	else
	{
		CXmlNodeUI node = xml.child(_T("Item"));
		CXmlAttributeUI attr;

		//文件名：显式 file= 或 res= 才覆盖；修正串不含 file= 时，保持 m_sFileName 不变
		if (attr = node.attribute(_T("file")))
			sFileName = attr.as_string();
		else if (attr = node.attribute(_T("res")))
			sFileName = attr.as_string();

		//绘制参数：存在才覆盖
		if (attr = node.attribute(_T("dest"))) 
		{
			m_rcDest = attr.as_string();
			if (pManager) m_rcDest = pManager->GetDPIObj()->LogicalToPixelRect(m_rcDest);
		}
		if (attr = node.attribute(_T("source")))
		{
			m_rcSource = attr.as_string();	//目前就是为了切小图适配dpi用的，不应该缩放。
		}
		if (attr = node.attribute(_T("corner")))
		{
			m_rcCorner = attr.as_string(); //目前就是为了切小图适配dpi用的，不应该缩放。
		}
		if (attr = node.attribute(_T("mask")))
		{
			m_dwMask = attr.as_string();
		}
		if (attr = node.attribute(_T("fade")))
		{
			m_uFade = attr.as_string().toInt();
		}
		if (attr = node.attribute(_T("hole")))
		{
			m_bHole = attr.as_string().toBool();
		}
		if (attr = node.attribute(_T("xtiled")))
		{
			m_bTiledX = attr.as_string().toBool();
		}
		if (attr = node.attribute(_T("ytiled")))
		{
			m_bTiledY = attr.as_string().toBool();
		}
		if (attr = node.attribute(_T("hsl")))
		{
			m_bHSL = attr.as_string().toBool();
		}
		if (attr = node.attribute(_T("padding"))) 
		{
			m_rcPadding = attr.as_string();
			if (pManager) m_rcPadding = pManager->GetDPIObj()->LogicalToPixelThickness(m_rcPadding);
		}
		if (attr = node.attribute(_T("fillcolor")))
		{
			m_svg.fillcolor = attr.as_string();
		}
		if (attr = node.attribute(_T("fillcolor2")))
		{
			m_svg.fillcolor2 = attr.as_string();
		}
		if (attr = node.attribute(_T("fillcolor3")))
		{
			m_svg.fillcolor3 = attr.as_string();
		}
		if (attr = node.attribute(_T("fillgradient")))
		{
			m_svg.fillgradient = attr.as_string();
		}
		if (attr = node.attribute(_T("strokecolor")))
		{
			m_svg.strokecolor = attr.as_string();
		}
		if (attr = node.attribute(_T("strokecolor2")))
		{
			m_svg.strokecolor2 = attr.as_string();
		}
		if (attr = node.attribute(_T("strokecolor3")))
		{
			m_svg.strokecolor3 = attr.as_string();
		}
		if (attr = node.attribute(_T("strokegradient")))
		{
			m_svg.strokegradient = attr.as_string();
		}
		if (attr = node.attribute(_T("round")))
		{
			m_svg.round = attr.as_string().toInt();
			if (pManager) m_svg.round = pManager->GetDPIObj()->LogicalToPixel(m_svg.round);
		}

		//width/height（SVG 期望尺寸）
		if (attr = node.attribute(_T("width"))) 
		{
			m_svg.width = attr.as_string().toInt();
			if (pManager) m_svg.width = pManager->GetDPIObj()->LogicalToPixel(m_svg.width);
		}
		if (attr = node.attribute(_T("height"))) 
		{
			m_svg.height = attr.as_string().toInt();
			if (pManager) m_svg.height = pManager->GetDPIObj()->LogicalToPixel(m_svg.height);
		}

		//align / valign
		if (attr = node.attribute(_T("align"))) 
		{
			CDuiString sAlign = attr.as_string();
			if (_tcsicmp(sAlign.GetData(), _T("left")) == 0) 
			{
				m_uAlign &= ~(DT_CENTER | DT_RIGHT); m_uAlign |= DT_LEFT;
			} else if (_tcsicmp(sAlign.GetData(), _T("right")) == 0) 
			{
				m_uAlign &= ~(DT_LEFT | DT_CENTER); m_uAlign |= DT_RIGHT;
			} else if (_tcsicmp(sAlign.GetData(), _T("center")) == 0) 
			{
				m_uAlign &= ~(DT_LEFT | DT_RIGHT); m_uAlign |= DT_CENTER;
			}
		}
		if (attr = node.attribute(_T("valign"))) 
		{
			CDuiString sValign = attr.as_string();
			if (_tcsicmp(sValign.GetData(), _T("top")) == 0) 
			{
				m_uAlign &= ~(DT_BOTTOM | DT_VCENTER); m_uAlign |= DT_TOP;
			} 
			else if (_tcsicmp(sValign.GetData(), _T("bottom")) == 0) 
			{
				m_uAlign &= ~(DT_TOP | DT_VCENTER); m_uAlign |= DT_BOTTOM;
			} 
			else if (_tcsicmp(sValign.GetData(), _T("vcenter")) == 0) 
			{
				m_uAlign &= ~(DT_TOP | DT_BOTTOM); m_uAlign |= DT_VCENTER;
			}
		}
	}

	// 调整DPI资源
	if (pManager && pManager->GetDPIObj()->GetScale() != 100 && !sFileName.IsEmpty()) 
	{
		CDuiString sScale;
		sScale.Format(_T("@%d."), pManager->GetDPIObj()->GetScale());

		//如果对应dpi的图像不存在，就不要替换了。
		CDuiString sImageNameTemp = sFileName;
		int sel = sImageNameTemp.ReverseFind(_T("."));
		if (sel >= 0)
			sImageNameTemp.Insert(sel, sScale);

		CUIFile file;
		if (file.LoadFile(sImageNameTemp))
		{
			sFileName = sImageNameTemp;
		}
	}
	if (!sFileName.IsEmpty())
		m_sFileName = sFileName;
}

uiBool UIImageAttr::IsSvgImg() const
{
	LPCTSTR pstrFile = m_sFileName.GetData();
	const int nLen = (int)_tcslen(pstrFile);
	return nLen > 4 && _tcsicmp(pstrFile + nLen - 4, _T(".svg")) == 0;
}


//////////////////////////////////////////////////////////////////////////
//
//

void UIRender::DrawBitmap(UIBitmap *pUiBitmap, const CDuiRect& rc, const CDuiRect& rcPaint, const CDuiRect& rcBmpPart, const CDuiRect& rcCorners, bool bAlpha, BYTE uFade, bool hole, bool xtiled, bool ytiled)
{
// 		CStdRefPtr<UIRender> pRender = MakeRefPtr<UIRender>(UIGlobal::CreateRenderTarget());
// 		pRender->CloneFrom(this);
// 		pRender->SelectObject(pUiBitmap);

	CDuiRect rcTemp;
	CDuiRect rcDest;
	if( bAlpha || uFade < 255 ) 
	{
		// middle
		if( !hole ) {
			rcDest.SetRect(rc.left + rcCorners.left, rc.top + rcCorners.top,
				rc.right - rcCorners.right, rc.bottom - rcCorners.bottom);
			if( rcTemp.Intersect(rcPaint, rcDest) ) {
				if( !xtiled && !ytiled ) {
					rcDest.right -= rcDest.left;
					rcDest.bottom -= rcDest.top;
// 						AlphaBlend(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 							rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
// 							rcBmpPart.right - rcBmpPart.left - rcCorners.left - rcCorners.right, \
// 							rcBmpPart.bottom - rcBmpPart.top - rcCorners.top - rcCorners.bottom, uFade);
					DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
						rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
						rcBmpPart.GetWidth() - rcCorners.left - rcCorners.right, \
						rcBmpPart.GetHeight() - rcCorners.top - rcCorners.bottom, uFade);
				}
				else if( xtiled && ytiled ) {
					LONG lWidth = rcBmpPart.GetWidth() - rcCorners.left - rcCorners.right;
					LONG lHeight = rcBmpPart.GetHeight() - rcCorners.top - rcCorners.bottom;
					int iTimesX = (rcDest.GetWidth() + lWidth - 1) / lWidth;
					int iTimesY = (rcDest.GetHeight() + lHeight - 1) / lHeight;
					for( int j = 0; j < iTimesY; ++j ) {
						LONG lDestTop = rcDest.top + lHeight * j;
						LONG lDestBottom = rcDest.top + lHeight * (j + 1);
						LONG lDrawHeight = lHeight;
						if( lDestBottom > rcDest.bottom ) {
							lDrawHeight -= lDestBottom - rcDest.bottom;
							lDestBottom = rcDest.bottom;
						}
						for( int i = 0; i < iTimesX; ++i ) {
							LONG lDestLeft = rcDest.left + lWidth * i;
							LONG lDestRight = rcDest.left + lWidth * (i + 1);
							LONG lDrawWidth = lWidth;
							if( lDestRight > rcDest.right ) {
								lDrawWidth -= lDestRight - rcDest.right;
								lDestRight = rcDest.right;
							}
// 								AlphaBlend(rcDest.left + lWidth * i, rcDest.top + lHeight * j, 
// 									lDestRight - lDestLeft, lDestBottom - lDestTop, pRender, 
// 									rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, lDrawWidth, lDrawHeight, uFade);
							DrawBitmapAlpha(rcDest.left + lWidth * i, rcDest.top + lHeight * j, 
								lDestRight - lDestLeft, lDestBottom - lDestTop, pUiBitmap, 
								rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, lDrawWidth, lDrawHeight, uFade);
						}
					}
				}
				else if( xtiled ) {
					LONG lWidth = rcBmpPart.GetWidth() - rcCorners.left - rcCorners.right;
					int iTimes = (rcDest.GetWidth() + lWidth - 1) / lWidth;
					for( int i = 0; i < iTimes; ++i ) {
						LONG lDestLeft = rcDest.left + lWidth * i;
						LONG lDestRight = rcDest.left + lWidth * (i + 1);
						LONG lDrawWidth = lWidth;
						if( lDestRight > rcDest.right ) {
							lDrawWidth -= lDestRight - rcDest.right;
							lDestRight = rcDest.right;
						}
// 							AlphaBlend(lDestLeft, rcDest.top, lDestRight - lDestLeft, rcDest.bottom, 
// 								pRender, rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
// 								lDrawWidth, rcBmpPart.bottom - rcBmpPart.top - rcCorners.top - rcCorners.bottom, uFade);
						DrawBitmapAlpha(lDestLeft, rcDest.top, lDestRight - lDestLeft, rcDest.bottom, 
							pUiBitmap, rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
							lDrawWidth, rcBmpPart.GetHeight() - rcCorners.top - rcCorners.bottom, uFade);
					}
				}
				else { // ytiled
					LONG lHeight = rcBmpPart.GetHeight() - rcCorners.top - rcCorners.bottom;
					int iTimes = (rcDest.GetHeight() + lHeight - 1) / lHeight;
					for( int i = 0; i < iTimes; ++i ) {
						LONG lDestTop = rcDest.top + lHeight * i;
						LONG lDestBottom = rcDest.top + lHeight * (i + 1);
						LONG lDrawHeight = lHeight;
						if( lDestBottom > rcDest.bottom ) {
							lDrawHeight -= lDestBottom - rcDest.bottom;
							lDestBottom = rcDest.bottom;
						}
// 							AlphaBlend(rcDest.left, rcDest.top + lHeight * i, rcDest.right, lDestBottom - lDestTop, 
// 								pRender, rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
// 								rcBmpPart.right - rcBmpPart.left - rcCorners.left - rcCorners.right, lDrawHeight, uFade);         
						DrawBitmapAlpha(rcDest.left, rcDest.top + lHeight * i, rcDest.right, lDestBottom - lDestTop, 
							pUiBitmap, rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
							rcBmpPart.GetWidth() - rcCorners.left - rcCorners.right, lDrawHeight, uFade);
					}
				}
			}
		}

		// left-top
		if( rcCorners.left > 0 && rcCorners.top > 0 ) {
			rcDest.SetRect(rc.left, rc.top, rc.left + rcCorners.left, rc.top + rcCorners.top);
			if( rcTemp.Intersect(rcPaint, rcDest) ) {
				rcDest.right -= rcDest.left;
				rcDest.bottom -= rcDest.top;
// 					AlphaBlend(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 						rcBmpPart.left, rcBmpPart.top, rcCorners.left, rcCorners.top, uFade);
				DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
					rcBmpPart.left, rcBmpPart.top, rcCorners.left, rcCorners.top, uFade);
			}
		}
		// top
		if( rcCorners.top > 0 ) {
			rcDest.SetRect(rc.left + rcCorners.left, rc.top,
				rc.right - rcCorners.right, rc.top + rcCorners.top);
			if( rcTemp.Intersect(rcPaint, rcDest) ) {
				rcDest.right -= rcDest.left;
				rcDest.bottom -= rcDest.top;
// 					AlphaBlend(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 						rcBmpPart.left + rcCorners.left, rcBmpPart.top, rcBmpPart.right - rcBmpPart.left - \
// 						rcCorners.left - rcCorners.right, rcCorners.top, uFade);
				DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
					rcBmpPart.left + rcCorners.left, rcBmpPart.top, rcBmpPart.GetWidth() - \
					rcCorners.left - rcCorners.right, rcCorners.top, uFade);
			}
		}
		// right-top
		if( rcCorners.right > 0 && rcCorners.top > 0 ) {
			rcDest.SetRect(rc.right - rcCorners.right, rc.top, rc.right, rc.top + rcCorners.top);
			if( rcTemp.Intersect(rcPaint, rcDest) ) {
				rcDest.right -= rcDest.left;
				rcDest.bottom -= rcDest.top;
// 					AlphaBlend(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 						rcBmpPart.right - rcCorners.right, rcBmpPart.top, rcCorners.right, rcCorners.top, uFade);
				DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
					rcBmpPart.right - rcCorners.right, rcBmpPart.top, rcCorners.right, rcCorners.top, uFade);
			}
		}
		// left
		if( rcCorners.left > 0 ) {
			rcDest.SetRect(rc.left, rc.top + rcCorners.top, rc.left + rcCorners.left,
				rc.bottom - rcCorners.bottom);
			if( rcTemp.Intersect(rcPaint, rcDest) ) {
				rcDest.right -= rcDest.left;
				rcDest.bottom -= rcDest.top;
// 					AlphaBlend(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 						rcBmpPart.left, rcBmpPart.top + rcCorners.top, rcCorners.left, rcBmpPart.bottom - \
// 						rcBmpPart.top - rcCorners.top - rcCorners.bottom, uFade);
				DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
					rcBmpPart.left, rcBmpPart.top + rcCorners.top, rcCorners.left, rcBmpPart.GetHeight() - \
					rcCorners.top - rcCorners.bottom, uFade);
			}
		}
		// right
		if( rcCorners.right > 0 ) {
			rcDest.SetRect(rc.right - rcCorners.right, rc.top + rcCorners.top, rc.right,
				rc.bottom - rcCorners.bottom);
			if( rcTemp.Intersect(rcPaint, rcDest) ) {
				rcDest.right -= rcDest.left;
				rcDest.bottom -= rcDest.top;
// 					AlphaBlend(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 						rcBmpPart.right - rcCorners.right, rcBmpPart.top + rcCorners.top, rcCorners.right, \
// 						rcBmpPart.bottom - rcBmpPart.top - rcCorners.top - rcCorners.bottom, uFade);
				DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
					rcBmpPart.right - rcCorners.right, rcBmpPart.top + rcCorners.top, rcCorners.right, \
					rcBmpPart.GetHeight() - rcCorners.top - rcCorners.bottom, uFade);
			}
		}
		// left-bottom
		if( rcCorners.left > 0 && rcCorners.bottom > 0 ) {
			rcDest.SetRect(rc.left, rc.bottom - rcCorners.bottom,
				rc.left + rcCorners.left, rc.bottom);
			if( rcTemp.Intersect(rcPaint, rcDest) ) {
				rcDest.right -= rcDest.left;
				rcDest.bottom -= rcDest.top;
// 					AlphaBlend(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 						rcBmpPart.left, rcBmpPart.bottom - rcCorners.bottom, rcCorners.left, rcCorners.bottom, uFade);
				DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
					rcBmpPart.left, rcBmpPart.bottom - rcCorners.bottom, rcCorners.left, rcCorners.bottom, uFade);
			}
		}
		// bottom
		if( rcCorners.bottom > 0 ) {
			rcDest.SetRect(rc.left + rcCorners.left, rc.bottom - rcCorners.bottom,
				rc.right - rcCorners.right, rc.bottom);
			if( rcTemp.Intersect(rcPaint, rcDest) ) {
				rcDest.right -= rcDest.left;
				rcDest.bottom -= rcDest.top;
// 					AlphaBlend(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 						rcBmpPart.left + rcCorners.left, rcBmpPart.bottom - rcCorners.bottom, \
// 						rcBmpPart.right - rcBmpPart.left - rcCorners.left - rcCorners.right, rcCorners.bottom, uFade);
				DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
					rcBmpPart.left + rcCorners.left, rcBmpPart.bottom - rcCorners.bottom, \
					rcBmpPart.GetWidth() - rcCorners.left - rcCorners.right, rcCorners.bottom, uFade);
			}
		}
		// right-bottom
		if( rcCorners.right > 0 && rcCorners.bottom > 0 ) {
			rcDest.SetRect(rc.right - rcCorners.right, rc.bottom - rcCorners.bottom,
				rc.right, rc.bottom);
			if( rcTemp.Intersect(rcPaint, rcDest) ) {
				rcDest.right -= rcDest.left;
				rcDest.bottom -= rcDest.top;
// 					AlphaBlend(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 						rcBmpPart.right - rcCorners.right, rcBmpPart.bottom - rcCorners.bottom, rcCorners.right, \
// 						rcCorners.bottom, uFade);
				DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
					rcBmpPart.right - rcCorners.right, rcBmpPart.bottom - rcCorners.bottom, rcCorners.right, \
					rcCorners.bottom, uFade);
			}
		}
	}
	else 
	{
		if (rc.GetWidth() == rcBmpPart.GetWidth() \
			&& rc.GetHeight() == rcBmpPart.GetHeight() \
			&& rcCorners.left == 0 && rcCorners.right == 0 && rcCorners.top == 0 && rcCorners.bottom == 0)
		{
			if( rcTemp.Intersect(rcPaint, rc) ) {
// 					BitBlt(rcTemp.left, rcTemp.top, rcTemp.right - rcTemp.left, rcTemp.bottom - rcTemp.top, \
// 						pRender, rcBmpPart.left + rcTemp.left - rc.left, rcBmpPart.top + rcTemp.top - rc.top, SRCCOPY);
				DrawBitmapAlpha(rcTemp.left, rcTemp.top, rcTemp.GetWidth(), rcTemp.GetHeight(), \
					pUiBitmap, rcBmpPart.left + rcTemp.left - rc.left, rcBmpPart.top + rcTemp.top - rc.top, \
					rcTemp.GetWidth(), rcTemp.GetHeight(), uFade);
			}
		}
		else
		{
			// middle
			if( !hole ) {
				rcDest.SetRect(rc.left + rcCorners.left, rc.top + rcCorners.top,
					rc.right - rcCorners.right, rc.bottom - rcCorners.bottom);
				if( rcTemp.Intersect(rcPaint, rcDest) ) {
					if( !xtiled && !ytiled ) {
						rcDest.right -= rcDest.left;
						rcDest.bottom -= rcDest.top;
// 							StretchBlt(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 								rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
// 								rcBmpPart.right - rcBmpPart.left - rcCorners.left - rcCorners.right, \
// 								rcBmpPart.bottom - rcBmpPart.top - rcCorners.top - rcCorners.bottom, SRCCOPY);
						DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
							rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
							rcBmpPart.GetWidth() - rcCorners.left - rcCorners.right, \
							rcBmpPart.GetHeight() - rcCorners.top - rcCorners.bottom, uFade);
					}
					else if( xtiled && ytiled ) {
						LONG lWidth = rcBmpPart.GetWidth() - rcCorners.left - rcCorners.right;
						LONG lHeight = rcBmpPart.GetHeight() - rcCorners.top - rcCorners.bottom;
						int iTimesX = (rcDest.GetWidth() + lWidth - 1) / lWidth;
						int iTimesY = (rcDest.GetHeight() + lHeight - 1) / lHeight;
						for( int j = 0; j < iTimesY; ++j ) {
							LONG lDestTop = rcDest.top + lHeight * j;
							LONG lDestBottom = rcDest.top + lHeight * (j + 1);
							LONG lDrawHeight = lHeight;
							if( lDestBottom > rcDest.bottom ) {
								lDrawHeight -= lDestBottom - rcDest.bottom;
								lDestBottom = rcDest.bottom;
							}
							for( int i = 0; i < iTimesX; ++i ) {
								LONG lDestLeft = rcDest.left + lWidth * i;
								LONG lDestRight = rcDest.left + lWidth * (i + 1);
								LONG lDrawWidth = lWidth;
								if( lDestRight > rcDest.right ) {
									lDrawWidth -= lDestRight - rcDest.right;
									lDestRight = rcDest.right;
								}
// 									BitBlt(rcDest.left + lWidth * i, rcDest.top + lHeight * j, \
// 										lDestRight - lDestLeft, lDestBottom - lDestTop, pRender, \
// 										rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, SRCCOPY);
								DrawBitmapAlpha(rcDest.left + lWidth * i, rcDest.top + lHeight * j, \
									lDestRight - lDestLeft, lDestBottom - lDestTop, pUiBitmap, \
									rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
									rcTemp.GetWidth(), rcTemp.GetHeight(), uFade);
							}
						}
					}
					else if( xtiled ) {
						LONG lWidth = rcBmpPart.GetWidth() - rcCorners.left - rcCorners.right;
						int iTimes = (rcDest.GetWidth() + lWidth - 1) / lWidth;
						for( int i = 0; i < iTimes; ++i ) {
							LONG lDestLeft = rcDest.left + lWidth * i;
							LONG lDestRight = rcDest.left + lWidth * (i + 1);
							LONG lDrawWidth = lWidth;
							if( lDestRight > rcDest.right ) {
								lDrawWidth -= lDestRight - rcDest.right;
								lDestRight = rcDest.right;
							}
// 								StretchBlt(lDestLeft, rcDest.top, lDestRight - lDestLeft, rcDest.bottom, 
// 									pRender, rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
// 									lDrawWidth, rcBmpPart.bottom - rcBmpPart.top - rcCorners.top - rcCorners.bottom, SRCCOPY);
							DrawBitmapAlpha(lDestLeft, rcDest.top, lDestRight - lDestLeft, rcDest.bottom, 
								pUiBitmap, rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
								lDrawWidth, rcBmpPart.GetHeight() - rcCorners.top - rcCorners.bottom, uFade);
						}
					}
					else { // ytiled
						LONG lHeight = rcBmpPart.GetHeight() - rcCorners.top - rcCorners.bottom;
						int iTimes = (rcDest.GetHeight() + lHeight - 1) / lHeight;
						for( int i = 0; i < iTimes; ++i ) {
							LONG lDestTop = rcDest.top + lHeight * i;
							LONG lDestBottom = rcDest.top + lHeight * (i + 1);
							LONG lDrawHeight = lHeight;
							if( lDestBottom > rcDest.bottom ) {
								lDrawHeight -= lDestBottom - rcDest.bottom;
								lDestBottom = rcDest.bottom;
							}
// 								StretchBlt(rcDest.left, rcDest.top + lHeight * i, rcDest.right, lDestBottom - lDestTop, 
// 									pRender, rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
// 									rcBmpPart.right - rcBmpPart.left - rcCorners.left - rcCorners.right, lDrawHeight, SRCCOPY);  
							DrawBitmapAlpha(rcDest.left, rcDest.top + lHeight * i, rcDest.right, lDestBottom - lDestTop, 
								pUiBitmap, rcBmpPart.left + rcCorners.left, rcBmpPart.top + rcCorners.top, \
								rcBmpPart.GetWidth() - rcCorners.left - rcCorners.right, lDrawHeight, uFade);
						}
					}
				}
			}

			// left-top
			if( rcCorners.left > 0 && rcCorners.top > 0 ) {
				rcDest.SetRect(rc.left, rc.top, rc.left + rcCorners.left, rc.top + rcCorners.top);
				if( rcTemp.Intersect(rcPaint, rcDest) ) {
					rcDest.right -= rcDest.left;
					rcDest.bottom -= rcDest.top;
// 						StretchBlt(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 							rcBmpPart.left, rcBmpPart.top, rcCorners.left, rcCorners.top, SRCCOPY);
					DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
						rcBmpPart.left, rcBmpPart.top, rcCorners.left, rcCorners.top, uFade);
				}
			}
			// top
			if( rcCorners.top > 0 ) {
				rcDest.SetRect(rc.left + rcCorners.left, rc.top,
					rc.right - rcCorners.right, rc.top + rcCorners.top);
				if( rcTemp.Intersect(rcPaint, rcDest) ) {
					rcDest.right -= rcDest.left;
					rcDest.bottom -= rcDest.top;
// 						StretchBlt(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 							rcBmpPart.left + rcCorners.left, rcBmpPart.top, rcBmpPart.right - rcBmpPart.left - \
// 							rcCorners.left - rcCorners.right, rcCorners.top, SRCCOPY);
					DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
						rcBmpPart.left + rcCorners.left, rcBmpPart.top, rcBmpPart.GetWidth() - \
						rcCorners.left - rcCorners.right, rcCorners.top, uFade);
				}
			}
			// right-top
			if( rcCorners.right > 0 && rcCorners.top > 0 ) {
				rcDest.SetRect(rc.right - rcCorners.right, rc.top, rc.right, rc.top + rcCorners.top);
				if( rcTemp.Intersect(rcPaint, rcDest) ) {
					rcDest.right -= rcDest.left;
					rcDest.bottom -= rcDest.top;
// 						StretchBlt(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 							rcBmpPart.right - rcCorners.right, rcBmpPart.top, rcCorners.right, rcCorners.top, SRCCOPY);
					DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
						rcBmpPart.right - rcCorners.right, rcBmpPart.top, rcCorners.right, rcCorners.top, uFade);
				}
			}
			// left
			if( rcCorners.left > 0 ) {
				rcDest.SetRect(rc.left, rc.top + rcCorners.top, rc.left + rcCorners.left,
					rc.bottom - rcCorners.bottom);
				if( rcTemp.Intersect(rcPaint, rcDest) ) {
					rcDest.right -= rcDest.left;
					rcDest.bottom -= rcDest.top;
// 						StretchBlt(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 							rcBmpPart.left, rcBmpPart.top + rcCorners.top, rcCorners.left, rcBmpPart.bottom - \
// 							rcBmpPart.top - rcCorners.top - rcCorners.bottom, SRCCOPY);
					DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
						rcBmpPart.left, rcBmpPart.top + rcCorners.top, rcCorners.left, rcBmpPart.bottom - \
						rcBmpPart.top - rcCorners.top - rcCorners.bottom, uFade);
				}
			}
			// right
			if( rcCorners.right > 0 ) {
				rcDest.SetRect(rc.right - rcCorners.right, rc.top + rcCorners.top, rc.right,
					rc.bottom - rcCorners.bottom);
				if( rcTemp.Intersect(rcPaint, rcDest) ) {
					rcDest.right -= rcDest.left;
					rcDest.bottom -= rcDest.top;
// 						StretchBlt(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 							rcBmpPart.right - rcCorners.right, rcBmpPart.top + rcCorners.top, rcCorners.right, \
// 							rcBmpPart.bottom - rcBmpPart.top - rcCorners.top - rcCorners.bottom, SRCCOPY);
					DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
						rcBmpPart.right - rcCorners.right, rcBmpPart.top + rcCorners.top, rcCorners.right, \
						rcBmpPart.GetHeight() - rcCorners.top - rcCorners.bottom, uFade);
				}
			}
			// left-bottom
			if( rcCorners.left > 0 && rcCorners.bottom > 0 ) {
				rcDest.SetRect(rc.left, rc.bottom - rcCorners.bottom,
					rc.left + rcCorners.left, rc.bottom);
				if( rcTemp.Intersect(rcPaint, rcDest) ) {
					rcDest.right -= rcDest.left;
					rcDest.bottom -= rcDest.top;
// 						StretchBlt(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 							rcBmpPart.left, rcBmpPart.bottom - rcCorners.bottom, rcCorners.left, rcCorners.bottom, SRCCOPY);
					DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
						rcBmpPart.left, rcBmpPart.bottom - rcCorners.bottom, rcCorners.left, rcCorners.bottom, uFade);
				}
			}
			// bottom
			if( rcCorners.bottom > 0 ) {
				rcDest.SetRect(rc.left + rcCorners.left, rc.bottom - rcCorners.bottom,
					rc.right - rcCorners.right, rc.bottom);
				if( rcTemp.Intersect(rcPaint, rcDest) ) {
					rcDest.right -= rcDest.left;
					rcDest.bottom -= rcDest.top;
// 						StretchBlt(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 							rcBmpPart.left + rcCorners.left, rcBmpPart.bottom - rcCorners.bottom, \
// 							rcBmpPart.right - rcBmpPart.left - rcCorners.left - rcCorners.right, rcCorners.bottom, SRCCOPY);
					DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
						rcBmpPart.left + rcCorners.left, rcBmpPart.bottom - rcCorners.bottom, \
						rcBmpPart.GetWidth() - rcCorners.left - rcCorners.right, rcCorners.bottom, uFade);
				}
			}
			// right-bottom
			if( rcCorners.right > 0 && rcCorners.bottom > 0 ) {
				rcDest.SetRect(rc.right - rcCorners.right, rc.bottom - rcCorners.bottom,
					rc.right, rc.bottom);
				if( rcTemp.Intersect(rcPaint, rcDest) ) {
					rcDest.right -= rcDest.left;
					rcDest.bottom -= rcDest.top;
// 						StretchBlt(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pRender, \
// 							rcBmpPart.right - rcCorners.right, rcBmpPart.bottom - rcCorners.bottom, rcCorners.right, \
// 							rcCorners.bottom, SRCCOPY);
					DrawBitmapAlpha(rcDest.left, rcDest.top, rcDest.right, rcDest.bottom, pUiBitmap, \
						rcBmpPart.right - rcCorners.right, rcBmpPart.bottom - rcCorners.bottom, rcCorners.right, \
						rcCorners.bottom, uFade);
				}
			}
		}
	}
}

void UIRender::DrawBackColor(const CDuiRect& rcItem, const CDuiSize &round, CDuiColor dwBackColor, CDuiColor dwBackColor2, CDuiColor dwBackColor3, bool bVertical)
{
	if( !dwBackColor.IsTransparent() )
	{
		if( !dwBackColor2.IsTransparent() ) 
		{
			if( !dwBackColor3.IsTransparent() ) 
			{
				CDuiRect rc = rcItem;
				rc.bottom = rc.CenterPoint().y;
				DrawGradient(rc, dwBackColor, dwBackColor2, bVertical, 8);

				rc.top = rc.bottom;
				rc.bottom = rcItem.bottom;
				DrawGradient(rc, dwBackColor2, dwBackColor3, bVertical, 8);
			}
			else
			{
				DrawGradient(rcItem, dwBackColor, dwBackColor2, bVertical, 16);
			}
		}
		else
		{
			DrawColor(rcItem, round, dwBackColor);
		}
	}
}

void UIRender::DrawLine(const CDuiRect& rc, int nSize, CDuiColor dwPenColor, int nStyle)
{
	DrawLine(rc.left, rc.top, rc.right, rc.bottom, nSize, dwPenColor, nStyle);
}

void UIRender::DrawBorder(const CDuiRect &rcItem, int nBorderSize, CDuiSize cxyBorderRound, CDuiRect rcBorderSize, CDuiColor dwColor, int nBorderStyle)
{
	if(nBorderSize > 0)
	{
		if(cxyBorderRound.cx > 0 || cxyBorderRound.cy > 0 )
		{
			DrawRoundRect(rcItem, nBorderSize, cxyBorderRound, dwColor, nBorderStyle);
		}
		else
		{
			DrawRect(rcItem, nBorderSize, dwColor, nBorderStyle);
		}
	}
	else
	{
		CDuiRect rcBorder;

		if(rcBorderSize.left > 0){
			rcBorder		= rcItem;
			rcBorder.right	= rcBorder.left;
			DrawLine(rcBorder,rcBorderSize.left,dwColor, nBorderStyle);
		}
		if(rcBorderSize.top > 0){
			rcBorder		= rcItem;
			rcBorder.bottom	= rcBorder.top;
			DrawLine(rcBorder,rcBorderSize.top, dwColor, nBorderStyle);
		}
		if(rcBorderSize.right > 0){
			rcBorder		= rcItem;
			rcBorder.right -= 1;
			rcBorder.left	= rcBorder.right;
			DrawLine(rcBorder,rcBorderSize.right, dwColor, nBorderStyle);
		}
		if(rcBorderSize.bottom > 0){
			rcBorder		= rcItem;
			rcBorder.bottom -= 1;
			rcBorder.top	= rcBorder.bottom;
			DrawLine(rcBorder,rcBorderSize.bottom, dwColor, nBorderStyle);
		}
	}
}

void UIRender::DrawText(CDuiRect& rc, const CDuiRect &rcTextPadding, LPCTSTR pstrText, CDuiColor dwTextColor, UIFont* pFont, UINT uStyle)
{
	if((uStyle & DT_CALCRECT) == DT_CALCRECT)
	{
		DrawText(rc, pstrText, dwTextColor, pFont, uStyle);

		rc.Inflate(0, 0,
			rcTextPadding.left + rcTextPadding.right,
			rcTextPadding.top + rcTextPadding.bottom);
	}
	else
	{
		rc.SetPadding(rcTextPadding);

		DrawText(rc, pstrText, dwTextColor, pFont, uStyle);
	}
}

void UIRender::DrawText(CDuiRect& rc, const CDuiRect &rcTextPadding, LPCTSTR pstrText, CDuiColor dwTextColor, UIFont* pFont, UINT uStyle, CDuiColor dwTextBKColor)
{
	DrawColor(rc, CDuiSize(0,0), dwTextBKColor);
	DrawText(rc, rcTextPadding, pstrText, dwTextColor, pFont, uStyle);
}

bool UIRender::DrawImage(const CDuiRect& rcItem, const CDuiRect& rcPaint, UIImageAttr* pAttr)
{
	CPaintManagerUI* pManager = GetManager();
	if (!pManager || pAttr == NULL) return false;

	//先按当前 DPI 解析，保证 dest/padding/align 等绘制参数已按像素换算
	pAttr->EnsureParsed(pManager);

	//////////////////////////////////////////////////////////////////////////
	//调整dest

	//如果有定义attr.m_rcDest，调整显示为控件位置的偏移
	CDuiRect rcDest = rcItem;
	CDuiRect rcAttrDest = pAttr->GetDest();
	if (!rcAttrDest.IsEmpty())
	{
		rcDest.SetRect(rcItem.left + rcAttrDest.left,
			rcItem.top + rcAttrDest.top,
			rcItem.left + rcAttrDest.right,
			rcItem.top + rcAttrDest.bottom);
		if (rcDest.right > rcItem.right) rcDest.right = rcItem.right;
		if (rcDest.bottom > rcItem.bottom) rcDest.bottom = rcItem.bottom;
	}

	if ((pAttr->GetAlign() & DT_RIGHT) == DT_RIGHT) 
	{
		rcDest.left = rcItem.right - rcAttrDest.GetWidth();
		rcDest.right = rcItem.right;
	}
	else if ((pAttr->GetAlign() & DT_CENTER) == DT_CENTER)
	{
		rcDest.left = rcItem.left + (rcItem.GetWidth() - rcAttrDest.GetWidth()) / 2;
		rcDest.right = rcDest.left + rcAttrDest.GetWidth();
	}

	if ((pAttr->GetAlign() & DT_BOTTOM) == DT_BOTTOM)
	{
		rcDest.top = rcItem.bottom - rcAttrDest.GetHeight();
		rcDest.bottom = rcItem.bottom;
	}
	else if ((pAttr->GetAlign() & DT_VCENTER) == DT_VCENTER) {
		rcDest.top = rcItem.top + (rcItem.GetHeight() - rcAttrDest.GetHeight()) / 2;
		rcDest.bottom = rcDest.top + rcAttrDest.GetHeight();
	}

	CDuiRect rcAttrPadding = pAttr->GetPadding();
	rcDest.Offset(rcAttrPadding.left, rcAttrPadding.top);
	rcDest.Offset(-rcAttrPadding.right, -rcAttrPadding.bottom);
	if (rcDest.right > rcItem.right) rcDest.right = rcItem.right;
	if (rcDest.bottom > rcItem.bottom) rcDest.bottom = rcItem.bottom;

	CDuiRect rcTemp;
	if (!rcTemp.Intersect(rcDest, rcItem)) return true;
	if (!rcTemp.Intersect(rcDest, rcPaint)) return true;


	const UIImage* data = pAttr->GetImage(pManager, &rcDest);
	if (!data) return false;

	//////////////////////////////////////////////////////////////////////////
	//调整source
	CDuiRect rcSource = pAttr->GetSource();
	if (rcSource.IsEmpty())
	{
		rcSource.right = data->nWidth;
		rcSource.bottom = data->nHeight;
	}
	if (rcSource.right > data->nWidth) rcSource.right = data->nWidth;
	if (rcSource.bottom > data->nHeight) rcSource.bottom = data->nHeight;

	DrawBitmap(data->bitmap, rcDest, rcPaint,
		rcSource, pAttr->GetCorner(), pManager->IsLayered() ? true : data->bAlpha,
		pAttr->GetFade(), pAttr->IsHole(), pAttr->IsTiledX(), pAttr->IsTiledY());

	return true;
}

} // namespace DuiLib


