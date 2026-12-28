#include "StdAfx.h"
#include "UIGroupBox.h"

namespace DuiLib
{
IMPLEMENT_DUICONTROL(CGroupBoxUI)

namespace
{
//标题文本相对控件左上角的水平偏移，以及标题两侧与边框缺口的留白(像素值)
const int kTitleOffsetLeft = 20;
const int kTitleGapPadding = 10;

//描绘带标题缺口的圆角边框：顶边在 [nGapLeft, nGapRight] 区间断开，不依赖背景色覆盖
void DrawBorderWithGap(UIRender *pRender, const CDuiRect &rcFrame, int nBorderSize, int nRadius,
	CDuiColor dwColor, int nStyle, int nGapLeft, int nGapRight)
{
	CDuiRect rc = rcFrame;
	rc.Deflate(nBorderSize / 2, nBorderSize / 2);
	//RECT 的 right/bottom 为开区间边界，内缩 1 像素后再绘制，否则右边与底边会落在裁剪区之外
	rc.right -= 1;
	rc.bottom -= 1;
	if( rc.IsEmpty() ) return;

	nRadius = CLAMP(nRadius, 0, MIN(rc.GetWidth(), rc.GetHeight()) / 2);

	const int L = rc.left;
	const int T = rc.top;
	const int R = rc.right;
	const int B = rc.bottom;
	bool bGap = (nGapLeft > L) && (nGapRight > nGapLeft) && (nGapRight < R);

	//圆角与直线边的切线端点
	const int nCornerLeft = L + nRadius;
	const int nCornerRight = R - nRadius;

	//顶边：有标题时在缺口区间断开
	if( bGap ) {
		if( nGapRight < nCornerRight )
			pRender->DrawLine(MAX(nGapRight, nCornerLeft), T, nCornerRight, T, nBorderSize, dwColor, nStyle);
		if( nGapLeft > nCornerLeft )
			pRender->DrawLine(nCornerLeft, T, MIN(nGapLeft, nCornerRight), T, nBorderSize, dwColor, nStyle);
	}
	else if( nCornerLeft < nCornerRight ) {
		pRender->DrawLine(nCornerLeft, T, nCornerRight, T, nBorderSize, dwColor, nStyle);
	}

	//左右竖边与底边
	pRender->DrawLine(L, T + nRadius, L, B - nRadius, nBorderSize, dwColor, nStyle);
	pRender->DrawLine(R, T + nRadius, R, B - nRadius, nBorderSize, dwColor, nStyle);
	pRender->DrawLine(nCornerRight, B, nCornerLeft, B, nBorderSize, dwColor, nStyle);

	if( nRadius <= 0 ) return;

	//四个圆角：以 2 倍半径为包围盒，按 1/4 圆弧绘制
	pRender->DrawArc(CDuiRect(L, T, L + 2 * nRadius, T + 2 * nRadius), 180, 90, nBorderSize, dwColor, nStyle);			//左上
	pRender->DrawArc(CDuiRect(R - 2 * nRadius, T, R, T + 2 * nRadius), 270, 90, nBorderSize, dwColor, nStyle);			//右上
	pRender->DrawArc(CDuiRect(R - 2 * nRadius, B - 2 * nRadius, R, B), 0, 90, nBorderSize, dwColor, nStyle);				//右下
	pRender->DrawArc(CDuiRect(L, B - 2 * nRadius, L + 2 * nRadius, B), 90, 90, nBorderSize, dwColor, nStyle);			//左下
}
} // namespace

//////////////////////////////////////////////////////////////////////////
//
CGroupBoxUI::CGroupBoxUI()
{
	m_uTextStyle = DT_SINGLELINE | DT_VCENTER | DT_CENTER;
	SetInset(CDuiRect(20, 25, 20, 20));
}

CGroupBoxUI::~CGroupBoxUI()
{
}

LPCTSTR CGroupBoxUI::GetClass() const
{
	return _T("GroupBox");
}

LPVOID CGroupBoxUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, _T("GroupBox")) == 0 ) return static_cast<CGroupBoxUI*>(this);
	return CVerticalLayoutUI::GetInterface(pstrName);
}

void CGroupBoxUI::PaintText(UIRender *pRender)
{
	CDuiString sText = GetText();
	if( sText.IsEmpty() ) {
		return;
	}

	if( m_dwTextColor.IsTransparent() ) m_dwTextColor = m_pManager->GetDefaultFontColor();
	if( m_dwDisabledTextColor.IsTransparent() ) m_dwDisabledTextColor = m_pManager->GetDefaultDisabledColor();

	CDuiRect rcText = CalcTitleRect(pRender);

	CDuiColor dwTextColor = m_dwTextColor;
	if(!IsEnabled()) dwTextColor = m_dwDisabledTextColor;
	pRender->DrawText(rcText, CDuiRect(0,0,0,0), sText, dwTextColor, GetRuntimeFont(), m_uTextStyle);
}

void CGroupBoxUI::PaintBorder(UIRender *pRender)
{
	int nBorderSize = GetBorderSize();
	if( nBorderSize <= 0 ) {
		return;
	}

	CDuiColor dwColor = GetRuntimeBorderColor();
	if( dwColor.IsTransparent() ) {
		return;
	}

	//边框顶边穿过标题文字的中线，缺口区间与标题文本区域一致
	CDuiRect rcText = CalcTitleRect(pRender);

	CDuiRect rcItem = m_rcItem;
	if( rcText.GetHeight() > 0 ) rcItem.top += rcText.GetHeight() / 2 + 1;

	CDuiSize szRound = GetBorderRound();
	DrawBorderWithGap(pRender, rcItem, nBorderSize, (szRound.cx + szRound.cy) / 2,
		GetAdjustColor(dwColor), GetBorderStyle(), rcText.left, rcText.right);
}

CDuiRect CGroupBoxUI::CalcTitleRect(UIRender *pRender) const
{
	CDuiRect rcText = m_rcItem;

	CDuiString sText = GetText();
	if( sText.IsEmpty() ) {
		rcText.bottom = rcText.top;
		return rcText;
	}

	//使用文本自身的尺寸计算标题区域，避免绘制路径内再次走一次 DOM 计算
	CDuiSize szText = pRender->GetTextSize(sText, GetRuntimeFont(), m_uTextStyle);

	rcText.left = rcText.left + kTitleOffsetLeft;
	rcText.right = rcText.left + szText.cx + kTitleGapPadding;
	rcText.bottom = rcText.top + szText.cy;

	return rcText;
}

void CGroupBoxUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	CVerticalLayoutUI::SetAttribute(pstrName, pstrValue);
}
} // namespace DuiLib


