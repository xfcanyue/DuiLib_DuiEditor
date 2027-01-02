// StdAfx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__E30B2003_188B_4EB4_AB99_3F3734D6CE6C__INCLUDED_)
#define AFX_STDAFX_H__E30B2003_188B_4EB4_AB99_3F3734D6CE6C__INCLUDED_

#pragma once

#ifdef __GNUC__
// 怎么都没找到min，max的头文件-_-
#ifndef min
#define min(a,b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef max
#define max(a,b) (((a) > (b)) ? (a) : (b))
#endif
#endif

#ifndef __FILET__
#define __DUILIB_STR2WSTR(str)	L##str
#define _DUILIB_STR2WSTR(str)	__DUILIB_STR2WSTR(str)
#ifdef _UNICODE
#define __FILET__	_DUILIB_STR2WSTR(__FILE__)
#define __FUNCTIONT__	_DUILIB_STR2WSTR(__FUNCTION__)
#else
#define __FILET__	__FILE__
#define __FUNCTIONT__	__FUNCTION__
#endif
#endif

#define _CRT_SECURE_NO_DEPRECATE

// Remove pointless warning messages
#ifdef _MSC_VER
#pragma warning (disable : 4511) // copy operator could not be generated
#pragma warning (disable : 4512) // assignment operator could not be generated
#pragma warning (disable : 4702) // unreachable code (bugs in Microsoft's STL)
#pragma warning (disable : 4786) // identifier was truncated
#pragma warning (disable : 4996) // function or variable may be unsafe (deprecated)
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS // eliminate deprecation warnings for VS2005
#endif
#endif // _MSC_VER
#ifdef __BORLANDC__
#pragma option -w-8027		   // function not expanded inline
#endif



//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

#ifdef WIN32
// Required for VS 2008 (fails on XP and Win2000 without this fix)
#ifndef _WIN32_WINNT
#define _WIN32_WINNT _WIN32_WINNT_WINXP//0x0501
#endif

#ifndef WINVER                 // Specify that the minimum required platform is Windows 7.
#define WINVER 0x0601          //WIN7
#endif
#define MOUSEEVENTF_FROMTOUCH 0xFF515700

#include <olectl.h>
#endif

#include "UIlib.h"

#define lengthof(x) (sizeof(x)/sizeof(*x))
#ifndef MAX
#define MAX max
#endif
#ifndef MIN
#define MIN min
#endif
#define CLAMP(x,a,b) (MIN(b,MAX(a,x)))

//////////////////////////////////////////////////////////////////////////

// xmake links a separate pugixml target. Existing IDE projects remain header-only.
// DuiLib uses pugixml in char/UTF-8 mode; conversions happen in the XML wrapper.
#ifndef DUILIB_EXTERNAL_PUGIXML
#define PUGIXML_HEADER_ONLY
#endif
#include "../3rd/pugixml/pugixml.hpp"




//////////////////////////////////////////////////////////////////////////
// 
#ifdef DUILIB_WIN32
namespace DuiLib
{
//GdiPlus初始化
#define GDIPLUS_STARTUP_INSTANCE GdiplusStartup::Instance()
class GdiplusStartup
{
public:
	//创建任何Gdiplus对象之前都要先调用一下
	static void Instance()
	{
		static GdiplusStartup obj;
	}
protected:
	GdiplusStartup()
	{
		Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);
	}
	~GdiplusStartup()
	{
		Gdiplus::GdiplusShutdown(gdiplusToken);
	}
private:
	Gdiplus::GdiplusStartupInput gdiplusStartupInput;
	ULONG_PTR gdiplusToken;
};
} // namespace DuiLib
#else
#define GDIPLUS_STARTUP_INSTANCE
#endif //DUILIB_WIN32

#ifdef DUILIB_SDL
#include <SDL3/SDL.h>
#ifdef DUILIB_OHOS
#include <SDL3/SDL_main.h>
#endif
//#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
//#include <SDL3_gfxPrimitives.h>
#	ifdef WIN32
#		ifdef _M_ARM64EC
#		elif defined(_M_ARM64)
#		elif defined(_WIN64)
#			ifdef _DEBUG
#				pragma comment(lib, "../3rd/SDL/VisualC/x64/Debug/SDL3x64_d.lib")
//#				pragma comment(lib, "../3rd/SDL_image/VisualC/x64/Debug/SDL3_image64_d.lib")
#				pragma comment(lib, "../3rd/SDL_ttf/VisualC/x64/Debug/SDL3_ttf64_d.lib")
//#				pragma comment(lib, "../3rd/SDL_gfx/Win32/Debug/SDL3_gfx64_d.lib")
#			else
#				pragma comment(lib, "../3rd/SDL/VisualC/Win32/Debug/SDL3x64.lib")
//#				pragma comment(lib, "../3rd/SDL_image/VisualC/Win32/Debug/SDL3_image64.lib")
#				pragma comment(lib, "../3rd/SDL_ttf/VisualC/Win32/Debug/SDL3_ttf64.lib")
//#				pragma comment(lib, "../3rd/SDL_gfx/Win32/Debug/SDL3_gfx64.lib")
#			endif
#		else
#			ifdef _DEBUG
#				pragma comment(lib, "../3rd/SDL/VisualC/Win32/Debug/SDL3_d.lib")
//#				pragma comment(lib, "../3rd/SDL_image/VisualC/Win32/Debug/SDL3_image_d.lib")
#				pragma comment(lib, "../3rd/SDL_ttf/VisualC/Win32/Debug/SDL3_ttf_d.lib")
//#				pragma comment(lib, "../3rd/SDL_gfx/Win32/Debug/SDL3_gfx_d.lib")
#			else
#				pragma comment(lib, "../3rd/SDL/VisualC/Win32/Debug/SDL3.lib")
//#				pragma comment(lib, "../3rd/SDL_image/VisualC/Win32/Debug/SDL3_image.lib")
#				pragma comment(lib, "../3rd/SDL_ttf/VisualC/Win32/Debug/SDL3_ttf.lib")
//#				pragma comment(lib, "../3rd/SDL_gfx/Win32/Debug/SDL3_gfx.lib")
#			endif
#		endif
#	endif
#endif

#include "Render/UIClipWin32.h"
#include "Render/UIClipSdl.h"

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__E30B2003_188B_4EB4_AB99_3F3734D6CE6C__INCLUDED_)

