#ifndef __UIOBJECT_SDL_H__
#define __UIOBJECT_SDL_H__
#pragma once

#include "IRender.h"

#ifdef DUILIB_SDL
namespace DuiLib { 
/////////////////////////////////////////////////////////////////////////////////////
//
class UILIB_API UIFont_sdl : public UIFont
{
public:
	UIFont_sdl();

	virtual void DeleteObject() override;

	virtual UINT_PTR  GetHandle() override;

	virtual uiBool CreateDefaultFont() override;
	virtual uiBool CreateFont(const TFontInfo &info) override;

	virtual UIFont* Clone() override;

	virtual int GetHeight() override;

protected:
	virtual ~UIFont_sdl();

protected:
	TTF_Font *m_pTTF; //主字体
	std::vector<TTF_Font*> m_vSpareFonts; //备用字体
};

//////////////////////////////////////////////////////////////////////////
//
class UILIB_API UIPen_sdl : public UIPen
{
public:
	UIPen_sdl();
	virtual void DeleteObject() override;
	virtual uiBool CreatePen(int nStyle, int nWidth, CDuiColor dwColor) override;
protected:
	virtual ~UIPen_sdl();
private:
};

//////////////////////////////////////////////////////////////////////////
//
class UILIB_API UIBitmap_sdl : public UIBitmap
{
public:
	UIBitmap_sdl();
	virtual const emUIOBJTYPE ObjectType() const override {  return OT_BITMAP_SDL;  }
	virtual void DeleteObject() override;
	virtual uiBool CreateFromData(LPBYTE pImage, int width, int height, CDuiColor mask) override;

	virtual UINT_PTR  GetHandle()	override;
	virtual BYTE* GetBits() override;
	virtual int	GetWidth() override;
	virtual int GetHeight() override;
	virtual uiBool IsAlpha() override;

	virtual UIBitmap *Clone() override;

	virtual void Clear() override;
	virtual void ClearAlpha(const CDuiRect &rc, int alpha = 0) override;

	virtual uiBool SaveFile(LPCTSTR pstrFileName) override;

	//获取纹理，纹理持久化。不存在则创建新的，记得找个机会删除。
	SDL_Texture* GetTexture(SDL_Renderer* pRenderer);

	// 删除指定渲染器对应的纹理
	void DeleteTexture(SDL_Renderer* pRenderer);

	// 删除所有缓存纹理
	void DeleteAllTextures();

protected:
	virtual ~UIBitmap_sdl();
protected:
	SDL_Surface* m_surface;
	BYTE* m_pDataBits;
	int m_nWidth;
	int m_nHeight;

	std::map<SDL_Renderer*, SDL_Texture*> m_textureMap;
};

/////////////////////////////////////////////////////////////////////////////////////
//
class UILIB_API UIImage_sdl : public UIImage
{
public:
	UIImage_sdl();

	virtual void DeleteObject() override;
protected:
	virtual ~UIImage_sdl();
};

//////////////////////////////////////////////////////////////////////////
//
class UILIB_API UIBrush_sdl : public UIBrush
{
public:
	UIBrush_sdl();

	virtual void DeleteObject() override;
	virtual uiBool CreateSolidBrush(CDuiColor clr) override;
	virtual uiBool CreateBitmapBrush(UIBitmap *bitmap) override;

protected:
	virtual ~UIBrush_sdl();

private:
};

//////////////////////////////////////////////////////////////////////////
//
//
class UILIB_API UIPath_sdl  : public UIPath
{
public:
	UIPath_sdl();

	virtual void DeleteObject() override;

	virtual uiBool Beginpath() override;
	virtual uiBool EndPath() override;
	virtual uiBool AbortPath() override;

	virtual uiBool AddLine(int x1, int y1, int x2, int y2) override;
	virtual uiBool AddLines(CDuiPoint *points, int count) override;

// 		virtual BOOL AddArc(int x, int y, int width, int height, double angel1, double angel2) override;
// 
protected:
	virtual ~UIPath_sdl();

protected:
};

} // namespace DuiLib
#endif //#ifdef DUILIB_SDL

#endif // __UIOBJECT_CAIRO_H__

