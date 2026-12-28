#ifndef __UIFADEBUTTON_H__
#define __UIFADEBUTTON_H__
#pragma once

#include "UIButton.h"

namespace DuiLib {

// Compatibility preset: all fade logic lives in CButtonUI; FadeButton enables it by default.
class UILIB_API CFadeButtonUI : public CButtonUI
{
	DECLARE_DUICONTROL(CFadeButtonUI)
public:
	CFadeButtonUI();

	virtual LPCTSTR GetClass() const override;
	virtual LPVOID GetInterface(LPCTSTR pstrName) override;
};

} // namespace DuiLib

#endif // __UIFADEBUTTON_H__
