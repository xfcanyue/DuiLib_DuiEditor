#include "StdAfx.h"
#include "UIRichEdit.h"
#include "TxtWinHost.h"

#ifdef DUILIB_WIN32
namespace DuiLib {

#define ID_RICH_UNDO			101
#define ID_RICH_CUT				102
#define ID_RICH_COPY			103
#define ID_RICH_PASTE			104
#define ID_RICH_CLEAR			105
#define ID_RICH_SELECTALL		106
#define ID_RICH_REDO			107

const LONG cInitTextMax = (32 * 1024) - 1;

HRESULT CreateHost(CRichEditUI *re, const CREATESTRUCT *pcs, CTxtWinHost **pptec)
{
	HRESULT hr = E_FAIL;
	CTxtWinHost *phost = new CTxtWinHost();
	if(phost) {
		if (phost->Init(re, pcs)) {
			*pptec = phost;
			hr = S_OK;
		}
	}

	if (FAILED(hr)) {
		delete phost;
	}

	return uiTrue;
}

/////////////////////////////////////////////////////////////////////////////////////
//
//
IMPLEMENT_DUICONTROL(CRichEditUI)
	// 		CRichEditUI::CRichEditUI() : m_pTwh(NULL), m_bVScrollBarFixing(false), m_bWantTab(true), m_bWantReturn(true), 
	// 		m_bWantCtrlReturn(true), m_bTransparent(true), m_bRich(true), m_bReadOnly(false), m_bWordWrap(false), m_dwTextColor(0), m_iFont(-1), 
	// 		m_iLimitText(cInitTextMax), m_lTwhStyle(ES_MULTILINE), m_bDrawCaret(true), m_bInited(false), m_chLeadByte(0),m_uButtonState(0),
	// 		m_dwTipValueColor(0xFFBAC0C5), m_uTipValueAlign(DT_SINGLELINE | DT_LEFT)

	//modify by liqs99 
	CRichEditUI::CRichEditUI() : m_pTwh(NULL), m_bVScrollBarFixing(false), m_bWantTab(true), m_bWantReturn(false), 
	m_bWantCtrlReturn(false), m_bTransparent(true), m_bRich(false), m_bWordWrap(false), m_bParagraphIndent(false), 
	m_iLimitText(cInitTextMax), m_lTwhStyle(ES_LEFT|ES_VERTICAL|ECO_VERTICAL), m_bDrawCaret(true), m_bInited(false),
	m_uHostFontDpi(0), m_chLeadByte(0),
	m_dwTipValueColor(0xFFBAC0C5), m_uTipValueAlign(DT_SINGLELINE | DT_LEFT)
{
#ifndef _UNICODE
	m_fAccumulateDBC =true;
#else
	m_fAccumulateDBC= false;
#endif
	 m_uTextStyle = DT_TOP;
}

CRichEditUI::~CRichEditUI()
{
	if( m_pTwh ) {
		m_pTwh->Release();
		m_pManager->RemoveMessageFilter(this);
	}
}

LPCTSTR CRichEditUI::GetClass() const
{
	return _T("RichEdit");
}

LPVOID CRichEditUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcscmp(pstrName, DUI_CTR_RICHEDIT) == 0 ) return static_cast<CRichEditUI*>(this);
	return CContainerUI::GetInterface(pstrName);
}

UINT CRichEditUI::GetControlFlags() const
{
	if( !IsEnabled() ) return CControlUI::GetControlFlags();

	return UIFLAG_SETCURSOR | UIFLAG_TABSTOP;
}

bool CRichEditUI::IsMultiLine()
{
	return (m_lTwhStyle & ES_MULTILINE) == ES_MULTILINE;
}

void CRichEditUI::SetMultiLine(bool bMultiLine)
{
	if(!bMultiLine) m_lTwhStyle &= ~ES_MULTILINE;
	else  m_lTwhStyle |= ES_MULTILINE;
}

bool CRichEditUI::IsWantTab()
{
	return m_bWantTab;
}

void CRichEditUI::SetWantTab(bool bWantTab)
{
	m_bWantTab = bWantTab;
}

bool CRichEditUI::IsWantReturn()
{
	return m_bWantReturn;
}

void CRichEditUI::SetWantReturn(bool bWantReturn)
{
	m_bWantReturn = bWantReturn;
}

bool CRichEditUI::IsWantCtrlReturn()
{
	return m_bWantCtrlReturn;
}

void CRichEditUI::SetWantCtrlReturn(bool bWantCtrlReturn)
{
	m_bWantCtrlReturn = bWantCtrlReturn;
}

bool CRichEditUI::IsTransparent()
{
	return m_bTransparent;
}

void CRichEditUI::SetTransparent(bool bTransparent)
{
	m_bTransparent = bTransparent;
	if( m_pTwh ) m_pTwh->SetTransparent(bTransparent);
}

bool CRichEditUI::IsRich()
{
	return m_bRich;
}

void CRichEditUI::SetRich(bool bRich)
{
	m_bRich = bRich;
	if( m_pTwh ) m_pTwh->SetRichTextFlag(bRich);
}

void CRichEditUI::SetReadOnly(bool bReadOnly)
{
	if(IsReadOnly() == bReadOnly) return;
	CControlUI::SetReadOnly(bReadOnly);
	m_lTwhStyle |= ES_READONLY; 
	if( m_pTwh ) m_pTwh->SetReadOnly(bReadOnly);
}

bool CRichEditUI::IsWordWrap()
{
	return m_bWordWrap;
}

void CRichEditUI::SetWordWrap(bool bWordWrap)
{
	m_bWordWrap = bWordWrap;
	if( m_pTwh ) m_pTwh->SetWordWrap(bWordWrap);
}

bool CRichEditUI::IsParagraphIndent()
{
	return m_bParagraphIndent;
}

void CRichEditUI::SetParagraphIndent(bool bIndent)
{
	m_bParagraphIndent = bIndent;
	if(m_pTwh)
	{
		const CHARFORMATW *cf;
		m_pTwh->TxGetCharFormat(&cf);
		m_pTwh->SetParagraphIndent(cf->yHeight * 2);
		m_pTwh->GetTextServices()->OnTxPropertyBitsChange(TXTBIT_PARAFORMATCHANGE, 0);
	}
}

void CRichEditUI::SetFont(LPCTSTR index)
{
	SetFontAttr(m_pFont, index);
	m_uHostFontDpi = 0;
	SyncHostFont();
}

void CRichEditUI::SetFont(LPCTSTR pStrFontName, int nSize, bool bBold, bool bUnderline, bool bItalic)
{
	if( m_pTwh ) {
		LOGFONT lf = { 0 };
		::GetObject(::GetStockObject(DEFAULT_GUI_FONT), sizeof(LOGFONT), &lf);
		_tcsncpy(lf.lfFaceName, pStrFontName, LF_FACESIZE);
		lf.lfCharSet = DEFAULT_CHARSET;
		// nSize 为逻辑字号，按当前 DPI 换算成像素，避免高分屏下字体偏小
		CPaintManagerUI* pManager = GetManager();
		lf.lfHeight = -(pManager != NULL ? pManager->GetDPIObj()->LogicalToPixel(nSize) : nSize);
		if( bBold ) lf.lfWeight = FW_BOLD;
		if( bUnderline ) lf.lfUnderline = uiTrue;
		if( bItalic ) lf.lfItalic = uiTrue;
		HFONT hFont = ::CreateFontIndirect(&lf);
		if( hFont == NULL ) return;
		m_pTwh->SetFont(hFont);
		m_uHostFontDpi = (pManager != NULL) ? pManager->GetDPIObj()->GetDPI() : 0;
		::DeleteObject(hFont);
	}
}

void CRichEditUI::SyncHostFont()
{
	if (m_pTwh == NULL || GetManager() == NULL)
		return;

	UINT uDpi = GetManager()->GetDPIObj()->GetDPI();
	if (m_uHostFontDpi == uDpi)
		return;

	RefUIFont pFont = GetRuntimeFont();
	if (pFont == NULL)
		return;

	m_pTwh->SetFont(pFont->GetHFONT());
	m_uHostFontDpi = uDpi;
}

LONG CRichEditUI::GetWinStyle()
{
	return m_lTwhStyle;
}

void CRichEditUI::SetWinStyle(LONG lStyle)
{
	m_lTwhStyle = lStyle;
}

void CRichEditUI::SetTextColor(CDuiColor dwTextColor)
{
	CContainerUI::SetTextColor(dwTextColor);
	if( m_pTwh ) {
		m_pTwh->SetColor(dwTextColor);
	}
}

int CRichEditUI::GetLimitText()
{
	return m_iLimitText;
}

void CRichEditUI::SetLimitText(int iChars)
{
	m_iLimitText = iChars;
	if( m_pTwh ) {
		m_pTwh->LimitText(m_iLimitText);
	}
}

long CRichEditUI::GetTextLength(DWORD dwFlags) const
{
	GETTEXTLENGTHEX textLenEx;
	textLenEx.flags = dwFlags;
#ifdef _UNICODE
	textLenEx.codepage = 1200;
#else
	textLenEx.codepage = CP_ACP;
#endif
	LRESULT lResult;
	HRESULT lSendMessage = TxSendMessage(EM_GETTEXTLENGTHEX, (WPARAM)&textLenEx, 0, &lResult);
	if(!SUCCEEDED(lSendMessage)) return 0;
	return (long)lResult;
}

CDuiString CRichEditUI::GetText() const
{
	long lLen = GetTextLength(GTL_DEFAULT);
	LPTSTR lpText = NULL;
	GETTEXTEX gt;
	gt.flags = GT_DEFAULT;
#ifdef _UNICODE
	gt.cb = sizeof(TCHAR) * (lLen + 1) ;
	gt.codepage = 1200;
	lpText = new TCHAR[lLen + 1];
	::ZeroMemory(lpText, (lLen + 1) * sizeof(TCHAR));
#else
	gt.cb = sizeof(TCHAR) * lLen * 2 + 1;
	gt.codepage = CP_ACP;
	lpText = new TCHAR[lLen * 2 + 1];
	::ZeroMemory(lpText, (lLen * 2 + 1) * sizeof(TCHAR));
#endif
	gt.lpDefaultChar = NULL;
	gt.lpUsedDefChar = NULL;
	TxSendMessage(EM_GETTEXTEX, (WPARAM)&gt, (LPARAM)lpText, 0);
	CDuiString sText(lpText);
	delete[] lpText;
	return sText;
}

void CRichEditUI::SetText(LPCTSTR pstrText)
{
	m_sText = pstrText;
	// 解析xml换行符
	m_sText.Replace(_T("{\\n}"), _T("\n"));
	if( !m_pTwh ) return;
	SetSel(0, -1);
	ReplaceSel(pstrText, uiFalse);
}

bool CRichEditUI::IsModify() const
{ 
	if( !m_pTwh ) return false;
	LRESULT lResult;
	TxSendMessage(EM_GETMODIFY, 0, 0, &lResult);
	return (uiBool)lResult == uiTrue;
}

void CRichEditUI::SetModify(bool bModified) const
{ 
	TxSendMessage(EM_SETMODIFY, bModified, 0, 0);
}

void CRichEditUI::GetSel(CHARRANGE &cr) const
{ 
	TxSendMessage(EM_EXGETSEL, 0, (LPARAM)&cr, 0); 
}

void CRichEditUI::GetSel(long& nStartChar, long& nEndChar) const
{
	CHARRANGE cr;
	TxSendMessage(EM_EXGETSEL, 0, (LPARAM)&cr, 0); 
	nStartChar = cr.cpMin;
	nEndChar = cr.cpMax;
}

int CRichEditUI::SetSel(CHARRANGE &cr)
{ 
	LRESULT lResult;
	TxSendMessage(EM_EXSETSEL, 0, (LPARAM)&cr, &lResult); 
	return (int)lResult;
}

int CRichEditUI::SetSel(long nStartChar, long nEndChar)
{
	CHARRANGE cr;
	cr.cpMin = nStartChar;
	cr.cpMax = nEndChar;
	LRESULT lResult;
	TxSendMessage(EM_EXSETSEL, 0, (LPARAM)&cr, &lResult); 
	return (int)lResult;
}

void CRichEditUI::ReplaceSel(LPCTSTR lpszNewText, bool bCanUndo)
{
#ifdef _UNICODE		
	TxSendMessage(EM_REPLACESEL, (WPARAM) bCanUndo, (LPARAM)lpszNewText, 0); 
#else
	int iLen = _tcslen(lpszNewText);
	LPWSTR lpText = new WCHAR[iLen + 1];
	::ZeroMemory(lpText, (iLen + 1) * sizeof(WCHAR));
	::MultiByteToWideChar(CP_ACP, 0, lpszNewText, -1, (LPWSTR)lpText, iLen) ;
	TxSendMessage(EM_REPLACESEL, (WPARAM) bCanUndo, (LPARAM)lpText, 0); 
	delete[] lpText;
#endif
}

void CRichEditUI::ReplaceSelW(LPCWSTR lpszNewText, bool bCanUndo)
{
	TxSendMessage(EM_REPLACESEL, (WPARAM) bCanUndo, (LPARAM)lpszNewText, 0); 
}

CDuiString CRichEditUI::GetSelText() const
{
	if( !m_pTwh ) return CDuiString();
	CHARRANGE cr;
	cr.cpMin = cr.cpMax = 0;
	TxSendMessage(EM_EXGETSEL, 0, (LPARAM)&cr, 0);
	LPWSTR lpText = NULL;
	lpText = new WCHAR[cr.cpMax - cr.cpMin + 1];
	::ZeroMemory(lpText, (cr.cpMax - cr.cpMin + 1) * sizeof(WCHAR));
	TxSendMessage(EM_GETSELTEXT, 0, (LPARAM)lpText, 0);
	CDuiString sText;
	//sText = (LPCWSTR)lpText;
	UISTRING_CONVERSION;
	sText = UIW2T(lpText);
	delete[] lpText;
	return sText;
}

int CRichEditUI::SetSelAll()
{
	return SetSel(0, -1);
}

int CRichEditUI::SetSelNone()
{
	return SetSel(-1, 0);
}

bool CRichEditUI::GetZoom(int& nNum, int& nDen) const
{
	LRESULT lResult;
	TxSendMessage(EM_GETZOOM, (WPARAM)&nNum, (LPARAM)&nDen, &lResult);
	return (uiBool)lResult == uiTrue;
}

bool CRichEditUI::SetZoom(int nNum, int nDen)
{
	if (nNum < 0 || nNum > 64) return false;
	if (nDen < 0 || nDen > 64) return false;
	LRESULT lResult;
	TxSendMessage(EM_SETZOOM, nNum, nDen, &lResult);
	return (uiBool)lResult == uiTrue;
}

bool CRichEditUI::SetZoomOff()
{
	LRESULT lResult;
	TxSendMessage(EM_SETZOOM, 0, 0, &lResult);
	return (uiBool)lResult == uiTrue;
}

WORD CRichEditUI::GetSelectionType() const
{
	LRESULT lResult;
	TxSendMessage(EM_SELECTIONTYPE, 0, 0, &lResult);
	return (WORD)lResult;
}

bool CRichEditUI::GetAutoURLDetect() const
{
	LRESULT lResult;
	TxSendMessage(EM_GETAUTOURLDETECT, 0, 0, &lResult);
	return (uiBool)lResult == uiTrue;
}

bool CRichEditUI::SetAutoURLDetect(bool bAutoDetect)
{
	LRESULT lResult;
	TxSendMessage(EM_AUTOURLDETECT, bAutoDetect, 0, &lResult);
	return (uiBool)lResult == uiFalse;
}

DWORD CRichEditUI::GetEventMask() const
{
	LRESULT lResult;
	TxSendMessage(EM_GETEVENTMASK, 0, 0, &lResult);
	return (DWORD)lResult;
}

DWORD CRichEditUI::SetEventMask(DWORD dwEventMask)
{
	LRESULT lResult;
	TxSendMessage(EM_SETEVENTMASK, 0, dwEventMask, &lResult);
	return (DWORD)lResult;
}

CDuiString CRichEditUI::GetTextRange(long nStartChar, long nEndChar) const
{
	TEXTRANGEW tr = { 0 };
	tr.chrg.cpMin = nStartChar;
	tr.chrg.cpMax = nEndChar;
	LPWSTR lpText = NULL;
	lpText = new WCHAR[nEndChar - nStartChar + 1];
	::ZeroMemory(lpText, (nEndChar - nStartChar + 1) * sizeof(WCHAR));
	tr.lpstrText = lpText;
	TxSendMessage(EM_GETTEXTRANGE, 0, (LPARAM)&tr, 0);
	CDuiString sText;
	//sText = (LPCWSTR)lpText;
	UISTRING_CONVERSION;
	sText = UIW2T(lpText);
	delete[] lpText;
	return sText;
}

void CRichEditUI::HideSelection(bool bHide, bool bChangeStyle)
{
	TxSendMessage(EM_HIDESELECTION, bHide, bChangeStyle, 0);
}

void CRichEditUI::ScrollCaret()
{
	TxSendMessage(EM_SCROLLCARET, 0, 0, 0);
}

int CRichEditUI::InsertText(long nInsertAfterChar, LPCTSTR lpstrText, bool bCanUndo)
{
	int nRet = SetSel(nInsertAfterChar, nInsertAfterChar);
	ReplaceSel(lpstrText, bCanUndo);
	return nRet;
}

int CRichEditUI::AppendText(LPCTSTR lpstrText, bool bCanUndo)
{
	int nRet = SetSel(-1, -1);
	ReplaceSel(lpstrText, bCanUndo);
	return nRet;
}

DWORD CRichEditUI::GetDefaultCharFormat(CHARFORMAT2 &cf) const
{
	cf.cbSize = sizeof(CHARFORMAT2);
	LRESULT lResult;
	TxSendMessage(EM_GETCHARFORMAT, 0, (LPARAM)&cf, &lResult);
	return (DWORD)lResult;
}

bool CRichEditUI::SetDefaultCharFormat(CHARFORMAT2 &cf)
{
	if( !m_pTwh ) return false;
	cf.cbSize = sizeof(CHARFORMAT2);
	LRESULT lResult;
	TxSendMessage(EM_SETCHARFORMAT, 0, (LPARAM)&cf, &lResult);
	if( (uiBool)lResult == uiTrue ) {
		CHARFORMAT2W cfw;
		cfw.cbSize = sizeof(CHARFORMAT2W);
		TxSendMessage(EM_GETCHARFORMAT, 1, (LPARAM)&cfw, 0);
		m_pTwh->SetCharFormat(cfw);
		return true;
	}
	return false;
}

DWORD CRichEditUI::GetSelectionCharFormat(CHARFORMAT2 &cf) const
{
	cf.cbSize = sizeof(CHARFORMAT2);
	LRESULT lResult;
	TxSendMessage(EM_GETCHARFORMAT, 1, (LPARAM)&cf, &lResult);
	return (DWORD)lResult;
}

bool CRichEditUI::SetSelectionCharFormat(CHARFORMAT2 &cf)
{
	if( !m_pTwh ) return false;
	cf.cbSize = sizeof(CHARFORMAT2);
	LRESULT lResult;
	TxSendMessage(EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf, &lResult);
	return (uiBool)lResult == uiTrue;
}

bool CRichEditUI::SetWordCharFormat(CHARFORMAT2 &cf)
{
	if( !m_pTwh ) return false;
	cf.cbSize = sizeof(CHARFORMAT2);
	LRESULT lResult;
	TxSendMessage(EM_SETCHARFORMAT, SCF_SELECTION|SCF_WORD, (LPARAM)&cf, &lResult); 
	return (uiBool)lResult == uiTrue;
}

DWORD CRichEditUI::GetParaFormat(PARAFORMAT2 &pf) const
{
	pf.cbSize = sizeof(PARAFORMAT2);
	LRESULT lResult;
	TxSendMessage(EM_GETPARAFORMAT, 0, (LPARAM)&pf, &lResult);
	return (DWORD)lResult;
}

bool CRichEditUI::SetParaFormat(PARAFORMAT2 &pf)
{
	if( !m_pTwh ) return false;
	pf.cbSize = sizeof(PARAFORMAT2);
	LRESULT lResult;
	TxSendMessage(EM_SETPARAFORMAT, 0, (LPARAM)&pf, &lResult);
	if( (uiBool)lResult == uiTrue ) {
		m_pTwh->SetParaFormat(pf);
		return true;
	}
	return false;
}

bool CRichEditUI::CanUndo()
{
	if( !m_pTwh ) return false;
	LRESULT lResult;
	TxSendMessage(EM_CANUNDO, 0, 0, &lResult);
	return (uiBool)lResult == uiTrue; 
}

bool CRichEditUI::CanRedo()
{
	if( !m_pTwh ) return false;
	LRESULT lResult;
	TxSendMessage(EM_CANREDO, 0, 0, &lResult);
	return (uiBool)lResult == uiTrue; 
}

bool CRichEditUI::CanPaste()
{
	if( !m_pTwh ) return false;
	LRESULT lResult;
	TxSendMessage(EM_CANPASTE, 0, 0, &lResult);
	return (uiBool)lResult == uiTrue; 
}
bool CRichEditUI::Redo()
{ 
	if( !m_pTwh ) return false;
	LRESULT lResult;
	TxSendMessage(EM_REDO, 0, 0, &lResult);
	return (uiBool)lResult == uiTrue; 
}

bool CRichEditUI::Undo()
{ 
	if( !m_pTwh ) return false;
	LRESULT lResult;
	TxSendMessage(EM_UNDO, 0, 0, &lResult);
	return (uiBool)lResult == uiTrue; 
}

void CRichEditUI::Clear()
{ 
	TxSendMessage(WM_CLEAR, 0, 0, 0); 
}

void CRichEditUI::Copy()
{ 
	TxSendMessage(WM_COPY, 0, 0, 0); 
}

void CRichEditUI::Cut()
{ 
	TxSendMessage(WM_CUT, 0, 0, 0); 
}

void CRichEditUI::Paste()
{ 
	TxSendMessage(WM_PASTE, 0, 0, 0); 
}

int CRichEditUI::GetLineCount() const
{ 
	if( !m_pTwh ) return 0;
	LRESULT lResult;
	TxSendMessage(EM_GETLINECOUNT, 0, 0, &lResult);
	return (int)lResult; 
}

CDuiString CRichEditUI::GetLine(int nIndex, int nMaxLength) const
{
	LPWSTR lpText = NULL;
	lpText = new WCHAR[nMaxLength + 1];
	::ZeroMemory(lpText, (nMaxLength + 1) * sizeof(WCHAR));
	*(LPWORD)lpText = (WORD)nMaxLength;
	TxSendMessage(EM_GETLINE, nIndex, (LPARAM)lpText, 0);
	CDuiString sText;
	//sText = (LPCWSTR)lpText;
	UISTRING_CONVERSION;
	sText = UIW2T(lpText);
	delete[] lpText;
	return sText;
}

int CRichEditUI::LineIndex(int nLine) const
{
	LRESULT lResult;
	TxSendMessage(EM_LINEINDEX, nLine, 0, &lResult);
	return (int)lResult;
}

int CRichEditUI::LineLength(int nLine) const
{
	LRESULT lResult;
	TxSendMessage(EM_LINELENGTH, nLine, 0, &lResult);
	return (int)lResult;
}

bool CRichEditUI::LineScroll(int nLines, int nChars)
{
	LRESULT lResult;
	TxSendMessage(EM_LINESCROLL, nChars, nLines, &lResult);
	return (uiBool)lResult == uiTrue;
}

CDuiPoint CRichEditUI::GetCharPos(long lChar) const
{ 
	CDuiPoint pt; 
	TxSendMessage(EM_POSFROMCHAR, (WPARAM)&pt, (LPARAM)lChar, 0); 
	return pt;
}

long CRichEditUI::LineFromChar(long nIndex) const
{ 
	if( !m_pTwh ) return 0L;
	LRESULT lResult;
	TxSendMessage(EM_EXLINEFROMCHAR, 0, nIndex, &lResult);
	return (long)lResult;
}

CDuiPoint CRichEditUI::PosFromChar(UINT nChar) const
{ 
	POINTL pt; 
	TxSendMessage(EM_POSFROMCHAR, (WPARAM)&pt, nChar, 0); 
	return CDuiPoint(pt.x, pt.y); 
}

int CRichEditUI::CharFromPos(CDuiPoint pt) const
{ 
	POINTL ptl = {pt.x, pt.y}; 
	if( !m_pTwh ) return 0;
	LRESULT lResult;
	TxSendMessage(EM_CHARFROMPOS, 0, (LPARAM)&ptl, &lResult);
	return (int)lResult; 
}

void CRichEditUI::EmptyUndoBuffer()
{ 
	TxSendMessage(EM_EMPTYUNDOBUFFER, 0, 0, 0); 
}

UINT CRichEditUI::SetUndoLimit(UINT nLimit)
{ 
	if( !m_pTwh ) return 0;
	LRESULT lResult;
	TxSendMessage(EM_SETUNDOLIMIT, (WPARAM) nLimit, 0, &lResult);
	return (UINT)lResult; 
}

long CRichEditUI::StreamIn(int nFormat, EDITSTREAM &es)
{ 
	if( !m_pTwh ) return 0L;
	LRESULT lResult;
	TxSendMessage(EM_STREAMIN, nFormat, (LPARAM)&es, &lResult);
	return (long)lResult;
}

long CRichEditUI::StreamOut(int nFormat, EDITSTREAM &es)
{ 
	if( !m_pTwh ) return 0L;
	LRESULT lResult;
	TxSendMessage(EM_STREAMOUT, nFormat, (LPARAM)&es, &lResult);
	return (long)lResult; 
}

void CRichEditUI::SetAccumulateDBCMode( bool bDBCMode )
{
	m_fAccumulateDBC = bDBCMode;
}

bool CRichEditUI::IsAccumulateDBCMode()
{
	return m_fAccumulateDBC;
}

void CRichEditUI::DoInit()
{
	if(m_bInited)
		return ;

	CREATESTRUCT cs;
	cs.style = m_lTwhStyle;
	cs.x = 0;
	cs.y = 0;
	cs.cy = 0;
	cs.cx = 0;
	cs.lpszName = m_sText.GetData();
	CreateHost(this, &cs, &m_pTwh);
	if( m_pTwh ) {
		if( m_bTransparent ) m_pTwh->SetTransparent(uiTrue);
		LRESULT lResult;
		m_pTwh->GetTextServices()->TxSendMessage(EM_SETLANGOPTIONS, 0, 0, &lResult);
		m_pTwh->GetTextServices()->TxSendMessage(EM_SETEVENTMASK, 0, ENM_DROPFILES|ENM_LINK|ENM_CHANGE, &lResult);
		m_pTwh->OnTxInPlaceActivate(NULL);
		m_pManager->AddMessageFilter(this);
		if( m_pManager->IsLayered() ) m_pManager->SetTimer(this, DEFAULT_TIMERID, ::GetCaretBlinkTime());
		if (!IsEnabled()) {
			m_pTwh->SetColor(m_pManager->GetDefaultDisabledColor());
		}
		if (m_pManager != NULL)
			m_uHostFontDpi = m_pManager->GetDPIObj()->GetDPI();
	}

	m_bInited= true;
}

HRESULT CRichEditUI::TxSendMessage(UINT msg, WPARAM wparam, LPARAM lparam, LRESULT *plresult) const
{
	if( m_pTwh ) {
		if( msg == WM_KEYDOWN && TCHAR(wparam) == VK_RETURN ) {
			if( !m_bWantReturn || (::GetKeyState(VK_CONTROL) < 0 && !m_bWantCtrlReturn) ) {
				if( m_pManager != NULL ) m_pManager->SendNotify((CControlUI*)this, DUI_MSGTYPE_RETURN);
				return S_OK;
			}
		}
		return m_pTwh->GetTextServices()->TxSendMessage(msg, wparam, lparam, plresult);
	}
	return S_FALSE;
}

IDropTarget* CRichEditUI::GetTxDropTarget()
{
	IDropTarget *pdt = NULL;
	if( m_pTwh->GetTextServices()->TxGetDropTarget(&pdt) == NOERROR ) return pdt;
	return NULL;
}

bool CRichEditUI::OnTxViewChanged()
{
	return true;
}

bool CRichEditUI::SetDropAcceptFile(bool bAccept) 
{
	LRESULT lResult;
	TxSendMessage(EM_SETEVENTMASK, 0,ENM_DROPFILES|ENM_LINK, // ENM_CHANGE| ENM_CORRECTTEXT | ENM_DRAGDROPDONE | ENM_DROPFILES | ENM_IMECHANGE | ENM_LINK | ENM_OBJECTPOSITIONS | ENM_PROTECTED | ENM_REQUESTRESIZE | ENM_SCROLL | ENM_SELCHANGE | ENM_UPDATE,
		&lResult);
	return (uiBool)lResult == uiFalse;
}

void CRichEditUI::OnTxNotify(DWORD iNotify, void *pv)
{
	switch(iNotify)
	{ 
	case EN_CHANGE:
		{
			GetManager()->SendNotify(this, DUI_MSGTYPE_TEXTCHANGED);
			if(IsAutoCalcWidth() || IsAutoCalcHeight())
				NeedParentUpdate();
			break;
		}
	case EN_DROPFILES:   
	case EN_MSGFILTER:   
	case EN_OLEOPFAILED:   
	case EN_PROTECTED:   
	case EN_SAVECLIPBOARD:   
	case EN_SELCHANGE:   
	case EN_STOPNOUNDO:   
	case EN_LINK:   
	case EN_OBJECTPOSITIONS:   
	case EN_DRAGDROPDONE:   
		{
			if(pv)                        // Fill out NMHDR portion of pv   
			{   
				LONG nId =  GetWindowLong(this->GetManager()->GetPaintWindow(), GWL_ID);   
				NMHDR  *phdr = (NMHDR *)pv;   
				phdr->hwndFrom = this->GetManager()->GetPaintWindow();   
				phdr->idFrom = nId;   
				phdr->code = iNotify;  

				if(SendMessage(this->GetManager()->GetPaintWindow(), WM_NOTIFY, (WPARAM) nId, (LPARAM) pv))   
				{   
					//hr = S_FALSE;   
				}   
			}    
		}
		break;
	}
}

// 多行非rich格式的richedit有一个滚动条bug，在最后一行是空行时，LineDown和SetScrollPos无法滚动到最后
// 引入iPos就是为了修正这个bug
void CRichEditUI::SetScrollPos(CDuiSize szPos, bool bMsg)
{
	int cx = 0;
	int cy = 0;
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) {
		int iLastScrollPos = m_pVerticalScrollBar->GetScrollPos();
		m_pVerticalScrollBar->SetScrollPos(szPos.cy);
		cy = m_pVerticalScrollBar->GetScrollPos() - iLastScrollPos;
	}
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) {
		int iLastScrollPos = m_pHorizontalScrollBar->GetScrollPos();
		m_pHorizontalScrollBar->SetScrollPos(szPos.cx);
		cx = m_pHorizontalScrollBar->GetScrollPos() - iLastScrollPos;
	}
	if( cy != 0 ) {
		int iPos = 0;
		if( m_pTwh && !m_bRich && m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) 
			iPos = m_pVerticalScrollBar->GetScrollPos();
		WPARAM wParam = MAKEWPARAM(SB_THUMBPOSITION, m_pVerticalScrollBar->GetScrollPos());
		TxSendMessage(WM_VSCROLL, wParam, 0L, 0);
		if( m_pTwh && !m_bRich && m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) {
			if( cy > 0 && m_pVerticalScrollBar->GetScrollPos() <= iPos )
				m_pVerticalScrollBar->SetScrollPos(iPos);
		}
	}
	if( cx != 0 ) {
		WPARAM wParam = MAKEWPARAM(SB_THUMBPOSITION, m_pHorizontalScrollBar->GetScrollPos());
		TxSendMessage(WM_HSCROLL, wParam, 0L, 0);
	}
}

void CRichEditUI::LineUp()
{
	TxSendMessage(WM_VSCROLL, SB_LINEUP, 0L, 0);
}

void CRichEditUI::LineDown()
{
	int iPos = 0;
	if( m_pTwh && !m_bRich && m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) 
		iPos = m_pVerticalScrollBar->GetScrollPos();
	TxSendMessage(WM_VSCROLL, SB_LINEDOWN, 0L, 0);
	if( m_pTwh && !m_bRich && m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) {
		if( m_pVerticalScrollBar->GetScrollPos() <= iPos )
			m_pVerticalScrollBar->SetScrollPos(m_pVerticalScrollBar->GetScrollRange());
	}
}

void CRichEditUI::PageUp()
{
	TxSendMessage(WM_VSCROLL, SB_PAGEUP, 0L, 0);
}

void CRichEditUI::PageDown()
{
	TxSendMessage(WM_VSCROLL, SB_PAGEDOWN, 0L, 0);
}

void CRichEditUI::HomeUp()
{
	TxSendMessage(WM_VSCROLL, SB_TOP, 0L, 0);
}

void CRichEditUI::EndDown()
{
	TxSendMessage(WM_VSCROLL, SB_BOTTOM, 0L, 0);
}

void CRichEditUI::LineLeft()
{
	TxSendMessage(WM_HSCROLL, SB_LINELEFT, 0L, 0);
}

void CRichEditUI::LineRight()
{
	TxSendMessage(WM_HSCROLL, SB_LINERIGHT, 0L, 0);
}

void CRichEditUI::PageLeft()
{
	TxSendMessage(WM_HSCROLL, SB_PAGELEFT, 0L, 0);
}

void CRichEditUI::PageRight()
{
	TxSendMessage(WM_HSCROLL, SB_PAGERIGHT, 0L, 0);
}

void CRichEditUI::HomeLeft()
{
	TxSendMessage(WM_HSCROLL, SB_LEFT, 0L, 0);
}

void CRichEditUI::EndRight()
{
	TxSendMessage(WM_HSCROLL, SB_RIGHT, 0L, 0);
}

void CRichEditUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pParent != NULL ) m_pParent->DoEvent(event);
		else CControlUI::DoEvent(event);
		return;
	}

	if( event.Type == UIEVENT_SETCURSOR && IsEnabled() )
	{
		if( m_pTwh && m_pTwh->DoSetCursor(NULL, &event.ptMouse) ) {
			return;
		}
	}
	else if( event.Type == UIEVENT_WINDOWSIZE ) {
		if( m_pTwh ) m_pTwh->NeedFreshCaret();
	}
	else if( event.Type == UIEVENT_SETFOCUS ) {
		if( m_pTwh ) {
			m_pTwh->OnTxInPlaceActivate(NULL);
			m_pTwh->GetTextServices()->TxSendMessage(WM_SETFOCUS, 0, 0, 0);
		}
		SetFocusState(true);
		Invalidate();
		return;
	}
	if( event.Type == UIEVENT_KILLFOCUS )  {
		if( m_pTwh ) {
			m_pTwh->OnTxInPlaceActivate(NULL);
			m_pTwh->GetTextServices()->TxSendMessage(WM_KILLFOCUS, 0, 0, 0);
		}
		SetFocusState(false);
		Invalidate();
		return;
	}
	else if( event.Type == UIEVENT_TIMER ) {
		if( event.wParam == DEFAULT_TIMERID ) {
			if( m_pTwh && m_pManager->IsLayered() && IsFocused() ) {
				if (::GetFocus() != m_pManager->GetPaintWindow()) return;
				m_bDrawCaret = !m_bDrawCaret;
				CDuiPoint ptCaret;
				::GetCaretPos(&ptCaret);
				CDuiRect rcCaret(ptCaret.x, ptCaret.y, ptCaret.x + m_pTwh->GetCaretWidth(), 
					ptCaret.y + m_pTwh->GetCaretHeight() );
				CDuiRect rcTemp = rcCaret;
				if( !rcCaret.Intersect(rcTemp, m_rcItem) ) return;
				CControlUI* pParent = this;
				CDuiRect rcParent;
				while( pParent = pParent->GetParent() ) {
					rcTemp = rcCaret;
					rcParent = pParent->GetPos();
					if( !rcCaret.Intersect(rcTemp, rcParent) ) {
						return;
					}
				}                    
				m_pManager->Invalidate(rcCaret);
			}
			return;
		}
		if( m_pTwh ) {
			m_pTwh->GetTextServices()->TxSendMessage(WM_TIMER, event.wParam, event.lParam, 0);
		} 
		return;
	}
	if( event.Type == UIEVENT_SCROLLWHEEL ) {
		if( (event.wKeyState & MK_CONTROL) != 0  ) {
			return;
		}
	}
	if( event.Type == UIEVENT_BUTTONDOWN || event.Type == UIEVENT_DBLCLICK ) 
	{
		return;
	}
	if( event.Type == UIEVENT_MOUSEMOVE ) 
	{
		return;
	}
	if( event.Type == UIEVENT_BUTTONUP ) 
	{
		return;
	}
	if( event.Type > UIEVENT__KEYBEGIN && event.Type < UIEVENT__KEYEND )
	{
		return;
	}
	CContainerUI::DoEvent(event);
}

CDuiSize CRichEditUI::EstimateSize(CDuiSize szAvailable)
{
	SyncHostFont();
	if (m_pTwh && (IsAutoCalcWidth() || IsAutoCalcHeight()))
	{
		CDuiSize szNeed;
		CDuiRect rc = szAvailable;
		CDuiRect rcInset = GetInset();
		rc.SetInset(rcInset);

		CDuiRect rcText = rc;
		rcText.SetPadding(m_rcTextPadding);

		CDuiRect rcScrollView = rcText;

		bool bVScrollBarVisiable = false;
		if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) {
			bVScrollBarVisiable = true;
			rc.Offset(0, -m_pVerticalScrollBar->GetScrollPos());
			rc.bottom += m_pVerticalScrollBar->GetScrollRange();
			rc.right -= m_pVerticalScrollBar->GetFixedWidth();
			rcScrollView.right -= m_pVerticalScrollBar->GetFixedWidth();
		}
		if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) {
			rc.Offset(-m_pHorizontalScrollBar->GetScrollPos(), 0);
			rc.right += m_pHorizontalScrollBar->GetScrollRange();
			rc.bottom -= m_pHorizontalScrollBar->GetFixedHeight();
			rcScrollView.bottom -= m_pHorizontalScrollBar->GetFixedHeight();
		}

		CDuiRect rcScrollTextView = rcScrollView;
		rcScrollTextView.SetPadding(m_rcTextPadding);

		m_pTwh->SetClientRect(&rcScrollTextView);

		LONG lWidth = rcText.GetWidth();
		
		if(m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible()) 
			lWidth += m_pVerticalScrollBar->GetFixedWidth();
		LONG lHeight = 0;
		SIZEL szExtent = { -1, -1 };
		int hret = m_pTwh->GetTextServices()->TxGetNaturalSize(
			DVASPECT_CONTENT, 
			GetManager()->GetPaintDC(), 
			NULL,
			NULL,
			TXTNS_FITTOCONTENT,
			&szExtent,
			&lWidth,
			&lHeight);

		if(IsAutoCalcWidth())
		{
			szNeed.cx = lWidth + m_rcTextPadding.left + m_rcTextPadding.right + rcInset.left + rcInset.right;
			if(szNeed.cx < GetMinWidth()) szNeed.cx = GetMinWidth();
			if(szNeed.cx > GetMaxWidth()) szNeed.cx = GetMaxWidth();
		}

		if(IsAutoCalcHeight())
		{
			szNeed.cy = lHeight + m_rcTextPadding.top + m_rcTextPadding.bottom + rcInset.top + rcInset.bottom;
			if(szNeed.cy < GetMinHeight()) szNeed.cy = GetMinHeight();
			if(szNeed.cy > GetMaxHeight()) szNeed.cy = GetMaxHeight();
		}
		
		szNeed.Inflate(0, 5);
		return LogicalToPixel(szNeed);
	}
	//return CDuiSize(m_rcItem); // 这种方式在第一次设置大小之后就大小不变了
	return CContainerUI::EstimateSize(szAvailable);
}

void CRichEditUI::SetPos(CDuiRect rc, bool bNeedInvalidate)
{
	SyncHostFont();
	CControlUI::SetPos(rc, bNeedInvalidate);
	rc = m_rcItem;

	//////////////////////////////////////////////////////////////////////////
	//add by liqs99, 实现单行时RichEdit垂直居中
	if(!IsMultiLine())
	{
		if((m_uTextStyle & DT_TOP) == DT_TOP)
		{
			CDuiSize sz = GetManager()->Render()->GetTextSize(_T("A"), GetRuntimeFont(), 0);
			rc.top += (rc.GetHeight() - sz.cy) / 2;
		}
		else if((m_uTextStyle & DT_VCENTER) == DT_VCENTER)
		{
			CDuiSize sz = GetManager()->Render()->GetTextSize(_T("A"), GetRuntimeFont(), 0);
			rc.top += (rc.GetHeight() - sz.cy) / 2;
			rc.bottom -= (rc.GetHeight() - sz.cy) / 2;
		}
		else if((m_uTextStyle & DT_BOTTOM) == DT_BOTTOM)
		{
			CDuiSize sz = GetManager()->Render()->GetTextSize(_T("A"), GetRuntimeFont(), 0);
			rc.top += rc.GetHeight() - sz.cy;
		}
	}
	//////////////////////////////////////////////////////////////////////////

	CDuiRect rcInset = GetInset();
	rc.SetInset(rcInset);

	CDuiRect rcScrollView = rc;

	bool bVScrollBarVisiable = false;
	if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) {
		bVScrollBarVisiable = true;
		rc.Offset(0, -m_pVerticalScrollBar->GetScrollPos());
		rc.bottom += m_pVerticalScrollBar->GetScrollRange();
		rc.right -= m_pVerticalScrollBar->GetFixedWidth();
		rcScrollView.right -= m_pVerticalScrollBar->GetFixedWidth();
	}
	if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) {
		rc.Offset(-m_pHorizontalScrollBar->GetScrollPos(), 0);
		rc.right += m_pHorizontalScrollBar->GetScrollRange();
		rc.bottom -= m_pHorizontalScrollBar->GetFixedHeight();
		rcScrollView.bottom -= m_pHorizontalScrollBar->GetFixedHeight();
	}

	if( m_pTwh != NULL ) {
		CDuiRect rcScrollTextView = rcScrollView;
		rcScrollTextView.SetPadding(m_rcTextPadding);
		CDuiRect rcText = rc;
		rcText.SetPadding(m_rcTextPadding);
		m_pTwh->SetClientRect(&rcScrollTextView);
		if( bVScrollBarVisiable && (!m_pVerticalScrollBar->IsVisible() || m_bVScrollBarFixing) ) {
			LONG lWidth = rcText.GetWidth() + m_pVerticalScrollBar->GetFixedWidth();
			LONG lHeight = 0;
			SIZEL szExtent = { -1, -1 };
			m_pTwh->GetTextServices()->TxGetNaturalSize(
				DVASPECT_CONTENT, 
				GetManager()->GetPaintDC(), 
				NULL,
				NULL,
				TXTNS_FITTOCONTENT,
				&szExtent,
				&lWidth,
				&lHeight);
			if( lHeight > rcText.GetHeight() ) {
				m_pVerticalScrollBar->SetVisible(true);
				m_pVerticalScrollBar->SetScrollPos(0);
				m_bVScrollBarFixing = true;
			}
			else {
				if( m_bVScrollBarFixing ) {
					m_pVerticalScrollBar->SetVisible(false);
					m_bVScrollBarFixing = false;
				}
			}
		}
	}

	if( m_pVerticalScrollBar != NULL && m_pVerticalScrollBar->IsVisible() ) {
		CDuiRect rcScrollBarPos(rcScrollView.right, rcScrollView.top,
			rcScrollView.right + m_pVerticalScrollBar->GetFixedWidth(), rcScrollView.bottom);
		m_pVerticalScrollBar->SetPos(rcScrollBarPos, false);
	}
	if( m_pHorizontalScrollBar != NULL && m_pHorizontalScrollBar->IsVisible() ) {
		CDuiRect rcScrollBarPos(rcScrollView.left, rcScrollView.bottom, rcScrollView.right,
			rcScrollView.bottom + m_pHorizontalScrollBar->GetFixedHeight());
		m_pHorizontalScrollBar->SetPos(rcScrollBarPos, false);
	}

	for( int it = 0; it < m_items.GetSize(); it++ ) {
		CControlUI* pControl = static_cast<CControlUI*>(m_items[it]);
		if( !pControl->IsVisible() ) continue;
		if( pControl->IsFloat() ) {
			SetFloatPos(it);
		}
		else {
			CDuiSize sz = rc;
			if( sz.cx < pControl->GetMinWidth() ) sz.cx = pControl->GetMinWidth();
			if( sz.cx > pControl->GetMaxWidth() ) sz.cx = pControl->GetMaxWidth();
			if( sz.cy < pControl->GetMinHeight() ) sz.cy = pControl->GetMinHeight();
			if( sz.cy > pControl->GetMaxHeight() ) sz.cy = pControl->GetMaxHeight();
			CDuiRect rcCtrl(rc.left, rc.top, rc.left + sz.cx, rc.top + sz.cy);
			pControl->SetPos(rcCtrl, false);
		}
	}
}

void CRichEditUI::Move(CDuiSize szOffset, bool bNeedInvalidate)
{
	CContainerUI::Move(szOffset, bNeedInvalidate);
	if( m_pTwh != NULL ) {
		CDuiRect rc = m_rcItem;
		CDuiRect rcInset = GetInset();
		rc.SetInset(rcInset);

		if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) rc.right -= m_pVerticalScrollBar->GetFixedWidth();
		if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) rc.bottom -= m_pHorizontalScrollBar->GetFixedHeight();
		m_pTwh->SetClientRect(&rc);
	}
}

bool CRichEditUI::DoPaint(UIRender *pRender, const CDuiRect& rcPaint, CControlUI* pStopControl)
{
	SyncHostFont();
	CDuiRect rcTemp;
	if( !rcTemp.Intersect(rcPaint, m_rcItem) ) return true;

	UIClip clip;
	clip.GenerateClip(pRender, rcTemp);
	CControlUI::DoPaint(pRender, rcPaint, pStopControl);

	if( m_pTwh ) {
		CDuiRect rc;
		m_pTwh->GetControlRect(&rc);
		// Remember wparam is actually the hdc and lparam is the update
		// rect because this message has been preprocessed by the window.
		m_pTwh->GetTextServices()->TxDraw(
			DVASPECT_CONTENT,  		// Draw Aspect
			/*-1*/0,				// Lindex
			NULL,					// Info for drawing optimazation
			NULL,					// target device information
			pRender->GetDC(),	   // Draw device HDC
			NULL, 				   	// Target device HDC
			(RECTL*)&rc,			// Bounding client rectangle
			NULL, 		            // Clipping rectangle for metafiles
			(CDuiRect*)&rcPaint,		// Update rectangle
			NULL, 	   				// Call back function
			NULL,					// Call back parameter
			0);				        // What view of the object
		if( m_bVScrollBarFixing ) {
			LONG lWidth = rc.GetWidth() + m_pVerticalScrollBar->GetFixedWidth();
			LONG lHeight = 0;
			SIZEL szExtent = { -1, -1 };
			m_pTwh->GetTextServices()->TxGetNaturalSize(
				DVASPECT_CONTENT, 
				GetManager()->GetPaintDC(), 
				NULL,
				NULL,
				TXTNS_FITTOCONTENT,
				&szExtent,
				&lWidth,
				&lHeight);
			if( lHeight <= rc.GetHeight() ) {
				NeedUpdate();
			}
		}
	}

	if( m_items.GetSize() > 0 ) {
		CDuiRect rc = m_rcItem;
		CDuiRect rcInset = GetInset();
		rc.SetInset(rcInset);
		if( m_pVerticalScrollBar && m_pVerticalScrollBar->IsVisible() ) rc.right -= m_pVerticalScrollBar->GetFixedWidth();
		if( m_pHorizontalScrollBar && m_pHorizontalScrollBar->IsVisible() ) rc.bottom -= m_pHorizontalScrollBar->GetFixedHeight();

		if( !rcTemp.Intersect(rcPaint, rc) ) {
			for( int it = 0; it < m_items.GetSize(); it++ ) {
				CControlUI* pControl = static_cast<CControlUI*>(m_items[it]);
				if( pControl == pStopControl ) return false;
				if( !pControl->IsVisible() ) continue;
				if( !rcTemp.Intersect(rcPaint, pControl->GetPos()) ) continue;
				if( pControl->IsFloat() ) {
					if( !rcTemp.Intersect(m_rcItem, pControl->GetPos()) ) continue;
					if( !pControl->Paint(pRender, rcPaint, pStopControl) ) return false;
				}
			}
		}
		else {
			UIClip childClip;
			childClip.GenerateClip(pRender, rcTemp);
			for( int it = 0; it < m_items.GetSize(); it++ ) {
				CControlUI* pControl = static_cast<CControlUI*>(m_items[it]);
				if( pControl == pStopControl ) return false;
				if( !pControl->IsVisible() ) continue;
				if( !rcTemp.Intersect(rcPaint, pControl->GetPos()) ) continue;
				if( pControl->IsFloat() ) {
					if( !rcTemp.Intersect(m_rcItem, pControl->GetPos()) ) continue;
					childClip.UseOldClipBegin(pRender);
					if( !pControl->Paint(pRender, rcPaint, pStopControl) ) return false;
					childClip.UseOldClipEnd(pRender);
				}
				else {
					if( !rcTemp.Intersect(rc, pControl->GetPos()) ) continue;
					if( !pControl->Paint(pRender, rcPaint, pStopControl) ) return false;
				}
			}
		}
	}

	if( m_pTwh && m_pTwh->IsShowCaret() && m_pManager->IsLayered() && IsFocused() && m_bDrawCaret ) {
		CDuiPoint ptCaret;
		::GetCaretPos(&ptCaret);
		if( m_rcItem.PtInRect(ptCaret) ) {
			CDuiRect rcCaret(ptCaret.x, ptCaret.y, ptCaret.x, ptCaret.y + m_pTwh->GetCaretHeight() );
			//光标颜色跟随文字色，未设置文字色时回落到黑色
			CDuiColor dwCaretColor = GetTextColor();
			if( dwCaretColor.IsTransparent() ) dwCaretColor = 0xFF000000;
			pRender->DrawLine(rcCaret, m_pTwh->GetCaretWidth(), dwCaretColor);
		}
	}

	if( m_pVerticalScrollBar != NULL ) {
		if( m_pVerticalScrollBar == pStopControl ) return false;
		if (m_pVerticalScrollBar->IsVisible()) {
			if( rcTemp.Intersect(rcPaint, m_pVerticalScrollBar->GetPos()) ) {
				if( !m_pVerticalScrollBar->Paint(pRender, rcPaint, pStopControl) ) return false;
			}
		}
	}

	if( m_pHorizontalScrollBar != NULL ) {
		if( m_pHorizontalScrollBar == pStopControl ) return false;
		if (m_pHorizontalScrollBar->IsVisible()) {
			if( rcTemp.Intersect(rcPaint, m_pHorizontalScrollBar->GetPos()) ) {
				if( !m_pHorizontalScrollBar->Paint(pRender, rcPaint, pStopControl) ) return false;
			}
		}
	}
	// 绘制提示文字
	CDuiString sDrawText = GetText();
	if(sDrawText.IsEmpty() && !IsFocused()) {
		CDuiColor dwTextColor = GetTipValueColor();
		CDuiString sTipValue = GetTipValue();
		CDuiRect rc = m_rcItem;
		rc.SetPadding(m_rcTextPadding);
		UINT uTextAlign = GetTipValueAlign();
		if(IsMultiLine()) uTextAlign |= DT_TOP;
		else uTextAlign |= DT_VCENTER;
		pRender->DrawText(rc, GetTextPadding(), sTipValue, dwTextColor, GetRuntimeFont(), uTextAlign);
	}
	return true;
}

void CRichEditUI::SetTipValue( LPCTSTR pStrTipValue )
{
	m_sTipValue	= pStrTipValue;
}

CDuiString CRichEditUI::GetTipValue()
{
	CLangPackageUI *pkg = GetLangPackage();
	if(pkg && GetResourceID() > 0)
	{
		CDuiString s = pkg->GetTipValue(GetResourceID());
		if(!s.IsEmpty()) return s; 
	}
	else if (IsResourceText())
	{
		CDuiString s = CLangManagerUI::LoadString(m_sTipValue);
		if(!s.IsEmpty()) return s;
	}

	return m_sTipValue;
}

void CRichEditUI::SetTipValueColor( CDuiColor dwColor )
{
	m_dwTipValueColor = dwColor;
}

CDuiColor CRichEditUI::GetTipValueColor()
{
	return m_dwTipValueColor;
}

void CRichEditUI::SetTipValueAlign(UINT uAlign)
{
	m_uTipValueAlign = uAlign;
	if(GetText().IsEmpty()) Invalidate();
}

UINT CRichEditUI::GetTipValueAlign()
{
	return m_uTipValueAlign;
}

void CRichEditUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcscmp(pstrName, _T("vscrollbar")) == 0 ) {
		if( _tcscmp(pstrValue, _T("true")) == 0 ) m_lTwhStyle |= ES_DISABLENOSCROLL | WS_VSCROLL;
	}
	if( _tcscmp(pstrName, _T("autovscroll")) == 0 ) {
		if( _tcscmp(pstrValue, _T("true")) == 0 ) m_lTwhStyle |= ES_AUTOVSCROLL;
	}
	else if( _tcscmp(pstrName, _T("hscrollbar")) == 0 ) {
		if( _tcscmp(pstrValue, _T("true")) == 0 ) m_lTwhStyle |= ES_DISABLENOSCROLL | WS_HSCROLL;
	}
	if( _tcscmp(pstrName, _T("autohscroll")) == 0 ) {
		if( _tcscmp(pstrValue, _T("true")) == 0 ) m_lTwhStyle |= ES_AUTOHSCROLL;
	}
	else if( _tcsicmp(pstrName, _T("multiline")) == 0 ) {
		SetMultiLine(_tcscmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcscmp(pstrName, _T("wanttab")) == 0 ) {
		SetWantTab(_tcscmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcscmp(pstrName, _T("wantreturn")) == 0 ) {
		SetWantReturn(_tcscmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcscmp(pstrName, _T("wantctrlreturn")) == 0 ) {
		SetWantCtrlReturn(_tcscmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcscmp(pstrName, _T("transparent")) == 0 ) {
		SetTransparent(_tcscmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcscmp(pstrName, _T("rich")) == 0 ) {
		SetRich(_tcscmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcscmp(pstrName, _T("paragraphindent")) == 0 ) {
		SetParagraphIndent(_tcscmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcscmp(pstrName, _T("multiline")) == 0 ) {
		if( _tcscmp(pstrValue, _T("false")) == 0 ) m_lTwhStyle &= ~ES_MULTILINE;
	}
	else if( _tcscmp(pstrName, _T("password")) == 0 ) {
		if( _tcscmp(pstrValue, _T("true")) == 0 ) m_lTwhStyle |= ES_PASSWORD;
	}
	else if( _tcsicmp(pstrName, _T("maxchar")) == 0 ) SetLimitText(_ttoi(pstrValue));
	else if( _tcsicmp(pstrName, _T("tipvalue")) == 0 ) SetTipValue(pstrValue);
	else if( _tcsicmp(pstrName, _T("tipvaluecolor")) == 0 ) SetTipValueColor(pstrValue);
	else if( _tcsicmp(pstrName, _T("tipvaluealign")) == 0 ) {
		if( _tcsstr(pstrValue, _T("left")) != NULL ) {
			m_uTipValueAlign = DT_SINGLELINE | DT_LEFT;
		}
		if( _tcsstr(pstrValue, _T("center")) != NULL ) {
			m_uTipValueAlign = DT_SINGLELINE | DT_CENTER;
		}
		if( _tcsstr(pstrValue, _T("right")) != NULL ) {
			m_uTipValueAlign = DT_SINGLELINE | DT_RIGHT;
		}
	}
	else CContainerUI::SetAttribute(pstrName, pstrValue);
}

LRESULT CRichEditUI::MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, bool& bHandled)
{
	if( !IsVisible() || !IsEnabled() ) return 0;
	if( !IsMouseEnabled() && uMsg >= WM_MOUSEFIRST && uMsg <= WM_MOUSELAST ) return 0;
	if( uMsg == WM_MOUSEWHEEL && (LOWORD(wParam) & MK_CONTROL) == 0 ) return 0;

	if (uMsg == WM_IME_COMPOSITION) {
		// 解决微软输入法位置异常的问题
		HIMC hIMC = ImmGetContext(GetManager()->GetPaintWindow());
		if (hIMC)  {
			CDuiPoint point;
			GetCaretPos(&point);

			COMPOSITIONFORM Composition;
			Composition.dwStyle = CFS_POINT;
			Composition.ptCurrentPos.x = point.x;
			Composition.ptCurrentPos.y = point.y;
			ImmSetCompositionWindow(hIMC, &Composition);

			ImmReleaseContext(GetManager()->GetPaintWindow(),hIMC);
		}

		return 0;
	}
	bool bWasHandled = true;
	if( (uMsg >= WM_MOUSEFIRST && uMsg <= WM_MOUSELAST) || uMsg == WM_SETCURSOR ) {
		if( !m_pTwh->IsCaptured() ) {
			switch (uMsg) {
			case WM_LBUTTONDOWN:
			case WM_LBUTTONUP:
			case WM_LBUTTONDBLCLK:
			case WM_RBUTTONDOWN:
			case WM_RBUTTONUP:
				{
					CDuiPoint pt(lParam);
					CControlUI* pHover = GetManager()->FindControl(pt);
					if(pHover != this) {
						bWasHandled = false;
						return 0;
					}
				}
				break;
			}
		}
		// Mouse message only go when captured or inside rect
		DWORD dwHitResult = m_pTwh->IsCaptured() ? HITRESULT_HIT : HITRESULT_OUTSIDE;
		if( dwHitResult == HITRESULT_OUTSIDE ) {
			CDuiRect rc;
			m_pTwh->GetControlRect(&rc);
			CDuiPoint pt(lParam);
			if( uMsg == WM_SETCURSOR ) {
				::GetCursorPos(&pt);
				::ScreenToClient(GetManager()->GetPaintWindow(), &pt);
			}
			else if( uMsg == WM_MOUSEWHEEL ) ::ScreenToClient(GetManager()->GetPaintWindow(), &pt);
			if( rc.PtInRect(pt) && !GetManager()->IsCaptured() ) dwHitResult = HITRESULT_HIT;
		}
		if( dwHitResult != HITRESULT_HIT ) return 0;
		if( uMsg == WM_SETCURSOR ) bWasHandled = false;
		else if( uMsg == WM_LBUTTONDOWN || uMsg == WM_LBUTTONDBLCLK || uMsg == WM_RBUTTONDOWN ) {
			if (!GetManager()->IsNoActivate()) ::SetFocus(GetManager()->GetPaintWindow());
			SetFocus();
		}

		if(uMsg == WM_LBUTTONUP)	//add by liqs99
		{
			if( m_pManager != NULL )
			{
				m_pManager->SendNotify(this, DUI_MSGTYPE_CLICK);
			}
		}
	}
#ifdef _UNICODE
	else if( uMsg >= WM_KEYFIRST && uMsg <= WM_KEYLAST ) {
#else
	else if( (uMsg >= WM_KEYFIRST && uMsg <= WM_KEYLAST) || uMsg == WM_CHAR || uMsg == WM_IME_CHAR ) {
#endif
		if( !IsFocused() ) return 0;
	}
#ifdef _USEIMM
	else if( uMsg == WM_IME_STARTCOMPOSITION ) {
		if( IsFocused() ) {
			CDuiPoint ptCaret;
			::GetCaretPos(&ptCaret);
			HIMC hMic = ::ImmGetContext(GetManager()->GetPaintWindow());
			COMPOSITIONFORM cpf;
			cpf.dwStyle = CFS_FORCE_POSITION;
			cpf.ptCurrentPos.x = ptCaret.x + m_pTwh->GetCaretWidth();
			cpf.ptCurrentPos.y = ptCaret.y;
			::ImmSetCompositionWindow(hMic, &cpf);

			// 此处原先把 UIFont* 当作 HFONT 使用，导致取到的 LOGFONT 无效
			UIFont* pFont = GetRuntimeFont();
			HFONT hFont = pFont != NULL ? pFont->GetHFONT() : NULL;
			if (hFont != NULL) {
				LOGFONT lf;
				::GetObject(hFont, sizeof(LOGFONT), &lf);
				::ImmSetCompositionFont(hMic, &lf);
			}

			::ImmReleaseContext(GetManager()->GetPaintWindow(), hMic);
		}
		bWasHandled = false;
		return 0;
	}
#endif
	else if( uMsg == WM_CONTEXTMENU ) {
		CDuiPoint pt(lParam);
		::ScreenToClient(GetManager()->GetPaintWindow(), &pt);
		CControlUI* pHover = GetManager()->FindControl(pt);
		if(pHover != this) {
			bWasHandled = false;
			return 0;
		}
		//创建一个弹出式菜单
		HMENU hPopMenu = CreatePopupMenu();
		AppendMenu(hPopMenu, 0, ID_RICH_UNDO, _T("撤销(&U)"));
		AppendMenu(hPopMenu, 0, ID_RICH_REDO, _T("重做(&R)"));
		AppendMenu(hPopMenu, MF_SEPARATOR, 0, _T(""));
		AppendMenu(hPopMenu, 0, ID_RICH_CUT, _T("剪切(&X)"));
		AppendMenu(hPopMenu, 0, ID_RICH_COPY, _T("复制(&C)"));
		AppendMenu(hPopMenu, 0, ID_RICH_PASTE, _T("粘帖(&V)"));
		AppendMenu(hPopMenu, 0, ID_RICH_CLEAR, _T("清空(&L)"));
		AppendMenu(hPopMenu, MF_SEPARATOR, 0, _T(""));
		AppendMenu(hPopMenu, 0, ID_RICH_SELECTALL, _T("全选(&A)"));

		//初始化菜单项
		UINT uUndo = (CanUndo() ? 0 : MF_GRAYED);
		EnableMenuItem(hPopMenu, ID_RICH_UNDO, MF_BYCOMMAND | uUndo);
		UINT uRedo = (CanRedo() ? 0 : MF_GRAYED);
		EnableMenuItem(hPopMenu, ID_RICH_REDO, MF_BYCOMMAND | uRedo);
		UINT uSel = ((GetSelectionType() != SEL_EMPTY) ? 0 : MF_GRAYED);
		UINT uReadonly = IsReadOnly() ? MF_GRAYED : 0;
		EnableMenuItem(hPopMenu, ID_RICH_CUT, MF_BYCOMMAND | uSel | uReadonly);
		EnableMenuItem(hPopMenu, ID_RICH_COPY, MF_BYCOMMAND | uSel);
		EnableMenuItem(hPopMenu, ID_RICH_CLEAR, MF_BYCOMMAND | uReadonly);
		EnableMenuItem(hPopMenu, ID_RICH_PASTE, MF_BYCOMMAND | uReadonly);
		::ClientToScreen(GetManager()->GetPaintWindow(), &pt);
		TrackPopupMenu(hPopMenu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, GetManager()->GetPaintWindow(), NULL);
		DestroyMenu(hPopMenu);
	}
	else if( uMsg == WM_COMMAND ) {
		bHandled = uiFalse;
		if( !IsFocused() ) return 0;
		UINT uCmd = (UINT)wParam;
		switch(uCmd) {
		case ID_RICH_UNDO:
			{
				Undo();
				break;
			}
		case ID_RICH_REDO:
			{
				Redo();
				break;
			}
		case ID_RICH_CUT:
			{
				Cut();
				break;
			}
		case ID_RICH_COPY:
			{
				Copy();
				break;
			}
		case ID_RICH_PASTE:
			{
				Paste();
				break;
			}
		case ID_RICH_CLEAR:
			{
				SetSel(0,-1);
				Clear();
				break;
			}
		case ID_RICH_SELECTALL:
			{
				SetSelAll();
				break;
			}
		default:break;
		}
	}
	else
	{
		switch( uMsg ) {
		case WM_HELP:
			bWasHandled = false;
			break;
		default:
			return 0;
		}
	}
	if(WM_CHAR == uMsg)
	{
#ifndef _UNICODE
		// check if we are waiting for 2 consecutive WM_CHAR messages
		if ( IsAccumulateDBCMode() )
		{
			if ( (::GetKeyState(VK_KANA) & 0x1) )
			{
				// turn off accumulate mode
				SetAccumulateDBCMode ( false );
				m_chLeadByte = 0;
			}
			else
			{
				if ( !m_chLeadByte )
				{
					// This is the first WM_CHAR message, 
					// accumulate it if this is a LeadByte.  Otherwise, fall thru to
					// regular WM_CHAR processing.
					if ( IsDBCSLeadByte ( (WORD)wParam ) )
					{
						// save the Lead Byte and don't process this message
						m_chLeadByte = (WORD)wParam << 8 ;

						//TCHAR a = (WORD)wParam << 8 ;
						return 0;
					}
				}
				else
				{
					// This is the second WM_CHAR message,
					// combine the current byte with previous byte.
					// This DBC will be handled as WM_IME_CHAR.
					wParam |= m_chLeadByte;
					uMsg = WM_IME_CHAR;

					// setup to accumulate more WM_CHAR
					m_chLeadByte = 0; 
				}
			}
		}
#endif
	}
	LRESULT lResult = 0;
	HRESULT Hr = TxSendMessage(uMsg, wParam, lParam, &lResult);
	if( Hr == S_OK ) bHandled = bWasHandled;
	else if( (uMsg >= WM_KEYFIRST && uMsg <= WM_KEYLAST) || uMsg == WM_CHAR || uMsg == WM_IME_CHAR )
		bHandled = bWasHandled;
	else if( uMsg >= WM_MOUSEFIRST && uMsg <= WM_MOUSELAST ) {
		if( m_pTwh->IsCaptured() ) bHandled = bWasHandled;
	}
	return lResult;
}

bool CRichEditUI::OnEnableResponseDefaultKeyEvent(WPARAM wParam)
{
	if(wParam == VK_RETURN && IsFocused() && (IsWantReturn() || IsWantCtrlReturn()) )
		return false;
	return true;
}

} // namespace DuiLib
#endif //#ifdef DUILIB_WIN32


	

