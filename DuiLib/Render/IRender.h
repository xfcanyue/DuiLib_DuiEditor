#ifndef __IRENDER_H__
#define __IRENDER_H__

#pragma once

namespace DuiLib {
/////////////////////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////////////////////
//
enum emRenderEngine
{
	DuiLib_Render_Default,	//默认的，就是原来的模式。
	DuiLib_Render_GdiPlus,	//统一使用Gdiplus绘制
	DuiLib_Render_Cairo,	//使用cairo图像库
	DuiLib_Render_Sdl,		//使用SDL原生
	//DuiLib_Render_Skia,	//使用skia图像库
};

//
enum emUIOBJTYPE
{
	OT_NULL=0,
	OT_HDC,
	OT_FONT,
	OT_PEN,
	OT_BRUSH,
	OT_PATH,
	OT_BITMAP,
	OT_BITMAP_CAIRO,
	OT_BITMAP_PIXBUF,
	OT_BITMAP_SDL,
	OT_IMAGE,
};

class UILIB_API UIObject : public IObjRef
{
public:
	virtual const	emUIOBJTYPE ObjectType() const	= 0;	//{ return OT_NULL; }
	virtual void	DeleteObject()					= 0;
};

//////////////////////////////////////////////////////////////////////////
typedef struct UILIB_API tagFontInfo
{
	tagFontInfo()
	{
		iSize		= 12;
		bBold		= false;
		bUnderline	= false;
		bItalic		= false;
	}
	CDuiString id;
	CDuiString sFontName;
	int			iSize;
	bool		bBold;
	bool		bUnderline;
	bool		bItalic;
} TFontInfo, *LPFontInfo;

class UILIB_API UIFont : public TObjRefImpl<UIObject>
{
protected:
	UIFont();
	virtual ~UIFont() {}
	virtual void OnFinalRelease() override;

public:
	virtual const emUIOBJTYPE ObjectType() const override {  return OT_FONT;  }

	virtual UINT_PTR  GetHandle()		= 0;
	#ifdef DUILIB_WIN32
	virtual HFONT GetHFONT() = 0;
	#endif

	//构造默认字体
	virtual uiBool CreateDefaultFont() = 0;

	//构造字体
	virtual uiBool CreateFont(const TFontInfo &info) = 0;

	//克隆字体
	virtual UIFont* Clone() = 0;

	//获取字体高度
	virtual int GetHeight() = 0;

	//字体信息
	const TFontInfo &GetFontInfo() const { return m_info; }

	CDuiString GetKey();
protected:
	TFontInfo m_info;
	uiBool m_bBindCash;

//////////////////////////////////////////////////////////////////////////
public:
	static CDuiString BuildKey(const TFontInfo &info);
	static CStdRefPtr<UIFont> GetCachedFont(LPCTSTR id);
	static uiBool AddCachedFont(LPCTSTR key, UIFont *pFont);
	static uiBool RemoveCachedFont(const UIFont *pFont);
	static uiBool RemoveCachedFont(LPCTSTR id);
private:
	//所有创建的字体缓存，弱引用，不负责释放。
	static CStdStringPtrMap m_sCashFont; 
};
typedef CStdRefPtr<UIFont> RefUIFont;

class UILIB_API UIFontAttr : public TObjRefImpl<IObjRef>
{
public:
	UIFontAttr();
	UIFontAttr(const UIFontAttr& src);
	UIFontAttr& operator=(const UIFontAttr& src);
	virtual ~UIFontAttr();

	void SetId(LPCTSTR id);
	CDuiString GetId() const;

	void SetFontInfo(const TFontInfo &info);

	RefUIFont GetFont(CPaintManagerUI* pManager);

protected:
	void Clear();
	void CopyFrom(const UIFontAttr& src);
	uiBool Parse(CPaintManagerUI *pMananger);
private:
	TFontInfo m_info;		//原始info
	RefUIFont m_pFont;		//强引用
	CDuiString m_sKey;		//缓存KEY
	uiBool m_bParsed;		//是否已经解析过id;
};
typedef CStdRefPtr<UIFontAttr> RefUIFontAttr;

class UILIB_API UIPen  : public TObjRefImpl<UIObject>
{
protected:
	UIPen();
	virtual ~UIPen() {}

public:
	virtual const emUIOBJTYPE ObjectType() const override { return OT_PEN; }
#ifdef DUILIB_WIN32
	virtual HPEN GetHPEN() const = 0;
#endif

	virtual uiBool CreatePen(int nStyle, int nWidth, CDuiColor dwColor) = 0;

	bool operator == (UIPen &obj) const;

	int GetStyle() const		{ return m_nStyle;	}
	int GetWidth() const		{ return m_nWidth;	}
	CDuiColor GetColor() const		{ return m_dwColor; }
protected:
	int m_nStyle;
	int m_nWidth;
	CDuiColor m_dwColor;
};

class UILIB_API UIBitmap  : public TObjRefImpl<UIObject>
{
protected:
	virtual ~UIBitmap() {}

public:	
	virtual const emUIOBJTYPE ObjectType() const override {  return OT_BITMAP;  }

	//hBitmap由内部释放
#ifdef DUILIB_WIN32
	virtual uiBool CreateFromHBitmap(HBITMAP hBitmap) = 0;

	virtual uiBool CreateARGB32Bitmap(HDC hDC, int width, int height, uiBool bFlip) = 0;

	virtual uiBool CreateCompatibleBitmap(HDC hDC, int width, int height) = 0;
#endif

	virtual uiBool CreateFromData(LPBYTE pImage, int width, int height, CDuiColor mask) = 0;

	virtual UINT_PTR  GetHandle() = 0;
#ifdef DUILIB_WIN32
	virtual HBITMAP GetHBITMAP()	= 0;
#endif
	virtual BYTE* GetBits()			= 0;
	virtual int	GetWidth()			= 0;
	virtual int GetHeight()			= 0;
	virtual uiBool IsAlpha()			= 0;

	virtual UIBitmap *Clone()		= 0;

	virtual void Clear() = 0;

	virtual void ClearAlpha(const CDuiRect &rc, int alpha = 0) = 0;

	virtual uiBool SaveFile(LPCTSTR pstrFileName) = 0;
};

struct UILIB_API TSvgImage
{
	TSvgImage() { width = height = round = 0; }
	int width;
	int height;
	int round;	//svg圆角半径(像素, 0=不圆角)
	CDuiColor fillcolor;	//svg填充颜色
	CDuiColor fillcolor2;	//svg gradient stop 2 (enables fill gradient)
	CDuiColor fillcolor3;	//svg gradient stop 3 (optional, 3-stop gradient)
	CDuiString fillgradient;//svg fill gradient direction: ver/hor/diag, default ver
	CDuiColor strokecolor;  //svg笔画颜色
	CDuiColor strokecolor2;	//svg stroke gradient stop 2 (enables stroke gradient)
	CDuiColor strokecolor3;	//svg stroke gradient stop 3 (optional)
	CDuiString strokegradient;//svg stroke gradient direction: ver/hor/diag, default ver
};

class UILIB_API UIImage : public TObjRefImpl<UIObject>
{
protected:
	virtual ~UIImage() {}
	virtual void OnFinalRelease() override;
public:
	virtual const emUIOBJTYPE ObjectType() const override { return OT_IMAGE; }

	#ifdef DUILIB_WIN32
	virtual uiBool CreateImage(HBITMAP hBitmap, bool bAlpha) = 0;
	#endif

	//载入图像
	uiBool LoadImage(const CUIFile& f, const TSvgImage *svgImg = NULL, CDuiColor mask = CDuiColor(), CPaintManagerUI* pManager = NULL);

	//图像HSL转换
	void AdjustHslImage(bool bUseHSL, short H, short S, short L);

	//从内存中载入图像，支持图像格式：bmp, jpg, png, svg
	virtual uiBool LoadImageFromMemory(const LPBYTE pData, DWORD dwSize, const TSvgImage *svgImg = NULL, CDuiColor mask = CDuiColor(), CPaintManagerUI* pManager = NULL);

	//从内存中载入gif图像, arrImageInfo返回每帧图像， 使用完记得释放arrImageInfo
	virtual bool LoadGifImageFromMemory(const LPBYTE pData, DWORD dwSize, std::vector<CStdRefPtr<UIImage>>& arrImageInfo);

	int GetWidth() const { return nWidth; }
	int GetHeight() const { return nHeight; }

	void SetKey(LPCTSTR key) { UIImage::key = key; }
	void SetDirty(uiBool bDirty) { UIImage::bDirty = bDirty;  }
	uiBool IsDirty() const { return bDirty; }
	void SetBindingImageCash(uiBool bBind) { UIImage::bBindCash = bBind; }
public:
	UIBitmap *bitmap;		//图像数据
	LPBYTE pBits;			//转换HSL时会用到的
	LPBYTE pSrcBits;		//转换HSL时会用到的，保存转换之前的pBits
	int nWidth;				//宽度
	int nHeight;			//高度
	bool bAlpha;			//透明
	bool bUseHSL;			//HSL模式
	CDuiColor dwMask;		//透明色
	int delay;				//gif动画每帧延时
	CDuiString key;			//hash
	uiBool bDirty;			// 标记为脏数据，下次重新载入图片。
	uiBool bBindCash;		// 标记是否加入CPaintManangerUI::s_ImageCash
};
typedef CStdRefPtr<UIImage> RefUIImage;

/////////////////////////////////////////////////////////////////////////////////////
//
//
// 图片属性对象：解析 XML 中的图片属性串（bkimage / foreimage 等），
// 保存原始串、解析结果与缓存键，并按需持有图像实例。
// 控件通过 CStdRefPtr<UIImageAttr> 惰性持有，空属性不分配任何对象。
//
class UILIB_API UIImageAttr : public TObjRefImpl<IObjRef>
{
public:
	UIImageAttr();
	UIImageAttr(const UIImageAttr& src);
	UIImageAttr& operator=(const UIImageAttr& src);
	virtual ~UIImageAttr();

	//原始属性串，如：file='a.png' dest='0,0,100,30' corner='4,4,4,4'
	//注意：字符串中的数值为逻辑值
	void SetAttrString(LPCTSTR sAttr, CPaintManagerUI *pManager);
	CDuiString GetAttrString() const;

	//按当前 DPI 确保属性已解析（属性解析与绘制目标尺寸计算都依赖解析结果）
	void EnsureParsed(CPaintManagerUI* pManager);

	//修正属性，字符串中的数值为逻辑值
	void AppendModifyString(LPCTSTR sAttr, CPaintManagerUI *pManager);
	CDuiString GetModifyString() const;

	//获取图片，rcTarget只用svg图片未显示配置width或height时使用。
	UIImage* GetImage(CPaintManagerUI* pManager, const CDuiRect *rcTarget=NULL);
	//
	void SetImage(RefUIImage pImage, CPaintManagerUI* pManager);

	//缓存键：解析后生成；未设置属性时为空
	const CDuiString& GetKey() const			{ return m_sKey;	}

	void Parse(LPCTSTR sAttrString, CPaintManagerUI* pManager);

	//解析结果（GetImage 解析后有效）
	const CDuiString& GetFileName() const		{ return m_sFileName;	}
	CDuiColor GetMask() const					{ return m_dwMask;		}
	const TSvgImage *GetSvgImg()				{ return &m_svg;		}
	uiBool IsSvgImg() const;
	bool IsHSL() const							{ return m_bHSL;		}

	//绘制参数
	const CDuiRect& GetDest() const				{ return m_rcDest;		}
	const CDuiRect& GetSource() const			{ return m_rcSource;	}
	const CDuiRect& GetCorner() const			{ return m_rcCorner;	}
	const CDuiRect& GetPadding() const			{ return m_rcPadding;	}
	BYTE GetFade() const						{ return m_uFade;		}
	bool IsHole() const							{ return m_bHole;		}
	bool IsTiledX() const						{ return m_bTiledX;		}
	bool IsTiledY() const						{ return m_bTiledY;		}
	UINT GetAlign() const						{ return m_uAlign;		}

	//直接设置绘制参数（像素值，不做 DPI 换算，换算由调用方负责）
	void SetDest(CDuiRect rc)					{ m_rcDest = rc;		}
	void SetSource(CDuiRect rc)					{ m_rcSource = rc;		}
	void SetCorner(CDuiRect rc)					{ m_rcCorner = rc;		}
	void SetPadding(CDuiRect rc)				{ m_rcPadding = rc;		}
	void SetFade(BYTE uFade)					{ m_uFade = uFade;		}
	void SetHole(bool bHole)					{ m_bHole = bHole;		}
	void SetTiledX(bool bTiledX)				{ m_bTiledX = bTiledX;	}
	void SetTiledY(bool bTiledY)				{ m_bTiledY = bTiledY;	}
	void SetAlign(UINT uAlign)					{ m_uAlign = uAlign;	}

private:
	void Clear();
	void CopyFrom(const UIImageAttr& src);
	CDuiString BuildKey(CPaintManagerUI* pManager, const CDuiRect *rcTarget);

	CDuiString m_sAttrString;	//原始属性串
	CDuiString m_sAttrModify;	//修正属性

	CDuiString m_sKey;			//缓存键

	CDuiString m_sFileName;		//DPI 修补后的文件名
	CDuiColor  m_dwMask;		//透明色
	TSvgImage m_svg;
	bool	   m_bHSL;			//HSL 色彩模式

	CDuiRect m_rcDest;			//显示位置（像素）
	CDuiRect m_rcSource;		//源图区域（像素）
	CDuiRect m_rcCorner;		//圆角（像素）
	CDuiRect m_rcPadding;		//外边距（像素）
	BYTE	m_uFade;			//透明度
	bool	m_bHole;			//圆角区域不绘制
	bool	m_bTiledX;			//横向平铺
	bool	m_bTiledY;			//纵向平铺
	UINT	m_uAlign;			//对齐方式

	RefUIImage			m_pImage;	//强引用
	int m_dpi;
};
typedef CStdRefPtr<UIImageAttr> RefUIImageAttr;

//////////////////////////////////////////////////////////////////////////
//
//
class UILIB_API UIBrush  : public TObjRefImpl<UIObject>
{
protected:
	virtual ~UIBrush() {}

public:
	virtual const emUIOBJTYPE ObjectType() const override { return OT_BRUSH; }
#ifdef DUILIB_WIN32
	virtual HBRUSH GetHBrush() const = 0;
#endif

	//hBrush由内部释放
#ifdef DUILIB_WIN32
	virtual uiBool CreateFromHBrush(HBRUSH hBrush) = 0;
#endif

	//用指定的实线初始化画刷
	virtual uiBool CreateSolidBrush(CDuiColor clr) = 0;

	//从位图构造画刷
	virtual uiBool CreateBitmapBrush(UIBitmap *bitmap) = 0;
};

class UILIB_API UIPath  : public TObjRefImpl<UIObject>
{
protected:
	virtual ~UIPath() {}

public:
	virtual const emUIOBJTYPE ObjectType() const override {  return OT_PATH;  }

	//开始定义新的路径 
	virtual uiBool Beginpath()	= 0;

	//结束定义路径
	virtual uiBool EndPath()		= 0;

	//结束定义路径 并且 清理
	virtual uiBool AbortPath()	= 0;

	//由多个线段组成的多边形
	virtual uiBool AddLine(int x1, int y1, int x2, int y2) = 0;

	//由多个点组成的多边形
	virtual uiBool AddLines(CDuiPoint *points, int count) = 0;
};

/////////////////////////////////////////////////////////////////////////////////////
//
//
class UILIB_API UIRender : public IObjRef
{
protected:
	virtual ~UIRender() {}

public:
#ifdef DUILIB_WIN32
	virtual void Init(CPaintManagerUI *pManager, HDC hDC = NULL) = 0;
	virtual void AttachDC(CPaintManagerUI *pManager, HDC hDC) = 0;
	virtual HDC GetDC() = 0;

	virtual void SaveDC() = 0;
	virtual void RestoreDC() = 0;
	virtual CStdRefPtr<UIObject> SelectObject(UIObject *pObject) = 0;
	virtual void RestoreObject(UIObject *pObject = NULL) = 0;
	virtual void RestoreDefaultObject() = 0;
#else
	virtual void Init(CPaintManagerUI* pManager, PVOID pParam) = 0;
	virtual HANDLE GetHandle() = 0;
#endif

	virtual void BeginPaint() {}
	virtual void EndPaint() {}

	virtual bool CloneFrom(UIRender *pSrcRender) = 0;

	virtual UIBitmap *GetBitmap() = 0;

	virtual bool Resize(int width, int height) = 0;
	virtual bool Resize(const CDuiRect &rc) = 0;

	virtual int GetWidth() const = 0;
	virtual int GetHeight() const = 0;

	//擦除当前画布。
	virtual void Clear() = 0;
	virtual void ClearAlpha(const CDuiRect &rc, int alpha = 0) = 0;


	virtual CDuiColor SetPixel(int x, int y, CDuiColor dwColor) = 0;

	//BitBlt (bit block transfer)
	virtual uiBool BitBlt(int x, int y, int nWidth, int nHeight, UIRender *pSrcRender, int xSrc, int ySrc, DWORD dwRop = SRCCOPY ) = 0;
	
	//stretch BitBlt
	virtual uiBool StretchBlt(int x, int y, int nWidth, int nHeight, UIRender *pSrcRender, int xSrc, int ySrc, int nWidthSrc, int nHeightSrc, DWORD dwRop = SRCCOPY) = 0;

	//显示具有透明或半透明像素的位图
	virtual uiBool AlphaBlend(int x, int y, int nWidth, int nHeight, UIRender *pSrcRender, int xSrc, int ySrc, int nWidthSrc, int nHeightSrc, int alpha ) = 0;

	//绘制位图
	virtual void DrawBitmapAlpha(int x, int y, int nWidth, int nHeight, UIBitmap *pUiBitmap, int xSrc, int ySrc, int nWidthSrc, int nHeightSrc, int alpha) = 0;

	//画颜色(填充颜色)
	virtual void DrawColor(const CDuiRect& rc, const CDuiSize &round, CDuiColor color) = 0;

	//画渐变色
	virtual void DrawGradient(const CDuiRect& rc, CDuiColor dwFirst, CDuiColor dwSecond, bool bVertical, int nSteps) = 0;

	//画线  MoveTo(x1, y1)，LineTo(x2, y2)
	virtual void DrawLine(int x1, int y1, int x2, int y2, int nSize, CDuiColor dwPenColor,int nStyle = PS_SOLID) = 0;

	//画边框
	virtual void DrawRect(const CDuiRect& rc, int nSize, CDuiColor dwPenColor,int nStyle = PS_SOLID) = 0;

	//画圆角边框
	virtual void DrawRoundRect(const CDuiRect& rc, int nSize, const CDuiSize &round, CDuiColor dwPenColor,int nStyle = PS_SOLID) = 0;

	//画圆或椭圆
	virtual void DrawEllipse(const CDuiRect& rc, int nSize, CDuiColor dwPenColor, int nStyle = PS_SOLID) = 0;

	//绘制圆弧（椭圆弧）
	//rc: 椭圆的外接矩形
	//fStartAngle: 起始角度（度），0 度位于 3 点钟方向，顺时针为正
	//fSweepAngle: 扫过的角度（度），正值为顺时针，负值为逆时针；为 0 时不绘制，绝对值 >= 360 时绘制整圈
	//nSize: 线宽（像素）
	//dwPenColor: 画笔颜色
	//nStyle: 线型（PS_SOLID、PS_DASH、PS_DOT、PS_DASHDOT、PS_DASHDOTDOT），默认实线
	virtual void DrawArc(const CDuiRect& rc, float fStartAngle, float fSweepAngle, int nSize, CDuiColor dwPenColor, int nStyle = PS_SOLID) = 0;

	//填充圆或椭圆
	virtual void FillEllipse(const CDuiRect& rc, CDuiColor dwColor) = 0;

	//绘制文本
	virtual void DrawText(CDuiRect& rc, LPCTSTR pstrText, CDuiColor dwTextColor, UIFont* pFont, UINT uStyle) = 0;

	//建立路径
	virtual UIPath* CreatePath() = 0;	

	//绘制路径
	virtual uiBool DrawPath(const UIPath* path, int nSize, CDuiColor dwColor) = 0;

	//填充路径
	virtual uiBool FillPath(const UIPath* path, const CDuiColor dwColor) = 0;

	//绘制文字的占用的空间大小
	virtual CDuiSize GetTextSize(LPCTSTR pstrText, UIFont* pFont, UINT uStyle) = 0;

	//////////////////////////////////////////////////////////////////////////
	CPaintManagerUI *GetManager() { return m_pManager; }

	//绘制位图
	void DrawBitmap(UIBitmap *pUiBitmap, const CDuiRect& rc, const CDuiRect& rcPaint, const CDuiRect& rcBmpPart, const CDuiRect& rcCorners, bool bAlpha, BYTE uFade = 255, bool hole = false, bool xtiled = false, bool ytiled = false);

	//画背景色
	void DrawBackColor(const CDuiRect& rc, const CDuiSize &round, CDuiColor dwBackColor, CDuiColor dwBackColor2=CDuiColor(), CDuiColor dwBackColor3=CDuiColor(), bool bVertical=true);

	//画线  MoveTo(rc.left, rc.top)，LineTo(rc.right, rc.bottom)
	void DrawLine(const CDuiRect& rc, int nSize, CDuiColor dwPenColor,int nStyle = PS_SOLID);

	//画边框
	void DrawBorder(const CDuiRect &rcItem, int nBorderSize, CDuiSize szBorderRound, CDuiRect rcBorderSize, CDuiColor dwColor, int nBorderStyle);

	//绘制文本
	void DrawText(CDuiRect& rc, const CDuiRect &rcTextPadding, LPCTSTR pstrText, CDuiColor dwTextColor, UIFont* pFont, UINT uStyle);

	//绘制带背景颜色的文本
	void DrawText(CDuiRect& rc, const CDuiRect &rcTextPadding, LPCTSTR pstrText, CDuiColor dwTextColor, UIFont* pFont, UINT uStyle, CDuiColor dwTextBKColor);

	bool DrawImage(const CDuiRect& rcItem, const CDuiRect& rcPaint, UIImageAttr* pAttr);
protected:
	CPaintManagerUI *m_pManager;
};

/////////////////////////////////////////////////////////////////////////////////////
//
//
class UILIB_API UIClipBase
{
public:
	virtual void GenerateClip(UIRender *pRender, CDuiRect rc) = 0;
	virtual void GenerateRoundClip(UIRender *pRender, CDuiRect rc, CDuiRect rcItem, int roundX, int roundY) = 0;
	virtual void UseOldClipBegin(UIRender *pRender) = 0;
	virtual void UseOldClipEnd(UIRender *pRender) = 0;
};

class UILIB_API UIRenderFactory : public IObjRef
{
protected:
	virtual ~UIRenderFactory() {}
public:
	virtual UIRender *CreateRenderTarget()		= 0;

	virtual UIFont *CreateFont()				= 0;
	virtual UIPen *CreatePen()					= 0;
	virtual UIBitmap *CreateBitmap()			= 0;
	virtual UIBrush *CreateBrush()				= 0;
	virtual UIImage *CreateImage()				= 0;
};

} // namespace DuiLib

#endif // __UIRENDER_H__

