#pragma once

#include "UIlib.h"

#ifdef WIN32

#include "Utils/UIDataExchange.hpp"

#ifndef _LIBPATH_
#define _LIBPATH_(p,f)   p##f
#endif

// Helper macro: concatenate DuiLib and the remaining library name.
#define DUI_LIB_NAME(base) "DuiLib" base

//////////////////////////////////////////////////////////////////////////
#ifdef UILIB_STATIC
#ifdef _M_ARM64EC
#elif defined(_M_ARM64)
#	ifdef _UNICODE
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_arm64usd.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_arm64us.lib")))
#		endif
#	else
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_arm64sd.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_arm64s.lib")))
#		endif
#	endif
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
#	ifdef _UNICODE
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_arm64ud.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_arm64u.lib")))
#		endif
#	else
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_arm64d.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../Lib/" DUI_LIB_NAME("_arm64.lib")))
#		endif
#	endif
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