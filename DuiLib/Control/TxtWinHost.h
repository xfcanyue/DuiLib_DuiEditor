#ifndef __TXTWINHOST_H__
#define __TXTWINHOST_H__

#pragma once
#ifdef DUILIB_WIN32

#ifdef _USEIMM
#include <imm.h>
#pragma comment(lib, "imm32.lib")
#endif

#ifndef LY_PER_INCH
#define LY_PER_INCH 1440
#endif

#ifndef HIMETRIC_PER_INCH
#define HIMETRIC_PER_INCH 2540
#endif

#include <textserv.h>

namespace DuiLib {

class CTxtWinHost : public ITextHost
{
public:
	CTxtWinHost();
	HRESULT InitDefaultCharFormat(CHARFORMAT2W* pcf, HFONT hfont);
	HRESULT InitDefaultParaFormat(PARAFORMAT2* ppf);
	uiBool Init(CRichEditUI *re , const CREATESTRUCT *pcs);
	virtual ~CTxtWinHost();

	ITextServices* GetTextServices(void) { return pserv; }
	void SetClientRect(CDuiRect *prc);
	CDuiRect* GetClientRect() { return &rcClient; }
	uiBool IsWordWrap(void) { return fWordWrap; }
	void SetWordWrap(uiBool fWordWrap);
	uiBool IsReadOnly();
	void SetReadOnly(uiBool fReadOnly);

	void SetFont(HFONT hFont);
	void SetColor(CDuiColor dwColor);

	SIZEL* GetExtent();
	void SetExtent(SIZEL *psizelExtent);

	void LimitText(LONG nChars);

	uiBool IsCaptured();

	uiBool IsShowCaret();

	void NeedFreshCaret();

	INT GetCaretWidth();
	INT GetCaretHeight();

	uiBool GetAllowBeep();
	void SetAllowBeep(uiBool fAllowBeep);

	WORD GetDefaultAlign();
	void SetDefaultAlign(WORD wNewAlign);

	uiBool GetRichTextFlag();
	void SetRichTextFlag(uiBool fNew);

	LONG GetDefaultLeftIndent();
	void SetDefaultLeftIndent(LONG lNewIndent);

	uiBool SetSaveSelection(uiBool fSaveSelection);

	HRESULT OnTxInPlaceDeactivate();
	HRESULT OnTxInPlaceActivate(LPCRECT prcClient);

	uiBool GetActiveState(void) { return fInplaceActive; }

	uiBool DoSetCursor(CDuiRect *prc, CDuiPoint *pt);

	void SetTransparent(uiBool fTransparent);

	void GetControlRect(LPRECT prc);

	LONG SetAccelPos(LONG laccelpos);

	WCHAR SetPasswordChar(WCHAR chPasswordChar);

	void SetDisabled(uiBool fOn);

	LONG SetSelBarWidth(LONG lSelBarWidth);

	uiBool GetTimerState();

	void SetParagraphIndent(LONG lIdentSize);

	void SetCharFormat(CHARFORMAT2W &c);

	void SetParaFormat(PARAFORMAT2 &p);

	// -----------------------------
	//	IUnknown interface
	// -----------------------------
	virtual HRESULT _stdcall QueryInterface(REFIID riid, void **ppvObject) override;
	virtual ULONG _stdcall AddRef(void) override;
	virtual ULONG _stdcall Release(void) override;

	// -----------------------------
	//	ITextHost interface
	// -----------------------------
	virtual HDC TxGetDC() override;
	virtual INT TxReleaseDC(HDC hdc) override;
	virtual uiBool TxShowScrollBar(INT fnBar, uiBool fShow) override;
	virtual uiBool TxEnableScrollBar (INT fuSBFlags, INT fuArrowflags) override;
	virtual uiBool TxSetScrollRange(INT fnBar, LONG nMinPos, INT nMaxPos, uiBool fRedraw) override;
	virtual uiBool TxSetScrollPos (INT fnBar, INT nPos, uiBool fRedraw) override;
	virtual void TxInvalidateRect(LPCRECT prc, uiBool fMode) override;
	virtual void TxViewChange(uiBool fUpdate) override;
	virtual uiBool TxCreateCaret(HBITMAP hbmp, INT xWidth, INT yHeight) override;
	virtual uiBool TxShowCaret(uiBool fShow) override;
	virtual uiBool TxSetCaretPos(INT x, INT y) override;
	virtual uiBool TxSetTimer(UINT idTimer, UINT uTimeout) override;
	virtual void TxKillTimer(UINT idTimer) override;
	virtual void TxScrollWindowEx (INT dx, INT dy, LPCRECT lprcScroll, LPCRECT lprcClip, HRGN hrgnUpdate, LPRECT lprcUpdate, UINT fuScroll) override;
	virtual void TxSetCapture(uiBool fCapture) override;
	virtual void TxSetFocus() override;
	virtual void TxSetCursor(HCURSOR hcur, uiBool fText) override;
	virtual uiBool TxScreenToClient (LPPOINT lppt) override;
	virtual uiBool TxClientToScreen (LPPOINT lppt) override;
	virtual HRESULT TxActivate( LONG * plOldState ) override;
	virtual HRESULT TxDeactivate( LONG lNewState ) override;
	virtual HRESULT TxGetClientRect(LPRECT prc) override;
	virtual HRESULT TxGetViewInset(LPRECT prc) override;
	virtual HRESULT TxGetCharFormat(const CHARFORMATW **ppCF ) override;
	virtual HRESULT TxGetParaFormat(const PARAFORMAT **ppPF) override;
	virtual COLORREF TxGetSysColor(int nIndex) override;
	virtual HRESULT TxGetBackStyle(TXTBACKSTYLE *pstyle) override;
	virtual HRESULT TxGetMaxLength(DWORD *plength) override;
	virtual HRESULT TxGetScrollBars(DWORD *pdwScrollBar) override;
	virtual HRESULT TxGetPasswordChar(TCHAR *pch) override;
	virtual HRESULT TxGetAcceleratorPos(LONG *pcp) override;
	virtual HRESULT TxGetExtent(LPSIZEL lpExtent) override;
	virtual HRESULT OnTxCharFormatChange (const CHARFORMATW * pcf) override;
	virtual HRESULT OnTxParaFormatChange (const PARAFORMAT * ppf) override;
	virtual HRESULT TxGetPropertyBits(DWORD dwMask, DWORD *pdwBits) override;
	virtual HRESULT TxNotify(DWORD iNotify, void *pv) override;
	virtual HIMC TxImmGetContext(void) override;
	virtual void TxImmReleaseContext(HIMC himc) override;
	virtual HRESULT TxGetSelectionBarWidth (LONG *lSelBarWidth) override;

private:
	CRichEditUI *m_re;
	ULONG	cRefs;					// Reference Count
	ITextServices	*pserv;		    // pointer to Text Services object
	// Properties

	DWORD		dwStyle;				// style bits

	unsigned	fEnableAutoWordSel	:1;	// enable Word style auto word selection?
	unsigned	fWordWrap			:1;	// Whether control should word wrap
	unsigned	fAllowBeep			:1;	// Whether beep is allowed
	unsigned	fRich				:1;	// Whether control is rich text
	unsigned	fSaveSelection		:1;	// Whether to save the selection when inactive
	unsigned	fInplaceActive		:1; // Whether control is inplace active
	unsigned	fTransparent		:1; // Whether control is transparent
	unsigned	fTimer				:1;	// A timer is set
	unsigned    fCaptured           :1;
	unsigned    fShowCaret          :1;
	unsigned    fNeedFreshCaret     :1; // 修正改变大小后点击其他位置原来光标不能消除的问题

	INT         iCaretWidth;
	INT         iCaretHeight;
	INT         iCaretLastWidth;
	INT         iCaretLastHeight;
	LONG		lSelBarWidth;			// Width of the selection bar
	LONG  		cchTextMost;			// maximum text size
	DWORD		dwEventMask;			// DoEvent mask to pass on to parent window
	LONG		icf;
	LONG		ipf;
	CDuiRect		rcClient;				// Client Rect for this control
	SIZEL		sizelExtent;			// Extent array
	CHARFORMAT2W cf;					// Default character format
	PARAFORMAT2	pf;					    // Default paragraph format
	LONG		laccelpos;				// Accelerator position
	WCHAR		chPasswordChar;		    // Password character
};

} // namespace DuiLib

#endif //#ifdef DUILIB_WIN32
#endif // __TXTWINHOST_H__


