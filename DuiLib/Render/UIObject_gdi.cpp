#include "StdAfx.h"
#include "UIObject_gdi.h"

///////////////////////////////////////////////////////////////////////////////////////
#ifdef DUILIB_WIN32
namespace DuiLib {
//////////////////////////////////////////////////////////////////////////
//
//
UIFont_gdi::UIFont_gdi()
{
	m_hFont = NULL;
	memset(&tm, 0, sizeof(tm));
}

UIFont_gdi::~UIFont_gdi()
{
	if(m_hFont != NULL) { ::DeleteObject(m_hFont); m_hFont = NULL; }
	memset(&tm, 0, sizeof(tm));
}

void UIFont_gdi::DeleteObject()
{
	if(m_hFont != NULL) { ::DeleteObject(m_hFont); m_hFont = NULL; }
	memset(&tm, 0, sizeof(tm));
}

UINT_PTR UIFont_gdi::GetHandle()
{
	return (UINT_PTR)m_hFont;
}

HFONT UIFont_gdi::GetHFONT()
{
	return m_hFont;
}

uiBool UIFont_gdi::CreateDefaultFont()
{
	DeleteObject();

	LOGFONT lf = { 0 };
	::GetObject(::GetStockObject(DEFAULT_GUI_FONT), sizeof(LOGFONT), &lf);

	TFontInfo info;
	info.sFontName = lf.lfFaceName;
	info.iSize = -lf.lfHeight;
	info.bBold = (lf.lfWeight >= FW_BOLD);
	info.bUnderline = (lf.lfUnderline == uiTrue);
	info.bItalic = (lf.lfItalic == uiTrue);

	return CreateFont(info);
}

uiBool UIFont_gdi::CreateFont(const TFontInfo &info)
{
	m_info = info;

	if(m_info.sFontName.IsEmpty())
		return uiFalse;

	LOGFONT lf = { 0 };
	::GetObject(::GetStockObject(DEFAULT_GUI_FONT), sizeof(LOGFONT), &lf);
	if(m_info.sFontName.GetLength() > 0) 
	{
		_tcsncpy(lf.lfFaceName, m_info.sFontName.GetData(), LF_FACESIZE - 1);
		lf.lfFaceName[LF_FACESIZE - 1] = _T('\0');
	}
	lf.lfCharSet = DEFAULT_CHARSET;
	// lfHeight 统一使用负值（字符高度），NULL 路径仅表示没有 DPI 上下文，
	// 不应改变语义，否则与 SetDPI 之后重建的字体高度不一致。
	lf.lfHeight = -m_info.iSize;
	if( m_info.bBold ) lf.lfWeight = FW_BOLD;
	if( m_info.bUnderline ) lf.lfUnderline = uiTrue;
	if( m_info.bItalic ) lf.lfItalic = uiTrue;

	m_hFont = ::CreateFontIndirect(&lf);
	if( m_hFont == NULL ) 
		return uiFalse;

	HDC hDC = ::GetDC(NULL);
	if(hDC != NULL)
	{
		HFONT hOldFont = (HFONT) ::SelectObject(hDC, m_hFont);
		::GetTextMetrics(hDC, &tm);
		::SelectObject(hDC, hOldFont);
		::ReleaseDC(NULL, hDC);
	}
	return uiTrue;
}

UIFont* UIFont_gdi::Clone()
{
	UIFont_gdi *pNewFont	= new UIFont_gdi;
	if(!pNewFont->CreateFont(m_info))
	{
		delete pNewFont; pNewFont = NULL;
	}
	ASSERT(pNewFont);
	return pNewFont;
}

int UIFont_gdi::GetHeight()
{
	return tm.tmHeight;
}

//////////////////////////////////////////////////////////////////////////
//
//
UIPen_gdi::UIPen_gdi()
{
	m_hPen = NULL;
}

UIPen_gdi::~UIPen_gdi() 
{
	if(m_hPen) { ::DeleteObject(m_hPen); m_hPen = NULL; }
}

void UIPen_gdi::DeleteObject()
{
	if(m_hPen) { ::DeleteObject(m_hPen); m_hPen = NULL; }
}

HPEN UIPen_gdi::GetHPEN() const
{
	return m_hPen;
}

uiBool UIPen_gdi::CreatePen(int nStyle, int nWidth, CDuiColor dwColor)
{
	DeleteObject();

	m_nStyle = nWidth;
	m_nWidth = nWidth;
	m_dwColor = dwColor;

	LOGPEN lg;
	lg.lopnColor = dwColor.ToCOLORREF();
	lg.lopnStyle = nStyle;
	lg.lopnWidth.x = nWidth;
	m_hPen = CreatePenIndirect(&lg);
	return m_hPen != NULL;
}

//////////////////////////////////////////////////////////////////////////
//
//
UIBrush_gdi::UIBrush_gdi() 
{
	m_hBrush = NULL;
}

UIBrush_gdi::~UIBrush_gdi() 
{
	if(m_hBrush) { ::DeleteObject(m_hBrush); m_hBrush = NULL; }
}

void UIBrush_gdi::DeleteObject()
{
	if(m_hBrush) { ::DeleteObject(m_hBrush); m_hBrush = NULL; }
}

HBRUSH UIBrush_gdi::GetHBrush() const
{
	return m_hBrush;
}

uiBool UIBrush_gdi::CreateFromHBrush(HBRUSH hBrush)
{
	DeleteObject();
	m_hBrush = (HBRUSH)hBrush;
	return uiTrue;
}

uiBool UIBrush_gdi::CreateSolidBrush(CDuiColor clr)
{
	DeleteObject();
	m_hBrush = ::CreateSolidBrush(clr.ToCOLORREF());
	return m_hBrush != NULL;
}

uiBool UIBrush_gdi::CreateBitmapBrush(UIBitmap *bitmap)
{
	DeleteObject();
	m_hBrush = ::CreatePatternBrush(bitmap->GetHBITMAP());
	return m_hBrush != NULL;
}

//////////////////////////////////////////////////////////////////////////
//
//
UIPath_gdi::UIPath_gdi()
{
	m_hDC = NULL;
	memset(&m_curPoint, 0, sizeof(CDuiPoint));
}

UIPath_gdi::UIPath_gdi(HDC hDC)
{
	m_hDC = hDC;
	memset(&m_curPoint, 0, sizeof(CDuiPoint));
}

UIPath_gdi::~UIPath_gdi()
{
	
}

void UIPath_gdi::DeleteObject()
{
	
}

uiBool UIPath_gdi::Beginpath()
{
	if(m_hDC == NULL) return uiFalse;
	return ::BeginPath(m_hDC);
}

uiBool UIPath_gdi::EndPath()
{
	if(m_hDC == NULL) return uiFalse;
	return ::EndPath(m_hDC);
}

uiBool UIPath_gdi::AbortPath()
{
	if(m_hDC == NULL) return uiFalse;
	return ::AbortPath(m_hDC);
}

uiBool UIPath_gdi::AddLine(int x1, int y1, int x2, int y2)
{
	if(m_hDC == NULL) return uiFalse;
	
	if(m_curPoint.x != x1 && m_curPoint.y != y1)
	{
		CDuiPoint lastPoint;
		::MoveToEx(m_hDC, x1, y1, &lastPoint);
	}
	::LineTo(m_hDC, x2, y2);
	m_curPoint.SetPoint(x2, y2);
	return uiTrue;
}

uiBool UIPath_gdi::AddLines(CDuiPoint *points, int count)
{
	if(m_hDC == NULL) return uiFalse;
	CDuiPoint pt;
	::MoveToEx(m_hDC, points[0].x, points[0].y, &pt);
	for (int i=1; i<count; i++)
	{
		::LineTo(m_hDC, points[i].x, points[i].y);
	}
	::LineTo(m_hDC, points[0].x, points[0].y);
	return uiTrue;
}

//////////////////////////////////////////////////////////////////////////
//
//
UIBitmap_gdi::UIBitmap_gdi()
{
	m_hBitmap = NULL;
	m_pBits = NULL;
	m_nWidth = 0;
	m_nHeight = 0;
	m_bAlphaChannel = uiFalse;
}

UIBitmap_gdi::~UIBitmap_gdi()
{
	if(m_hBitmap != NULL) { ::DeleteObject(m_hBitmap); m_hBitmap = NULL; }
	m_pBits = NULL;
	m_nWidth = 0;
	m_nHeight = 0;
}

void UIBitmap_gdi::DeleteObject()
{
	if(m_hBitmap != NULL) { ::DeleteObject(m_hBitmap); m_hBitmap = NULL; }
	m_pBits = NULL;
	m_nWidth = 0;
	m_nHeight = 0;
}

uiBool UIBitmap_gdi::CreateFromHBitmap(HBITMAP hBitmap)
{
	DeleteObject();
	m_hBitmap = (HBITMAP)hBitmap;

	BITMAP info;
	::GetObject(m_hBitmap, sizeof(info), &info);
	m_pBits = (LPBYTE)info.bmBits;
	m_nWidth = info.bmWidth;
	m_nHeight = info.bmHeight;
	return uiTrue;
}

uiBool UIBitmap_gdi::CreateARGB32Bitmap(HDC hDC, int width, int height, uiBool bFlip)
{
	DeleteObject();
	m_nWidth = width;
	m_nHeight = height;

	BITMAPINFO bmi = { 0 };
	::ZeroMemory(&bmi, sizeof(BITMAPINFO));
	bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmi.bmiHeader.biWidth = width;
	bmi.bmiHeader.biHeight = bFlip? -height : height;
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biBitCount = 32;
	bmi.bmiHeader.biCompression = BI_RGB;
	bmi.bmiHeader.biSizeImage = width * height * sizeof(DWORD);

	m_hBitmap = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, (void **)&m_pBits, NULL, 0);
	return m_hBitmap != NULL;
}

uiBool UIBitmap_gdi::CreateCompatibleBitmap(HDC hDC, int width, int height)
{
	DeleteObject();
	m_nWidth = width;
	m_nHeight = height;

	m_hBitmap = ::CreateCompatibleBitmap(hDC, width, height);
	if(m_hBitmap)
	{
		BITMAP info;
		::GetObject(m_hBitmap, sizeof(info), &info);
		m_pBits = LPBYTE(info.bmBits);
	}
	return m_hBitmap != NULL;
}

uiBool UIBitmap_gdi::CreateFromData(LPBYTE pImage, int width, int height, CDuiColor mask)
{
	if(!CreateARGB32Bitmap(NULL, width, height, uiTrue))
		return uiFalse;

	m_bAlphaChannel = uiFalse;

	//stbi的图像
	//pImage[0], R
	//pImage[1], G
	//pImage[2], B
	//pImage[3], alpha

	//RGBA 转 BGRA
	LPBYTE pDest = m_pBits;
	for( int i = 0; i < width * height; i++ ) 
	{
		pDest[i*4 + 3] = pImage[i*4 + 3];
		if( pDest[i*4 + 3] < 255 )
		{
			pDest[i*4] = (BYTE)(DWORD(pImage[i*4 + 2])*pImage[i*4 + 3]/255);
			pDest[i*4 + 1] = (BYTE)(DWORD(pImage[i*4 + 1])*pImage[i*4 + 3]/255);
			pDest[i*4 + 2] = (BYTE)(DWORD(pImage[i*4])*pImage[i*4 + 3]/255); 
			m_bAlphaChannel = uiTrue;
		}
		else
		{
			pDest[i*4] = pImage[i*4 + 2];
			pDest[i*4 + 1] = pImage[i*4 + 1];
			pDest[i*4 + 2] = pImage[i*4]; 
		}

		if( *(DWORD*)(&pDest[i*4]) == mask.ToARGB() ) {
			pDest[i*4] = (BYTE)0;
			pDest[i*4 + 1] = (BYTE)0;
			pDest[i*4 + 2] = (BYTE)0; 
			pDest[i*4 + 3] = (BYTE)0;
			m_bAlphaChannel = uiTrue;
		}
	}
	return uiTrue;
}

UINT_PTR UIBitmap_gdi::GetHandle()
{
	return (UINT_PTR)m_hBitmap;
}

HBITMAP UIBitmap_gdi::GetHBITMAP()
{
	return m_hBitmap;
}

BYTE* UIBitmap_gdi::GetBits()
{
	return m_pBits;
}

int	UIBitmap_gdi::GetWidth()
{
	return m_nWidth;
}

int UIBitmap_gdi::GetHeight()
{
	return m_nHeight;
}

uiBool UIBitmap_gdi::IsAlpha()
{
	return m_bAlphaChannel;
}

UIBitmap *UIBitmap_gdi::Clone()
{
	UIBitmap_gdi *bmp = new UIBitmap_gdi;
	bmp->CreateFromHBitmap(m_hBitmap);
	return bmp;
}

void UIBitmap_gdi::Clear()
{
	if(m_pBits == NULL || m_hBitmap == NULL)
		return;
	memset(m_pBits, 0, m_nWidth * m_nHeight * sizeof(DWORD));
}

void UIBitmap_gdi::ClearAlpha(const CDuiRect &rc, int alpha)
{
	if (m_pBits == NULL)
		return;

	unsigned int * pBmpBits = (unsigned int *)m_pBits;
	int nTop = MAX(rc.top, 0);
	int nBottom = MIN(rc.bottom, m_nHeight);
	int nLeft = MAX(rc.left, 0);
	int nRight = MIN(rc.right, m_nWidth);
	if (nRight > nLeft)	{
		for (int i = nTop; i < nBottom; ++i) {
			::memset(pBmpBits + i * m_nWidth + nLeft, alpha, (nRight - nLeft) * 4);
		}
	}
}

uiBool UIBitmap_gdi::SaveFile(LPCTSTR pstrFileName)
{
	if(m_hBitmap == NULL) 
		return uiFalse;

	HDC     hDC;
	//当前分辨率下每象素所占字节数
	int     iBits;
	//位图中每象素所占字节数
	WORD     wBitCount;
	//定义调色板大小，     位图中像素字节大小     ，位图文件大小     ，     写入文件字节数
	DWORD     dwPaletteSize=0,   dwBmBitsSize=0,   dwDIBSize=0,   dwWritten=0;
	//位图属性结构
	BITMAP     Bitmap;
	//位图文件头结构
	BITMAPFILEHEADER     bmfHdr;
	//位图信息头结构
	BITMAPINFOHEADER     bi;
	//指向位图信息头结构
	LPBITMAPINFOHEADER     lpbi;
	//定义文件，分配内存句柄，调色板句柄
	HANDLE     fh,   hDib,   hPal,hOldPal=NULL;

	int aa = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + 288 * 352 * 24 / 8;

	//计算位图文件每个像素所占字节数
	hDC  = CreateDC(_T("DISPLAY"),   NULL,   NULL,   NULL);
	iBits  = GetDeviceCaps(hDC,   BITSPIXEL)     *     GetDeviceCaps(hDC,   PLANES);
	DeleteDC(hDC);
	if(iBits <=  1)
		wBitCount = 1;
	else  if(iBits <=  4)
		wBitCount  = 4;
	else if(iBits <=  8)
		wBitCount  = 8;
	else
		wBitCount  = 24;

	GetObject(m_hBitmap,   sizeof(Bitmap),   (LPSTR)&Bitmap);
	bi.biSize= sizeof(BITMAPINFOHEADER);
	bi.biWidth = Bitmap.bmWidth;
	bi.biHeight =  Bitmap.bmHeight;
	bi.biPlanes =  1;
	bi.biBitCount = wBitCount;
	bi.biCompression= BI_RGB;
	bi.biSizeImage = Bitmap.bmWidth * Bitmap.bmHeight * 3;
	bi.biXPelsPerMeter = 0;
	bi.biYPelsPerMeter = 0;
	bi.biClrImportant = 0;
	bi.biClrUsed =  0;

	dwBmBitsSize  = ((Bitmap.bmWidth *wBitCount+31) / 32)*4* Bitmap.bmHeight;

	//为位图内容分配内存
	hDib  = GlobalAlloc(GHND,dwBmBitsSize+dwPaletteSize+sizeof(BITMAPINFOHEADER));
	lpbi  = (LPBITMAPINFOHEADER)GlobalLock(hDib);
	*lpbi  = bi;

	//     处理调色板
	hPal  = GetStockObject(DEFAULT_PALETTE);
	if (hPal)
	{
		hDC  = ::GetDC(NULL);
		hOldPal = ::SelectPalette(hDC,(HPALETTE)hPal, uiFalse);
		RealizePalette(hDC);
	}

	//     获取该调色板下新的像素值
	GetDIBits(hDC,m_hBitmap, 0,(UINT)Bitmap.bmHeight,
		(LPSTR)lpbi+ sizeof(BITMAPINFOHEADER)+dwPaletteSize,
		(BITMAPINFO *)lpbi, DIB_RGB_COLORS);

	//恢复调色板
	if (hOldPal)
	{
		::SelectPalette(hDC,   (HPALETTE)hOldPal,   uiTrue);
		RealizePalette(hDC);
		::ReleaseDC(NULL,   hDC);
	}

	//创建位图文件
	fh  = CreateFile(pstrFileName,   GENERIC_WRITE,0,   NULL,   CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN,   NULL);

	if (fh     ==  INVALID_HANDLE_VALUE)         return     uiFalse;

	//     设置位图文件头
	bmfHdr.bfType  = 0x4D42;     //     "BM"
	dwDIBSize  = sizeof(BITMAPFILEHEADER)+sizeof(BITMAPINFOHEADER)+dwPaletteSize+dwBmBitsSize;
	bmfHdr.bfSize  = dwDIBSize;
	bmfHdr.bfReserved1  = 0;
	bmfHdr.bfReserved2  = 0;
	bmfHdr.bfOffBits  = (DWORD)sizeof(BITMAPFILEHEADER)+(DWORD)sizeof(BITMAPINFOHEADER)+dwPaletteSize;
	//     写入位图文件头
	WriteFile(fh,   (LPSTR)&bmfHdr,   sizeof(BITMAPFILEHEADER),   &dwWritten,   NULL);
	//     写入位图文件其余内容
	WriteFile(fh,   (LPSTR)lpbi,   dwDIBSize - 14,   &dwWritten,   NULL);
	//清除
	GlobalUnlock(hDib);
	GlobalFree(hDib);
	CloseHandle(fh);

	return     uiTrue;
}

//////////////////////////////////////////////////////////////////////////
//
//
UIImage_gdi::UIImage_gdi()
{
	bitmap = new UIBitmap_gdi;
	pBits		= nullptr;
	pSrcBits	= nullptr;;
	nWidth			= 0;
	nHeight			= 0;
	bAlpha		= false;
	bUseHSL		= false;
	delay		= 0;
	bDirty = uiFalse;
	bBindCash = uiFalse;
}

UIImage_gdi::~UIImage_gdi()
{
	//pBits是从::CreateDIBSection搞过来的，不能delete
	//pSrcBits 是HSL色彩转换时分配的，需要delete
	if (pSrcBits) { delete[] pSrcBits; pSrcBits = NULL; }	
	if(bitmap) { bitmap->Release(); };
}

void UIImage_gdi::DeleteObject()
{
	bitmap->DeleteObject();
	if (pSrcBits) { delete[] pSrcBits; pSrcBits = NULL; }
}

uiBool UIImage_gdi::CreateImage(HBITMAP hBitmap, bool bAlpha)
{
	bitmap->CreateFromHBitmap(hBitmap);
	pBits = bitmap->GetBits();
	nWidth = bitmap->GetWidth();
	nHeight = bitmap->GetHeight();
	UIImage_gdi::bAlpha = bAlpha;
	return uiTrue;
}
} // namespace DuiLib
#endif //#ifdef DUILIB_WIN32


