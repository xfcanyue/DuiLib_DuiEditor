#pragma once

#include "UIlib.h"

#ifdef WIN32

#include "Utils/UIDataExchange.hpp"

#ifndef _LIBPATH_
#define _LIBPATH_(p,f)   p##f
#endif

// 判断 VC 版本：VS2010 或更早时不添加后缀，VS2019+ 添加 "2019"
// #if _MSC_VER >= 1920
//     #define DUI_LIB_SUFFIX "2019"
// #else
//     #define DUI_LIB_SUFFIX ""
// #endif
#define DUI_LIB_SUFFIX ""
// 辅助宏：将 DuiLib 与版本后缀拼接，然后接其余部分
#define DUI_LIB_NAME(base) "DuiLib" DUI_LIB_SUFFIX base

//////////////////////////////////////////////////////////////////////////
#ifdef UILIB_STATIC
#ifdef _M_ARM64EC
#elif defined(_M_ARM64)
#elif defined(_WIN64)
#	ifdef _UNICODE
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_x64usd.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_x64us.lib")))
#		endif
#	else
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_x64sd.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_x64s.lib")))
#		endif
#	endif
#else   // x86 (Win32)
#	ifdef _UNICODE
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_usd.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_us.lib")))
#		endif
#	else
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_sd.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_s.lib")))
#		endif
#	endif
#endif

//////////////////////////////////////////////////////////////////////////
#else   // 动态库 (非 UILIB_STATIC)

#ifdef _M_ARM64EC
#elif defined(_M_ARM64)
#elif defined(_WIN64)
#	ifdef _UNICODE
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_x64ud.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_x64u.lib")))
#		endif
#	else
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_x64d.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_x64.lib")))
#		endif
#	endif
#else   // x86 (Win32)
#	ifdef _UNICODE
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_ud.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_u.lib")))
#		endif
#	else
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_d.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME(".lib")))
#		endif
#	endif
#endif

//////////////////////////////////////////////////////////////////////////
#endif
#endif