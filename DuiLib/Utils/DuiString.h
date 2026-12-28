#pragma once
#ifndef __DUISTRING_H__
#define __DUISTRING_H__

#include <vector>
#include <map>

#ifdef __GNUC__

inline int MulDiv(int nNumber, int nNumerator, int nDenominator)
{
	long long x = nNumber;
	x *= nNumerator;
	x = (x + nDenominator - 1) / nDenominator;
	return static_cast<int>(x);
}

inline LPTSTR CharNext(LPCTSTR lpsz)
{
	return (LPTSTR)lpsz + 1;
}
#endif

namespace DuiLib
{
#ifndef DUISTRING_DEFAULT_BASE_RADIX
#define DUISTRING_DEFAULT_BASE_RADIX 2	//DuiString中，float/double转字符串时，默认的小数点长度。
#endif

//////////////////////////////////////////////////////////////////////////
enum DuiStringEncoding
{
	duistring_encoding_auto,
	duistring_encoding_ansi,
	duistring_encoding_unicode,
	duistring_encoding_utf8
};

//////////////////////////////////////////////////////////////////////////
class UILIB_API DuiStringTraitsA
{
public:
	static size_t ui_strlen(const char *pstr);
	static char *ui_strchr(char *string, int ch);
	static char *ui_strrchr(char *string, int ch);
	static char *ui_strstr(char *_Str, const char *_SubStr);
	static char *ui_strrstr(char *_Str, const char *_SubStr);
	static char *ui_strcat(char *dst, const char *src);
	static char *ui_strncat(char *dst, const char *src, size_t n);
	static char *ui_strcpy(char *dest,const char *source);
	static char *ui_strncpy(char *dest,const char *source, size_t count);
	static int ui_strcmp (const char *src, const char *dst);
	static int ui_stricmp (const char *src, const char *dst);
	static char *ui_strupr(char *&pstr);
	static char *ui_strlwr(char *&pstr);
	static int ui_atoi(const char *str);
	static uiInt64 ui_atoi64(const char *str);
	static float ui_atof(const char *str);
	static double ui_strtod (const char *nptr);

	static BYTE Char2Hex(char ch);
	static uiInt64 ui_hextoi64(const char *str);
	static void ui_tohex(const char *str, char *dst_str);

	static int __cdecl formatV(char *&pstr, const char *pstrFormat, va_list ap);
	static int __cdecl format(char *string, size_t count, const char *format, va_list ap);

	static void bool_to_string(char *string, bool b);
	static void int_to_string(char *str, int n);
	static void int64_to_string(char *str, uiInt64 n);
	static void double_to_string(char *str, double s, int base=-1);
	static void float_to_string(char *str, float s, int base=-1);

	//内部使用：分配缓冲区、写入并回填长度
	static void assign_bool(char *&pstr, bool val);
	static void assign_int(char *&pstr, int val);
	static void assign_int64(char *&pstr, uiInt64 val);
	static void assign_double(char *&pstr, double val, int base);
	static void assign_float(char *&pstr, float val, int base);
	static void assign_hex(char *&dst_str, const char *str);

	//////////////////////////////////////////////////////////////////////////
	static char *GetNullString();
	static char *MakeNewString(char *&pstr, int nStrLength, int nSizeOfChar);
	static void EnsureAllocString(char *&pstr, int nStrLength, int nSizeOfChar);
	static void FreeString(char *&pstr);
	static int GetBufferLength(char *pstr);
	static int GetLength(const char *pstr);
	static char *GetBuffer(char *&pstr, int nMinBufferLength);
	static void ReleaseBuffer(char *&pstr, int nNewLength);
	static void Empty(char *&pstr);
	static void SetAt(char *&pstr, int nIndex, char ch);
	static void assign_string(char *&pstr, DuiStringEncoding dst_encoding, const void *src_string, int src_strlength, DuiStringEncoding src_encoding, uiBool bMemString);
	static void append_string(char *&pstr, DuiStringEncoding dst_encoding, const void *src_string, int src_strlength, DuiStringEncoding src_encoding);
	static void TrimLeft(char *&pstr);
	static void TrimRight(char *&pstr);
	static void URLEncode(const char *str, char *&dst_str, DuiStringEncoding encoding, uiBool x_www_form_urlencoded);
	static void URLDecode(const char *str, char *&dst_str, DuiStringEncoding encoding, uiBool x_www_form_urlencoded);
};

class UILIB_API DuiStringTraitsW
{
public:
	static size_t ui_strlen(const wchar_t *pstr);
	static wchar_t *ui_strchr(wchar_t *string, int ch);
	static wchar_t *ui_strrchr(wchar_t *string, int ch);
	static wchar_t *ui_strstr(wchar_t *_Str, const wchar_t *_SubStr);
	static wchar_t *ui_strrstr(wchar_t *_Str, const wchar_t *_SubStr);
	static wchar_t *ui_strcat(wchar_t *dst, const wchar_t *src);
	static wchar_t *ui_strncat(wchar_t *dst, const wchar_t *src, size_t n);
	static wchar_t *ui_strcpy(wchar_t *dest, const wchar_t *source);
	static wchar_t *ui_strncpy(wchar_t *dest, const wchar_t *source, size_t count);
	static int ui_strcmp(const wchar_t *src, const wchar_t *dst);
	static int ui_stricmp(const wchar_t *src, const wchar_t *dst);
	static wchar_t *ui_strupr(wchar_t *&pstr);
	static wchar_t *ui_strlwr(wchar_t *&pstr);
	static int ui_atoi(const wchar_t *str);
	static uiInt64 ui_atoi64(const wchar_t *str);
	static float ui_atof(const wchar_t *str);
	static double ui_strtod (const wchar_t *nptr);

	static BYTE Char2Hex(wchar_t ch);
	static uiInt64 ui_hextoi64(const wchar_t *str);
	static void ui_tohex(const wchar_t *str, wchar_t *dst_str);

	static int __cdecl formatV(wchar_t *&pstr, const wchar_t *pstrFormat, va_list ap);
	static int __cdecl format(wchar_t *string, size_t count, const wchar_t *format, va_list ap);

	static void bool_to_string(wchar_t *string, bool b);
	static void int_to_string(wchar_t *str, int n);
	static void int64_to_string(wchar_t *str, uiInt64 n);
	static void double_to_string(wchar_t *str, double s, int base=-1);
	static void float_to_string(wchar_t *str, float s, int base=-1);

	//内部使用：分配缓冲区、写入并回填长度
	static void assign_bool(wchar_t *&pstr, bool val);
	static void assign_int(wchar_t *&pstr, int val);
	static void assign_int64(wchar_t *&pstr, uiInt64 val);
	static void assign_double(wchar_t *&pstr, double val, int base);
	static void assign_float(wchar_t *&pstr, float val, int base);
	static void assign_hex(wchar_t *&dst_str, const wchar_t *str);

	//////////////////////////////////////////////////////////////////////////
	static wchar_t *GetNullString();
	static wchar_t *MakeNewString(wchar_t *&pstr, int nStrLength, int nSizeOfChar);
	static void EnsureAllocString(wchar_t *&pstr, int nStrLength, int nSizeOfChar);
	static void FreeString(wchar_t *&pstr);
	static int GetBufferLength(wchar_t *pstr);
	static int GetLength(const wchar_t *pstr);
	static wchar_t *GetBuffer(wchar_t *&pstr, int nMinBufferLength);
	static void ReleaseBuffer(wchar_t *&pstr, int nNewLength);
	static void Empty(wchar_t *&pstr);
	static void SetAt(wchar_t *&pstr, int nIndex, wchar_t ch);
	static void assign_string(wchar_t *&pstr, DuiStringEncoding dst_encoding, const void *src_string, int src_strlength, DuiStringEncoding src_encoding, uiBool bMemString);
	static void append_string(wchar_t *&pstr, DuiStringEncoding dst_encoding, const void *src_string, int src_strlength, DuiStringEncoding src_encoding);
	static void TrimLeft(wchar_t *&pstr);
	static void TrimRight(wchar_t *&pstr);
	static void URLEncode(const wchar_t *str, wchar_t *&dst_str, DuiStringEncoding encoding, uiBool x_www_form_urlencoded);
	static void URLDecode(const wchar_t *str, wchar_t *&dst_str, DuiStringEncoding encoding, uiBool x_www_form_urlencoded);
};

template< typename uichar, class DuiTraits, DuiStringEncoding StringEncoding > class DuiStringT;
typedef DuiStringT<wchar_t, DuiStringTraitsW, duistring_encoding_unicode>	CDuiStringW;
typedef DuiStringT<char, DuiStringTraitsA, duistring_encoding_ansi>			CDuiStringA;
typedef DuiStringT<char, DuiStringTraitsA, duistring_encoding_utf8>			CDuiStringUtf8;
#ifdef _UNICODE
typedef CDuiStringW	CDuiString;
#elif defined _UTF8CODE
typedef CDuiStringUtf8	CDuiString;
#else
typedef CDuiStringA	CDuiString;
#endif

/////////////////////////////////////////////////////////////////////////////////////
// DuiStringT模板类
//
template< typename uichar, class DuiTraits, DuiStringEncoding StringEncoding >
class DuiStringT
{
public:
	DuiStringT()									{ m_pstr = DuiTraits::GetNullString();						}
	DuiStringT(char ch)								{ m_pstr = DuiTraits::GetNullString(); Assign(ch);			}
	DuiStringT(wchar_t ch)							{ m_pstr = DuiTraits::GetNullString(); Assign(ch);			}
	DuiStringT(const char *lpsz, int nLen = -1)		{ m_pstr = DuiTraits::GetNullString(); Assign(lpsz, nLen);	}
	DuiStringT(const wchar_t *lpsz, int nLen = -1)	{ m_pstr = DuiTraits::GetNullString(); Assign(lpsz, nLen);	}

	DuiStringT(const CDuiStringA &str)
	{
		m_pstr = DuiTraits::GetNullString();
		DuiTraits::assign_string(m_pstr, StringEncoding, str.toString(), str.GetLength(), str.GetEncoding(), uiTrue);
	}

	DuiStringT(const CDuiStringUtf8 &str)
	{
		m_pstr = DuiTraits::GetNullString();
		DuiTraits::assign_string(m_pstr, StringEncoding, str.toString(), str.GetLength(), str.GetEncoding(), uiTrue);
	}

	DuiStringT(const CDuiStringW &str)
	{
		m_pstr = DuiTraits::GetNullString();
		DuiTraits::assign_string(m_pstr, StringEncoding, str.toString(), str.GetLength(), str.GetEncoding(), uiTrue);
	}

	DuiStringT(bool val)
	{
		m_pstr = DuiTraits::GetNullString();
		Assign(val);
	}

	DuiStringT(int val)
	{
		m_pstr = DuiTraits::GetNullString();
		Assign(val);
	}

	DuiStringT(uiInt64 val)
	{
		m_pstr = DuiTraits::GetNullString();
		Assign(val);
	}

	DuiStringT(double val, int base=DUISTRING_DEFAULT_BASE_RADIX)
	{
		m_pstr = DuiTraits::GetNullString();
		DuiTraits::assign_double(m_pstr, val, base);
	}

	DuiStringT(float val, int base=DUISTRING_DEFAULT_BASE_RADIX)
	{
		m_pstr = DuiTraits::GetNullString();
		DuiTraits::assign_float(m_pstr, val, base);
	}

	~DuiStringT() 
	{ 
		DuiTraits::FreeString(m_pstr); 
	}

	//设置缓冲区长度（字符数，不含终止符）
	void SetBufferLength(int iLength) 
	{ 
		DuiTraits::EnsureAllocString(m_pstr, iLength, sizeof(uichar)); 
	}

	//获取缓冲区可容纳的字符数（不含终止符），返回值可能大于设置的长度
	int GetBufferLength() 
	{ 
		return DuiTraits::GetBufferLength(m_pstr); 
	}

	//返回字符串缓冲区, nMinBufferLength>0时，当前缓冲区小于nMinBufferLength，重新分配缓冲区。
	//写入数据后应调用 ReleaseBuffer() 告知实际长度。
	uichar *GetBuffer(int nMinBufferLength = -1)
	{
		return DuiTraits::GetBuffer(m_pstr, nMinBufferLength);
	}

	//释放缓冲区：nNewLength >= 0 时采用该长度并补终止符；默认按实际内容重算
	void ReleaseBuffer(int nNewLength = -1)
	{
		DuiTraits::ReleaseBuffer(m_pstr, nNewLength);
	}

	void Empty() 
	{ 
		DuiTraits::Empty(m_pstr); 
	}

	int GetLength() const 
	{ 
		return DuiTraits::GetLength(m_pstr); 
	}

	bool IsEmpty() const 
	{ 
		return GetLength() == 0; 
	}

	const uichar *GetData() const 
	{ 
		return m_pstr; 
	}

	void SetAt(int nIndex, uichar ch) 
	{ 
		DuiTraits::SetAt(m_pstr, nIndex, ch); 
	}

	uichar GetAt(int nIndex) const
	{
		if(nIndex < 0 || nIndex >= GetLength())	return 0;
		return m_pstr[nIndex];
	}

	operator const uichar *() const 
	{ 
		return m_pstr; 
	}

	const uichar &operator[] (int nIndex) const 
	{ 
		ASSERT(nIndex>=0 && nIndex<GetLength());
		return m_pstr[nIndex];
	}

	//这个操作即使是读取也会重构字符串，比如 uichar ch = str[0];
	//所以禁止直接获取字符引用赋值的行为 str[0] = _T('x'); 应该使用SetAt();
// 		uichar& operator[] (int nIndex)
// 		{
// 			GetBuffer(GetLength() + 1); // 强制分离
// 			return m_pstr[nIndex];
// 		}

	//创建新的内存，并且拷贝字符串
	void CopyFrom(const DuiStringT &str)
	{
		if (this == &str) return;
		DuiTraits::EnsureAllocString(m_pstr, str.GetLength(), sizeof(uichar));
		DuiTraits::assign_string(m_pstr, StringEncoding, str.toString(), str.GetLength(), StringEncoding, uiFalse);
	}

	//////////////////////////////////////////////////////////////////////////
	DuiStringT& Assign(char ch)
	{
		//DuiTraits::assign_string(m_pstr, StringEncoding, &ch, 1, StringEncoding, FALSE);
		char str[] = { ch, '\0' };
		Assign(str, 1);
		return *this;
	}	
	DuiStringT& Append(char ch)
	{
		//DuiTraits::append_string(m_pstr, StringEncoding, &ch, 1, StringEncoding);
		char str[] = { ch, '\0' };
		Append(str, 1);
		return *this;
	}
	DuiStringT& operator=(const char ch)			{ Assign(ch);		return *this; }
	DuiStringT& operator+=(const char ch)			{ Append(ch);		return *this; }
	DuiStringT operator+(const char ch) const		{ DuiStringT sTemp = *this; sTemp.Append(ch);		return sTemp; }
	friend CDuiString UILIB_API operator+(char lpStr, const CDuiString& string2);

	//////////////////////////////////////////////////////////////////////////
	DuiStringT& Assign(wchar_t ch)
	{
		//DuiTraits::assign_string(m_pstr, StringEncoding, &ch, 1, duistring_encoding_unicode, FALSE);
		wchar_t str[] = { ch, L'\0' };
		Assign(str, 1);
		return *this;
	}	
	DuiStringT& Append(wchar_t ch)
	{
		//DuiTraits::append_string(m_pstr, StringEncoding, &ch, 1, duistring_encoding_unicode);
		wchar_t str[] = { ch, L'\0' };
		Append(str, 1);
		return *this;
	}
	DuiStringT& operator=(const wchar_t ch)			{ Assign(ch);		return *this; }
	DuiStringT& operator+=(const wchar_t ch)		{ Append(ch);		return *this; }
	DuiStringT operator+(const wchar_t ch) const	{ DuiStringT sTemp = *this; sTemp.Append(ch);		return sTemp; }
	friend CDuiString UILIB_API operator+(wchar_t lpStr, const CDuiString& string2);

	//////////////////////////////////////////////////////////////////////////
	DuiStringT& Assign(const char *pstr, int cchMax = -1)
	{
		cchMax = (cchMax < 0 ? (int)DuiStringTraitsA::ui_strlen(pstr) : cchMax);
		if (StringEncoding == duistring_encoding_unicode)
		{
#ifdef _UTF8CODE
			DuiTraits::assign_string(m_pstr, StringEncoding, pstr, cchMax, duistring_encoding_utf8, uiFalse);
#else
			DuiTraits::assign_string(m_pstr, StringEncoding, pstr, cchMax, duistring_encoding_ansi, uiFalse);
#endif
		}
		else
		{
			DuiTraits::assign_string(m_pstr, StringEncoding, pstr, cchMax, StringEncoding, uiFalse);
		}
		return *this;
	}
	DuiStringT& Append(const char *pstr, int cchMax=-1) 
	{ 
		int srclen = DuiStringTraitsA::ui_strlen(pstr);
		if(srclen == 0 || cchMax == 0)
			return *this;
		if(cchMax > 0 && cchMax < srclen)
			srclen = cchMax;
		if (StringEncoding == duistring_encoding_unicode)
		{
#ifdef _UTF8CODE
			DuiTraits::append_string(m_pstr, StringEncoding, pstr, srclen, duistring_encoding_utf8);
#else
			DuiTraits::append_string(m_pstr, StringEncoding, pstr, srclen, duistring_encoding_ansi);
#endif
		}
		else
		{
			DuiTraits::append_string(m_pstr, StringEncoding, pstr, srclen, StringEncoding);
		}
		return *this;
	}
	DuiStringT& operator=(const char *pstr)			{ Assign(pstr);		return *this; }
	DuiStringT& operator+=(const char *pstr)		{ Append(pstr);		return *this; }
	DuiStringT operator+(const char *lpStr) const	{ DuiStringT sTemp = *this; sTemp.Append(lpStr);	return sTemp; }
	friend CDuiString UILIB_API operator+(const char *lpStr, const CDuiString& string2);

	//////////////////////////////////////////////////////////////////////////
	DuiStringT& Assign(const wchar_t *pstr, int cchMax = -1)
	{
		cchMax = (cchMax < 0 ? (int)DuiStringTraitsW::ui_strlen(pstr) : cchMax);
		DuiTraits::assign_string(m_pstr, StringEncoding, pstr, cchMax, duistring_encoding_unicode, uiFalse);
		return *this;
	}
	DuiStringT& Append(const wchar_t *pstr, int cchMax=-1) 
	{ 
		int srclen = DuiStringTraitsW::ui_strlen(pstr);
		if(srclen == 0 || cchMax == 0)
			return *this;
		if(cchMax > 0 && cchMax < srclen)
			srclen = cchMax;
		DuiTraits::append_string(m_pstr, StringEncoding, pstr, srclen, duistring_encoding_unicode);  
		return *this;
	}
	DuiStringT& operator=(const wchar_t *pstr)			{ Assign(pstr);		return *this; }
	DuiStringT& operator+=(const wchar_t *pstr)			{ Append(pstr);		return *this; }
	DuiStringT operator+(const wchar_t *lpStr) const	{ DuiStringT sTemp = *this; sTemp.Append(lpStr);	return sTemp; }
	friend CDuiString UILIB_API operator+(const wchar_t *lpStr, const CDuiString& string2);

	//////////////////////////////////////////////////////////////////////////
	DuiStringT& Assign(const CDuiStringA &str)
	{
		DuiTraits::assign_string(m_pstr, StringEncoding, str.toString(), str.GetLength(), str.GetEncoding(), uiTrue); return *this;
	}
	DuiStringT& Append(const CDuiStringA &str)
	{
		DuiTraits::append_string(m_pstr, StringEncoding, str.toString(), str.GetLength(), str.GetEncoding()); return *this;
	}
	DuiStringT& operator=(const CDuiStringA& src)		{ Assign(src);		return *this; }
	DuiStringT& operator+=(const CDuiStringA& src)		{ Append(src);		return *this; }
	DuiStringT operator+(const CDuiStringA& src) const	{ DuiStringT sTemp = *this; sTemp.Append(src);	return sTemp; }

	//////////////////////////////////////////////////////////////////////////
	DuiStringT& Assign(const CDuiStringUtf8 &str)
	{
		DuiTraits::assign_string(m_pstr, StringEncoding, str.toString(), str.GetLength(), str.GetEncoding(), uiTrue); return *this;
	}
	DuiStringT& Append(const CDuiStringUtf8 &str)
	{
		DuiTraits::append_string(m_pstr, StringEncoding, str.toString(), str.GetLength(), str.GetEncoding()); return *this;
	}
	DuiStringT& operator=(const CDuiStringUtf8& src)		{ Assign(src);		return *this; }
	DuiStringT& operator+=(const CDuiStringUtf8& src)		{ Append(src);		return *this; }
	DuiStringT operator+(const CDuiStringUtf8& src) const	{ DuiStringT sTemp = *this; sTemp.Append(src);	return sTemp; }

	//////////////////////////////////////////////////////////////////////////
	DuiStringT& Assign(const CDuiStringW &str)
	{
		DuiTraits::assign_string(m_pstr, StringEncoding, str.toString(), str.GetLength(), str.GetEncoding(), uiTrue); return *this;
	}
	DuiStringT& Append(const CDuiStringW &str)
	{
		DuiTraits::append_string(m_pstr, StringEncoding, str.toString(), str.GetLength(), str.GetEncoding()); return *this;
	}
	DuiStringT& operator=(const CDuiStringW& src)			{ Assign(src);		return *this; }
	DuiStringT& operator+=(const CDuiStringW& src)			{ Append(src);		return *this; }
	DuiStringT operator+(const CDuiStringW& src) const		{ DuiStringT sTemp = *this; sTemp.Append(src);	return sTemp; }

	//////////////////////////////////////////////////////////////////////////
	DuiStringT& Assign(bool val)					{ DuiTraits::assign_bool(m_pstr, val); return *this;	}
	DuiStringT& Append(bool val)					{ DuiStringT sTemp; sTemp.Assign(val); Append(sTemp); return *this; }
	DuiStringT& operator=(bool src)					{ Assign(src);		return *this; }
	DuiStringT& operator+=(bool src)				{ Append(src);		return *this; }
	DuiStringT operator+(bool src) const			{ DuiStringT sTemp = *this; sTemp.Append(src);	return sTemp; }
	friend CDuiString UILIB_API operator+(bool lpStr, const CDuiString& string2);
	
	//////////////////////////////////////////////////////////////////////////
	DuiStringT& Assign(int val)						{ DuiTraits::assign_int(m_pstr, val); return *this;	}
	DuiStringT& Append(int val)						{ DuiStringT sTemp; sTemp.Assign(val); Append(sTemp); return *this; }
	DuiStringT& operator=(int src)					{ Assign(src);		return *this; }
	DuiStringT& operator+=(int src)					{ Append(src);		return *this; }
	DuiStringT operator+(int src) const				{ DuiStringT sTemp = *this; sTemp.Append(src);	return sTemp; }
	friend CDuiString UILIB_API operator+(int lpStr, const CDuiString& string2);

	//////////////////////////////////////////////////////////////////////////
	DuiStringT& Assign(uiInt64 val)			{ DuiTraits::assign_int64(m_pstr, val); return *this;	}
	DuiStringT& Append(uiInt64 val)			{ DuiStringT sTemp; sTemp.Assign(val); Append(sTemp); return *this; }
	DuiStringT& operator=(uiInt64 src)		{ Assign(src);		return *this; }
	DuiStringT& operator+=(uiInt64 src)		{ Append(src);		return *this; }
	DuiStringT operator+(uiInt64 src) const	{ DuiStringT sTemp = *this; sTemp.Append(src);	return sTemp; }
	friend CDuiString UILIB_API operator+(uiInt64 lpStr, const CDuiString& string2);

	//////////////////////////////////////////////////////////////////////////	
	DuiStringT& Assign(double val, int base=DUISTRING_DEFAULT_BASE_RADIX)		
	{ 
		DuiTraits::assign_double(m_pstr, val, base); return *this;
	}
	DuiStringT& Append(double val, int base=DUISTRING_DEFAULT_BASE_RADIX)		
	{ 
		DuiStringT sTemp; sTemp.Assign(val,base); Append(sTemp); return *this; 
	}
	DuiStringT& operator=(double src)				{ Assign(src,DUISTRING_DEFAULT_BASE_RADIX);		return *this; }
	DuiStringT& operator+=(double src)				{ Append(src,DUISTRING_DEFAULT_BASE_RADIX);		return *this;}
	DuiStringT operator+(double src) const			{ DuiStringT sTemp = *this; sTemp.Append(src,2);	return sTemp; }
	friend CDuiString UILIB_API operator+(double lpStr, const CDuiString& string2);

	//////////////////////////////////////////////////////////////////////////
	DuiStringT& Assign(float val, int base=DUISTRING_DEFAULT_BASE_RADIX)		
	{ 
		DuiTraits::assign_float(m_pstr, val, base); return *this;
	}
	DuiStringT& Append(float val, int base=DUISTRING_DEFAULT_BASE_RADIX)		
	{ 
		DuiStringT sTemp; sTemp.Assign(val,base); Append(sTemp); return *this; 
	}
	DuiStringT& operator=(float src)				{ Assign(src,DUISTRING_DEFAULT_BASE_RADIX);		return *this; }
	DuiStringT& operator+=(float src)				{ Append(src,DUISTRING_DEFAULT_BASE_RADIX);		return *this; }
	DuiStringT operator+(float src) const			{ DuiStringT sTemp = *this; sTemp.Append(src,2);	return sTemp; }
	friend CDuiString UILIB_API operator+(float lpStr, const CDuiString& string2);

	//////////////////////////////////////////////////////////////////////////
	DuiStringT& Insert(int nIndex, DuiStringT str)
	{
		if (nIndex < 0) return *this;
		DuiStringT left = Left(nIndex);
		DuiStringT right = Right(GetLength() - nIndex);
		DuiStringT newstr = left + str + right;
		Assign(newstr);
		return (*this);
	}

	//////////////////////////////////////////////////////////////////////////
	const uichar *toString() const						{ return (const uichar *)m_pstr; }
	bool toBool(bool def = false) const					{ return m_pstr[0]=='1' || m_pstr[0]=='t' || m_pstr[0]=='T' || m_pstr[0]=='Y' || m_pstr[0]=='y'; }
	int toInt(int def = 0) const						{ return DuiTraits::ui_atoi(m_pstr); }
	uiInt64 toInt64(uiInt64 def = 0) const		{ return DuiTraits::ui_atoi64(m_pstr); }
	double toDouble(double def = 0) const				{ return DuiTraits::ui_strtod(m_pstr); }
	float toFloat(float def = 0) const					{ return DuiTraits::ui_atof(m_pstr); }

	//把整个字符串 当成 16进制格式 转为 Int64
	uiInt64 HexToInt64() const							{ return DuiTraits::ui_hextoi64(m_pstr); }

	//把整个字符串 当成 10进制格式 转为 Hex
	DuiStringT toHex() const							{ DuiStringT sTemp; DuiTraits::assign_hex(sTemp.m_pstr, m_pstr); return sTemp; }

	//////////////////////////////////////////////////////////////////////////
	bool operator == (const uichar *str) const { return (Compare(str) == 0); };
	bool operator != (const uichar *str) const { return (Compare(str) != 0); };
	bool operator <= (const uichar *str) const { return (Compare(str) <= 0); };
	bool operator <  (const uichar *str) const { return (Compare(str) <  0); };
	bool operator >= (const uichar *str) const { return (Compare(str) >= 0); };
	bool operator >  (const uichar *str) const { return (Compare(str) >  0); };

	int Compare(const uichar *pstr) const
	{
		if(!pstr && IsEmpty())
			return 0;
		return DuiTraits::ui_strcmp(m_pstr, pstr);
	}

	int CompareNoCase(const uichar *pstr) const
	{
		if(!pstr && IsEmpty())
			return 0;
		return DuiTraits::ui_stricmp(m_pstr, pstr);
	}

	bool IsEquals(const uichar *str) const { return (Compare(str) == 0); }

	void MakeUpper()
	{
		DuiTraits::ui_strupr(m_pstr);
	}

	void MakeLower()
	{
		DuiTraits::ui_strlwr(m_pstr);
	}

	DuiStringT Left(int iLength) const
	{
		if( iLength < 0 ) iLength = 0;
		if( iLength > GetLength() ) iLength = GetLength();
		return DuiStringT(m_pstr, iLength);
	}

	DuiStringT Mid(int iPos, int iLength=-1) const
	{
		if(iPos < 0) iPos = 0;
		if( iLength < 0 ) iLength = GetLength() - iPos;
		if( iPos + iLength > GetLength() ) iLength = GetLength() - iPos;
		if( iLength <= 0 ) return DuiStringT();
		return DuiStringT(m_pstr + iPos, iLength);
	}

	DuiStringT Right(int iLength) const
	{
		if (iLength <= 0) return DuiStringT();
		if (iLength > GetLength()) iLength = GetLength();
		int iPos = GetLength() - iLength;
		return DuiStringT(m_pstr + iPos, iLength);
	}

// 		CDuiString sTemp = _T("aaa_bbb_ccc_ddd_eee");
// 		CDuiString s0 = sTemp.Section(_T("_"), 0);		//aaa
// 		CDuiString s1 = sTemp.Section(_T("_"), 1);		//bbb_ccc_ddd_eee
// 		CDuiString s2 = sTemp.Section(_T("_"), 2);		//ccc_ddd_eee
// 		CDuiString s3 = sTemp.Section(_T("_"), 0, 0);	//aaa
// 		CDuiString s4 = sTemp.Section(_T("_"), 1, 1);	//bbb
// 		CDuiString s5 = sTemp.Section(_T("_"), 2, 2);	//ccc
// 		CDuiString s6 = sTemp.Section(_T("_"), 0, 1);	//aaa
// 		CDuiString s7 = sTemp.Section(_T("_"), 1, 2);	//bbb_ccc
// 		CDuiString s8 = sTemp.Section(_T("_"), 2, 3);	//ccc_ddd
	DuiStringT Section(const uichar *pstr, int start, int end=-1)
	{
		if(start < 0)
			return DuiStringT();

		int pos1 = Find(pstr);
		if(pos1 < 0) return DuiStringT();

		if(start == 0)
			return Left(pos1);

		int pos2 = 0;
		int findTimes = 1;
		int cchlen = DuiTraits::ui_strlen(pstr);
		while (start != findTimes)
		{
			pos2 = Find(pstr, pos1 + cchlen);
			if(pos2 < 0) return DuiStringT();
			findTimes++;
			pos1 = pos2;
		}

		if(end < 0 || end < start)
			return Mid(pos1+cchlen, GetLength()-pos1-cchlen);

		int posTemp = pos1;
		while (end+1 != findTimes)
		{
			pos2 = Find(pstr, posTemp + cchlen);
			if(pos2 < 0)
			{
				pos2 = GetLength()-pos1-1;
				break;
			}
			findTimes++;
			posTemp = pos2;
		}
		return Mid(pos1+cchlen, pos2-pos1-cchlen);
	}

// 		CDuiString sTemp = _T("aaa_bbb_ccc_ddd_eee");
// 		CDuiString s10 = sTemp.ReverseSection(_T("_"), 0);		//eee
// 		CDuiString s11 = sTemp.ReverseSection(_T("_"), 1);		//aaa_bbb_ccc_ddd
// 		CDuiString s12 = sTemp.ReverseSection(_T("_"), 2);		//aaa_bbb_ccc
// 		CDuiString s13 = sTemp.ReverseSection(_T("_"), 0, 0);	//eee
// 		CDuiString s14 = sTemp.ReverseSection(_T("_"), 1, 1);	//ddd
// 		CDuiString s15 = sTemp.ReverseSection(_T("_"), 2, 2);	//ccc
// 		CDuiString s16 = sTemp.ReverseSection(_T("_"), 0, 1);	//eee
// 		CDuiString s17 = sTemp.ReverseSection(_T("_"), 1, 2);	//ccc_ddd
// 		CDuiString s18 = sTemp.ReverseSection(_T("_"), 2, 3);	//bbb_ccc
	DuiStringT ReverseSection(const uichar *pstr, int start, int end=-1)
	{
		if(start < 0)
			return DuiStringT();

		int pos1 = ReverseFind(pstr);
		if(pos1 < 0) return DuiStringT();

		if(start == 0)
			return Right(GetLength() - pos1 - 1);

		int pos2 = 0;
		int findTimes = 1;
		int cchlen = DuiTraits::ui_strlen(pstr);
		while (start != findTimes)
		{
			pos2 = ReverseFind(pstr, GetLength() - pos1 + cchlen);
			if(pos2 < 0) return DuiStringT();
			findTimes++;
			pos1 = pos2;
		}

		if(end < 0 || end < start)
			return Left(pos1);

		int posTemp = pos1;
		while (end+1 != findTimes)
		{
			pos2 = ReverseFind(pstr,  GetLength() - posTemp + cchlen);
			if(pos2 < 0)
			{
				pos2 = GetLength()-pos1-1;
				break;
			}
			findTimes++;
			posTemp = pos2;
		}
		return Mid(pos2+1, pos1-pos2-1);
	}

	int Find(uichar ch, int iPos = 0) const
	{
		ASSERT(iPos>=0 && iPos<=GetLength());
		if( iPos != 0 && (iPos < 0 || iPos >= GetLength()) ) return -1;
		const uichar *p = DuiTraits::ui_strchr(m_pstr + iPos, ch);
		if( p == NULL ) return -1;
		return (int)(p - m_pstr);
	}

	int Find(const uichar *pstrSub, int iPos = 0) const
	{
		ASSERT(iPos>=0 && iPos<=GetLength());
		if( iPos != 0 && (iPos < 0 || iPos > GetLength()) ) return -1;
		const uichar *p = DuiTraits::ui_strstr(m_pstr + iPos, pstrSub);
		if( p == NULL ) return -1;
		return (int)(p - m_pstr);
	}

	int ReverseFind(uichar ch, int iPos = 0) const
	{
		ASSERT(iPos>=0 && iPos<=GetLength());
		if( iPos != 0 && (iPos < 0 || iPos > GetLength()) ) return -1;
		DuiStringT sTemp = Left(GetLength()-iPos);
		const uichar *p = DuiTraits::ui_strrchr(sTemp.m_pstr, ch);
		if( p == NULL ) return -1;
		return (int)(p - sTemp.m_pstr);
	}

	int ReverseFind(const uichar *pstrSub, int iPos = 0) const
	{
		ASSERT(iPos>=0 && iPos<=GetLength());
		if( iPos != 0 && (iPos < 0 || iPos > GetLength()) ) return -1;
		DuiStringT sTemp = Left(GetLength()-iPos);
		const uichar *p = DuiTraits::ui_strrstr(sTemp.m_pstr, pstrSub);
		if( p == NULL ) return -1;
		return (int)(p - sTemp.m_pstr);
	}

	int Replace(const uichar *pstrFrom, const uichar *pstrTo)
	{
		DuiStringT sTemp;
		int nCount = 0;
		int iPos = Find(pstrFrom);
		if( iPos < 0 ) return 0;
		int cchFrom = DuiTraits::ui_strlen(pstrFrom);
		if (cchFrom == 0) return 0;
		int cchTo = DuiTraits::ui_strlen(pstrTo);
		while( iPos >= 0 ) {
			sTemp = Left(iPos);
			sTemp += pstrTo;
			sTemp += Mid(iPos + cchFrom);
			Assign(sTemp);
			iPos = Find(pstrFrom, iPos + cchTo);
			nCount++;
		}
		return nCount;
	}

	DuiStringT &TrimLeft()
	{
		DuiTraits::TrimLeft(m_pstr);
		return *this;
	}

	DuiStringT &TrimRight()
	{
		DuiTraits::TrimRight(m_pstr);
		return *this;
	}

	DuiStringT &Trim()
	{
		DuiTraits::TrimLeft(m_pstr);
		DuiTraits::TrimRight(m_pstr);
		return *this;
	}

	DuiStringT &Remove(const uichar *pstr)
	{
		int cchRemove = DuiTraits::ui_strlen(pstr);
		if (cchRemove == 0)
			return *this;

		DuiStringT sTemp;
		int pos = 0;
		int found = Find(pstr, pos);

		while (found >= 0)
		{
			// 追加匹配位置之前的内容
			sTemp += Mid(pos, found - pos);
			// 跳过匹配的子串
			pos = found + cchRemove;
			// 继续查找下一个匹配
			found = Find(pstr, pos);
		}

		// 追加最后剩余部分
		sTemp += Mid(pos);

		Assign(sTemp);
		return *this;
	}

	DuiStringT &Delete(int nIndex, int nCount)
	{
		DuiStringT sTemp;
		sTemp += Left(nIndex);
		sTemp += Mid(nIndex+nCount, GetLength()-nIndex-nCount);
		Assign(sTemp);
		return *this;
	}

	DuiStringT &ReverseDelete(int nIndex, int nCount)
	{
		DuiStringT sTemp;
		sTemp += Left(GetLength()-nIndex-nCount);
		sTemp += Right(nIndex);
		Assign(sTemp);
		return *this;
	}

	int __cdecl AppendFormat(const uichar *pstrFormat, ...)
	{
		DuiStringT s;

		va_list Args;
		va_start(Args, pstrFormat);
		s.InnerFormat(pstrFormat, Args);
		va_end(Args);

		Append(s);
		return GetLength();
	}

	int __cdecl Format(const uichar *pstrFormat, ...)
	{
		int nRet;
		va_list Args;
		va_start(Args, pstrFormat);
		nRet = InnerFormat(pstrFormat, Args);
		va_end(Args);
		return nRet;
	}

	int __cdecl FormatV(const uichar *pstrFormat, va_list Args)
	{
		return DuiTraits::formatV(m_pstr, pstrFormat, Args);
	}

	int __cdecl SmallFormat(const uichar *pstrFormat, ...)
	{
		uichar szBuffer[64] = { 0 };
		va_list argList;
		va_start(argList, pstrFormat);
		int iRet = DuiTraits::format(szBuffer, sizeof(szBuffer)/sizeof(uichar), pstrFormat, argList);
		va_end(argList);
		Assign(szBuffer);
		return iRet;
	}

	int __cdecl InnerFormat(const uichar *pstrFormat, va_list Args)
	{
		return DuiTraits::formatV(m_pstr, pstrFormat, Args);
	}

	CDuiStringA convert_to_ansi() const		{ CDuiStringA s;	s=(*this);		return s; }
	CDuiStringUtf8 convert_to_utf8() const	{ CDuiStringUtf8 s;	s=(*this);		return s; }
	CDuiStringW convert_to_unicode() const	{ CDuiStringW s;	s=(*this);		return s; }
	CDuiString convert_to_auto() const 
	{
#ifdef _UNICODE
		return convert_to_unicode();
#elif defined _UTF8CODE
		return convert_to_utf8();
#else
		return convert_to_ansi();
#endif
	}

	//URL编码, CDuiStringA使用GBK编码，其他使用UTF-8编码
	DuiStringT URLEncode(uiBool x_www_form_urlencoded = uiFalse) const	{ DuiStringT sTemp; DuiTraits::URLEncode(m_pstr, sTemp.m_pstr, StringEncoding, x_www_form_urlencoded); return sTemp; }
	
	//URL解码, CDuiStringA使用GBK编码，其他使用UTF-8编码
	DuiStringT URLDecode(uiBool x_www_form_urlencoded = uiFalse) const	{ DuiStringT sTemp; DuiTraits::URLDecode(m_pstr, sTemp.m_pstr, StringEncoding, x_www_form_urlencoded); return sTemp; }

	//
	DuiStringEncoding GetEncoding() const { return StringEncoding; }
protected:
	uichar *m_pstr;
};

//////////////////////////////////////////////////////////////////////////
//CDuiString数组类
//
template< typename uichar, class DuiString> class DuiStringArrayT;
typedef DuiStringArrayT<wchar_t, CDuiStringW>	CDuiStringArrayW;
typedef DuiStringArrayT<char,	CDuiStringA>	CDuiStringArrayA;
typedef DuiStringArrayT<char,	CDuiStringUtf8>	CDuiStringArrayUtf8;
#ifdef _UNICODE
typedef CDuiStringArrayW	CDuiStringArray;
#elif defined _UTF8CODE
typedef CDuiStringArrayUtf8	CDuiStringArray;
#else
typedef CDuiStringArrayA	CDuiStringArray;
#endif

template< typename uichar, class DuiString>
class UILIB_API DuiStringArrayT
{
public:
	DuiStringArrayT() 
	{
		m_bNoRepeat = false;
	}
	DuiStringArrayT(const DuiStringArrayT& src)
	{
		m_bNoRepeat = src.m_bNoRepeat;

		RemoveAll();
		for (int i=0; i<src.GetSize(); i++)
		{
			Add(src.GetAt(i), false);
		}
	}
	~DuiStringArrayT()
	{
		RemoveAll();
	}

	int GetSize() const
	{
		return m_arrString.size();
	}

	bool IsEmpty() const
	{
		return GetSize() <= 0;
	}

	void RemoveAll()
	{
		m_arrString.clear();
	}

	bool Add(const uichar *newElement, bool bNoRepeat=false)
	{
		if(newElement == NULL || *newElement == _T('\0')) return false;
		if(bNoRepeat && Find(newElement))  return false;
		m_arrString.push_back(newElement);
		return true;
	}

	bool Add(const DuiString &newElement, bool bNoRepeat=false)
	{
		if(bNoRepeat && Find(newElement))  return false;
		m_arrString.push_back(newElement);
		return true;
	}

	bool AddV(const uichar *pstrFormat, ...)
	{
		DuiString s;
		va_list Args;
		va_start(Args, pstrFormat);
		s.InnerFormat(pstrFormat, Args);
		va_end(Args);
		if(!s.IsEmpty())
		{
			Add(s, m_bNoRepeat);
		}
		return true;
	}

	bool Remove(const uichar *element)
	{
		typename std::vector<DuiString>::iterator it;
		for (it=m_arrString.begin(); it!=m_arrString.end(); it++)
		{	
			if(*it == element)
			{
				m_arrString.erase(it);
				return true;
			}
		}
		return false;
	}

	bool Find(const uichar *element)
	{
		for (UINT i=0; i<m_arrString.size(); i++)
		{
			if(m_arrString[i] == element)
				return true;
		}
		return false;
	}

	DuiString GetAt(int iIndex) const
	{
		if(iIndex < 0 || iIndex>=GetSize())
			return DuiString();
		return m_arrString[iIndex];
	}

	DuiString& operator[] (int nIndex)
	{
		return m_arrString[nIndex];
	}

	//分割字符串来构造数组，src=需要分割的字符串，sp=分割符. 若分隔符为NULL，则非字母数字为分割符号。
	void SplitString(const uichar *src, const uichar *sp = NULL)
	{
		if(sp == NULL || *sp == _T('\0'))
		{
			DuiString s;
			while (*src != _T('\0'))
			{
				if(!_istalnum(*src))
				{
					if(!s.IsEmpty())
					{
						Add(s); s.Empty();
					}
				}
				else
				{
					s += *src;
				}
				src++;
			}
			if(!s.IsEmpty()) Add(s);
		}
		else
		{
			DuiString text(src);
			int pos = text.Find(sp, 0);
			while (pos >= 0)
			{
				DuiString t = text.Left(pos);
				t.TrimLeft(); t.TrimRight();
				if(!t.IsEmpty()) Add(t);
				text = text.Right(text.GetLength() - pos - _tcslen(sp));
				pos = text.Find(sp);
			}
			text.TrimLeft(); text.TrimRight();
			if(!text.IsEmpty()) Add(text);
		}
	}

private:
	std::vector<DuiString> m_arrString;
	bool m_bNoRepeat;
};

#define MACROTOSTRINGMAP_ADD(c, a) c.Add(a, _T(#a));
class UILIB_API CMacroToStringMap //宏定义转为字符串
{
public:
	void Add(int i, LPCTSTR s);
	CDuiString Lookup(int i);
	UINT GetSize();
protected:
	std::map<int, CDuiString> m_arrString;
};

class UILIB_API CDuiBuffer
{
public:
	CDuiBuffer();
	CDuiBuffer(const void *pData, int len);
	CDuiBuffer(const CDuiBuffer& other);			// 拷贝构造，深拷贝
	CDuiBuffer& operator=(const CDuiBuffer& other); // 赋值运算符，深拷贝
	~CDuiBuffer();

	LPBYTE GetBuffer() const;
	int GetLength() const;

	void SetMaxBufferSize(int size);

	bool SetBufferSize(int size);	//扩容失败返回 false

	//newBufferSize > 0时，强行设置新的 _bufferLen = newBufferSize
	//否则，只是清空内容。
	void InitBuffer(int newBufferSize = 0);
	
	void AddInt(int n);		//插入数字, 转为字符串
	void AddByte(BYTE buffer);
	void AddByteFromHexString(CDuiString str); //从字符串"10 FF 10 01"构造Byte数组。 
	void AddString(LPCTSTR str);
	void AddStringW(const wchar_t* str);
	void AddStringA(const char* msg);
	void AddBuffer(const void *buffer, int len);
	void DeleteBuffer(int len);
	void CopyFrom(CDuiBuffer &buf);
	int GetMemSize();

	BYTE GetAt(int n);

	CDuiString FormatString();
public:
	int _bufferLen;		//当前buffer大小
	BYTE *_buffer;		//当前buffer
private:
	int m_nMemSize;		//当前内存大小
	int m_nMaxMemSize;	//允许分配的最大内存大小。注意：当超出限制时，会清空当前缓冲区。
};
//////////////////////////////////////////////////////////////////////////
//
//
class UILIB_API StringConverterUI
{
public:
	StringConverterUI();
	#ifdef WIN32
	StringConverterUI(UINT codepage);
	#endif //#ifdef WIN32
	~StringConverterUI();

public:
	LPCTSTR A_to_T(const void *buffer, int bufferlen = -1);

	LPCSTR T_to_A(const void *buffer, int bufferlen = -1);

	LPCTSTR W_to_T(const void *buffer, int bufferlen = -1);

	LPCWSTR T_to_W(const void *buffer, int bufferlen = -1);

	LPCTSTR utf8_to_T(const void *buffer, int bufferlen = -1);

	LPCSTR T_to_utf8(const void *buffer, int bufferlen = -1);

	LPCWSTR A_to_W(const void *buffer, int bufferlen = -1);

	LPCSTR W_to_A(const void *buffer, int bufferlen = -1);

	LPCSTR A_to_utf8(const void *buffer, int bufferlen = -1);

	LPCSTR utf8_to_A(const void *buffer, int bufferlen = -1);

	LPCSTR W_to_utf8(const void *buffer, int bufferlen = -1);

	LPCWSTR utf8_to_W(const void *buffer, int bufferlen = -1);

protected:
	void Alloc(UINT size);
	void Release();

	#ifndef WIN32
	bool iconv_convert(const char* tocode, const char* fromcode, const void* input, int input_len, size_t& out_len);
	#endif
private:
	BYTE *_block;
	#ifdef WIN32
	UINT m_cp;
	#else
	std::string m_from;
	#endif
};


#define UISTRING_CONVERSION					StringConverterUI _UISTRINGCONVERT_TEMP_INSTANCE_;
#define UISTRING_CONVERSION_EX(codepage)	StringConverterUI _UISTRINGCONVERT_TEMP_INSTANCE_(codepage);

#define UIA2T(p)	(_UISTRINGCONVERT_TEMP_INSTANCE_.A_to_T(p))
#define UIA2W(p)	(_UISTRINGCONVERT_TEMP_INSTANCE_.A_to_W(p))
#define UIA2UTF8(p)	(_UISTRINGCONVERT_TEMP_INSTANCE_.A_to_utf8(p))

#define UIW2T(p)	(_UISTRINGCONVERT_TEMP_INSTANCE_.W_to_T(p))
#define UIW2A(p)	(_UISTRINGCONVERT_TEMP_INSTANCE_.W_to_A(p))
#define UIW2UTF8(p)	(_UISTRINGCONVERT_TEMP_INSTANCE_.W_to_utf8(p))

#define UIT2A(p)	(_UISTRINGCONVERT_TEMP_INSTANCE_.T_to_A(p))
#define UIT2W(p)	(_UISTRINGCONVERT_TEMP_INSTANCE_.T_to_W(p))
#define UIT2UTF8(p)	(_UISTRINGCONVERT_TEMP_INSTANCE_.T_to_utf8(p))

#define UIUTF82T(p)	(_UISTRINGCONVERT_TEMP_INSTANCE_.utf8_to_T(p))
#define UIUTF82A(p)	(_UISTRINGCONVERT_TEMP_INSTANCE_.utf8_to_A(p))
#define UIUTF82W(p)	(_UISTRINGCONVERT_TEMP_INSTANCE_.utf8_to_W(p))

} // namespace DuiLib

#endif // __DUISTRING_H__

