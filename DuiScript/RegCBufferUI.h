#pragma once

namespace DuiLib
{

class regCBufferUI
{
protected:
	static void CBufferUI_Construct(CDuiBuffer *obj)
	{
		new (obj) CDuiBuffer();
	}

	static void CBufferUI_Destruct(CDuiBuffer *thisPointer)
	{
		thisPointer->~CDuiBuffer();
	}

	static void CBufferUI_AddStringA(const CDuiString &s, CDuiBuffer &dest)
	{
		CDuiStringA a = s;
		dest.AddStringA(a);
	}

	static void CBufferUI_AddStringW(const CDuiString &s, CDuiBuffer &dest)
	{
		CDuiStringW w = s;
		dest.AddStringW(w);
	}

	static void CBufferUI_AddBuffer(LPBYTE pBits, int len, CDuiBuffer &dest)
	{
		dest.AddBuffer(pBits, len);
	}
public:
	static bool Register(asIScriptEngine *engine)
	{
		int r =0;

		//×¢²áÀà
		r = engine->RegisterObjectType("CBuffer", sizeof(CDuiBuffer), asOBJ_VALUE | asOBJ_APP_CLASS_CDAK); assert( r >= 0 );
		r = engine->RegisterObjectBehaviour("CBuffer", asBEHAVE_CONSTRUCT,  "void f()", asFUNCTION(CBufferUI_Construct), asCALL_CDECL_OBJLAST);  assert( r >= 0 );
		r = engine->RegisterObjectBehaviour("CBuffer", asBEHAVE_DESTRUCT,   "void f()", asFUNCTION(CBufferUI_Destruct),  asCALL_CDECL_OBJLAST); assert( r >= 0 );
		
		//r = engine->RegisterObjectMethod("CDuiBuffer", "LPBYTE GetBuffer()", asMETHOD(CDuiBuffer, GetBuffer), asCALL_THISCALL);  assert( r >= 0 );
		REG_METHOD_FUNPR2("CBuffer", CDuiBuffer, LPBYTE, GetBuffer, () const);
		REG_METHOD_FUNPR2("CBuffer", CDuiBuffer, int, GetLength, () const);
		REG_METHOD_FUNPR2("CBuffer", CDuiBuffer, void, SetMaxBufferSize, (int size));
		REG_METHOD_FUNPR2("CBuffer", CDuiBuffer, bool, SetBufferSize, (int size));
		//REG_METHOD_FUNPR2("CBuffer", CDuiBuffer, void, InitBuffer, (int newBufferSize));
		r = engine->RegisterObjectMethod("CBuffer", "void InitBuffer(int newBufferSize=0)", asMETHODPR(CDuiBuffer, InitBuffer, (int), void), asCALL_THISCALL); assert( r >= 0 );
		REG_METHOD_FUNPR2("CBuffer", CDuiBuffer, void, AddInt, (int n));	
		REG_METHOD_FUNPR2("CBuffer", CDuiBuffer, void, AddByte, (BYTE buffer));
		REG_METHOD_FUNPR2("CBuffer", CDuiBuffer, void, AddByteFromHexString, (CDuiString str));

		r = engine->RegisterObjectMethod("CBuffer", "void AddStringA(string &buf)", asFUNCTIONPR(CBufferUI_AddStringA, (const CDuiString &, CDuiBuffer &), void), asCALL_CDECL_OBJLAST); assert( r >= 0 );
		r = engine->RegisterObjectMethod("CBuffer", "void AddStringW(string &buf)", asFUNCTIONPR(CBufferUI_AddStringW, (const CDuiString &, CDuiBuffer &), void), asCALL_CDECL_OBJLAST); assert( r >= 0 );

		//REG_METHOD_FUNPR2("CBuffer", CDuiBuffer, void, AddBuffer, (LPCVOID buffer, int len));
		r = engine->RegisterObjectMethod("CBuffer", "void AddBuffer(LPBYTE,int)", asFUNCTIONPR(CBufferUI_AddBuffer, (LPBYTE, int, CDuiBuffer&), void), asCALL_CDECL_OBJLAST); assert( r >= 0 );

		REG_METHOD_FUNPR2("CBuffer", CDuiBuffer, void, DeleteBuffer, (int));
		r = engine->RegisterObjectMethod("CBuffer", "void CopyFrom(CBuffer &buf)", asMETHOD(CDuiBuffer, CopyFrom), asCALL_THISCALL);  assert( r >= 0 );
		REG_METHOD_FUNPR2("CBuffer", CDuiBuffer, int, GetMemSize, ());
		REG_METHOD_FUNPR2("CBuffer", CDuiBuffer, BYTE, GetAt, (int n));
		return r >= 0;	
	}
};

} //namespace DuiLib

