#pragma once	

#ifndef __DUISCRIPT_INTERFACE_H__
#define __DUISCRIPT_INTERFACE_H__

#ifdef UILIB_STATIC
#define UISCRIPT_API 
#else
#if defined(UISCRIPT_EXPORTS)
#	if defined(_MSC_VER)
#		define UISCRIPT_API __declspec(dllexport)
#	else
#		define UISCRIPT_API 
#	endif
#else
#	if defined(_MSC_VER)
#		define UISCRIPT_API __declspec(dllimport)
#	else
#		define UISCRIPT_API 
#	endif
#endif
#endif

#include "../angelscript/angelscript/include/angelscript.h"

#define SCRIPT_DEBUG_CONTINUE		1
#define SCRIPT_DEBUG_SETP_INTO		2
#define SCRIPT_DEBUG_SETP_OVER		3
#define SCRIPT_DEBUG_SETP_OUT		4
#define SCRIPT_DEBUG_SETP_CURSOR	5
#define SCRIPT_DEBUG_ABORT			6

typedef enum enumUIScriptMsgType
{
	usMsg_GoToLine			= 0,	//执行到line行
	usMsg_CheckBreakPoint	= 1,	//判断当前行是否需要断点
	usMsg_PrintContext		= 2,	//PrintContext, 通过这个消息获取当前的脚本堆栈内容
	usMsg_Message			= 3,	//输出文本信息
	usMsg_RunBegin			= 4,	//脚本开始运行
	usMsg_RunEnd			= 5,	//脚本正常结束
	usMsg_RunAbort			= 6		//脚本异常结束
}UIScriptMsgType;

typedef struct tagScriptMessage
{
	UIScriptMsgType type; 
	int line;
	bool breakpoint; //从回调函数返回是否断点
	const char *message;
	asIScriptContext *ctx;
}TScriptMessage;
typedef void(CALLBACK *SCRIPTMESSAGECALLBACK)(TScriptMessage *msg, UINT_PTR userdata);

class IScriptHelper
{
public:
	virtual void SetScriptMessageCallBack(SCRIPTMESSAGECALLBACK pFun, UINT_PTR userdata) = 0;
	virtual asIScriptEngine *GetEngine() const = 0;
// 	virtual IScriptContext *CreateContext() = 0;
// 	virtual void ReleaseContext(IScriptContext *ctx) = 0;
	//////////////////////////////////////////////////////////////////////////
	virtual DuiLib::CDuiString AddScriptFile(LPCTSTR pstrFileName, LPCTSTR pstrModuleName=NULL) = 0;
	virtual DuiLib::CDuiString AddScriptCode(LPCTSTR pstrCode, LPCTSTR pstrModuleName=NULL) = 0;
	virtual bool RemoveScript(LPCTSTR pstrModuleName) = 0;
	virtual void RemoveAllScript() = 0;

	virtual bool CompileScript() = 0;

	virtual BOOL IsRunning()			= 0;
	virtual void DebugRun()				= 0;
	virtual BOOL IsCanDebugRun()		= 0;
	virtual void DebugStop()			= 0;
	virtual BOOL IsCanDebugStop()		= 0;
	virtual void DebugStepInto()		= 0;
	virtual BOOL IsCanDebugStepInto()	= 0;
	virtual void DebugStepOver()		= 0;
	virtual BOOL IsCanDebugStepOver()	= 0;
	virtual void DebugStepReturn()		= 0;
	virtual BOOL IsCanDebugStepReturn() = 0;
	virtual void DebugStepCursor()		= 0;
	virtual BOOL IsCanDebugStepCursor() = 0;
};

UISCRIPT_API DuiLib::IScriptManager* __stdcall CreateScriptEngine();
UISCRIPT_API void __stdcall DeleteScriptEngine(DuiLib::IScriptManager *pEngine);

UISCRIPT_API void __stdcall DuiScriptRegister();

typedef IScriptHelper* (__stdcall *CREATE_SCRIPT_HELPER)();
typedef void (__stdcall *DELETE_SCRIPT_HELPER)(IScriptHelper *pHelper);

UISCRIPT_API IScriptHelper* __stdcall CreateScriptHelper();
UISCRIPT_API void __stdcall DeleteScriptHelper(IScriptHelper *pHelper);


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
#ifndef UISCRIPT_EXPORTS

#ifndef _LIBPATH_
#define _LIBPATH_(p,f)   p##f
#endif

// Helper macro: concatenate DuiScript and the remaining library name.
#define UISCRIPT_LIB_NAME(base) "DuiScript" base
//////////////////////////////////////////////////////////////////////////
#ifdef UILIB_STATIC

#if defined(_M_ARM64)
#	ifdef _UNICODE
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_arm64usd.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_arm64us.lib")))
#		endif
#	else
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_arm64sd.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_arm64s.lib")))
#		endif
#	endif
#elif defined(_WIN64)
#	ifdef _UNICODE
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_x64usd.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_x64us.lib")))
#		endif
#	else
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_x64sd.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_x64s.lib")))
#		endif
#	endif
#else
#	ifdef _UNICODE
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_usd.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_us.lib")))
#		endif
#	else
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_sd.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_s.lib")))
#		endif
#	endif
#endif

#else //#ifndef UISCRIPT_EXPORTS

#if defined(_M_ARM64)
#	ifdef _UNICODE
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_arm64ud.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_arm64u.lib")))
#		endif
#	else
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_arm64d.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_arm64.lib")))
#		endif
#	endif
#elif defined(_WIN64)
#	ifdef _UNICODE
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_x64ud.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_x64u.lib")))
#		endif
#	else
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_x64d.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_x64.lib")))
#		endif
#	endif
#else
#	ifdef _UNICODE
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_ud.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_u.lib")))
#		endif
#	else
#		ifdef _DEBUG
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME("_d.lib")))
#		else
#			pragma comment(lib,  _LIBPATH_(__FILE__,   "/../../Lib/" UISCRIPT_LIB_NAME(".lib")))
#		endif
#	endif
#endif

#endif //#ifdef UILIB_STATIC
#endif //#ifndef UILIB_EXPORTS


#endif // __DUISCRIPT_H__
