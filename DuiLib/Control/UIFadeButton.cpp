#include "StdAfx.h"
#include "UIFadeButton.h"

namespace DuiLib {

IMPLEMENT_DUICONTROL(CFadeButtonUI)

CFadeButtonUI::CFadeButtonUI()
{
	m_bFade = uiTrue;
}

LPCTSTR CFadeButtonUI::GetClass() const
{
	return _T("FadeButton");
}

LPVOID CFadeButtonUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcsicmp(pstrName, _T("FadeButton")) == 0 )
		return static_cast<CFadeButtonUI*>(this);
	return CButtonUI::GetInterface(pstrName);
}

} // namespace DuiLib
