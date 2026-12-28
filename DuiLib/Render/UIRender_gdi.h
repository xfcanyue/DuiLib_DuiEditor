#ifndef __UIRENDER_GDI_H__
#define __UIRENDER_GDI_H__

#pragma once
#include "UIObject_gdi.h"

#ifdef DUILIB_WIN32
namespace DuiLib {
/////////////////////////////////////////////////////////////////////////////////////
//
//
class UILIB_API UIRender_gdi : public TObjRefImpl<UIRender>
{
public:
	UIRender_gdi();
	virtual ~UIRender_gdi();

	virtual void Init(CPaintManagerUI *pManager, HDC hDC = NULL) override;
	virtual void AttachDC(CPaintManagerUI *pManager, HDC hDC) override;

	virtual HDC GetDC() override;

	virtual void BeginPaint() override;
	virtual void EndPaint() override;

	virtual bool CloneFrom(UIRender *pSrcRender) override;

	virtual UIBitmap *GetBitmap() override;

	virtual bool Resize(int width, int height) override;
	virtual bool Resize(const CDuiRect &rc) override;
	virtual int GetWidth() const override;
	virtual int GetHeight() const override;
	virtual void Clear() override;
	virtual void ClearAlpha(const CDuiRect &rc, int alpha = 0) override;

	virtual void SaveDC() override;
	virtual void RestoreDC() override;

	virtual CStdRefPtr<UIObject> SelectObject(UIObject *pObject) override;
	virtual void RestoreObject(UIObject *pObject = NULL) override;
	virtual void RestoreDefaultObject() override;

	virtual CDuiColor SetPixel(int x, int y, CDuiColor dwColor) override;

	virtual uiBool BitBlt(int x, int y, int nWidth, int nHeight, UIRender *pSrcRender, int xSrc, int ySrc, DWORD dwRop = SRCCOPY ) override;
	virtual uiBool StretchBlt(int x, int y, int nWidth, int nHeight, UIRender *pSrcRender, int xSrc, int ySrc, int nWidthSrc, int nHeightSrc, DWORD dwRop = SRCCOPY) override;
	virtual uiBool AlphaBlend(int x, int y, int nWidth, int nHeight, UIRender *pSrcRender, int xSrc, int ySrc, int nWidthSrc, int nHeightSrc, int alpha ) override;
	virtual void DrawBitmapAlpha(int x, int y, int nWidth, int nHeight, UIBitmap *pUiBitmap, int xSrc, int ySrc, int nWidthSrc, int nHeightSrc, int alpha) override;

	virtual void DrawColor(const CDuiRect& rc, const CDuiSize &round, CDuiColor color) override;
	virtual void DrawGradient(const CDuiRect& rc, CDuiColor dwFirst, CDuiColor dwSecond, bool bVertical, int nSteps) override;

	virtual void DrawLine(int x1, int y1, int x2, int y2, int nSize, CDuiColor dwPenColor,int nStyle = PS_SOLID) override;
	virtual void DrawRect(const CDuiRect& rc, int nSize, CDuiColor dwPenColor,int nStyle = PS_SOLID) override;
	virtual void DrawRoundRect(const CDuiRect& rc, int nSize, const CDuiSize &round, CDuiColor dwPenColor,int nStyle = PS_SOLID) override;
	virtual void DrawEllipse(const CDuiRect& rc, int nSize, CDuiColor dwPenColor,int nStyle = PS_SOLID) override;
	virtual void DrawArc(const CDuiRect& rc, float fStartAngle, float fSweepAngle, int nSize, CDuiColor dwPenColor, int nStyle = PS_SOLID) override;
	virtual void FillEllipse(const CDuiRect& rc, CDuiColor dwColor) override;
	virtual void DrawText(CDuiRect& rc, LPCTSTR pstrText, CDuiColor dwTextColor, UIFont* pFont, UINT uStyle) override;

	virtual UIPath* CreatePath() override;	
	virtual uiBool DrawPath(const UIPath* path, int nSize, CDuiColor dwColor) override;
	virtual uiBool FillPath(const UIPath* path, const CDuiColor dwColor) override;

	virtual CDuiSize GetTextSize(LPCTSTR pstrText, UIFont* pFont, UINT uStyle) override;

protected:
	HDC m_hDC;
	uiBool m_bAttachHDC;
	int m_iSaveDC;

	CStdRefPtr<UIBitmap>	m_curBmp;
	CStdRefPtr<UIPen>		m_curPen;
	CStdRefPtr<UIBrush>		m_curBrush;
	CStdRefPtr<UIFont>		m_curFont;

	CStdRefPtr<UIBitmap>	m_lastBmp;
	CStdRefPtr<UIPen>		m_lastPen;
	CStdRefPtr<UIBrush>		m_lastBrush;
	CStdRefPtr<UIFont>		m_lastFont;

	CStdRefPtr<UIBitmap>	m_defBmp;
	CStdRefPtr<UIPen>		m_defPen;
	CStdRefPtr<UIBrush>		m_defBrush;
	CStdRefPtr<UIFont>		m_defFont;
};

} // namespace DuiLib

#endif //#ifdef DUILIB_WIN32
#endif // __UIRENDER_H__

