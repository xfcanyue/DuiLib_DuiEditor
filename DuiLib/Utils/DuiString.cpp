#include "StdAfx.h"
#include <wctype.h>

namespace DuiLib
{
// va_copy 兼容：某些旧编译器/标准库里没有提供
#ifndef va_copy
#if defined(__va_copy)
// GCC/Clang 扩展名
#define va_copy(dest, src) __va_copy(dest, src)
#elif defined(_MSC_VER)
// MSVC 中 va_list 本质上是指针（x86: char*, x64: char*），直接赋值可用
#define va_copy(dest, src) ((dest) = (src))
#else
// 兜底：标准未保证，但在常见的平坦 ABI 上可用
#define va_copy(dest, src) ((dest) = (src))
#endif
#endif

/////////////////////////////////////////////////////////////////////////////////////
//
//
struct duistringdata : public ILinkedList
{
	//friend class duistringmem;
protected:
	uiAtomic nRefs;			//引用次数
	int nLength;			// 字符串长度（字符数，不含终止符）；-1 表示未知（已通过 GetBuffer 交出可写指针）
	UINT nAllocLength;		// 分配的缓冲区字节数（池块为 16/32/64/128）
public:
	void AddRef()
	{
		if (IsLock())
			return;
		UIATOMIC_INC(&nRefs);
	}
	uiBool ReleaseRef()
	{
		if (IsLock()) return uiFalse;
		return UIATOMIC_DEC(&nRefs) == 0;
	}
	uiBool IsShared() { return UIATOMIC_GET(&nRefs) > 1; }
	uiBool IsLock() { return UIATOMIC_GET(&nRefs) < 0; }
	void Lock() { UIATOMIC_SET(&nRefs, -1); }
	void SetAllocLength(int nAlloc) { nAllocLength = nAlloc;}
	int GetAllocLength() { return nAllocLength; }
	int GetLength() const		{ return nLength; }
	void SetLength(int n)		{ nLength = n; }
	LPBYTE data()			// TCHAR* to managed data
	{ return LPBYTE(this+1); }
};

//////////////////////////////////////////////////////////////////////////
class duistringmem
{
public:
	duistringmem()
	{
		m_nextCount16	= 128;
		m_nextCount32	= 128;
		m_nextCount64	= 64;
		m_nextCount128	= 32;
		MakeEmptyString();
#ifdef _DEBUG
//			OutputDebugStringA("construct duistringmem\r\n");
#endif
	}

	~duistringmem()
	{
		for (int i=0; i<m_listMem.GetSize(); i++)
		{
			free( (BYTE*)m_listMem[i] );
		}
		free((BYTE* )m_pEmptyString);
#ifdef _DEBUG
//			OutputDebugStringA("destroy duistringmem\r\n");
#endif
	}

	 //分配字符串内存，strlength 为字节数：(字符串长度 + 1) * sizeof(uichar)
	duistringdata *Alloc(int strlength)
	{
		CDuiInnerLock lock(&m_lock);
		duistringdata *s = NULL;
		if(strlength <= 16)
		{
			s = MakeStringData(m_list16, 16, m_nextCount16);
		}
		else if(strlength <= 32)
		{
			s = MakeStringData(m_list32, 32, m_nextCount32);
		}
		else if(strlength <= 64)
		{
			s = MakeStringData(m_list64, 64, m_nextCount64);
		}
		else if(strlength <= 128)
		{
			s = MakeStringData(m_list128, 128, m_nextCount128);
		}
		else
		{
			int memsize = sizeof(duistringdata) + strlength;
			s = (duistringdata *)malloc(memsize);
			if(!s) return nullptr;
			memset(static_cast<void*>(s), 0, memsize);
			s->SetAllocLength(strlength);				
		}

		ASSERT(s);
		if(s)
		{
			s->SetLength(0);
			s->AddRef();
		}
		return s;
	}

	void Free(duistringdata *s)
	{
		if(s->IsLock())
			return;

		if(s == m_pEmptyString)
		{
			//空字符串不处理
		}
		else if(s->GetAllocLength() <= 16)
		{
			RecoverStringData(m_list16, 16, s);
		}
		else if(s->GetAllocLength() <= 32)
		{
			RecoverStringData(m_list32, 32, s);
		}
		else if(s->GetAllocLength() <= 64)
		{
			RecoverStringData(m_list64, 64, s);
		}
		else if(s->GetAllocLength() <= 128)
		{
			RecoverStringData(m_list128, 128, s);
		}
		else
		{
			CDuiInnerLock lock(&m_lock);
			if(s->ReleaseRef())
				free((BYTE *)s);
		}
	}

	LPBYTE GetEmptyString()
	{
		return m_pEmptyString->data();
	}
protected:
	void MakeEmptyString()
	{
		int memsize = sizeof(duistringdata) + 16;
		m_pEmptyString = (duistringdata *)malloc(memsize);
		if(!m_pEmptyString) return;
		memset(static_cast<void*>(m_pEmptyString), 0, memsize);
		m_pEmptyString->SetAllocLength(16);
		m_pEmptyString->Lock();
	}

	duistringdata *MakeStringData(CStdLinkList<duistringdata> &listdata, int nAllocLength, int &nMakeCount)
	{
		if(listdata.empty())
		{
			int memsize = sizeof(duistringdata) + nAllocLength;
			BYTE *pBlock = (BYTE *)malloc(memsize * nMakeCount); //每次申请 nMakeCount 个字符串
			if(!pBlock) return nullptr;
			memset(pBlock, 0, memsize * nMakeCount);
			m_listMem.Add(pBlock);

			for (int i=0; i<nMakeCount; i++)
			{
				duistringdata *s = (duistringdata *)(pBlock + (i * memsize));
				s->SetAllocLength(nAllocLength);
				listdata.push_back(s);
			}

			nMakeCount *= 2;

#ifdef _DEBUG
// 				CString ss;
// 				ss.Format(_T("分配字符串内存池，长度=%d, 个数=%d。\r\n"), strlength, nMakeCount);
// 				OutputDebugString(ss);
#endif
		}
#ifdef _DEBUG
		duistringdata *data = listdata.pop_back();
// 			CString ss;
// 			ss.Format(_T("获取字符串(%d), 剩余空闲=%d。\r\n"), strlength, listdata.size());
// 			OutputDebugString(ss);
		return data;
#else
		return listdata.pop_back();
#endif
	}

	void RecoverStringData(CStdLinkList<duistringdata> &listdata, int strlength, duistringdata *s)
	{
		CDuiInnerLock lock(&m_lock);
		if(s->ReleaseRef())
		{
			memset(s->data(), 0, s->GetAllocLength());
			s->SetLength(0);
			listdata.push_back(s);
#ifdef _DEBUG
// 				CString ss;
// 				ss.Format(_T("回收字符串(%d), 剩余空闲=%d。\r\n"), strlength, listdata.size());
// 				OutputDebugString(ss);
#endif
		}
	}
protected:
	CDuiLock m_lock;
	duistringdata *m_pEmptyString;				//空字符串
	CStdPtrArray m_listMem;						//已申请的内存块列表
	CStdLinkList<duistringdata> m_list16;		//空闲的长度为16的字符串列表
	int m_nextCount16;
	CStdLinkList<duistringdata> m_list32;		//空闲的长度为32的字符串列表
	int m_nextCount32;
	CStdLinkList<duistringdata> m_list64;		//空闲的长度为64的字符串列表
	int m_nextCount64;
	CStdLinkList<duistringdata> m_list128;		//空闲的长度为128的字符串列表
	int m_nextCount128;
};

//////////////////////////////////////////////////////////////////////////
class DuiStringMgr
{
public:
	static duistringmem* GetInstance()
	{
		//确保在每个string构造之前构造，确保在每个string析构之后析构
		static duistringmem smem;
		return &smem;
	}

	static duistringdata *GetStringData(const void *pstr)
	{
		return ((duistringdata *)pstr)-1;
	}
};

//////////////////////////////////////////////////////////////////////////
//
//
size_t DuiStringTraitsA::ui_strlen(const char *pstr)							{ return pstr ? ::strlen(pstr) : 0; }
char *DuiStringTraitsA::ui_strchr(char *string, int ch)							{ return ::strchr(string, ch); }
char *DuiStringTraitsA::ui_strrchr(char *string, int ch)						{ return ::strrchr(string, ch); }
char *DuiStringTraitsA::ui_strstr(char *_Str, const char *_SubStr)				{ return ::strstr(_Str, _SubStr); }
char *DuiStringTraitsA::ui_strrstr(char *_Str, const char *_SubStr)				
{ 
	int len = ui_strlen(_Str);
	if(len == 0) 
		return NULL;

	char *cpstart = _Str;
	char *cp = (char *) _Str + len - 1;
	char *s1, *s2;

	if ( !*_SubStr )
		return((char *)_Str);

	while (*cp)
	{
		s1 = cp;
		s2 = (char *) _SubStr;

		while ( *s1 && *s2 && !(*s1-*s2) )
			s1++, s2++;

		if (!*s2)
			return(cp);

		if(cp == cpstart)
			break;

		cp--;
	}

	return(NULL);
}
char *DuiStringTraitsA::ui_strcat(char *dst, const char *src)					{ return ::strcat(dst, src); }
char *DuiStringTraitsA::ui_strncat(char *dst, const char *src, size_t n)		{ return ::strncat(dst, src, n); }
char *DuiStringTraitsA::ui_strcpy(char *dest,const char *source)				{ return ::strcpy(dest, source); }
char *DuiStringTraitsA::ui_strncpy(char *dest,const char *source, size_t count) { return ::strncpy(dest, source, count); }
int DuiStringTraitsA::ui_strcmp (const char *src, const char *dst)				
{ 
	if(!src && !dst) return 0;
	if(!src && dst) return -1;
	if(src && !dst) return 1;
	return ::strcmp(src, dst); 
}

int DuiStringTraitsA::ui_stricmp (const char *src, const char *dst) 
{
	if(!src && !dst) return 0;
	if(!src && dst) return -1;
	if(src && !dst) return 1;
#ifdef WIN32
	return ::stricmp(src, dst); 
#else
	return ::strcasecmp(src, dst);
#endif
}

char *DuiStringTraitsA::ui_strupr(char *&pstr)		
{
	if (!pstr || *pstr == '\0') return pstr;

	duistringdata *mem = DuiStringMgr::GetStringData(pstr);
	if (mem->IsShared() || mem->IsLock())
		EnsureAllocString(pstr, (int)ui_strlen(pstr), sizeof(char));

#ifdef WIN32
	return ::strupr(pstr); 
#else
	char *pTemp = pstr;
	while (*pTemp != '\0')
	{
		if (*pTemp >= 'a' && *pTemp <= 'z') {
			//*src -= 32;
			*pTemp = static_cast<char>(*pTemp - 32);
		}
		pTemp++;
	}
	return pstr;
#endif
}

char *DuiStringTraitsA::ui_strlwr(char *&pstr)		
{
	if (!pstr || *pstr == '\0') return pstr;

	duistringdata *mem = DuiStringMgr::GetStringData(pstr);
	if (mem->IsShared() || mem->IsLock())
		EnsureAllocString(pstr, (int)ui_strlen(pstr), sizeof(char));

#ifdef WIN32
	return ::strlwr(pstr);
#else
	char *pTemp = pstr;
	while (*pTemp != '\0')
	{
		if (*pTemp >= 'A' && *pTemp <= 'Z') {
			*pTemp = static_cast<char>(*pTemp + 32);
		}
		pTemp++;
	}
	return pstr;
#endif
}

int DuiStringTraitsA::ui_atoi(const char *str)		{ return ::atoi(str); }
uiInt64 DuiStringTraitsA::ui_atoi64(const char *str)			
{ 
#ifdef WIN32
	return _atoi64(str);
#else
	return (uiInt64)strtoll(str, NULL, 10);
#endif
}
float DuiStringTraitsA::ui_atof(const char *str)	{ return static_cast<float>(::atof(str)); }
double DuiStringTraitsA::ui_strtod (const char *nptr) { return ::strtod(nptr, 0); }

BYTE DuiStringTraitsA::Char2Hex(char ch)
{
	if(ch>='0' && ch <='9')
		return ch - '0';
	else if(ch >='A' && ch<='F')
		return ch - 'A' + 10;
	else if(ch>='a' && ch<='f')
		return ch - 'a' + 10;
	return 0;
}

uiInt64 DuiStringTraitsA::ui_hextoi64(const char *str)
{
	int len = ui_strlen(str);
	if(len == 0 || len%2 != 0)
		return 0;
	
	uiInt64 ret = 0;
	int i = 0;
	while ( i < len)
	{
		BYTE bt1 = Char2Hex(str[i]);
		BYTE bt2 = Char2Hex(str[i+1]);
		BYTE bt = (bt1 << 4) | bt2;
		ret = (ret << 8) + bt;
		i += 2;
	}
	return ret;
}

void DuiStringTraitsA::ui_tohex(const char *str, char *dst_str)
{
	int nBase = ui_atoi(str);
	sprintf(dst_str, "%02X", nBase);
}

int __cdecl DuiStringTraitsA::formatV(char *&pstr, const char *pstrFormat, va_list Args)
{
#if _MSC_VER <= 1400
	int nLen = 0;
	//空串时 pstr 指向锁定的共享单例，或字符串处于共享状态，
	//必须先分离成可写块；独占块由下面的 while 循环按需要扩容
	{
		duistringdata *mem = DuiStringMgr::GetStringData(pstr);
		if (mem->IsShared() || mem->IsLock())
			EnsureAllocString(pstr, (int)ui_strlen(pstr), sizeof(char));
	}
	while (uiTrue)
	{
		int buffLen = GetBufferLength(pstr) + 1;   // 含终止符的槽位数，供 format 使用
		va_list cpArgs;
		va_copy(cpArgs, Args);
		nLen = format(pstr, buffLen, pstrFormat, cpArgs);
		va_end(cpArgs);
		if (nLen == -1)
		{
			// 旧版 _vsnprintf 缓冲不足时返回 -1，缓冲区内容已被截断并终止，
			// 按实际内容回填长度，避免缓存与内容不一致
			DuiStringMgr::GetStringData(pstr)->SetLength((int)ui_strlen(pstr));
			return -1;
		}
		if (nLen < buffLen)
			break;
		EnsureAllocString(pstr, nLen+1, sizeof(char));
	}
	DuiStringMgr::GetStringData(pstr)->SetLength(nLen);
	return nLen;
#else
	va_list cp;
	va_copy(cp, Args);
	int nLen = format(NULL, 0, pstrFormat, cp);
	va_end(cp);
	if (nLen < 0) return -1;
	EnsureAllocString(pstr, nLen, sizeof(char));
	int nRet = format(pstr, GetBufferLength(pstr) + 1, pstrFormat, Args);   // +1：format 需要含终止符的槽位数
	// 出错时以实际内容为准，避免缓存长度大于真实长度
	DuiStringMgr::GetStringData(pstr)->SetLength(nRet >= 0 ? nRet : (int)ui_strlen(pstr));
	return nRet;
#endif
}

int __cdecl DuiStringTraitsA::format(char *string, size_t count, const char *format, va_list ap) 
{ 
#ifdef WIN32
	return ::_vsnprintf(string, count, format, ap);
#else
	return ::vsnprintf(string, count, format, ap);
#endif
}

void DuiStringTraitsA::bool_to_string(char *string, bool b) 
{ 
	ui_strcpy(string, b ? "true" : "false");
}

void DuiStringTraitsA::int_to_string(char *str, int n)
{
	sprintf(str, "%d", n);
}

void DuiStringTraitsA::int64_to_string(char *str, uiInt64 n)
{
#ifdef _MSC_VER
#if _MSC_VER >= 1800
	sprintf(str, "%lld", n);
#else
	sprintf(str, "%I64d", n);
#endif
#else
	sprintf(str, "%lld", n);
#endif
}

void DuiStringTraitsA::double_to_string(char *str, double s, int base)
{ 
	if(base >= 0) 
	{ 
		char sFormat[32]; 
		sprintf(sFormat, "%%.%df", base); 
		sprintf(str, sFormat, s); 
	}
	else 
	{ 
		sprintf(str, "%f", s); 
	}
}

void DuiStringTraitsA::float_to_string(char *str, float s, int base)
{ 
	if(base >= 0) 
	{ 
		char sFormat[32]; 
		sprintf(sFormat, "%%.%df", base); 
		sprintf(str, sFormat, s); 
	}
	else 
	{ 
		sprintf(str, "%f", s); 
	}
}

void DuiStringTraitsA::assign_bool(char *&pstr, bool val)
{
	EnsureAllocString(pstr, 64, sizeof(char));
	bool_to_string(pstr, val);
	ReleaseBuffer(pstr, -1);
}

void DuiStringTraitsA::assign_int(char *&pstr, int val)
{
	EnsureAllocString(pstr, 64, sizeof(char));
	int_to_string(pstr, val);
	ReleaseBuffer(pstr, -1);
}

void DuiStringTraitsA::assign_int64(char *&pstr, uiInt64 val)
{
	EnsureAllocString(pstr, 64, sizeof(char));
	int64_to_string(pstr, val);
	ReleaseBuffer(pstr, -1);
}

void DuiStringTraitsA::assign_double(char *&pstr, double val, int base)
{
	EnsureAllocString(pstr, 64, sizeof(char));
	double_to_string(pstr, val, base);
	ReleaseBuffer(pstr, -1);
}

void DuiStringTraitsA::assign_float(char *&pstr, float val, int base)
{
	EnsureAllocString(pstr, 64, sizeof(char));
	float_to_string(pstr, val, base);
	ReleaseBuffer(pstr, -1);
}

void DuiStringTraitsA::assign_hex(char *&dst_str, const char *str)
{
	EnsureAllocString(dst_str, 64, sizeof(char));
	ui_tohex(str, dst_str);
	ReleaseBuffer(dst_str, -1);
}

char *DuiStringTraitsA::GetNullString() { return (char *)DuiStringMgr::GetInstance()->GetEmptyString(); }

char *DuiStringTraitsA::MakeNewString(char *&pstr, int nStrLength, int nSizeOfChar)
{
	duistringdata *oldmem = DuiStringMgr::GetStringData(pstr);
	UINT nNeedAlloc = (nStrLength + 1) * nSizeOfChar;

	duistringdata *newdata = DuiStringMgr::GetInstance()->Alloc(nNeedAlloc);
	if (!newdata) return pstr;   // 分配失败返回原指针，调用方自行处理

	int oldLen = GetLength(pstr);
	if (oldLen > 0 && oldLen <= nStrLength) //新分配的字符串短，原来的字符串长，就越界了！！！
	{
		ui_strcpy((char *)newdata->data(), pstr);
		newdata->SetLength(oldLen);
	}

	char *oldptr = pstr;         // 保存旧块的字符串指针
	pstr = (char *)newdata->data();
	return oldptr;               // 返回旧块的可释放指针（调用方用 FreeString 释放）
}

void DuiStringTraitsA::EnsureAllocString(char *&pstr, int nStrLength, int nSizeOfChar)
{
	duistringdata *mem = DuiStringMgr::GetStringData(pstr);
	UINT nNeedAlloc = (nStrLength + 1) * nSizeOfChar;

	// 长度不够/被共享/被锁定 → 新建并自动释放旧块
	if (mem->GetAllocLength() < nNeedAlloc || mem->IsShared() || mem->IsLock())
	{
		char *oldptr = MakeNewString(pstr, nStrLength, nSizeOfChar);
		// 分配失败时 MakeNewString 返回原指针，此时不能释放
		if (oldptr != pstr)
			FreeString(oldptr);
	}
}

void DuiStringTraitsA::FreeString(char *&pstr)
{
	if(pstr)
	{
		duistringdata *data = DuiStringMgr::GetStringData(pstr);
		if(!data->IsLock())
		{
			DuiStringMgr::GetInstance()->Free(data);
			pstr = GetNullString();
		}
	}
}

int DuiStringTraitsA::GetBufferLength(char *pstr)
{
	duistringdata *data = DuiStringMgr::GetStringData(pstr);
	// 返回可容纳的字符数（不含终止符），与 SetBufferLength 的口径一致
	int nCapacity = (int)(data->GetAllocLength() / sizeof(char)) - 1;
	return nCapacity > 0 ? nCapacity : 0;
}

int DuiStringTraitsA::GetLength(const char *pstr)
{
	if (!pstr) return 0;

	duistringdata *data = DuiStringMgr::GetStringData(pstr);
	int nLen = data->GetLength();
	if (nLen >= 0)
		return nLen;

	// 长度未知（缓冲区被外部直接写入过），按需重算但不回填，
	// 避免旧指针继续写入后缓存值失真
	return (int)ui_strlen(pstr);
}

char *DuiStringTraitsA::GetBuffer(char *&pstr, int nMinBufferLength)
{
	int nCapacity = GetBufferLength(pstr);

	// 目标：不缩小现有容量，也不小于入参
	int nNeed = nCapacity;
	if (nMinBufferLength > nNeed) nNeed = nMinBufferLength;
	EnsureAllocString(pstr, nNeed, sizeof(char));

	// 交出可写指针后长度未知，写入完成须调用 ReleaseBuffer
	DuiStringMgr::GetStringData(pstr)->SetLength(-1);
	return pstr;
}

void DuiStringTraitsA::ReleaseBuffer(char *&pstr, int nNewLength)
{
	if (!pstr) return;

	duistringdata *data = DuiStringMgr::GetStringData(pstr);
	if (nNewLength < 0)
	{
		// 未指定长度：按实际内容重算
		data->SetLength((int)ui_strlen(pstr));
		return;
	}

	int nCapacity = GetBufferLength(pstr);
	if (nNewLength > nCapacity) nNewLength = nCapacity;
	pstr[nNewLength] = '\0';
	data->SetLength(nNewLength);
}

void DuiStringTraitsA::Empty(char *&pstr)
{
	duistringdata *data = DuiStringMgr::GetStringData(pstr);
	int nLen = data->GetLength();
	if (nLen < 0)
		nLen = (int)ui_strlen(pstr);
	if (nLen <= 0) return;

	if (data->IsShared() || data->IsLock())
	{
		FreeString(pstr);
		return;
	}
	memset(data->data(), 0, (nLen + 1) * sizeof(char));
	data->SetLength(0);
}

void DuiStringTraitsA::SetAt(char *&pstr, int nIndex, char ch)
{
	int nLen = GetLength(pstr);
	if(nIndex < 0 || nIndex >= nLen)
		return;

	duistringdata *data = DuiStringMgr::GetStringData(pstr);
	if(data->IsShared())
	{
		EnsureAllocString(pstr, nLen, sizeof(char));
	}
	pstr[nIndex] = ch;
}

void DuiStringTraitsA::assign_string(char *&pstr, DuiStringEncoding dst_encoding, const void *src_string, int src_strlength, DuiStringEncoding src_encoding, uiBool bMemString)
{
	if(src_strlength == 0)
	{
		FreeString(pstr);
		return;
	}

	// 自赋值：指针相同（或指向同一底层 buffer），直接返回。
	if(src_string == (const void *)pstr)
		return;

	if(dst_encoding == src_encoding)
	{
		if(bMemString)
		{
			duistringdata *src = DuiStringMgr::GetStringData(src_string);
			FreeString(pstr);
			pstr = (char *)src->data();
			src->AddRef();
			return;
		}

		EnsureAllocString(pstr, src_strlength, sizeof(char));
		ui_strncpy(pstr, (char *)src_string, src_strlength);
		pstr[src_strlength] = '\0';
		DuiStringMgr::GetStringData(pstr)->SetLength(src_strlength);
		return;
	}

	StringConverterUI conv;
	const char *pNewString = NULL;
	if(dst_encoding == duistring_encoding_ansi)
	{
		if(src_encoding == duistring_encoding_ansi)
		{

		}
		else if(src_encoding == duistring_encoding_utf8)
		{
			pNewString = conv.utf8_to_A(src_string, src_strlength);
			assign_string(pstr, dst_encoding, pNewString, ui_strlen(pNewString), duistring_encoding_ansi, uiFalse);
		}
		else if(src_encoding == duistring_encoding_unicode)
		{
			pNewString = conv.W_to_A(src_string, src_strlength);
			assign_string(pstr, dst_encoding, pNewString, ui_strlen(pNewString), duistring_encoding_ansi, uiFalse);
		}
	}
	else if(dst_encoding == duistring_encoding_utf8)
	{
		if(src_encoding == duistring_encoding_ansi)
		{
			pNewString = conv.A_to_utf8(src_string, src_strlength);
			assign_string(pstr, dst_encoding, pNewString, ui_strlen(pNewString), duistring_encoding_utf8, uiFalse);
		}
		else if(src_encoding == duistring_encoding_utf8)
		{

		}
		else if(src_encoding == duistring_encoding_unicode)
		{
			pNewString = conv.W_to_utf8(src_string, src_strlength);
			assign_string(pstr, dst_encoding, pNewString, ui_strlen(pNewString), duistring_encoding_utf8, uiFalse);
		}
	}		
}

void DuiStringTraitsA::append_string(char *&pstr, DuiStringEncoding dst_encoding, const void *src_string, int src_strlength, DuiStringEncoding src_encoding)
{
	if(src_strlength == 0) return;

	// 自引用保护：src_string 与 pstr 指向同一块时，
	// 必须先 MakeNewString 分离旧块但不释放，保证后续整个转换/追加流程中 src_string 始终有效
	char *pSelfOldMem = NULL;
	if (src_string == (const void*)pstr)
	{
		pSelfOldMem = MakeNewString(pstr, GetLength(pstr), sizeof(char));
	}

	// 编码相同，不转换
	if(dst_encoding == src_encoding)
	{
		int oldLen = GetLength(pstr);
		EnsureAllocString(pstr, oldLen + src_strlength, sizeof(char));
		ui_strncat(pstr, (char *)src_string, src_strlength);
		pstr[oldLen + src_strlength] = '\0';
		DuiStringMgr::GetStringData(pstr)->SetLength(oldLen + src_strlength);
		if (pSelfOldMem && pSelfOldMem != pstr) FreeString(pSelfOldMem);
		return;
	}

	StringConverterUI conv;
	const char *pNewString = NULL;

	if(dst_encoding == duistring_encoding_ansi)
	{
		if(src_encoding == duistring_encoding_ansi)
		{
			if (pSelfOldMem && pSelfOldMem != pstr) FreeString(pSelfOldMem);
			return; // 不会走到这里
		}
		else if(src_encoding == duistring_encoding_utf8)
		{
			pNewString = conv.utf8_to_A(src_string, src_strlength);
		}
		else if(src_encoding == duistring_encoding_unicode)
		{
			pNewString = conv.W_to_A(src_string, src_strlength);
		}
	}
	else if(dst_encoding == duistring_encoding_utf8)
	{
		if(src_encoding == duistring_encoding_ansi)
		{
			pNewString = conv.A_to_utf8(src_string, src_strlength);
		}
		else if(src_encoding == duistring_encoding_utf8)
		{
			if (pSelfOldMem && pSelfOldMem != pstr) FreeString(pSelfOldMem);
			return; // 不会走到这里
		}
		else if(src_encoding == duistring_encoding_unicode)
		{
			pNewString = conv.W_to_utf8(src_string, src_strlength);
		}
	}

	if(pNewString)
	{
		int oldLen = GetLength(pstr);
		int newLen = (int)ui_strlen(pNewString);   // 转换后的实际长度
		EnsureAllocString(pstr, oldLen + newLen, sizeof(char));
		ui_strncat(pstr, pNewString, newLen);
		pstr[oldLen + newLen] = '\0';
		DuiStringMgr::GetStringData(pstr)->SetLength(oldLen + newLen);
	}

	if (pSelfOldMem && pSelfOldMem != pstr) FreeString(pSelfOldMem);
}

void DuiStringTraitsA::TrimLeft(char *&pstr)
{
	if (!pstr) return;

	const char *lpsz = pstr;
	while (*lpsz && isspace((unsigned char)*lpsz))
		++lpsz;

	if (lpsz == pstr) return;  // 没有前导空白，不用改

	int newLen = GetLength(pstr) - (int)(lpsz - pstr);
	int nNeedAlloc = newLen + 1;  // 总字节数（含 '\0'）

	// 分配新字符串
	duistringdata *newdata = DuiStringMgr::GetInstance()->Alloc(nNeedAlloc);
	if (!newdata) return;   // 分配失败时保留原串

	memcpy(newdata->data(), lpsz, newLen);
	((char*)newdata->data())[newLen] = '\0';
	newdata->SetLength(newLen);

	// 释放旧数据
	duistringdata *olddata = DuiStringMgr::GetStringData(pstr);
	DuiStringMgr::GetInstance()->Free(olddata);

	pstr = (char*)newdata->data();
}

void DuiStringTraitsA::TrimRight(char *&pstr)
{
	if (!pstr) return;

	int nStrLen = GetLength(pstr);
	int i = nStrLen - 1;
	while (i >= 0 && isspace((unsigned char)pstr[i]))
		--i;

	if (i == nStrLen - 1) return;  // 没有尾部空白

	int newLen = i + 1;
	int nNeedAlloc = newLen + 1;

	duistringdata *data = DuiStringMgr::GetStringData(pstr);
	if (data->IsShared() || data->IsLock()) {
		// 共享或锁定：分配新内存
		duistringdata *newdata = DuiStringMgr::GetInstance()->Alloc(nNeedAlloc);
		if (!newdata) return;   // 分配失败时保留原串

		memcpy(newdata->data(), pstr, newLen);
		((char*)newdata->data())[newLen] = '\0';
		newdata->SetLength(newLen);

		DuiStringMgr::GetInstance()->Free(data);
		pstr = (char*)newdata->data();
	} else {
		// 独占：直接截断
		pstr[newLen] = '\0';
		data->SetLength(newLen);
	}
}

void DuiStringTraitsA::URLEncode(const char *str, char *&dst_str, DuiStringEncoding encoding, uiBool x_www_form_urlencoded)
{
	int srcLen = ui_strlen(str);
	for(int i=0; i<srcLen; i++)
	{
		unsigned char c = str[i];
		if((c >= '0' && c <= '9') || 
			(c >= 'A' && c <= 'Z') ||
			(c >= 'a' && c <= 'z') ||
			c == '-' || c == '_' || c == '.' || c == '~') //直接保留的字符：A-Z a-z 0-9 以及 - _ . ~
		{
			append_string(dst_str, encoding, &c, 1, encoding);
		}
		else if(x_www_form_urlencoded && c == 0x20) //空格，x-www-form-urlencoded环境下 空格转为加号'+'
		{
			append_string(dst_str, encoding, "+", 1, encoding);
		}
		else
		{
			char temp[16];
			sprintf(temp, "%%%02X", c);
			append_string(dst_str, encoding, temp, strlen(temp), encoding);
		}
	}
}

void DuiStringTraitsA::URLDecode(const char *str, char *&dst_str, DuiStringEncoding encoding, uiBool x_www_form_urlencoded)
{
	int srcLen = ui_strlen(str);
	for(int i=0; i<srcLen; i++)
	{
		char c = str[i];
		if(x_www_form_urlencoded && c == '+') //加号'+'，x-www-form-urlencoded环境下 加号转为空格
		{
			append_string(dst_str, encoding, " ", sizeof(char), encoding);
		}
		else if(c != '%')
		{
			append_string(dst_str, encoding, &c, 1, encoding);
		}
		else
		{
			if(i+2 >= srcLen)
				break;
			BYTE bt1 = Char2Hex(str[i+1]);
			BYTE bt2 = Char2Hex(str[i+2]);
			BYTE bt = (bt1 << 4) | bt2;
			append_string(dst_str, encoding, &bt, 1, encoding);
			i += 2;
		}	
	}
}

//////////////////////////////////////////////////////////////////////////
//
//
size_t DuiStringTraitsW::ui_strlen(const wchar_t *pstr)						{ return pstr ? ::wcslen(pstr) : 0; }
wchar_t *DuiStringTraitsW::ui_strchr(wchar_t *string, int ch)				{ return ::wcschr(string, ch); }
wchar_t *DuiStringTraitsW::ui_strrchr(wchar_t *string, int ch)				{ return ::wcsrchr(string, ch); }
wchar_t *DuiStringTraitsW::ui_strstr(wchar_t *_Str, const wchar_t *_SubStr) { return ::wcsstr(_Str, _SubStr); }
wchar_t *DuiStringTraitsW::ui_strrstr(wchar_t *_Str, const wchar_t *_SubStr) 
{ 
	int len = ui_strlen(_Str);
	if(len == 0) 
		return NULL;

	wchar_t *cpstart = _Str;
	wchar_t *cp = (wchar_t *)_Str + len - 1;
	wchar_t *s1, *s2;

	if ( !*_SubStr )
		return((wchar_t *)_Str);

	while (*cp)
	{
		s1 = cp;
		s2 = (wchar_t *) _SubStr;

		while ( *s1 && *s2 && !(*s1-*s2) )
			s1++, s2++;

		if (!*s2)
			return(cp);

		if(cp == cpstart)
			break;

		cp--;
	}

	return(NULL);
}
wchar_t *DuiStringTraitsW::ui_strcat(wchar_t *dst, const wchar_t *src)		{ return ::wcscat(dst, src); }
wchar_t *DuiStringTraitsW::ui_strncat(wchar_t *dst, const wchar_t *src, size_t n)	{ return ::wcsncat(dst, src, n); }
wchar_t *DuiStringTraitsW::ui_strcpy(wchar_t *dest, const wchar_t *source)	{ return ::wcscpy(dest, source); }
wchar_t *DuiStringTraitsW::ui_strncpy(wchar_t *dest, const wchar_t *source, size_t count) { return ::wcsncpy(dest, source, count); }
int DuiStringTraitsW::ui_strcmp(const wchar_t *src, const wchar_t *dst)		
{ 
	if(!src && !dst) return 0;
	if(!src && dst) return -1;
	if(src && !dst) return 1;
	return ::wcscmp(src, dst); 
}
int DuiStringTraitsW::ui_stricmp(const wchar_t *src, const wchar_t *dst) 
{  
	if(!src && !dst) return 0;
	if(!src && dst) return -1;
	if(src && !dst) return 1;
#ifdef WIN32
	return ::wcsicmp(src, dst); 
#else
// 		int f, l;
// 		do
// 		{
// 			if (((f = (wchar_t)(*(dst++))) >= 'A') && (f <= 'Z'))
// 				f -= L'A' - L'a';
// 			if (((l = (wchar_t)(*(src++))) >= L'A') && (l <= L'Z'))
// 				l -= 'A' - 'a';
// 		} while (f && (f == l));
// 		return(f - l);
	int f, l;
	do
	{
		if (((f = (wchar_t)(*(src++))) >= L'A') && (f <= L'Z')) f -= L'A' - L'a';
		if (((l = (wchar_t)(*(dst++))) >= L'A') && (l <= L'Z')) l -= L'A' - L'a';
	} while (f && (f == l));
	return(f - l);
#endif
}

wchar_t *DuiStringTraitsW::ui_strupr(wchar_t *&pstr) 
{
	if (!pstr || *pstr == 0) return pstr;

	duistringdata *mem = DuiStringMgr::GetStringData(pstr);
	if (mem->IsShared() || mem->IsLock())
		EnsureAllocString(pstr, (int)ui_strlen(pstr), sizeof(wchar_t));

#ifdef WIN32
	return ::wcsupr(pstr); 
#else
	wchar_t *pTemp = pstr;
	while (*pTemp != '\0')
	{
		if (*pTemp >= 'a' && *pTemp <= 'z') {
			*pTemp = static_cast<wchar_t>(*pTemp - 32);
		}
		pTemp++;
	}
	return pstr;
#endif
}

wchar_t *DuiStringTraitsW::ui_strlwr(wchar_t *&pstr) 
{
	if (!pstr || *pstr == 0) return pstr;

	duistringdata *mem = DuiStringMgr::GetStringData(pstr);
	if (mem->IsShared() || mem->IsLock())
		EnsureAllocString(pstr, (int)ui_strlen(pstr), sizeof(wchar_t));

#ifdef WIN32
	return ::wcslwr(pstr);
#else
	wchar_t *pTemp = pstr;
	while (*pTemp != '\0')
	{
		if (*pTemp >= 'A' && *pTemp <= 'Z') {
			*pTemp = static_cast<wchar_t>(*pTemp + 32);
		}
		pTemp++;
	}
	return pstr;
#endif
}

int DuiStringTraitsW::ui_atoi(const wchar_t *str) 
{ 
	return (int)wcstol(str, NULL, 10);
}

uiInt64 DuiStringTraitsW::ui_atoi64(const wchar_t *str) 
{ 
#ifdef WIN32
	return (uiInt64)_wcstoi64(str, NULL, 10);
#else
	return (uiInt64)wcstoll(str, NULL, 10);
#endif
}

float DuiStringTraitsW::ui_atof(const wchar_t *str) 
{ 
	return static_cast<float>(::wcstod(str, 0));
}

double DuiStringTraitsW::ui_strtod (const wchar_t *nptr) 
{ 
	return ::wcstod(nptr, 0); 
}

BYTE DuiStringTraitsW::Char2Hex(wchar_t ch)
{
	if(ch>=L'0' && ch <=L'9')
		return ch - L'0';
	else if(ch >=L'A' && ch<=L'F')
		return ch - L'A' + 10;
	else if(ch>=L'a' && ch<=L'f')
		return ch - L'a' + 10;
	return 0;
}

uiInt64 DuiStringTraitsW::ui_hextoi64(const wchar_t *str)
{
	int len = ui_strlen(str);
	if(len == 0 || len%2 != 0)
		return 0;

	uiInt64 ret = 0;
	int i = 0;
	while ( i < len)
	{
		BYTE bt1 = Char2Hex(str[i]);
		BYTE bt2 = Char2Hex(str[i+1]);
		BYTE bt = (bt1 << 4) | bt2;
		ret = (ret << 8) + bt;
		i += 2;
	}
	return ret;
}

void DuiStringTraitsW::ui_tohex(const wchar_t *str, wchar_t *dst_str)
{
	int nBase = ui_atoi(str);
	swprintf(dst_str, 64, L"%02X", nBase);
}

int __cdecl DuiStringTraitsW::formatV(wchar_t *&pstr, const wchar_t *pstrFormat, va_list Args)
{
#if _MSC_VER <= 1400
	int nLen = 0;
	//空串时 pstr 指向锁定的共享单例，或字符串处于共享状态，
	//必须先分离成可写块；独占块由下面的 while 循环按需要扩容
	{
		duistringdata *mem = DuiStringMgr::GetStringData(pstr);
		if (mem->IsShared() || mem->IsLock())
			EnsureAllocString(pstr, (int)ui_strlen(pstr), sizeof(wchar_t));
	}
	while (uiTrue)
	{
		int buffLen = GetBufferLength(pstr) + 1;   // 含终止符的槽位数，供 format 使用
		va_list cpArgs;
		va_copy(cpArgs, Args);
		nLen = format(pstr, buffLen, pstrFormat, cpArgs);
		va_end(cpArgs);
		if (nLen == -1)
		{
			// 旧版 _vsnwprintf 缓冲不足时返回 -1，缓冲区内容已被截断并终止，
			// 按实际内容回填长度，避免缓存与内容不一致
			DuiStringMgr::GetStringData(pstr)->SetLength((int)ui_strlen(pstr));
			return -1;
		}
		if (nLen < buffLen)
			break;
		EnsureAllocString(pstr, nLen+1, sizeof(wchar_t));
	}
	DuiStringMgr::GetStringData(pstr)->SetLength(nLen);
	return nLen;
#else
	va_list cp;
	va_copy(cp, Args);
	int nLen = format(NULL, 0, pstrFormat, cp);
	va_end(cp);
	if (nLen < 0) return -1;
	EnsureAllocString(pstr, nLen, sizeof(wchar_t));
	int nRet = format(pstr, GetBufferLength(pstr) + 1, pstrFormat, Args);   // +1：format 需要含终止符的槽位数
	// 出错时以实际内容为准，避免缓存长度大于真实长度
	DuiStringMgr::GetStringData(pstr)->SetLength(nRet >= 0 ? nRet : (int)ui_strlen(pstr));
	return nRet;
#endif
}

int __cdecl DuiStringTraitsW::format(wchar_t *string, size_t count, const wchar_t *format, va_list ap) 
{ 
#ifdef WIN32
	return ::_vsnwprintf(string, count, format, ap); 
#else
	return ::vswprintf(string, count, format, ap); 
#endif
}

void DuiStringTraitsW::bool_to_string(wchar_t *string, bool b) 
{ 
	ui_strcpy(string, b ? L"true" : L"false");
}

void DuiStringTraitsW::int_to_string(wchar_t *str, int n)
{
	swprintf(str, 64, L"%d", n);
}

void DuiStringTraitsW::int64_to_string(wchar_t *str, uiInt64 n)
{
#ifdef _MSC_VER
#if _MSC_VER >= 1800
	swprintf(str, 64, L"%lld", n);
#else
	swprintf(str, 64, L"%I64d", n);
#endif
#else
	swprintf(str, 64, L"%lld", n);
#endif
}

void DuiStringTraitsW::double_to_string(wchar_t *str, double s, int base)
{ 
	if(base >= 0) 
	{ 
		wchar_t sFormat[32]; 
		swprintf(sFormat, 32, L"%%.%df", base); 
		swprintf(str, 64, sFormat, s); 
	}
	else 
	{ 
		swprintf(str, 64, L"%f", s); 
	}
}

void DuiStringTraitsW::float_to_string(wchar_t *str, float s, int base)
{ 
	if(base >= 0) 
	{ 
		wchar_t sFormat[32]; 
		swprintf(sFormat, 32, L"%%.%df", base); 
		swprintf(str, 64, sFormat, s); 
	}
	else 
	{ 
		swprintf(str, 64, L"%f", s); 
	}
}

//////////////////////////////////////////////////////////////////////////
void DuiStringTraitsW::assign_bool(wchar_t *&pstr, bool val)
{
	EnsureAllocString(pstr, 64, sizeof(wchar_t));
	bool_to_string(pstr, val);
	ReleaseBuffer(pstr, -1);
}

void DuiStringTraitsW::assign_int(wchar_t *&pstr, int val)
{
	EnsureAllocString(pstr, 64, sizeof(wchar_t));
	int_to_string(pstr, val);
	ReleaseBuffer(pstr, -1);
}

void DuiStringTraitsW::assign_int64(wchar_t *&pstr, uiInt64 val)
{
	EnsureAllocString(pstr, 64, sizeof(wchar_t));
	int64_to_string(pstr, val);
	ReleaseBuffer(pstr, -1);
}

void DuiStringTraitsW::assign_double(wchar_t *&pstr, double val, int base)
{
	EnsureAllocString(pstr, 64, sizeof(wchar_t));
	double_to_string(pstr, val, base);
	ReleaseBuffer(pstr, -1);
}

void DuiStringTraitsW::assign_float(wchar_t *&pstr, float val, int base)
{
	EnsureAllocString(pstr, 64, sizeof(wchar_t));
	float_to_string(pstr, val, base);
	ReleaseBuffer(pstr, -1);
}

void DuiStringTraitsW::assign_hex(wchar_t *&dst_str, const wchar_t *str)
{
	EnsureAllocString(dst_str, 64, sizeof(wchar_t));
	ui_tohex(str, dst_str);
	ReleaseBuffer(dst_str, -1);
}

wchar_t *DuiStringTraitsW::GetNullString() { return (wchar_t *)DuiStringMgr::GetInstance()->GetEmptyString(); }

wchar_t *DuiStringTraitsW::MakeNewString(wchar_t *&pstr, int nStrLength, int nSizeOfChar)
{
	duistringdata *oldmem = DuiStringMgr::GetStringData(pstr);
	UINT nNeedAlloc = (nStrLength + 1) * nSizeOfChar;

	duistringdata *newdata = DuiStringMgr::GetInstance()->Alloc(nNeedAlloc);
	if (!newdata) return pstr;   // 分配失败返回原指针，调用方自行处理

	int oldLen = GetLength(pstr);
	if (oldLen > 0 && oldLen <= nStrLength) //新分配的字符串短，原来的字符串长，就越界了！！！
	{
		ui_strcpy((wchar_t *)newdata->data(), pstr);
		newdata->SetLength(oldLen);
	}

	wchar_t *oldptr = pstr;      // 保存旧块的字符串指针
	pstr = (wchar_t *)newdata->data();
	return oldptr;               // 返回旧块的可释放指针（调用方用 FreeString 释放）
}

void DuiStringTraitsW::EnsureAllocString(wchar_t *&pstr, int nStrLength, int nSizeOfChar)
{
	duistringdata *mem = DuiStringMgr::GetStringData(pstr);
	UINT nNeedAlloc = (nStrLength + 1) * nSizeOfChar;

	// 长度不够/被共享/被锁定 → 新建并自动释放旧块
	if (mem->GetAllocLength() < nNeedAlloc || mem->IsShared() || mem->IsLock())
	{
		wchar_t *oldptr = MakeNewString(pstr, nStrLength, nSizeOfChar);
		// 分配失败时 MakeNewString 返回原指针，此时不能释放
		if (oldptr != pstr)
			FreeString(oldptr);
	}
}

void DuiStringTraitsW::FreeString(wchar_t *&pstr)
{
	if(pstr)
	{
		duistringdata *data = DuiStringMgr::GetStringData(pstr);
		if(!data->IsLock())
		{
			DuiStringMgr::GetInstance()->Free(data);
			pstr = GetNullString();
		}
	}
}

int DuiStringTraitsW::GetBufferLength(wchar_t *pstr)
{
	duistringdata *data = DuiStringMgr::GetStringData(pstr);
	// 返回可容纳的字符数（不含终止符），与 SetBufferLength 的口径一致
	int nCapacity = (int)(data->GetAllocLength() / sizeof(wchar_t)) - 1;
	return nCapacity > 0 ? nCapacity : 0;
}

int DuiStringTraitsW::GetLength(const wchar_t *pstr)
{
	if (!pstr) return 0;

	duistringdata *data = DuiStringMgr::GetStringData(pstr);
	int nLen = data->GetLength();
	if (nLen >= 0)
		return nLen;

	// 长度未知（缓冲区被外部直接写入过），按需重算但不回填，
	// 避免旧指针继续写入后缓存值失真
	return (int)ui_strlen(pstr);
}

wchar_t *DuiStringTraitsW::GetBuffer(wchar_t *&pstr, int nMinBufferLength)
{
	int nCapacity = GetBufferLength(pstr);

	// 目标：不缩小现有容量，也不小于入参
	int nNeed = nCapacity;
	if (nMinBufferLength > nNeed) nNeed = nMinBufferLength;
	EnsureAllocString(pstr, nNeed, sizeof(wchar_t));

	// 交出可写指针后长度未知，写入完成须调用 ReleaseBuffer
	DuiStringMgr::GetStringData(pstr)->SetLength(-1);
	return pstr;
}

void DuiStringTraitsW::ReleaseBuffer(wchar_t *&pstr, int nNewLength)
{
	if (!pstr) return;

	duistringdata *data = DuiStringMgr::GetStringData(pstr);
	if (nNewLength < 0)
	{
		// 未指定长度：按实际内容重算
		data->SetLength((int)ui_strlen(pstr));
		return;
	}

	int nCapacity = GetBufferLength(pstr);
	if (nNewLength > nCapacity) nNewLength = nCapacity;
	pstr[nNewLength] = L'\0';
	data->SetLength(nNewLength);
}

void DuiStringTraitsW::Empty(wchar_t *&pstr)
{
	duistringdata *data = DuiStringMgr::GetStringData(pstr);
	int nLen = data->GetLength();
	if (nLen < 0)
		nLen = (int)ui_strlen(pstr);
	if (nLen <= 0) return;

	if (data->IsShared() || data->IsLock())
	{
		FreeString(pstr);
		return;
	}
	memset(data->data(), 0, (nLen + 1) * sizeof(wchar_t));
	data->SetLength(0);
}

void DuiStringTraitsW::SetAt(wchar_t *&pstr, int nIndex, wchar_t ch)
{
	int nLen = GetLength(pstr);
	if(nIndex < 0 || nIndex >= nLen)
		return;

	duistringdata *data = DuiStringMgr::GetStringData(pstr);
	if(data->IsShared())
	{
		EnsureAllocString(pstr, nLen, sizeof(wchar_t));
	}
	pstr[nIndex] = ch;
}

void DuiStringTraitsW::assign_string(wchar_t *&pstr, DuiStringEncoding dst_encoding, const void *src_string, int src_strlength, DuiStringEncoding src_encoding, uiBool bMemString)
{
	if(src_strlength == 0)
	{
		FreeString(pstr);
		return;
	}

	// 自赋值：指针相同（或指向同一底层 buffer），直接返回。
	if(src_string == (const void *)pstr)
		return;

	if(src_encoding == duistring_encoding_ansi)
	{
		StringConverterUI conv;
		const wchar_t *pNewString = conv.A_to_W(src_string, src_strlength);
		assign_string(pstr, dst_encoding, pNewString, ui_strlen(pNewString), duistring_encoding_unicode, uiFalse);
	}
	else if(src_encoding == duistring_encoding_utf8)
	{
		StringConverterUI conv;
		const wchar_t *pNewString = conv.utf8_to_W(src_string, src_strlength);
		assign_string(pstr, dst_encoding, pNewString, ui_strlen(pNewString), duistring_encoding_unicode, uiFalse);
	}
	else if(src_encoding == duistring_encoding_unicode)
	{
		if(bMemString)
		{
			duistringdata *src = DuiStringMgr::GetStringData(src_string);
			FreeString(pstr);
			pstr = (wchar_t *)src->data();
			src->AddRef();
			return;
		}

		EnsureAllocString(pstr, src_strlength, sizeof(wchar_t));
		DuiStringTraitsW::ui_strncpy(pstr, (wchar_t *)src_string, src_strlength);
		pstr[src_strlength] = L'\0';
		DuiStringMgr::GetStringData(pstr)->SetLength(src_strlength);
	}
}

void DuiStringTraitsW::append_string(wchar_t *&pstr, DuiStringEncoding dst_encoding, const void *src_string, int src_strlength, DuiStringEncoding src_encoding)
{
	if(src_strlength == 0) return;

	// 自引用保护：src_string 与 pstr 指向同一块时，
	// 必须先 MakeNewString 分离旧块但不释放，保证后续整个转换/追加流程中 src_string 始终有效
	wchar_t *pSelfOldMem = NULL;
	if (src_string == (const void*)pstr)
	{
		pSelfOldMem = MakeNewString(pstr, GetLength(pstr), sizeof(wchar_t));
	}

	StringConverterUI conv;
	const wchar_t *pNewString = NULL;
	if(src_encoding == duistring_encoding_ansi)
	{
		pNewString = conv.A_to_W(src_string, src_strlength);
	}
	else if(src_encoding == duistring_encoding_utf8)
	{
		pNewString = conv.utf8_to_W(src_string, src_strlength);
	}
	else if(src_encoding == duistring_encoding_unicode)
	{
		pNewString = (const wchar_t *)src_string;
	}	

	if(pNewString)
	{
		int oldLen = GetLength(pstr);
		int newLen = (int)ui_strlen(pNewString);
		EnsureAllocString(pstr, oldLen + newLen, sizeof(wchar_t));
		ui_strncat((wchar_t *)pstr, pNewString, newLen);
		pstr[oldLen + newLen] = L'\0';
		DuiStringMgr::GetStringData(pstr)->SetLength(oldLen + newLen);
	}

	if (pSelfOldMem && pSelfOldMem != pstr) FreeString(pSelfOldMem);
}

void DuiStringTraitsW::TrimLeft(wchar_t *&pstr)
{
	if (!pstr) return;

	const wchar_t *lpsz = pstr;
	while (*lpsz && iswspace(*lpsz))
		++lpsz;

	if (lpsz == pstr) return;

	int newLen = GetLength(pstr) - (int)(lpsz - pstr);
	int nNeedAlloc = (newLen + 1) * sizeof(wchar_t);

	duistringdata *newdata = DuiStringMgr::GetInstance()->Alloc(nNeedAlloc);
	if (!newdata) return;   // 分配失败时保留原串

	memcpy(newdata->data(), lpsz, newLen * sizeof(wchar_t));
	((wchar_t*)newdata->data())[newLen] = L'\0';
	newdata->SetLength(newLen);
	
	duistringdata *olddata = DuiStringMgr::GetStringData(pstr);
	DuiStringMgr::GetInstance()->Free(olddata);

	pstr = (wchar_t*)newdata->data();
}

void DuiStringTraitsW::TrimRight(wchar_t *&pstr)
{
	if (!pstr) return;

	int nStrLen = GetLength(pstr);
	int i = nStrLen - 1;
	while (i >= 0 && iswspace(pstr[i]))
		--i;

	if (i == nStrLen - 1) return;

	int newLen = i + 1;
	int nNeedAlloc = (newLen + 1) * sizeof(wchar_t);

	duistringdata *data = DuiStringMgr::GetStringData(pstr);
	if (data->IsShared() || data->IsLock()) 
	{
		duistringdata *newdata = DuiStringMgr::GetInstance()->Alloc(nNeedAlloc);
		if (!newdata) return;   // 分配失败时保留原串

		memcpy(newdata->data(), pstr, newLen * sizeof(wchar_t));
		((wchar_t*)newdata->data())[newLen] = L'\0';
		newdata->SetLength(newLen);
		
		DuiStringMgr::GetInstance()->Free(data);
		pstr = (wchar_t*)newdata->data();
	} else {
		pstr[newLen] = L'\0';
		data->SetLength(newLen);
	}
}

void DuiStringTraitsW::URLEncode(const wchar_t *str, wchar_t *&dst_str, DuiStringEncoding encoding, uiBool x_www_form_urlencoded)
{
	//转成UTF8再编码
	StringConverterUI conv;
	const char *strutf8 = conv.W_to_utf8(str, ui_strlen(str));

	int srcLen = ::strlen(strutf8);
	for(int i=0; i<srcLen; i++)
	{
		unsigned char c = strutf8[i];
		if((c >= '0' && c <= '9') || 
			(c >= 'A' && c <= 'Z') ||
			(c >= 'a' && c <= 'z') ||
			c == '-' || c == '_' || c == '.' || c == '~') //直接保留的字符：A-Z a-z 0-9 以及 - _ . ~
		{
			append_string(dst_str, encoding, &c, 1, duistring_encoding_utf8);
		}
		else if(x_www_form_urlencoded && c == 0x20) //空格，x-www-form-urlencoded环境下 空格转为加号'+'
		{
			append_string(dst_str, encoding, "+", 1, duistring_encoding_utf8);
		}
		else
		{
			wchar_t temp[16];
			swprintf(temp, 16, L"%%%02X", c);
			append_string(dst_str, encoding, temp, ui_strlen(temp), encoding);
		}
	}
}

void DuiStringTraitsW::URLDecode(const wchar_t *str, wchar_t *&dst_str, DuiStringEncoding encoding, uiBool x_www_form_urlencoded)
{
	//转成UTF8再解码
	StringConverterUI conv;
	const char *strutf8 = conv.W_to_utf8(str, ui_strlen(str));

	std::string strTemp;

	int srcLen = ::strlen(strutf8);
	for(int i=0; i<srcLen; i++)
	{
		unsigned char c = strutf8[i];
		if(x_www_form_urlencoded && c == '+') //加号'+'，x-www-form-urlencoded环境下 加号转为空格
		{
			strTemp += " ";
		}
		else if(c != '%')
		{
			strTemp += c;
		}
		else
		{
			if(i+2 >= srcLen)
				break;
			BYTE bt1 = DuiStringTraitsA::Char2Hex(strutf8[i+1]);
			BYTE bt2 = DuiStringTraitsA::Char2Hex(strutf8[i+2]);
			BYTE bt = (bt1 << 4) | bt2;
			strTemp += (char)bt;
			i += 2;
		}	
	}

	append_string(dst_str, encoding, strTemp.c_str(), strTemp.length(), duistring_encoding_utf8);
}

//////////////////////////////////////////////////////////////////////////
CDuiString UILIB_API operator+(char lpStr, const CDuiString& string2)
{
	CDuiString s(lpStr);
	return s + string2;
}

CDuiString UILIB_API operator+(wchar_t lpStr, const CDuiString& string2)
{
	CDuiString s(lpStr);
	return s + string2;
}

CDuiString UILIB_API operator+(const char *lpStr, const CDuiString& string2)
{
	CDuiString s(lpStr);
	return s + string2;
}

CDuiString UILIB_API operator+(const wchar_t *lpStr, const CDuiString& string2)
{
	CDuiString s(lpStr);
	return s + string2;
}

CDuiString UILIB_API operator+(bool lpStr, const CDuiString& string2)
{
	CDuiString s(lpStr);
	return s + string2;
}
CDuiString UILIB_API operator+(int lpStr, const CDuiString& string2)
{
	CDuiString s(lpStr);
	return s + string2;
}
CDuiString UILIB_API operator+(uiInt64 lpStr, const CDuiString& string2)
{
	CDuiString s(lpStr);
	return s + string2;
}
CDuiString UILIB_API operator+(double lpStr, const CDuiString& string2)
{
	CDuiString s(lpStr,2);
	return s + string2;
}
CDuiString UILIB_API operator+(float lpStr, const CDuiString& string2)
{
	CDuiString s(lpStr,2);
	return s + string2;
}

//////////////////////////////////////////////////////////////////////////
//
//
void CMacroToStringMap::Add(int i, LPCTSTR s)
{
	m_arrString[i] = s;
}

CDuiString CMacroToStringMap::Lookup(int i)
{
	std::map<int, CDuiString>::iterator it = m_arrString.find(i);
	if (it != m_arrString.end())
		return it->second;
	CDuiString str;
	str.Format(_T("[Unknown] = %X"), i);
	return str;
}

UINT CMacroToStringMap::GetSize()
{
	return (UINT)m_arrString.size();
}
//////////////////////////////////////////////////////////////////////////
//
//
CDuiBuffer::CDuiBuffer()
{
	_buffer = NULL;
	_bufferLen = 0;
	m_nMemSize = 0;
	m_nMaxMemSize = 100*1024*1024; //最大100MB

	SetBufferSize(1024);
	InitBuffer();
}

CDuiBuffer::CDuiBuffer(const void *pData, int len)
{
	_buffer = NULL;
	_bufferLen = 0;
	m_nMemSize = 0;
	m_nMaxMemSize = 100*1024*1024; //最大100MB

	SetBufferSize(1024);
	InitBuffer();
	AddBuffer(pData, len);
}

CDuiBuffer::CDuiBuffer(const CDuiBuffer& other)
	: _buffer(NULL), _bufferLen(0), m_nMemSize(0), m_nMaxMemSize(other.m_nMaxMemSize)
{
	if (other._buffer && other._bufferLen > 0 && SetBufferSize(other._bufferLen)) {
		memcpy(_buffer, other._buffer, other._bufferLen);
		_bufferLen = other._bufferLen;
	}
}

CDuiBuffer& CDuiBuffer::operator=(const CDuiBuffer& other)
{
	if (this != &other) 
	{
		// 先释放当前内存
		if (_buffer) {
			free(_buffer);
			_buffer = NULL;
			m_nMemSize = 0;
		}
		m_nMaxMemSize = other.m_nMaxMemSize;
		if (other._buffer && other._bufferLen > 0) {
			if (!SetBufferSize(other._bufferLen)) {
				_bufferLen = 0;
				return *this;
			}
			memcpy(_buffer, other._buffer, other._bufferLen);
			_bufferLen = other._bufferLen;
		} else {
			_bufferLen = 0;
		}
	}
	return *this;
}

CDuiBuffer::~CDuiBuffer()
{
	if(_buffer != NULL) free(_buffer);
	_buffer = NULL;
	_bufferLen = 0;
	m_nMemSize = 0;
	m_nMaxMemSize = 0;
}

LPBYTE CDuiBuffer::GetBuffer() const
{
	return _buffer;
}

int CDuiBuffer::GetLength() const
{
	return _bufferLen;
}

void CDuiBuffer::SetMaxBufferSize(int size)
{
	m_nMaxMemSize = size;
}

bool CDuiBuffer::SetBufferSize(int size)
{
	if (size <= 0) return false;
	if(m_nMemSize < size)
	{
		int newCapacity = m_nMemSize * 2;      // 2倍增长
		if (newCapacity < size) newCapacity = size;
		BYTE *p = (BYTE*)realloc(_buffer, newCapacity);
		if (!p) return false;
		_buffer = p;
		m_nMemSize = newCapacity;
	}
	return true;
}

void CDuiBuffer::InitBuffer(int newBufferSize)
{
	if (newBufferSize > 0)
	{
		if (!SetBufferSize(newBufferSize))
		{
			_bufferLen = 0;
			return;
		}
		ZeroMemory(_buffer, m_nMemSize * sizeof(BYTE));
		_bufferLen = newBufferSize;
	}
	else
	{
		ZeroMemory(_buffer, m_nMemSize * sizeof(BYTE));
		_bufferLen = 0;
	}
}

//插入数字字符串
void CDuiBuffer::AddInt(int n)
{
	char msg[255];
	sprintf(msg, "%d", n);
	AddStringA(msg);
}

void CDuiBuffer::AddByte(BYTE buffer)
{
	AddBuffer(&buffer, 1);
}

void CDuiBuffer::AddByteFromHexString(CDuiString str) //从字符串"10 FF 10 01"构造Byte数组。
{
	CDuiString s;
	for (int i=0; i<str.GetLength(); i++)
	{
		TCHAR ch = str.GetAt(i);
		if( (ch >= _T('0') && ch <= _T('9'))	||
			(ch >= _T('A') && ch <= _T('Z'))	||
			(ch >= _T('a') && ch <= _T('z'))	||
			ch == _T('x')						||
			ch == _T('X')						)
		{
			s.Append(ch);
		}
		else
		{
			if(!s.IsEmpty())
			{
				s.Remove(_T("0x"));
				s.Remove(_T("0X"));
				AddByte((BYTE)s.HexToInt64());
				s.Empty();
			}
		}
	}

	if(!s.IsEmpty())
	{
		s.Remove(_T("0x"));
		s.Remove(_T("0X"));
		AddByte((BYTE)s.HexToInt64());
		s.Empty();
	}
}

void CDuiBuffer::AddString(LPCTSTR str)
{
	AddBuffer(str, _tcslen(str) * sizeof(TCHAR));
}

void CDuiBuffer::AddStringW(const wchar_t* str)
{
	AddBuffer(str, wcslen(str) * sizeof(wchar_t));
}

void CDuiBuffer::AddStringA(const char* msg)
{
	AddBuffer(msg, strlen(msg));
}

void CDuiBuffer::AddBuffer(const void *buffer, int len)
{
	if (buffer == NULL || len <= 0) return;

	int newSize = _bufferLen + len;
	if (newSize < _bufferLen) return; // 长度计算溢出

	if( newSize > m_nMemSize)  
	{
		//超出内存限制，清零buffer
		if(newSize > m_nMaxMemSize && m_nMaxMemSize > 0)
		{
			InitBuffer();
			 if (len > m_nMemSize && !SetBufferSize(len)) return;
		}
		else
		{
			if (!SetBufferSize(newSize)) return;
		}
	}

	memcpy(_buffer+_bufferLen, buffer, len);
	_bufferLen += len;
}

void CDuiBuffer::DeleteBuffer(int len) //需要删除的数据长度, 往左移动
{
	if(len <= 0)	return;

	if(_bufferLen < len)
		len = _bufferLen;

	if(len <= 0)	return;

	int taillen =_bufferLen-len; //剩余的长度
	memcpy(_buffer, _buffer+len, taillen); //往左移动
	ZeroMemory(_buffer+taillen, len); //清空尾部的数据
	_bufferLen -= len;
}

void CDuiBuffer::CopyFrom(CDuiBuffer &buf)
{
	if (&buf == this) return;
	if (!SetBufferSize(buf.m_nMemSize)) return;
	memcpy(_buffer, buf._buffer, buf._bufferLen);
	_bufferLen = buf._bufferLen;
}

int CDuiBuffer::GetMemSize() 
{ 
	return m_nMemSize; 
}

BYTE CDuiBuffer::GetAt(int n)
{
	if( n < 0 || n >= _bufferLen) return 0;
	return _buffer[n];
}

CDuiString CDuiBuffer::FormatString()
{
	CDuiString sRet;
	for (int i=0; i<_bufferLen; i++)
	{
		if(!sRet.IsEmpty()) sRet += _T(" ");
		sRet.AppendFormat(_T("%02X"), _buffer[i]);
	}
	return sRet;
}
//////////////////////////////////////////////////////////////////////////
//
//
StringConverterUI::StringConverterUI()
{
	DuiStringMgr::GetInstance()->GetEmptyString();

	#ifdef WIN32
		m_cp = CP_ACP;
	#elif defined DUILIB_ANDROID
		m_from = "UTF-8";
	#else
		setlocale(LC_ALL, "");
		m_from = nl_langinfo(CODESET);
	#endif // #ifdef WIN32

	_block = NULL;
}

#ifdef WIN32
StringConverterUI::StringConverterUI(UINT codepage)
{
	DuiStringMgr::GetInstance()->GetEmptyString();
	m_cp = codepage;
	_block = NULL;
}
#endif //#ifdef WIN32

StringConverterUI::~StringConverterUI()
{
	Release();
}

LPCTSTR StringConverterUI::A_to_T(const void *buffer, int bufferlen)
{
#ifdef _UNICODE
	return A_to_W(buffer, bufferlen);
#else
	return (LPCTSTR)buffer;
#endif
}

LPCSTR StringConverterUI::T_to_A(const void *buffer, int bufferlen)
{
#ifdef _UNICODE
	return W_to_A(buffer, bufferlen);
#else
	return (LPCSTR)buffer;
#endif
}

LPCTSTR StringConverterUI::W_to_T(const void *buffer, int bufferlen)
{
#ifdef _UNICODE
	return (LPCTSTR)buffer;
#elif defined _UTF8CODE
	return W_to_utf8(buffer, bufferlen);
#else
	return W_to_A(buffer, bufferlen);
#endif
}

LPCWSTR StringConverterUI::T_to_W(const void *buffer, int bufferlen)
{
#ifdef _UNICODE
	return (LPCWSTR)buffer;
#elif defined _UTF8CODE
	return utf8_to_W(buffer, bufferlen);
#else
	return A_to_W(buffer, bufferlen);
#endif
}

LPCTSTR StringConverterUI::utf8_to_T(const void *buffer, int bufferlen)
{
#ifdef _UNICODE
	return utf8_to_W(buffer, bufferlen);
#elif defined _UTF8CODE
	return (LPCSTR)buffer;
#else
	return utf8_to_A(buffer, bufferlen);
#endif
}

LPCSTR StringConverterUI::T_to_utf8(const void *buffer, int bufferlen)
{
#ifdef _UNICODE
	return W_to_utf8(buffer, bufferlen);
#elif defined _UTF8CODE
	return (LPCSTR)buffer;
#else
	return A_to_utf8(buffer, bufferlen);
#endif
}

LPCWSTR StringConverterUI::A_to_W(const void *buffer, int bufferlen)
{
#ifdef WIN32
	int len = ::MultiByteToWideChar(m_cp, 0, (const char *)buffer, bufferlen, NULL, 0);
	Alloc((len+1) * sizeof(wchar_t));
	::MultiByteToWideChar(m_cp, 0, (const char*)buffer, bufferlen, (wchar_t*)_block, len);
	((wchar_t *)_block)[len] = L'\0';   // 显式补终止符
	return (LPCWSTR)_block;
#else
	size_t out_len = 0;
	int input_bytes = bufferlen;
	if (input_bytes < 0) input_bytes = (int)strlen((const char*)buffer);
	if (input_bytes == 0) return (LPCWSTR)DuiStringMgr::GetInstance()->GetEmptyString();

	const char* tocode = (sizeof(wchar_t) == 2) ? "UTF-16LE" : "UTF-32LE";
	if (!iconv_convert(tocode, m_from.c_str(), buffer, input_bytes, out_len))
		return (LPCWSTR)DuiStringMgr::GetInstance()->GetEmptyString();
	return (LPCWSTR)_block;
#endif //WIN32
}

LPCSTR StringConverterUI::W_to_A(const void *buffer, int bufferlen)
{
#ifdef WIN32
	int len = WideCharToMultiByte(m_cp, 0, (const wchar_t *)buffer, bufferlen, NULL, 0, NULL, NULL);
	Alloc((len + 1) * sizeof(char));
	WideCharToMultiByte(m_cp, 0, (const wchar_t*)buffer, bufferlen, (LPSTR)_block, len, NULL, NULL);
	((char *)_block)[len] = '\0';       // 显式补终止符
	return (LPCSTR)_block;
#else
	int input_chars = bufferlen;
	if (input_chars < 0) input_chars = (int)wcslen((const wchar_t*)buffer);
	if (input_chars == 0) return (LPCSTR)DuiStringMgr::GetInstance()->GetEmptyString();

	size_t out_len = 0;
	const char* fromcode = (sizeof(wchar_t) == 2) ? "UTF-16LE" : "UTF-32LE";
	if (!iconv_convert(m_from.c_str(), fromcode, buffer, input_chars * sizeof(wchar_t), out_len))
		return (LPCSTR)DuiStringMgr::GetInstance()->GetEmptyString();
	return (LPCSTR)_block;
#endif //#ifdef WIN32
}

LPCSTR StringConverterUI::A_to_utf8(const void *buffer, int bufferlen)
{
	StringConverterUI conv;
	LPCWSTR wstr = conv.A_to_W(buffer, bufferlen);
	return W_to_utf8(wstr, (int)wcslen(wstr));
}

LPCSTR StringConverterUI::utf8_to_A(const void *buffer, int bufferlen)
{
	StringConverterUI conv;
	LPCWSTR wstr = conv.utf8_to_W(buffer, bufferlen);
	return W_to_A(wstr, (int)wcslen(wstr));
}

LPCSTR StringConverterUI::W_to_utf8(const void *buffer, int bufferlen)
{
#ifdef WIN32
	int len = WideCharToMultiByte(CP_UTF8, 0, (const wchar_t *)buffer, bufferlen, NULL, 0, NULL, NULL);
	Alloc((len + 1) * sizeof(char));
	WideCharToMultiByte(CP_UTF8, 0, (const wchar_t*)buffer, bufferlen, (LPSTR)_block, len, NULL, NULL);
	((char *)_block)[len] = '\0';       // 显式补终止符
	return (LPCSTR)_block;
#else
	int input_chars = bufferlen;
	if (input_chars < 0) input_chars = (int)wcslen((const wchar_t*)buffer);
	if (input_chars == 0) return (LPCSTR)DuiStringMgr::GetInstance()->GetEmptyString();

	size_t out_len = 0;
	const char* fromcode = (sizeof(wchar_t) == 2) ? "UTF-16LE" : "UTF-32LE";
	if (!iconv_convert("UTF-8", fromcode, buffer, input_chars * sizeof(wchar_t), out_len))
		return (LPCSTR)DuiStringMgr::GetInstance()->GetEmptyString();
	return (LPCSTR)_block;
#endif // #ifdef WIN32
}

LPCWSTR StringConverterUI::utf8_to_W(const void *buffer, int bufferlen)
{
#ifdef WIN32
	int len = ::MultiByteToWideChar(CP_UTF8, NULL, (const char *)buffer, bufferlen, NULL, 0);
	Alloc((len + 1) * sizeof(wchar_t));
	::MultiByteToWideChar(CP_UTF8, NULL, (const char *)buffer, bufferlen, (wchar_t *)_block, len);
	((wchar_t *)_block)[len] = L'\0';   // 显式补终止符
#else
	int input_bytes = bufferlen;
	if (input_bytes < 0) input_bytes = (int)strlen((const char*)buffer);
	if (input_bytes == 0) return (LPCWSTR)DuiStringMgr::GetInstance()->GetEmptyString();

	size_t out_len = 0;
	const char* tocode = (sizeof(wchar_t) == 2) ? "UTF-16LE" : "UTF-32LE";
	if (!iconv_convert(tocode, "UTF-8", buffer, input_bytes, out_len))
		return (LPCWSTR)DuiStringMgr::GetInstance()->GetEmptyString();
	return (LPCWSTR)_block;
#endif //  #ifdef WIN32

	return (LPWSTR)_block;
}

void StringConverterUI::Alloc(UINT size)
{
	if(_block)
	{
		duistringdata *data = ((duistringdata *)_block)-1;
		if(data->GetAllocLength() < size)
		{
			DuiStringMgr::GetInstance()->Free(data);
			duistringdata *newdata = DuiStringMgr::GetInstance()->Alloc(size);
			if (!newdata) return;
			_block = (BYTE *)newdata->data();
		}
	}
	else
	{
		duistringdata *newdata = DuiStringMgr::GetInstance()->Alloc(size);
		_block = (BYTE *)newdata->data();
	}

// 		if(_block) Release();
// 		_block = new BYTE[size];
// 		memset(_block, 0, size);
}

void StringConverterUI::Release()
{
	if(_block != NULL)
	{
		duistringdata *data = ((duistringdata *)_block)-1;
		DuiStringMgr::GetInstance()->Free(data);
		_block = NULL;
	}

	//if(_block != NULL) { delete []_block; _block = NULL; }
}

#ifndef WIN32
bool StringConverterUI::iconv_convert(const char* tocode, const char* fromcode,
	const void* input, int input_len, size_t& out_len)
{
	if (!input || input_len <= 0) {
		out_len = 0;
		return true;
	}

	char* output = SDL_iconv_string(tocode, fromcode, (const char*)input, input_len);
	if (!output) { out_len = 0; return false; }

	// 目标编码的元素宽度
	const size_t w = (strstr(tocode, "16") || strstr(tocode, "UCS-2")) ? 2
		: (strstr(tocode, "32") || strstr(tocode, "UCS-4")) ? 4 : 1;

	// 计算真实字节数（不含终止符）
	size_t bytes;
	if (w > 1) {
		const char* p = output;
		while (true) {
			bool zero = true;
			for (size_t i = 0; i < w; ++i) if (p[i]) { zero = false; break; }
			if (zero) break;
			p += w;
		}
		bytes = (size_t)(p - output);
	} else {
		bytes = strlen(output);
	}

	// 复用 _block：容量足够时 Alloc 不分配，_block 保持不变
	Alloc((UINT)(bytes + w));
	if (!_block) { SDL_free(output); out_len = 0; return false; }

	memcpy(_block, output, bytes);
	memset(_block + bytes, 0, w);   // 按元素宽度补终止符
	SDL_free(output);

	out_len = bytes;
	return true;
}
#endif // !WIN32

} // namespace DuiLib


