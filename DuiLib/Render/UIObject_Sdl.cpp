#include "StdAfx.h"

#include "../Render/UIObject_Sdl.h"

#ifndef M_PI
#define M_PI       3.14159265358979323846
#endif

///////////////////////////////////////////////////////////////////////////////////////
#ifdef DUILIB_SDL
namespace DuiLib {
//////////////////////////////////////////////////////////////////////////
//
//
UIFont_sdl::UIFont_sdl()
{
	m_pTTF = NULL;
}

UIFont_sdl::~UIFont_sdl()
{
	if (m_pTTF) { TTF_CloseFont(m_pTTF); m_pTTF = NULL; }
	for (auto pFont : m_vSpareFonts) TTF_CloseFont(pFont);
	m_vSpareFonts.clear();
}

void UIFont_sdl::DeleteObject()
{
	if (m_pTTF) { TTF_CloseFont(m_pTTF); m_pTTF = NULL; }
	for (auto pFont : m_vSpareFonts) TTF_CloseFont(pFont);
	m_vSpareFonts.clear();
}


UINT_PTR UIFont_sdl::GetHandle()
{
	return (UINT_PTR)m_pTTF;
}

uiBool UIFont_sdl::CreateDefaultFont()
{
	TFontInfo info;
	info.sFontName = _T("微软雅黑");
	info.iSize = 12;
	info.bBold = uiFalse;
	info.bUnderline = uiFalse;
	info.bItalic = uiFalse;
	return CreateFont(info);
}

uiBool UIFont_sdl::CreateFont(const TFontInfo &info)
{
	m_info = info;

	int nFontCount = CPaintManagerUI::m_aFontFiles.GetSize();
	if (nFontCount == 0)
		return uiFalse;

	// DPI 相关计算，注意这里的m_info.iSize已经经过DPI计算过的。
	int dpi = 72;
	float ptsize = m_info.iSize;

	// 查找与字体名称匹配的主字体索引
	int mainFontIndex = -1;
	for (int i = 0; i < nFontCount; ++i) 
	{
		tagFontFile* ttfFile = static_cast<tagFontFile*>(CPaintManagerUI::m_aFontFiles.GetAt(i));
		if (ttfFile && ttfFile->sName == m_info.sFontName) 
		{
			mainFontIndex = i;
			break;
		}
	}

	// 如果未匹配到，使用默认逻辑：第一个字体作为主字体（索引0）
	if (mainFontIndex == -1) 
	{
		mainFontIndex = 0;
	}

	// 创建主字体
	tagFontFile* mainTtf = static_cast<tagFontFile*>(CPaintManagerUI::m_aFontFiles.GetAt(mainFontIndex));
	if (!mainTtf)
		return uiFalse;
	CDuiStringUtf8 utf8Path(mainTtf->sPathName);
	m_pTTF = TTF_OpenFont(utf8Path.toString(), ptsize);
	if (!m_pTTF) return uiFalse;   // 主字体创建失败则整体失败
	TTF_SetFontSizeDPI(m_pTTF, ptsize, dpi, dpi);

	// 创建备用字体（遍历所有字体，跳过主字体使用的那个文件）
	for (int i = 0; i < nFontCount; ++i) {
		if (i == mainFontIndex) continue;
		tagFontFile* spareTtf = static_cast<tagFontFile*>(CPaintManagerUI::m_aFontFiles.GetAt(i));
		if (!spareTtf) continue;

		CDuiStringUtf8 utf8SparePath(spareTtf->sPathName);
		TTF_Font* pSpareFont = TTF_OpenFont(utf8SparePath.toString(), ptsize);
		if (pSpareFont) 
		{
			TTF_SetFontSizeDPI(pSpareFont, ptsize, dpi, dpi);
			if (TTF_AddFallbackFont(m_pTTF, pSpareFont)) 
			{
				m_vSpareFonts.push_back(pSpareFont); // 存储，以备未来释放
			}
			else 
			{
				TTF_CloseFont(pSpareFont); // 失败立即释放
			}
		}
	}
	return uiTrue;
}

UIFont* UIFont_sdl::Clone()
{
	UIFont_sdl* pNewFont = new UIFont_sdl;
	if (!pNewFont->CreateFont(m_info))
	{
		delete pNewFont; pNewFont = NULL;
	}
	ASSERT(pNewFont);
	return pNewFont;
}

int UIFont_sdl::GetHeight()
{
	if (m_pTTF) {
		return TTF_GetFontHeight(m_pTTF);
	}
	// 构建失败时返回 0（像素），由调用方统一按 LogicalToPixel(12) 回退，
	// 不能返回逻辑值 iSize，否则与成功路径的单位不一致。
	return 0;
}

//////////////////////////////////////////////////////////////////////////
//
//
UIPen_sdl::UIPen_sdl()
{
}

UIPen_sdl::~UIPen_sdl()
{
	
}

void UIPen_sdl::DeleteObject()
{
	
}

uiBool UIPen_sdl::CreatePen(int nStyle, int nWidth, CDuiColor dwColor)
{
	return uiFalse;
}

//////////////////////////////////////////////////////////////////////////
//
//
UIBrush_sdl::UIBrush_sdl()
{

}

UIBrush_sdl::~UIBrush_sdl()
{
	
}

void UIBrush_sdl::DeleteObject()
{
	
}

uiBool UIBrush_sdl::CreateSolidBrush(CDuiColor clr)
{
    return uiFalse;
}

uiBool UIBrush_sdl::CreateBitmapBrush(UIBitmap *bitmap)
{
    return uiFalse;
}

//////////////////////////////////////////////////////////////////////////
//
//
UIPath_sdl::UIPath_sdl()
{
	
}

UIPath_sdl::~UIPath_sdl()
{

}

void UIPath_sdl::DeleteObject()
{

}

uiBool UIPath_sdl::Beginpath()
{
	return uiTrue;
}

uiBool UIPath_sdl::EndPath()
{
	return uiTrue;
}

uiBool UIPath_sdl::AbortPath()
{
	return uiTrue;
}

uiBool UIPath_sdl::AddLine(int x1, int y1, int x2, int y2)
{
	return uiTrue;
}

uiBool UIPath_sdl::AddLines(CDuiPoint *points, int count)
{
	return uiTrue;
}

//////////////////////////////////////////////////////////////////////////
//
//
UIBitmap_sdl::UIBitmap_sdl()
{
	m_surface = NULL;
	m_pDataBits = NULL;
	m_nWidth = 0;
	m_nHeight = 0;
}

UIBitmap_sdl::~UIBitmap_sdl()
{
	DeleteAllTextures();

	if (m_surface) { SDL_DestroySurface(m_surface); m_surface = NULL; }
	if (m_pDataBits) { free(m_pDataBits); m_pDataBits = NULL; }
	m_nWidth = 0;
	m_nHeight = 0;
}

void UIBitmap_sdl::DeleteObject()
{
	DeleteAllTextures();

	if (m_surface) { SDL_DestroySurface(m_surface); m_surface = NULL; }
	if (m_pDataBits) { free(m_pDataBits); m_pDataBits = NULL; }
	m_nWidth = 0;
	m_nHeight = 0;
}


uiBool UIBitmap_sdl::CreateFromData(LPBYTE pImage, int width, int height, CDuiColor mask)
{
	DeleteObject();

	m_pDataBits = (BYTE*)malloc(width * height * 4);
	if (pImage)
	{
		memcpy(m_pDataBits, pImage, width * height * 4);
	}
	else
	{
		memset(m_pDataBits, 0, width * height * 4);
	}

	m_nWidth = width;
	m_nHeight = height;

	m_surface = SDL_CreateSurfaceFrom(width, height,
		SDL_PIXELFORMAT_ABGR8888,
		m_pDataBits,
		width * 4);

	return m_surface != NULL;
}

UINT_PTR UIBitmap_sdl::GetHandle()
{
	return (UINT_PTR)m_surface;
}

BYTE* UIBitmap_sdl::GetBits()
{
	return m_pDataBits;
}

int	UIBitmap_sdl::GetWidth()
{
	return m_nWidth;
}

int UIBitmap_sdl::GetHeight()
{
	return m_nHeight;
}

uiBool UIBitmap_sdl::IsAlpha()
{
	return 0;
}

UIBitmap *UIBitmap_sdl::Clone()
{
	UIBitmap_sdl* bmp = NULL;
	return bmp;
}

void UIBitmap_sdl::Clear()
{
	DeleteAllTextures();
}

void UIBitmap_sdl::ClearAlpha(const CDuiRect &rc, int alpha)
{
	DeleteAllTextures();
}

uiBool UIBitmap_sdl::SaveFile(LPCTSTR pstrFileName)
{
	return uiFalse;
}

SDL_Texture* UIBitmap_sdl::GetTexture(SDL_Renderer* pRenderer)
{
	if (!pRenderer || !m_surface) return nullptr;

	// 查找是否已为该渲染器创建过纹理
	auto it = m_textureMap.find(pRenderer);
	if (it != m_textureMap.end()) {
		return it->second;
	}

	// 创建新纹理
	SDL_Texture* texture = SDL_CreateTextureFromSurface(pRenderer, m_surface);
	if (!texture) return nullptr;

	SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
	SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST); // SDL_SCALEMODE_LINEAR);

	// 存入 map
	m_textureMap[pRenderer] = texture;
	return texture;
}

void UIBitmap_sdl::DeleteTexture(SDL_Renderer* pRenderer)
{
	if (!pRenderer) return;
	auto it = m_textureMap.find(pRenderer);
	if (it != m_textureMap.end()) {
		if (it->second) SDL_DestroyTexture(it->second);
		m_textureMap.erase(it);
	}
}

void UIBitmap_sdl::DeleteAllTextures()
{
	for (auto& pair : m_textureMap) {
		if (pair.second) SDL_DestroyTexture(pair.second);
	}
	m_textureMap.clear();
}

//////////////////////////////////////////////////////////////////////////
//
//
UIImage_sdl::UIImage_sdl()
{
	bitmap = UIGlobal::CreateBitmap();
	pBits		= nullptr;
	pSrcBits	= nullptr;;
	nWidth		= 0;
	nHeight		= 0;
	bAlpha		= false;
	bUseHSL		= false;
	delay		= 0;
	bDirty = uiFalse;
	bBindCash = uiFalse;
}

UIImage_sdl::~UIImage_sdl()
{
	//pBits是从::CreateDIBSection搞过来的，不能delete
	//pSrcBits 是HSL色彩转换时分配的，需要delete
	if (pSrcBits) { delete[] pSrcBits; pSrcBits = NULL; }	
	if(bitmap) { bitmap->Release(); };
}

void UIImage_sdl::DeleteObject()
{
	bitmap->DeleteObject();
	if (pSrcBits) { delete[] pSrcBits; pSrcBits = NULL; }
}

} // namespace DuiLib
#endif //#ifdef DUILIB_SDL


