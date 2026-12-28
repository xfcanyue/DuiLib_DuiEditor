#ifndef __DPI_Base_H__
#define __DPI_Base_H__
#pragma once

namespace DuiLib {

//96 DPI = 100% scaling
//120 DPI = 125% scaling
//144 DPI = 150% scaling
//168 DPI = 175% scaling
//192 DPI = 200% scaling
//216 DPI = 225% scaling
//240 DPI = 250% scaling
//264 DPI = 275% scaling
//288 DPI = 300% scaling
//312 DPI = 325% scaling
//336 DPI = 350% scaling
//360 DPI = 375% scaling
//384 DPI = 400% scaling
//408 DPI = 425% scaling
//432 DPI = 450% scaling
//456 DPI = 475% scaling
//480 DPI = 500% scaling

class UILIB_API CDPI
{
public:
	static CDPI* CreateDpiObject();

public:
	CDPI();
	virtual ~CDPI();

	virtual int GetMainMonitorDPI() = 0;

	//设置DPI值（96/120/144）
	void SetDPI(UINT uDPI);

	//获取DPI值（96/120/144）
	UINT GetDPI() const;

	//设置百分比缩放值（100/125/150）
	void SetScale(UINT uScalePercent);

	//返回百分比缩放值（100/125/150）
	virtual UINT GetScale() const;

public:
	int ScaleInt(int iValue) const;
	int ScaleIntBack(int iValue) const;

	CDuiRect ScaleRect(const CDuiRect& rcRect) const;
	void ScaleRect(RECT* pRect) const;
	void ScaleRectBack(RECT* pRect) const;

	CDuiPoint ScalePoint(CDuiPoint ptPoint) const;
	void ScalePoint(CDuiPoint* pPoint) const;
	void ScalePointBack(CDuiPoint* pPoint) const;

	CDuiSize ScaleSize(const CDuiSize& szSize) const;
	void ScaleSize(SIZE* pSize) const;
	void ScaleSizeBack(SIZE* pSize) const;

public:
	// 标量
	int LogicalToPixel(int v) const;
	int PixelToLogical(int v) const;

	// 尺寸（cx/cy 各自缩放）
	CDuiSize LogicalToPixel(const CDuiSize& sz) const;
	CDuiSize PixelToLogical(const CDuiSize& sz) const;

	// 点
	CDuiPoint LogicalToPixel(const CDuiPoint& pt) const;
	CDuiPoint PixelToLogical(const CDuiPoint& pt) const;

	// 坐标矩形：位置和尺寸都缩放，保宽度精确
	CDuiRect LogicalToPixelRect(const CDuiRect& rc) const;
	CDuiRect PixelToLogicalRect(const CDuiRect& rc) const;

	// 四边独立标量：left/top/right/bottom 各自缩放
	// 用于 Margin / Padding / BorderThickness / Inset / SizeBox
	CDuiRect LogicalToPixelThickness(const CDuiRect& rc) const;
	CDuiRect PixelToLogicalThickness(const CDuiRect& rc) const;

protected:
	int m_nScale;
};


} // namespace DuiLib
#endif //__DPI_Base_H__
