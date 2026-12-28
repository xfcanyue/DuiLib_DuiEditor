#include "StdAfx.h"
#include "DPI.h"

namespace DuiLib
{
//96 DPI = 100% scaling
//120 DPI = 125% scaling
//144 DPI = 150% scaling
//168 DPI = 175% scaling
//192 DPI = 200% scaling

CDPI* CDPI::CreateDpiObject()
{
#ifdef DUILIB_WIN32
	return new CDpiWin32();
#elif defined(DUILIB_SDL)
	return new CDpiSdl();
#else
	return NULL;
#endif
}

CDPI::CDPI() : m_nScale(100)
{
	
}

CDPI::~CDPI()
{

}

void CDPI::SetDPI(UINT uDPI)
{
	SetScale(MulDiv(uDPI, 100, 96));
}

UINT CDPI::GetDPI() const
{
	return MulDiv(GetScale(), 96, 100);
}

UINT CDPI::GetScale() const
{
	return m_nScale;
}

void CDPI::SetScale(UINT uScalePercent)
{
	m_nScale = uScalePercent;
}

int CDPI::ScaleInt(int iValue) const
{
	return LogicalToPixel(iValue);
}

int CDPI::ScaleIntBack(int iValue) const
{
	return PixelToLogical(iValue);
}

CDuiRect CDPI::ScaleRect(const CDuiRect& rcRect) const
{
	return LogicalToPixelRect(rcRect);
}

void CDPI::ScaleRect(RECT* pRect) const
{
	CDuiRect rc(pRect->left, pRect->top, pRect->right, pRect->bottom);
	rc = LogicalToPixelRect(rc);
	pRect->left = rc.left;
	pRect->top = rc.top;
	pRect->right = rc.right;
	pRect->bottom = rc.bottom;
}

void CDPI::ScaleRectBack(RECT* pRect) const
{
	CDuiRect rc(pRect->left, pRect->top, pRect->right, pRect->bottom);
	rc = PixelToLogicalRect(rc);
	pRect->left = rc.left;
	pRect->top = rc.top;
	pRect->right = rc.right;
	pRect->bottom = rc.bottom;
}

void CDPI::ScalePoint(CDuiPoint* pPoint) const
{
	*pPoint = LogicalToPixel(*pPoint);
}

CDuiPoint CDPI::ScalePoint(CDuiPoint ptPoint) const
{
	return LogicalToPixel(ptPoint);
}

void CDPI::ScalePointBack(CDuiPoint* pPoint) const
{
	*pPoint = PixelToLogical(*pPoint);
}

void CDPI::ScaleSize(SIZE* pSize) const
{
	CDuiSize sz(pSize->cx, pSize->cy);
	sz = LogicalToPixel(sz);
	pSize->cx = sz.cx;
	pSize->cy = sz.cy;
}

CDuiSize CDPI::ScaleSize(const CDuiSize& szSize) const
{
	return LogicalToPixel(szSize);
}

void CDPI::ScaleSizeBack(SIZE* pSize) const
{
	CDuiSize sz(pSize->cx, pSize->cy);
	sz = PixelToLogical(sz);
	pSize->cx = sz.cx;
	pSize->cy = sz.cy;
}

//////////////////////////////////////////////////////////////////////////

int CDPI::LogicalToPixel(int v) const { return MulDiv(v, GetScale(), 100); }
int CDPI::PixelToLogical(int v) const { return MulDiv(v, 100, GetScale()); }

CDuiSize CDPI::LogicalToPixel(const CDuiSize& sz) const
{
	return CDuiSize(LogicalToPixel(sz.cx), LogicalToPixel(sz.cy));
}

CDuiSize CDPI::PixelToLogical(const CDuiSize& sz) const
{
	return CDuiSize(PixelToLogical(sz.cx), PixelToLogical(sz.cy));
}

CDuiPoint CDPI::LogicalToPixel(const CDuiPoint& pt) const
{
	return CDuiPoint(LogicalToPixel(pt.x), LogicalToPixel(pt.y));
}

CDuiPoint CDPI::PixelToLogical(const CDuiPoint& pt) const
{
	return CDuiPoint(PixelToLogical(pt.x), PixelToLogical(pt.y));
}

CDuiRect CDPI::LogicalToPixelRect(const CDuiRect& rc) const
{
	CDuiRect pixel;
	pixel.left = LogicalToPixel(rc.left);
	pixel.top = LogicalToPixel(rc.top);
	pixel.right = pixel.left + LogicalToPixel(rc.right - rc.left);
	pixel.bottom = pixel.top + LogicalToPixel(rc.bottom - rc.top);
	return pixel;
}

CDuiRect CDPI::PixelToLogicalRect(const CDuiRect& rc) const
{
	CDuiRect logical;
	logical.left = PixelToLogical(rc.left);
	logical.top = PixelToLogical(rc.top);
	logical.right = logical.left + PixelToLogical(rc.right - rc.left);
	logical.bottom = logical.top + PixelToLogical(rc.bottom - rc.top);
	return logical;
}

CDuiRect CDPI::LogicalToPixelThickness(const CDuiRect& rc) const
{
	CDuiRect r;
	r.left = LogicalToPixel(rc.left);
	r.top = LogicalToPixel(rc.top);
	r.right = LogicalToPixel(rc.right);
	r.bottom = LogicalToPixel(rc.bottom);
	return r;
}

CDuiRect CDPI::PixelToLogicalThickness(const CDuiRect& rc) const
{
	CDuiRect r;
	r.left = PixelToLogical(rc.left);
	r.top = PixelToLogical(rc.top);
	r.right = PixelToLogical(rc.right);
	r.bottom = PixelToLogical(rc.bottom);
	return r;
}

} // namespace DuiLib

