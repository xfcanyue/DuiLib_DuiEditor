#pragma once

namespace DuiLib
{

//ע��ؼ��ĺ����������а���LPCTSTR�ģ�ͨ������ⲿ������ת
//ԭ����64λϵͳ�У��ű��е�stringֵ��ʽת����LPCTSTRʵ���������ָ�룬��������32λ������ĵ�һ����Աָ�롣
//���кܶ������ĺ������õĵ��������Լ�������ӡ�
template <typename T>
class RegControlGeneric
{
public:
	static void RegControlGeneric::SetName(CDuiString s, void *pControl)
	{
		static_cast<T*>(pControl)->SetName(s);
	}

	static LPVOID RegControlGeneric::GetInterface(CDuiString s, void *pControl)
	{
		return static_cast<T*>(pControl)->GetInterface(s);
	}

	static void RegControlGeneric::SetText(CDuiString s, void *pControl)
	{
		static_cast<T*>(pControl)->SetText(s);
	}
};

template <typename T>
class regCControlUI
{
public:
	asIScriptEngine *engine;
	CDuiStringA classname;
	DECL_CONTROL_FACTORY(CControlUI);
	DECL_CONTROL_REGFACT(CControlUI);
public:
	virtual void reg(asIScriptEngine *engine_)
	{
		engine = engine_;
		int r = 0;
		r = engine->RegisterObjectType(classname, 0, asOBJ_REF|asOBJ_NOCOUNT); 

		REG_CONTROL_FACTORY();

		REG_CONTROL_FUNPR2("void SetName(string s)",		void, RegControlGeneric<T>::SetName,	(CDuiString,void*)	);
		REG_CONTROL_FUNPR(CDuiString,	GetName,			() const		);
		REG_CONTROL_FUNPR(LPCTSTR,		GetClass,			() const		);
		REG_CONTROL_FUNPR2("LPVOID GetInterface(string s)",	LPVOID, RegControlGeneric<T>::GetInterface,	(CDuiString,void*)	);
		REG_CONTROL_FUNPR(UINT,			GetControlFlags,	() const		);
		REG_CONTROL_FUNPR(bool,			Activate,			()				);

		REG_CONTROL_FUNPR(CPaintManagerUI*, GetManager,		()const								);
		REG_CONTROL_FUNPR(void,				SetManager,		(CPaintManagerUI*, CControlUI*, bool));
		REG_CONTROL_FUNPR(CControlUI*,		GetParent,		()const								);

		REG_CONTROL_FUNPR(bool,		  SetTimer,				(UINT nTimerID, UINT nElapse)	);
		REG_CONTROL_FUNPR(void,		  KillTimer,			(UINT nTimerID)					);

		REG_CONTROL_FUNPR(CDuiString, GetText,				() const						);
		REG_CONTROL_FUNPR2("void SetText(string s)",	void, RegControlGeneric<T>::SetText,	(CDuiString,void*)	);
		REG_CONTROL_FUNPR(int,		  GetTextN,				()								);
		REG_CONTROL_FUNPR(void,		  SetTextN,				(int n)							);

		REG_CONTROL_FUNPR(void,		 SetTextStyle,			(UINT uStyle)					);
		REG_CONTROL_FUNPR(UINT,		 GetTextStyle,			() const					);
		REG_CONTROL_FUNPR(CDuiRect,		 GetTextPadding,		() const					);
		REG_CONTROL_FUNPR(void,		 SetTextPadding,		(CDuiRect rc)					);

		REG_CONTROL_FUNPR(bool,		  IsResourceText,		() const						);
		REG_CONTROL_FUNPR(void,		  SetResourceText,		(bool bResource)				);
		REG_CONTROL_FUNPR(int,		  GetResourceID,		() const						);
		REG_CONTROL_FUNPR(void,		  SetResourceID,		(int resid)						);
		//REG_CONTROL_FUNPR(CLangPackageUI *, GetLangPackage, ()							);
		REG_CONTROL_FUNPR(void,		  SetSkinFile,			(LPCTSTR lpstrSkinFile)			);
		REG_CONTROL_FUNPR(CDuiString, GetSkinFile,			()								);
		REG_CONTROL_FUNPR(bool,		  IsDragEnabled,		() const						);
		REG_CONTROL_FUNPR(void,		  SetDragEnable,		(bool bDrag)					);
		REG_CONTROL_FUNPR(bool,		  IsDropEnabled,		() const						);
		REG_CONTROL_FUNPR(void,		  SetDropEnable,		(bool bDrop)					);


		//////////////////////////////////////////////////////////////////////////
		//����
		REG_CONTROL_FUNPR(CDuiString, GetFont,				() const						);
		REG_CONTROL_FUNPR(void,		 SetFont,				(LPCTSTR index)					);
		REG_CONTROL_FUNPR(CDuiString, GetHotFont,			() const						);
		REG_CONTROL_FUNPR(void,		 SetHotFont,			(LPCTSTR index)					);
		REG_CONTROL_FUNPR(CDuiString, GetPushedFont,		() const						);
		REG_CONTROL_FUNPR(void,		 SetPushedFont,			(LPCTSTR index)					);
		REG_CONTROL_FUNPR(CDuiString, GetFocusedFont,		() const						);
		REG_CONTROL_FUNPR(void,		 SetFocusedFont,		(LPCTSTR index)					);
		REG_CONTROL_FUNPR(CDuiString, GetDisabledFont,		() const						);
		REG_CONTROL_FUNPR(void,		 SetDisabledFont,		(LPCTSTR index)					);
		REG_CONTROL_FUNPR(CDuiString, GetSelectedFont,		() const						);
		REG_CONTROL_FUNPR(void,		 SetSelectedFont,		(LPCTSTR index)					);

		//////////////////////////////////////////////////////////////////////////
		//������ɫ
		REG_CONTROL_FUNPR(CDuiColor,	 GetTextColor,			() const						);
		REG_CONTROL_FUNPR(void,		 SetTextColor,			(CDuiColor dwColor)					);
		REG_CONTROL_FUNPR(CDuiColor,	 GetHotTextColor,		() const						);
		REG_CONTROL_FUNPR(void,		 SetHotTextColor,		(CDuiColor dwColor)					);
		REG_CONTROL_FUNPR(CDuiColor,	 GetPushedTextColor,	() const						);
		REG_CONTROL_FUNPR(void,		 SetPushedTextColor,	(CDuiColor dwColor)					);
		REG_CONTROL_FUNPR(CDuiColor,	 GetFocusedTextColor,	() const						);
		REG_CONTROL_FUNPR(void,		 SetFocusedTextColor,	(CDuiColor dwColor)					);
		REG_CONTROL_FUNPR(CDuiColor,	 GetDisabledTextColor,	() const						);
		REG_CONTROL_FUNPR(void,		 SetDisabledTextColor,	(CDuiColor dwColor)					);
		REG_CONTROL_FUNPR(CDuiColor,	 GetSelectedTextColor,	() const						);
		REG_CONTROL_FUNPR(void,		 SetSelectedTextColor,	(CDuiColor dwColor)					);

		//////////////////////////////////////////////////////////////////////////
		//��������ɫ
		REG_CONTROL_FUNPR(bool,		GetGradient,			()								);
		REG_CONTROL_FUNPR(void,		SetGradient,			(bool bVertical)				);
		REG_CONTROL_FUNPR(CDuiColor,	GetBkColor2,			() const						);
		REG_CONTROL_FUNPR(void,		SetBkColor2,			(CDuiColor dwBackColor)				);
		REG_CONTROL_FUNPR(CDuiColor,	GetBkColor3,			() const						);
		REG_CONTROL_FUNPR(void,		SetBkColor3,			(CDuiColor dwBackColor)				);

		//////////////////////////////////////////////////////////////////////////
		//����ɫ
		REG_CONTROL_FUNPR(CDuiColor,	GetBkColor,				() const						);
		REG_CONTROL_FUNPR(void,		SetBkColor,				(CDuiColor dwBackColor)				);
		REG_CONTROL_FUNPR(CDuiColor,	GetHotBkColor,			() const						);
		REG_CONTROL_FUNPR(void,		SetHotBkColor,			(CDuiColor dwColor)					);
		REG_CONTROL_FUNPR(CDuiColor,	GetFocusBkColor,		() const						);
		REG_CONTROL_FUNPR(void,		SetFocusBkColor,		(CDuiColor dwColor)					);
		REG_CONTROL_FUNPR(CDuiColor,	GetPushedBkColor,		() const						);
		REG_CONTROL_FUNPR(void,		SetPushedBkColor,		(CDuiColor dwColor)					);
		REG_CONTROL_FUNPR(CDuiColor,	GetDisabledBkColor,		() const						);
		REG_CONTROL_FUNPR(void,		SetDisabledBkColor,		(CDuiColor dwColor)					);
		REG_CONTROL_FUNPR(CDuiColor,	GetSelectBkColor,		()								);
		REG_CONTROL_FUNPR(void,		SetSelectedBkColor,		(CDuiColor dwBkColor)				);

		//////////////////////////////////////////////////////////////////////////
		//����ͼ
		REG_CONTROL_FUNPR(CDuiString,  GetBkImage,			()								);
		REG_CONTROL_FUNPR(void,		   SetBkImage,			(LPCTSTR pStrImage)				);

		//////////////////////////////////////////////////////////////////////////
		//ǰ��ɫ
		REG_CONTROL_FUNPR(CDuiColor,		GetForeColor,		() const						);
		REG_CONTROL_FUNPR(void,		   SetForeColor,		(CDuiColor dwForeColor)				);

		//////////////////////////////////////////////////////////////////////////
		//ǰ��ͼ
		REG_CONTROL_FUNPR(CDuiString,	GetForeImage,			() const					);
		REG_CONTROL_FUNPR(void,			SetForeImage,			(LPCTSTR pStrImage)			);
		REG_CONTROL_FUNPR(CDuiString,	GetHotForeImage,		() const					);
		REG_CONTROL_FUNPR(void,			SetHotForeImage,		(LPCTSTR pStrImage)			);
		REG_CONTROL_FUNPR(CDuiString,	GetPushedForeImage,		() const					);
		REG_CONTROL_FUNPR(void,			SetPushedForeImage,		(LPCTSTR pStrImage)			);
		REG_CONTROL_FUNPR(CDuiString,	GetFocusedForeImage,	() const					);
		REG_CONTROL_FUNPR(void,			SetFocusedForeImage,	(LPCTSTR pStrImage)			);
		REG_CONTROL_FUNPR(CDuiString,	GetDisabledForeImage,	() const					);
		REG_CONTROL_FUNPR(void,			SetDisabledForeImage,	(LPCTSTR pStrImage)			);
		REG_CONTROL_FUNPR(CDuiString,	GetSelectedForeImage,	() const					);
		REG_CONTROL_FUNPR(void,			SetSelectedForedImage,	(LPCTSTR pStrImage)			);

		//////////////////////////////////////////////////////////////////////////
		//״̬���
		REG_CONTROL_FUNPR(CDuiString,	 GetNormalImage,			() const				);
		REG_CONTROL_FUNPR(void,			 SetNormalImage,			(LPCTSTR pStrImage)		);
		REG_CONTROL_FUNPR(CDuiString,	 GetHotImage,				() const				);
		REG_CONTROL_FUNPR(void,			 SetHotImage,				(LPCTSTR pStrImage)		);
		REG_CONTROL_FUNPR(CDuiString,	 GetPushedImage,			() const				);
		REG_CONTROL_FUNPR(void,			 SetPushedImage,			(LPCTSTR pStrImage)		);
		REG_CONTROL_FUNPR(CDuiString,	 GetFocusedImage,			() const				);
		REG_CONTROL_FUNPR(void,			 SetFocusedImage,			(LPCTSTR pStrImage)		);
		REG_CONTROL_FUNPR(CDuiString,	 GetDisabledImage,			() const				);
		REG_CONTROL_FUNPR(void,			 SetDisabledImage,			(LPCTSTR pStrImage)		);

		REG_CONTROL_FUNPR(CDuiString,	 GetSelectedImage,			() const				);
		REG_CONTROL_FUNPR(void,			 SetSelectedImage,			(LPCTSTR pStrImage)		);
		REG_CONTROL_FUNPR(CDuiString,	 GetSelectedHotImage,		() const				);
		REG_CONTROL_FUNPR(void,			 SetSelectedHotImage,		(LPCTSTR pStrImage)		);
		REG_CONTROL_FUNPR(CDuiString,	 GetSelectedPushedImage,	() const				);
		REG_CONTROL_FUNPR(void,			 SetSelectedPushedImage,	(LPCTSTR pStrImage)		);
		REG_CONTROL_FUNPR(CDuiString,	 GetSelectedFocusedImage,	() const				);
		REG_CONTROL_FUNPR(void,			 SetSelectedFocusedImage,	(LPCTSTR pStrImage)		);
		REG_CONTROL_FUNPR(CDuiString,	 GetSelectedDisabledImage,	() const				);
		REG_CONTROL_FUNPR(void,			 SetSelectedDisabledImage,	(LPCTSTR pStrImage)		);

		//////////////////////////////////////////////////////////////////////////
		//�߿����
		REG_CONTROL_FUNPR(int,		   GetBorderSize,			() const					);
		REG_CONTROL_FUNPR(void,		   SetBorderSize,			(int nSize)					);
		REG_CONTROL_FUNPR(void,		   SetBorderRectSize,		(CDuiRect rc)					);
		REG_CONTROL_FUNPR(int,		   GetLeftBorderSize,		() const					);
		REG_CONTROL_FUNPR(void,		   SetLeftBorderSize,		(int nSize)					);
		REG_CONTROL_FUNPR(int,		   GetTopBorderSize,		() const					);
		REG_CONTROL_FUNPR(void,		   SetTopBorderSize,		(int nSize)					);
		REG_CONTROL_FUNPR(int,		   GetRightBorderSize,		() const					);
		REG_CONTROL_FUNPR(void,		   SetRightBorderSize,		(int nSize)					);
		REG_CONTROL_FUNPR(int,		   GetBottomBorderSize,		() const					);
		REG_CONTROL_FUNPR(void,		   SetBottomBorderSize,		(int nSize)					);
		REG_CONTROL_FUNPR(int,		   GetBorderStyle,			() const					);
		REG_CONTROL_FUNPR(void,		   SetBorderStyle,			(int nStyle)				);
		REG_CONTROL_FUNPR(CDuiSize,		   GetBorderRound,			() const					);
		REG_CONTROL_FUNPR(void,		   SetBorderRound,			(CDuiSize cxyRound)				);

		REG_CONTROL_FUNPR(CDuiColor,	   GetBorderColor,			() const					);
		REG_CONTROL_FUNPR(void,		   SetBorderColor,			(CDuiColor dwBorderColor)		);
		REG_CONTROL_FUNPR(CDuiColor,	   GetHotBorderColor,		() const					); 
		REG_CONTROL_FUNPR(void,		   SetHotBorderColor,		(CDuiColor dwBorderColor)		);
		REG_CONTROL_FUNPR(CDuiColor,	   GetPushedBorderColor,	() const					);
		REG_CONTROL_FUNPR(void,		   SetPushedBorderColor,	(CDuiColor dwBorderColor)		);
		REG_CONTROL_FUNPR(CDuiColor,	   GetFocusBorderColor,		() const					);
		REG_CONTROL_FUNPR(void,		   SetFocusBorderColor,		(CDuiColor dwBorderColor)		); 
		REG_CONTROL_FUNPR(void,		   SetDisableBorderColor,	(CDuiColor dwColor)				);
		REG_CONTROL_FUNPR(CDuiColor,	   GetDisableBorderColor,	() const					);
		REG_CONTROL_FUNPR(CDuiColor,	   GetSelectedBorderColor,	() const					);
		REG_CONTROL_FUNPR(void,		   SetSelectedBorderColor,	(CDuiColor dwBorderColor)		);

		//HSL��ɫ
		REG_CONTROL_FUNPR(bool,		   IsColorHSL,				() const					);
		REG_CONTROL_FUNPR(void,		   SetColorHSL,				(bool bColorHSL)			);
		//REG_CONTROL_FUNPR(bool,		   DrawImage,				(HDC hDC, LPCTSTR pStrImage, LPCTSTR pStrModify)		);


		// λ�����
		REG_CONTROL_FUNPR(CDuiRect,			  GetRelativePos,	() const				); 
		REG_CONTROL_FUNPR(CDuiRect,			  GetClientPos,		()				); 
		REG_CONTROL_FUNPR(const CDuiRect&,	  GetPos,			() const				);
		REG_CONTROL_FUNPR(void,			  SetPos,			(CDuiRect rc, bool bNeedInvalidate)				);
		//REG_CONTROL_FUN(bool,			  CalcPos,			(CControlUI *pChildControl, CDuiRect &rcChild)	); 
		REG_CONTROL_FUNPR(void,			  Move,				(CDuiSize szOffset, bool bNeedInvalidate)		);
		REG_CONTROL_FUNPR(int,			  GetWidth,			() const				);
		REG_CONTROL_FUNPR(int,			  GetHeight,		() const				);
		REG_CONTROL_FUNPR(int,			  GetX,				() const				);
		REG_CONTROL_FUNPR(int,			  GetY,				() const				);
		REG_CONTROL_FUNPR(CDuiRect,			  GetPadding,		() const				);
		REG_CONTROL_FUNPR(void,			  SetPadding,		(CDuiRect rcPadding)		); 
		REG_CONTROL_FUNPR(CDuiSize,			  GetFixedXY,		() const				);         
		REG_CONTROL_FUNPR(void,			  SetFixedXY,		(CDuiSize szXY)				);     
		REG_CONTROL_FUNPR(int,			  GetFixedWidth,	() const				);       
		REG_CONTROL_FUNPR(void,			  SetFixedWidth,	(int cx)				);     
		REG_CONTROL_FUNPR(int,			  GetFixedHeight,	() const				);   
		REG_CONTROL_FUNPR(void,			  SetFixedHeight,	(int cy)				); 
		REG_CONTROL_FUNPR(int,			  GetMinWidth,		() const				);
		REG_CONTROL_FUNPR(void,			  SetMinWidth,		(int cx)				);
		REG_CONTROL_FUNPR(int,			  GetMaxWidth,		() const				);
		REG_CONTROL_FUNPR(void,			  SetMaxWidth,		(int cx)				);
		REG_CONTROL_FUNPR(int,			  GetMinHeight,		() const				);
		REG_CONTROL_FUNPR(void,			  SetMinHeight,		(int cy)				);
		REG_CONTROL_FUNPR(int,			  GetMaxHeight,		() const				);
		REG_CONTROL_FUNPR(void,			  SetMaxHeight,		(int cy)				);
		//REG_CONTROL_FUN(TPercentInfo,	  GetFloatPercent,	() const				);
		//REG_CONTROL_FUN(void,			  SetFloatPercent,	(TPercentInfo piFloatPercent));
		REG_CONTROL_FUNPR(void,			  SetFloatAlign,	(UINT uAlign)			);
		REG_CONTROL_FUNPR(UINT,			  GetFloatAlign,	() const				);


		REG_CONTROL_FUNPR(bool,	 IsAutoCalcWidth,		() const				);
		REG_CONTROL_FUNPR(void,	 SetAutoCalcWidth,		(bool bAutoCalcWidth)	);
		REG_CONTROL_FUNPR(bool,	 IsAutoCalcHeight,		() const				);
		REG_CONTROL_FUNPR(void,	 SetAutoCalcHeight,		(bool bAutoCalcHeight)	);

		// �����ʾ
		REG_CONTROL_FUNPR(CDuiString,	  GetToolTip,		() const				);
		REG_CONTROL_FUNPR(void,			  SetToolTip,		(LPCTSTR pstrText)		);
		REG_CONTROL_FUNPR(void,			  SetToolTipWidth,	(int nWidth)			);
		REG_CONTROL_FUNPR(int,			  GetToolTipWidth,	(void)					);	

		// ���
		REG_CONTROL_FUNPR(WORD,			  GetCursor,		()						);
		REG_CONTROL_FUNPR(void,			  SetCursor,		(WORD wCursor)			);

		// ��ݼ�
		REG_CONTROL_FUNPR(TCHAR,		  GetShortcut,		() const				);
		REG_CONTROL_FUNPR(void,			  SetShortcut,		(TCHAR ch)				);

		// �˵�
		REG_CONTROL_FUNPR(bool,			  IsContextMenuUsed,	() const			);
		REG_CONTROL_FUNPR(void,			  SetContextMenuUsed,	(bool bMenuUsed)	);

		// �û�����
		REG_CONTROL_FUNPR(CDuiString,	  GetUserData,		()						);
		REG_CONTROL_FUNPR(void,			  SetUserData,		(LPCTSTR pstrText)		);
		REG_CONTROL_FUNPR(UINT_PTR,		  GetTag,			() const				); 
		REG_CONTROL_FUNPR(void,			  SetTag,			(UINT_PTR pTag)			); 


		// һЩ��Ҫ������
		REG_CONTROL_FUNPR(bool,		 IsVisible,				() const				);
		REG_CONTROL_FUNPR(void,		 SetVisible,			(bool bVisible)			);
		REG_CONTROL_FUNPR(void,		 SetInternVisible,		(bool bVisible)			);
		REG_CONTROL_FUNPR(bool,		 IsEnabled,				() const				);
		REG_CONTROL_FUNPR(void,		 SetEnabled,			(bool bEnable)			);
		REG_CONTROL_FUNPR(bool,		 IsMouseEnabled,		() const				);
		REG_CONTROL_FUNPR(void,		 SetMouseEnabled,		(bool bEnable)			);
		REG_CONTROL_FUNPR(bool,		 IsKeyboardEnabled,		() const				);
		REG_CONTROL_FUNPR(void,		 SetKeyboardEnabled,	(bool bEnable)			);
		REG_CONTROL_FUNPR(bool,		 IsFocused,				() const				);
		REG_CONTROL_FUNPR(void,		 SetFocus,				()						);
		REG_CONTROL_FUNPR(bool,		 IsFloat,				() const				);
		REG_CONTROL_FUNPR(void,		 SetFloat,				(bool bFloat)			);

		REG_CONTROL_FUNPR(bool,		 IsHotState,			() const				); 
		REG_CONTROL_FUNPR(void,		 SetHotState,			(bool bFloat)			); 

		//REG_CONTROL_FUN(CControlUI*, FindControl,				(FINDCONTROLPROC Proc, LPVOID pData, UINT uFlags);

		REG_CONTROL_FUNPR(void,		 Invalidate,				()					);
		REG_CONTROL_FUNPR(bool,		 IsUpdateNeeded,			() const			);
		REG_CONTROL_FUNPR(void,		 NeedUpdate,				()					);
		REG_CONTROL_FUNPR(void,		 NeedParentUpdate,			()					);
		REG_CONTROL_FUNPR(CDuiColor,	 GetAdjustColor,			(CDuiColor dwColor)		);

		REG_CONTROL_FUNPR(void,		 Init,						()					);
		REG_CONTROL_FUNPR(void,		 DoInit,					()					);

		REG_CONTROL_FUNPR(void,		 Event,						(TEventUI& event)	);
		REG_CONTROL_FUNPR(void,		 DoEvent,					(TEventUI& event)	);

		// �Զ���(δ�����)����
		REG_CONTROL_FUNPR(void,		 AddCustomAttribute,		(LPCTSTR pstrName, LPCTSTR pstrAttr)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetCustomAttribute,		(LPCTSTR pstrName) const				);
		REG_CONTROL_FUNPR(bool,		 RemoveCustomAttribute,		(LPCTSTR pstrName)						);
		REG_CONTROL_FUNPR(void,		 RemoveAllCustomAttribute,	()										);

		REG_CONTROL_FUNPR(void,		 SetAttribute,				(LPCTSTR pstrName, LPCTSTR pstrValue)	);
		//r = engine->RegisterObjectMethod(classname, "CControlUI @ApplyAttributeList()", asMETHODPR(T, ApplyAttributeList, (LPCTSTR pstrList), CControlUI*), asCALL_THISCALL); assert( r >= 0 );
		REG_CONTROL_FUNPR(void,		 ApplyAttributeList,		(LPCTSTR pstrList)	);

		REG_CONTROL_FUNPR(CDuiSize,		 EstimateSize,				(CDuiSize szAvailable)						);

		REG_CONTROL_FUNPR(void,		 DoPostPaint,				(UIRender *pRender, const CDuiRect &)		);

		//���ⴰ�ڲ���
		REG_CONTROL_FUNPR(void,		 SetVirtualWnd,				(LPCTSTR pstrValue)				);
		REG_CONTROL_FUNPR(CDuiString,GetVirtualWnd,				() const						);
	
	}
	
};

//////////////////////////////////////////////////////////////////////////
//CActiveXUI
template <typename T>
class regCActiveXUI : public regCControlUI<T>
{
	DECL_CONTROL_FACTORY(CActiveXUI);
	DECL_CONTROL_REGFACT(CActiveXUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(bool,			 IsDelayCreate,		() const			);
		REG_CONTROL_FUNPR(void,			 SetDelayCreate,	(bool bDelayCreate)	);
		REG_CONTROL_FUNPR(bool,			 IsMFC,				() const			);
		REG_CONTROL_FUNPR(void,			 SetMFC,			(bool bMFC)			);

		//REG_CONTROL_FUNPR(bool,			 CreateControl,		(LPCTSTR pstrCLSID)	);
		REG_CONTROL_FUNPR(CLSID,		 GetClisd,			() const			);
		REG_CONTROL_FUNPR(CDuiString,	 GetModuleName,		() const			);
		REG_CONTROL_FUNPR(void,			 SetModuleName,		(LPCTSTR pstrText)	);
	}
};

//////////////////////////////////////////////////////////////////////////
//CWebBrowserUI
template <typename T>
class regCWebBrowserUI : public regCActiveXUI<T>
{
	DECL_CONTROL_FACTORY(CWebBrowserUI);
	DECL_CONTROL_REGFACT(CWebBrowserUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void,		SetHomePage,	(LPCTSTR lpszUrl)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetHomePage,	()					);

		REG_CONTROL_FUNPR(void,	 SetAutoNavigation,	(bool bAuto)		);
		REG_CONTROL_FUNPR(bool,	 IsAutoNavigation,	()					);

		REG_CONTROL_FUNPR(void,	 Navigate2,			(LPCTSTR lpszUrl)	);
		REG_CONTROL_FUNPR(void,	 Refresh,			()					);
		REG_CONTROL_FUNPR(void,	 Refresh2,			(int Level)	);
		REG_CONTROL_FUNPR(void,	 GoBack,			()					);
		REG_CONTROL_FUNPR(void,	 GoForward,			()					);
		REG_CONTROL_FUNPR(void,	 NavigateHomePage,	()					);
		REG_CONTROL_FUNPR(void,	 NavigateUrl,		(LPCTSTR lpszUrl)	);
	}
};

//////////////////////////////////////////////////////////////////////////
//CColorPaletteUI
template <typename T>
class regCColorPaletteUI : public regCControlUI<T>
{
	DECL_CONTROL_FACTORY(CColorPaletteUI);
	DECL_CONTROL_REGFACT(CColorPaletteUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(CDuiColor,	 GetSelectColor,	()					);
		REG_CONTROL_FUNPR(void,	 SetSelectColor,	(CDuiColor dwColor)		);

		REG_CONTROL_FUNPR(void,	 SetPalletHeight,	(int nHeight)		);
		REG_CONTROL_FUNPR(int,	GetPalletHeight,	() const			);

		REG_CONTROL_FUNPR(void,	 SetBarHeight,		(int nHeight)		);
		REG_CONTROL_FUNPR(int,	 GetBarHeight,		() const			);

		REG_CONTROL_FUNPR(void,	 SetThumbImage,		(LPCTSTR pszImage)	);
		REG_CONTROL_FUNPR(CDuiString, GetThumbImage,		() const			);
	}
};

///////////////////////////////////////////////////////////////////////////
//CContainerUI
template <typename T>
class regCContainerUI : public regCControlUI<T>
{
	DECL_CONTROL_FACTORY(CContainerUI);
	DECL_CONTROL_REGFACT(CContainerUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(CControlUI*,	GetItemAt,		(int iIndex) const					);
		REG_CONTROL_FUNPR(int,			GetItemIndex,	(CControlUI* pControl) const		);
		REG_CONTROL_FUNPR(bool,			SetItemIndex,	(CControlUI* pControl, int iIndex)	);
		REG_CONTROL_FUNPR(int,			GetCount,		() const							);
		REG_CONTROL_FUNPR(bool,			Add,			(CControlUI* pControl)				);
		REG_CONTROL_FUNPR(bool,			AddAt,			(CControlUI* pControl, int iIndex)	);
		REG_CONTROL_FUNPR(bool,			Remove,			(CControlUI* pControl, bool bDoNotDestroy));
		REG_CONTROL_FUNPR(bool,			RemoveAt,		(int iIndex, bool bDoNotDestroy		));
		REG_CONTROL_FUNPR(void,			RemoveAll,		()									);

		REG_CONTROL_FUNPR(CDuiRect,	 GetInset,				() const				);
		REG_CONTROL_FUNPR(void,	 SetInset,				(CDuiRect rcInset)			);
		REG_CONTROL_FUNPR(int,	 GetChildPadding,		() const				);
		REG_CONTROL_FUNPR(void,	 SetChildPadding,		(int iPadding)			);
		REG_CONTROL_FUNPR(UINT,	 GetChildAlign,			() const				);
		REG_CONTROL_FUNPR(void,	 SetChildAlign,			(UINT iAlign)			);
		REG_CONTROL_FUNPR(UINT,	 GetChildVAlign,		() const				);
		REG_CONTROL_FUNPR(void,	 SetChildVAlign,		(UINT iVAlign)			);
		REG_CONTROL_FUNPR(bool,	 IsAutoDestroy,			() const				);
		REG_CONTROL_FUNPR(void,	 SetAutoDestroy,		(bool bAuto)			);
		REG_CONTROL_FUNPR(bool,	 IsDelayedDestroy,		() const				);
		REG_CONTROL_FUNPR(void,	 SetDelayedDestroy,		(bool bDelayed)			);
		REG_CONTROL_FUNPR(bool,	 IsMouseChildEnabled,	() const				);
		REG_CONTROL_FUNPR(void,	 SetMouseChildEnabled,	(bool bEnable)			);

		REG_CONTROL_FUNPR(int,	 FindSelectable,			(int iIndex, bool bForward) const				);

		REG_CONTROL_FUNPR(bool,	 SetSubControlText,			(LPCTSTR pstrSubControlName,LPCTSTR pstrText)	);
		REG_CONTROL_FUNPR(bool,	 SetSubControlFixedHeight,	(LPCTSTR pstrSubControlName,int cy)				);
		REG_CONTROL_FUNPR(bool,	 SetSubControlFixedWidth,	(LPCTSTR pstrSubControlName,int cx)				);
		REG_CONTROL_FUNPR(bool,	 SetSubControlUserData,		(LPCTSTR pstrSubControlName,LPCTSTR pstrText)	);

		REG_CONTROL_FUNPR(CDuiString,	GetSubControlText,			(LPCTSTR pstrSubControlName)					);
		REG_CONTROL_FUNPR(int,			GetSubControlFixedHeight,	(LPCTSTR pstrSubControlName)					);
		REG_CONTROL_FUNPR(int,			GetSubControlFixedWdith,	(LPCTSTR pstrSubControlName)					);
		REG_CONTROL_FUNPR(CControlUI*,	FindSubControl,				(LPCTSTR pstrSubControlName));

		REG_CONTROL_FUNPR(CDuiSize,	 GetScrollPos,		() const				);
		REG_CONTROL_FUNPR(CDuiSize,	 GetScrollRange,	() const				);
		REG_CONTROL_FUNPR(void,	 SetScrollPos,		(CDuiSize szPos, bool bMsg)	);
		REG_CONTROL_FUNPR(void,	 SetScrollStepSize,	(int nSize)				);
		REG_CONTROL_FUNPR(int,	 GetScrollStepSize,	() const				);
		REG_CONTROL_FUNPR(void,	 LineUp,	()	);
		REG_CONTROL_FUNPR(void,	 LineDown,	()	);
		REG_CONTROL_FUNPR(void,	 PageUp,	()	);
		REG_CONTROL_FUNPR(void,	 PageDown,	()	);
		REG_CONTROL_FUNPR(void,	 HomeUp,	()	);
		REG_CONTROL_FUNPR(void,	 EndDown,	()	);
		REG_CONTROL_FUNPR(void,	 LineLeft,	()	);
		REG_CONTROL_FUNPR(void,	 LineRight,	()	);
		REG_CONTROL_FUNPR(void,	 PageLeft,	()	);
		REG_CONTROL_FUNPR(void,	 PageRight,	()	);
		REG_CONTROL_FUNPR(void,	 HomeLeft,	()	);
		REG_CONTROL_FUNPR(void,	 EndRight,	()	);
		REG_CONTROL_FUNPR(void,	 EnableScrollBar, (bool bEnableVertical, bool bEnableHorizontal));
	}
};

//////////////////////////////////////////////////////////////////////////
//CGifAnimUI
template <typename T>
class regCGifAnimUI : public regCControlUI<T>
{
	DECL_CONTROL_FACTORY(CGifAnimUI);
	DECL_CONTROL_REGFACT(CGifAnimUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void,	SetAutoPlay,	(bool bIsAuto)	);
		REG_CONTROL_FUNPR(bool,	IsAutoPlay,		() const		);
		REG_CONTROL_FUNPR(void,	SetAutoSize,	(bool bIsAuto)	);
		REG_CONTROL_FUNPR(bool,	IsAutoSize,		() const		);
		REG_CONTROL_FUNPR(void,	PlayGif,		()				);
		REG_CONTROL_FUNPR(void,	PauseGif,		()				);
		REG_CONTROL_FUNPR(void,	StopGif,		()				);
	}
};

//////////////////////////////////////////////////////////////////////////
//CLabelUI
template <typename T>
class regCLabelUI : public regCControlUI<T>
{
	DECL_CONTROL_FACTORY(CLabelUI);
	DECL_CONTROL_REGFACT(CLabelUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;
	}
};

//////////////////////////////////////////////////////////////////////////
//CListElementUI

template <typename T>
class regCListElementUI : public regCControlUI<T>
{
//	DECL_CONTROL_FACTORY(CListElementUI);
//	DECL_CONTROL_REGFACT(CListElementUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(int,	 GetIndex,			() const				);
		REG_CONTROL_FUNPR(void,	 SetIndex,			(int iIndex)			);

		//IListOwnerUI* GetOwner();
		REG_CONTROL_FUNPR(void,	 SetOwner,			(CControlUI* pOwner)	);

		REG_CONTROL_FUNPR(bool,	 IsSelected,		() const				);
		REG_CONTROL_FUNPR(bool,	 Select,			(bool bSelect)			);
		REG_CONTROL_FUNPR(bool,	 SelectMulti,		(bool bSelect)			);
		REG_CONTROL_FUNPR(bool,	 IsExpanded,		() const				);
		REG_CONTROL_FUNPR(bool,	 Expand,			(bool bExpand)			);

		//REG_CONTROL_FUN(void,	 DrawItemBk,		(HDC hDC, const CDuiRect& rcItem)	);
	}
};

//////////////////////////////////////////////////////////////////////////
//CListLabelElementUI
template <typename T>
class regCListLabelElementUI : public regCListElementUI<T>
{
	DECL_CONTROL_FACTORY(CListLabelElementUI);
	DECL_CONTROL_REGFACT(CListLabelElementUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;
	}
};

//////////////////////////////////////////////////////////////////////////
//CScrollBarUI
template <typename T>
class regCScrollBarUI : public regCControlUI<T>
{
	DECL_CONTROL_FACTORY(CScrollBarUI);
	DECL_CONTROL_REGFACT(CScrollBarUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(CContainerUI*,	 GetOwner,	() const	);
		REG_CONTROL_FUNPR(void,	 SetOwner,	(CContainerUI* pOwner)	);

		REG_CONTROL_FUNPR(bool,	 IsHorizontal,		()							);
		REG_CONTROL_FUNPR(void,	 SetHorizontal,		(bool bHorizontal)			);
		REG_CONTROL_FUNPR(int,	 GetScrollRange,	() const					);
		REG_CONTROL_FUNPR(void,	 SetScrollRange,	(int nRange)				);
		REG_CONTROL_FUNPR(int,	 GetScrollPos,		() const					);
		REG_CONTROL_FUNPR(void,	 SetScrollPos,		(int nPos)					);
		REG_CONTROL_FUNPR(int,	 GetLineSize,		() const					);
		REG_CONTROL_FUNPR(void,	 SetLineSize,		(int nSize)					);

		REG_CONTROL_FUNPR(bool,		GetShowButton1,				()					);
		REG_CONTROL_FUNPR(void,		SetShowButton1,				(bool bShow)		);
		REG_CONTROL_FUNPR(CDuiString,	 GetButton1NormalImage,		()					);
		REG_CONTROL_FUNPR(void,		 SetButton1NormalImage,		(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetButton1HotImage,		()					);
		REG_CONTROL_FUNPR(void,		SetButton1HotImage,			(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetButton1PushedImage,		()					);
		REG_CONTROL_FUNPR(void,		SetButton1PushedImage,		(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetButton1DisabledImage,	()					);
		REG_CONTROL_FUNPR(void,		SetButton1DisabledImage,	(LPCTSTR pStrImage)	);

		REG_CONTROL_FUNPR(bool,		GetShowButton2,				()					);
		REG_CONTROL_FUNPR(void,		SetShowButton2,				(bool bShow)		);
		REG_CONTROL_FUNPR(CDuiString,	 GetButton2NormalImage,		()					);
		REG_CONTROL_FUNPR(void,		SetButton2NormalImage,		(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetButton2HotImage,		()					);
		REG_CONTROL_FUNPR(void,		SetButton2HotImage,			(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetButton2PushedImage,		()					);
		REG_CONTROL_FUNPR(void,		SetButton2PushedImage,		(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetButton2DisabledImage,	()					);
		REG_CONTROL_FUNPR(void,		SetButton2DisabledImage,	(LPCTSTR pStrImage)	);

		REG_CONTROL_FUNPR(CDuiString,	 GetThumbNormalImage,		()					);
		REG_CONTROL_FUNPR(void,		SetThumbNormalImage,		(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	GetThumbHotImage,			()					);
		REG_CONTROL_FUNPR(void,		SetThumbHotImage,			(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetThumbPushedImage,		()					);
		REG_CONTROL_FUNPR(void,		SetThumbPushedImage,		(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetThumbDisabledImage,		()					);
		REG_CONTROL_FUNPR(void,		SetThumbDisabledImage,		(LPCTSTR pStrImage)	);

		REG_CONTROL_FUNPR(CDuiString,	 GetRailNormalImage,	()					);
		REG_CONTROL_FUNPR(void,		SetRailNormalImage,		(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetRailHotImage,		()					);
		REG_CONTROL_FUNPR(void,		SetRailHotImage,		(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetRailPushedImage,	()					);
		REG_CONTROL_FUNPR(void,		SetRailPushedImage,		(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetRailDisabledImage,	()					);
		REG_CONTROL_FUNPR(void,		SetRailDisabledImage,	(LPCTSTR pStrImage)	);

		REG_CONTROL_FUNPR(CDuiString,	 GetBkNormalImage,	()					);
		REG_CONTROL_FUNPR(void,		SetBkNormalImage,	(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetBkHotImage,		()					);
		REG_CONTROL_FUNPR(void,		SetBkHotImage,		(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetBkPushedImage,	()					);
		REG_CONTROL_FUNPR(void,		SetBkPushedImage,	(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(CDuiString,	 GetBkDisabledImage,()					);
		REG_CONTROL_FUNPR(void,		SetBkDisabledImage,	(LPCTSTR pStrImage)	);
	}
};

///////////////////////////////////////////////////////////////////////////
//CVerticalLayoutUI
template <typename T>
class regCVerticalLayoutUI : public regCContainerUI<T>
{
	DECL_CONTROL_FACTORY(CVerticalLayoutUI);
	DECL_CONTROL_REGFACT(CVerticalLayoutUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void,	 SetSepHeight,	(int iHeight)					);
		REG_CONTROL_FUNPR(int,	 GetSepHeight,	() const						);
		REG_CONTROL_FUNPR(void,	 SetSepImmMode,	(bool bImmediately)				);
		REG_CONTROL_FUNPR(bool,	 IsSepImmMode,	() const						);
		REG_CONTROL_FUNPR(CDuiRect,	 GetThumbRect,	(bool bUseNew) const			);
	}
};

//////////////////////////////////////////////////////////////////////////
//CGroupBoxUI
template <typename T>
class regCGroupBoxUI : public regCVerticalLayoutUI<T>
{
	DECL_CONTROL_FACTORY(CGroupBoxUI);
	DECL_CONTROL_REGFACT(CGroupBoxUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;
	}
};

//////////////////////////////////////////////////////////////////////////
//CListBodyUI

template <typename T>
class regCListBodyUI : public regCVerticalLayoutUI<T>
{
	DECL_CONTROL_FACTORY(CListBodyUI);
	DECL_CONTROL_REGFACT(CListBodyUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

	}
};

//////////////////////////////////////////////////////////////////////////
//CListUI
template <typename T>
class regCListUI : public regCVerticalLayoutUI<T>
{
	DECL_CONTROL_FACTORY(CListUI);
	DECL_CONTROL_REGFACT(CListUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(int,		GetCurSel,					() const						);
		REG_CONTROL_FUNPR(int,		GetCurSelActivate,			() const						);
		REG_CONTROL_FUNPR(bool,		SelectItem,					(int iIndex, bool bTakeFocus,bool bTriggerEvent)	);
		REG_CONTROL_FUNPR(bool,		SelectItemActivate,			(int iIndex)					);

		REG_CONTROL_FUNPR(bool,		SelectMultiItem,			(int iIndex, bool bTakeFocus)	);
		REG_CONTROL_FUNPR(void,		SetMultiSelect,				(bool bMultiSel)				);
		REG_CONTROL_FUNPR(bool,		IsMultiSelect,				() const						);
		REG_CONTROL_FUNPR(bool,		UnSelectItem,				(int iIndex, bool bOthers)		);
		REG_CONTROL_FUNPR(void,		SelectAllItems,				()					);
		REG_CONTROL_FUNPR(void,		UnSelectAllItems,			()					);
		REG_CONTROL_FUNPR(int,		GetSelectItemCount,			() const			);
		REG_CONTROL_FUNPR(int,		GetNextSelItem,				(int nItem) const	);

		REG_CONTROL_FUNPR(bool,		IsFixedScrollbar,			()					);
		REG_CONTROL_FUNPR(void,		SetFixedScrollbar,			(bool bFixed)		);

		REG_CONTROL_FUNPR(CListHeaderUI*,	GetHeader,	() const	);  
		REG_CONTROL_FUNPR(CContainerUI*,	GetList,	() const	);
		REG_CONTROL_FUNPR(UINT,		GetListType,				()					);
		//REG_CONTROL_FUNPR(TListInfoUI*,		GetListInfo()	);

		REG_CONTROL_FUNPR(void,		EnsureVisible,				(int iIndex)		);
		REG_CONTROL_FUNPR(void,		Scroll,						(int dx, int dy)	);
	}
};

class regMenuCmd
{
	static MenuCmd *MenuCmd_Ref_Factory()
	{
		return new MenuCmd();
	}
public:
	static void Register(asIScriptEngine *engine)
	{
		int r =0;

		//Registering DuiLib Class
		r = engine->RegisterObjectType("MenuCmd", 0, asOBJ_REF|asOBJ_NOCOUNT); 

		// Registering the factory behaviour
		r = engine->RegisterObjectBehaviour("MenuCmd", asBEHAVE_FACTORY, "MenuCmd@ f()", asFUNCTION(MenuCmd_Ref_Factory), asCALL_CDECL);  assert( r >= 0 );
		
		r = engine->RegisterObjectMethod("MenuCmd", "string GetName()",		asMETHOD(MenuCmd, GetName),		asCALL_THISCALL);  assert( r >= 0 );
		r = engine->RegisterObjectMethod("MenuCmd", "string GetUserData()", asMETHOD(MenuCmd, GetUserData), asCALL_THISCALL);  assert( r >= 0 );
		r = engine->RegisterObjectMethod("MenuCmd", "string GetText()",		asMETHOD(MenuCmd, GetText),		asCALL_THISCALL);  assert( r >= 0 );
		r = engine->RegisterObjectMethod("MenuCmd", "UINT_PTR GetTag()",	asMETHOD(MenuCmd, GetTag),		asCALL_THISCALL);  assert( r >= 0 );

// 		r = engine->RegisterObjectProperty("MenuCmd", "string szName",		asOFFSET(MenuCmd, szName));			assert( r >= 0 );
// 		r = engine->RegisterObjectProperty("MenuCmd", "string szUserData",	asOFFSET(MenuCmd, szUserData));		assert( r >= 0 );
// 		r = engine->RegisterObjectProperty("MenuCmd", "string szText",		asOFFSET(MenuCmd, szText));			assert( r >= 0 );
// 		r = engine->RegisterObjectProperty("MenuCmd", "BOOL bChecked",		asOFFSET(MenuCmd, bChecked));		assert( r >= 0 );
	}
};

class regCMenuCmdUI
{
// 	static CMenuCmdUI *CMenuCmdUI_Ref_Factory()
// 	{
// 		return new CMenuCmdUI();
// 	}
	static void SetText(CDuiString sText, CMenuCmdUI *pControl)
	{
		pControl->SetText(sText);
	}
public:
	static void Register(asIScriptEngine *engine)
	{
		int r =0;

		//Registering DuiLib Class
		r = engine->RegisterObjectType("CMenuCmdUI", 0, asOBJ_REF|asOBJ_NOCOUNT); 

		// Registering the factory behaviour
		//r = engine->RegisterObjectBehaviour("CMenuCmdUI", asBEHAVE_FACTORY, "CMenuCmdUI@ f()", asFUNCTION(CMenuCmdUI_Ref_Factory), asCALL_CDECL);  assert( r >= 0 );

		r = engine->RegisterObjectMethod("CMenuCmdUI", "void Enable(BOOL bEnable)", asMETHOD(CMenuCmdUI, Enable), asCALL_THISCALL);  assert( r >= 0 );
		r = engine->RegisterObjectMethod("CMenuCmdUI", "BOOL IsEnable()", asMETHOD(CMenuCmdUI, IsEnable), asCALL_THISCALL);  assert( r >= 0 );

		r = engine->RegisterObjectMethod("CMenuCmdUI", "void SetCheck(BOOL bCheck)", asMETHOD(CMenuCmdUI, SetCheck), asCALL_THISCALL);  assert( r >= 0 );
		r = engine->RegisterObjectMethod("CMenuCmdUI", "BOOL IsCheck()", asMETHOD(CMenuCmdUI, IsCheck), asCALL_THISCALL);  assert( r >= 0 );

		r = engine->RegisterObjectMethod("CMenuCmdUI", "void SetText(string sText)", asFUNCTION(SetText), asCALL_CDECL_OBJLAST);  assert( r >= 0 );
		r = engine->RegisterObjectMethod("CMenuCmdUI", "string GetText()", asMETHOD(CMenuCmdUI, GetText), asCALL_THISCALL);  assert( r >= 0 );

		r = engine->RegisterObjectMethod("CMenuCmdUI", "string GetName()", asMETHOD(CMenuCmdUI, GetName), asCALL_THISCALL);  assert( r >= 0 );
	}
};

//////////////////////////////////////////////////////////////////////////
//CMenuUI
template <typename T>
class regCMenuUI : public regCListUI<T>
{
	DECL_CONTROL_FACTORY(CMenuUI);
	DECL_CONTROL_REGFACT(CMenuUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;
	}
};

//////////////////////////////////////////////////////////////////////////
//CHorizontalLayoutUI
template <typename T>
class regCHorizontalLayoutUI : public regCContainerUI<T>
{
	DECL_CONTROL_FACTORY(CHorizontalLayoutUI);
	DECL_CONTROL_REGFACT(CHorizontalLayoutUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void,	 SetSepWidth,	(int iWidth)					);
		REG_CONTROL_FUNPR(int,	 GetSepWidth,	() const						);
		REG_CONTROL_FUNPR(void,	 SetSepImmMode,	(bool bImmediately)				);
		REG_CONTROL_FUNPR(bool,	 IsSepImmMode,	() const						);
		REG_CONTROL_FUNPR(CDuiRect,	 GetThumbRect,	(bool bUseNew) const			);
	}
};

//////////////////////////////////////////////////////////////////////////
//CListContainerElementUI
template <typename T>
class regCListContainerElementUI : public regCHorizontalLayoutUI<T>
{
	DECL_CONTROL_FACTORY(CListContainerElementUI);
	DECL_CONTROL_REGFACT(CListContainerElementUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(int,	GetIndex,	() const			);
		REG_CONTROL_FUNPR(void,	SetIndex,	(int iIndex)		);

		REG_CONTROL_FUNPR(void, SetOwner, (CControlUI* pOwner)	);

		REG_CONTROL_FUNPR(bool,	IsSelected,		() const		);
		REG_CONTROL_FUNPR(bool,	Select,			(bool bSelect)	);
		REG_CONTROL_FUNPR(bool,	SelectMulti,	(bool bSelect)	);
		REG_CONTROL_FUNPR(bool,	IsExpanded,		() const		);
		REG_CONTROL_FUNPR(bool,	Expand,			(bool bExpand)	);
	}
};

//////////////////////////////////////////////////////////////////////////
//CListContainerHeaderItemUI
template <typename T>
class regCListContainerHeaderItemUI : public regCHorizontalLayoutUI<T>
{
	DECL_CONTROL_FACTORY(CListContainerHeaderItemUI);
	DECL_CONTROL_REGFACT(CListContainerHeaderItemUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(CDuiString,	GetSepImage,		() const			);
		REG_CONTROL_FUNPR(void,			SetSepImage,		(LPCTSTR pStrImage)	);
	}
};

//////////////////////////////////////////////////////////////////////////
//CListHeaderUI
template <typename T>
class regCListHeaderUI : public regCHorizontalLayoutUI<T>
{
	DECL_CONTROL_FACTORY(CListHeaderUI);
	DECL_CONTROL_REGFACT(CListHeaderUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void, SetScaleHeader, (bool bIsScale)	);
		REG_CONTROL_FUNPR(bool, IsScaleHeader, () const			);
	}
};

//////////////////////////////////////////////////////////////////////////
//CTreeNodeUI
template <typename T>
class regCTreeNodeUI : public regCListContainerElementUI<T>
{
	DECL_CONTROL_FACTORY(CTreeNodeUI);
	DECL_CONTROL_REGFACT(CTreeNodeUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void,	SetVisibleTag,	(bool _IsVisible)	);
		REG_CONTROL_FUNPR(bool,	GetVisibleTag,	()	);
		REG_CONTROL_FUNPR(void,	SetItemText,	(LPCTSTR pstrValue)	);
		REG_CONTROL_FUNPR(CDuiString,	GetItemText,	()	);
		REG_CONTROL_FUNPR(void,	CheckBoxSelected,	(bool _Selected)	);
		REG_CONTROL_FUNPR(bool,	IsCheckBoxSelected,	() const	);
		REG_CONTROL_FUNPR(bool,	IsHasChild,	() const	);
		REG_CONTROL_FUNPR(long,	GetTreeLevel,	() const	);
// 		REG_CONTROL_FUNPR2("bool,	AddChildNode(CTreeNodeUI@ _pTreeNodeUI)", bool,	AddChildNode,	(CTreeNodeUI* _pTreeNodeUI)	);
// 		REG_CONTROL_FUNPR2("bool RemoveNode(CTreeNodeUI@ _pTreeNodeUI)", bool, RemoveNode, (CTreeNodeUI* _pTreeNodeUI) );
// 		REG_CONTROL_FUNPR2("void SetParentNode(CTreeNodeUI@ _pParentTreeNode)", void, SetParentNode,	(CTreeNodeUI* _pParentTreeNode)	);
// 		REG_CONTROL_FUNPR2("CTreeNodeUI@ GetParentNode()", CTreeNodeUI*, GetParentNode, ()	);
		REG_CONTROL_FUNPR(long, GetCountChild, ()	);
		//REG_CONTROL_FUNPR(void SetTreeView(CTreeViewUI* _CTreeViewUI);
		//REG_CONTROL_FUNPR(CTreeViewUI* GetTreeView();
//		REG_CONTROL_FUNPR2("CTreeNodeUI@ GetChildNode(int _nIndex)", CTreeNodeUI*, GetChildNode, (int _nIndex)	);
		REG_CONTROL_FUNPR(void,	SetVisibleFolderBtn,	(bool _IsVisibled)	);
		REG_CONTROL_FUNPR(bool,	GetVisibleFolderBtn,	()	);
		REG_CONTROL_FUNPR(void,	SetVisibleCheckBtn,	(bool _IsVisibled)	);
		REG_CONTROL_FUNPR(bool,	GetVisibleCheckBtn,	()	);
		REG_CONTROL_FUNPR(void,	SetItemTextColor,	(CDuiColor _dwItemTextColor)	);
		REG_CONTROL_FUNPR(CDuiColor,GetItemTextColor,	() const	);
		REG_CONTROL_FUNPR(void,	SetItemHotTextColor,	(CDuiColor _dwItemHotTextColor)	);
		REG_CONTROL_FUNPR(CDuiColor,GetItemHotTextColor,	() const	);
		REG_CONTROL_FUNPR(void,	SetSelItemTextColor,	(CDuiColor _dwSelItemTextColor)	);
		REG_CONTROL_FUNPR(CDuiColor,GetSelItemTextColor,	() const	);
		REG_CONTROL_FUNPR(void,	SetSelItemHotTextColor,	(CDuiColor _dwSelHotItemTextColor)	);
		REG_CONTROL_FUNPR(CDuiColor,GetSelItemHotTextColor,	() const	);

		//CStdPtrArray GetTreeNodes();
		REG_CONTROL_FUNPR(int,	GetTreeIndex,	()	);
		REG_CONTROL_FUNPR(int,	GetNodeIndex,	()	);

// 		REG_CONTROL_FUNPR2("CHorizontalLayoutUI@ GetTreeNodeHoriznotal() const", CHorizontalLayoutUI*, GetTreeNodeHoriznotal, () const	);
// 		REG_CONTROL_FUNPR2("CCheckBoxUI@ GetFolderButton() const", CCheckBoxUI*, GetFolderButton, () const	);
// 		REG_CONTROL_FUNPR2("CLabelUI@ GetDottedLine() const", CLabelUI*, GetDottedLine, () const	);
// 		REG_CONTROL_FUNPR2("CCheckBoxUI@ GetCheckBox() const", CCheckBoxUI*, GetCheckBox, () const	);
// 		REG_CONTROL_FUNPR2("COptionUI@ GetItemButton() const", COptionUI*, GetItemButton, () const	);
	}
};

//////////////////////////////////////////////////////////////////////////
//CTreeViewUIdeUI
template <typename T>
class regCTreeViewUI : public regCListUI<T>
{
	DECL_CONTROL_FACTORY(CTreeViewUI);
	DECL_CONTROL_REGFACT(CTreeViewUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(UINT, GetListType, ());
		REG_CONTROL_FUNPR(bool, SetItemCheckBox, (bool _Selected, CTreeNodeUI* _TreeNode));
		REG_CONTROL_FUNPR(void, SetItemExpand, (bool _Expanded, CTreeNodeUI* _TreeNode));
		REG_CONTROL_FUNPR(void, SetVisibleFolderBtn, (bool _IsVisibled));
		REG_CONTROL_FUNPR(bool, GetVisibleFolderBtn, ());
		REG_CONTROL_FUNPR(void, SetVisibleCheckBtn, (bool _IsVisibled));
		REG_CONTROL_FUNPR(bool, GetVisibleCheckBtn, ());
		REG_CONTROL_FUNPR(void, SetItemMinWidth, (UINT _ItemMinWidth));
		REG_CONTROL_FUNPR(UINT, GetItemMinWidth, ());
		REG_CONTROL_FUNPR(void, SetItemTextColor, (CDuiColor _dwItemTextColor));
		REG_CONTROL_FUNPR(void, SetItemHotTextColor, (CDuiColor _dwItemHotTextColor));
		REG_CONTROL_FUNPR(void, SetSelItemTextColor, (CDuiColor _dwSelItemTextColor));
		REG_CONTROL_FUNPR(void, SetSelItemHotTextColor, (CDuiColor _dwSelHotItemTextColor));
	}
};

//////////////////////////////////////////////////////////////////////////
//CChildLayoutUI
template <typename T>
class regCChildLayoutUI : public regCContainerUI<T>
{
	DECL_CONTROL_FACTORY(CChildLayoutUI);
	DECL_CONTROL_REGFACT(CChildLayoutUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void, SetChildLayoutXML, (CDuiString pXML)	);
		REG_CONTROL_FUNPR(CDuiString, GetChildLayoutXML, () );
	}
};

//////////////////////////////////////////////////////////////////////////
//CChildWindowUI
template <typename T>
class regCChildWindowUI : public regCContainerUI<T>
{
	DECL_CONTROL_FACTORY(CChildWindowUI);
	DECL_CONTROL_REGFACT(CChildWindowUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;
		REG_CONTROL_FUNPR(void, RefreshWindow, () );
	}
};

//////////////////////////////////////////////////////////////////////////
//CComboUI
template <typename T>
class regCComboUI : public regCContainerUI<T>
{
	DECL_CONTROL_FACTORY(CComboUI);
	DECL_CONTROL_REGFACT(CComboUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(bool,			IsShowShadow,				()								);
		REG_CONTROL_FUNPR(void,			SetShowShadow,				(bool bShow)					);

		REG_CONTROL_FUNPR(CDuiString,	GetDropBoxAttributeList,()									);
		REG_CONTROL_FUNPR(void,			SetDropBoxAttributeList,	(LPCTSTR pstrList)				);
		REG_CONTROL_FUNPR(CDuiSize,			GetDropBoxSize,				() const						);
		REG_CONTROL_FUNPR(void,			SetDropBoxSize,				(CDuiSize szDropBox)				);

		//UINT GetListType();
		//TListInfoUI* GetListInfo();
		REG_CONTROL_FUNPR(int,			GetCurSel,					() const						);  
		REG_CONTROL_FUNPR(bool,			SelectItem,					(int iIndex, bool bTakeFocus, bool bTriggerEvent)	);
		REG_CONTROL_FUNPR(bool,			SelectMultiItem,			(int iIndex, bool bTakeFocus)	);
		REG_CONTROL_FUNPR(bool,			UnSelectItem,				(int iIndex, bool bOthers)		);
	}
};

//////////////////////////////////////////////////////////////////////////
//CLabelLayoutUI
template <typename T>
class regCLabelLayoutUI : public regCContainerUI<T>
{
	DECL_CONTROL_FACTORY(CLabelLayoutUI);
	DECL_CONTROL_REGFACT(CLabelLayoutUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;
	}
};

//////////////////////////////////////////////////////////////////////////
//CButtonLayoutUI
template <typename T>
class regCButtonLayoutUI : public regCLabelLayoutUI<T>
{
	DECL_CONTROL_FACTORY(CButtonLayoutUI);
	DECL_CONTROL_REGFACT(CButtonLayoutUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void,			BindTabIndex,			(int _BindTabIndex)			);
		REG_CONTROL_FUNPR(void,			BindTabLayoutName,		(LPCTSTR _TabLayoutName)	);
		REG_CONTROL_FUNPR(void,			BindTriggerTabSel,		(int _SetSelectIndex)		);
		REG_CONTROL_FUNPR(void,			RemoveBindTabIndex,		()							);
		REG_CONTROL_FUNPR(int,			GetBindTabLayoutIndex,	()							);
		REG_CONTROL_FUNPR(CDuiString,	GetBindTabLayoutName,	()							);
	}
};

//////////////////////////////////////////////////////////////////////////
//COptionLayoutUI
template <typename T>
class regCOptionLayoutUI : public regCButtonLayoutUI<T>
{
	DECL_CONTROL_FACTORY(COptionLayoutUI);
	DECL_CONTROL_REGFACT(COptionLayoutUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(CDuiString,	GetGroup,					() const								);
		REG_CONTROL_FUNPR(void,			SetGroup,					(LPCTSTR pStrGroupName)					);
		REG_CONTROL_FUNPR(bool,			IsSelected,					() const								);
		REG_CONTROL_FUNPR(void,			Selected,					(bool bSelected, bool bTriggerEvent)	);
	}
};

//////////////////////////////////////////////////////////////////////////
//CListHeaderItemUI
template <typename T>
class regCListHeaderItemUI : public regCContainerUI<T>
{
	DECL_CONTROL_FACTORY(CListHeaderItemUI);
	DECL_CONTROL_REGFACT(CListHeaderItemUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(DWORD,	GetSepWidth,		() const			);
		REG_CONTROL_FUNPR(void,		SetSepWidth,		(int iWidth)		);
		REG_CONTROL_FUNPR(CDuiString,	GetSepImage,		() const			);
		REG_CONTROL_FUNPR(void,		SetSepImage,		(LPCTSTR pStrImage)	);
		REG_CONTROL_FUNPR(void,		SetScale,			(int nScale)		);
		REG_CONTROL_FUNPR(int,		GetScale,			() const			);
	}
};

//////////////////////////////////////////////////////////////////////////
//CRichEditUI
template <typename T>
class regCRichEditUI : public regCContainerUI<T>
{
	DECL_CONTROL_FACTORY(CRichEditUI);
	DECL_CONTROL_REGFACT(CRichEditUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(bool,		IsMultiLine,		()	);
		REG_CONTROL_FUNPR(void,		SetMultiLine,		(bool bMultiLine)	);
		REG_CONTROL_FUNPR(bool,		IsWantTab,			()	);
		REG_CONTROL_FUNPR(void,		SetWantTab,			(bool bWantTab)	);
		REG_CONTROL_FUNPR(bool,		IsWantReturn,		()	);
		REG_CONTROL_FUNPR(void,		SetWantReturn,		(bool bWantReturn)	);
		REG_CONTROL_FUNPR(bool,		IsWantCtrlReturn,	()	);
		REG_CONTROL_FUNPR(void,		SetWantCtrlReturn,	(bool bWantCtrlReturn)	);
		REG_CONTROL_FUNPR(bool,		IsTransparent,		()	);
		REG_CONTROL_FUNPR(void,		SetTransparent,		(bool bTransparent)	);
		REG_CONTROL_FUNPR(bool,		IsRich,				()	);
		REG_CONTROL_FUNPR(void,		SetRich,			(bool bRich)	);
		REG_CONTROL_FUNPR(bool,		IsWordWrap,			()	);
		REG_CONTROL_FUNPR(void,		SetWordWrap,		(bool bWordWrap)	);
		REG_CONTROL_FUNPR(void,		SetFont,			(LPCTSTR pStrFontName, int nSize, bool bBold, bool bUnderline, bool bItalic)	);
		REG_CONTROL_FUNPR(LONG,		GetWinStyle,		()	);
		REG_CONTROL_FUNPR(void,		SetWinStyle,		(LONG lStyle)	);
		REG_CONTROL_FUNPR(int,		GetLimitText,		()	);
		REG_CONTROL_FUNPR(void,		SetLimitText,		(int iChars)	);
		REG_CONTROL_FUNPR(long,		GetTextLength,		(DWORD dwFlags) const	);
		REG_CONTROL_FUNPR(bool,		IsModify,			() const	);
		REG_CONTROL_FUNPR(void,		SetModify,			(bool bModified) const	);
		REG_CONTROL_FUNPR(int,		SetSel,				(long nStartChar, long nEndChar)	);
		REG_CONTROL_FUNPR(void,		ReplaceSel,			(LPCTSTR lpszNewText, bool bCanUndo)	);
		REG_CONTROL_FUNPR(CDuiString,GetSelText,		() const	);
		REG_CONTROL_FUNPR(int,		SetSelAll,			()	);
		REG_CONTROL_FUNPR(int,		SetSelNone,			()	);
		REG_CONTROL_FUNPR(WORD,		GetSelectionType,	() const	);
		REG_CONTROL_FUNPR(bool,		SetZoom,			(int nNum, int nDen)	);
		REG_CONTROL_FUNPR(bool,		SetZoomOff,			()	);
		REG_CONTROL_FUNPR(bool,		GetAutoURLDetect,	() const	);
		REG_CONTROL_FUNPR(bool,		SetAutoURLDetect,	(bool bAutoDetect)						);
		REG_CONTROL_FUNPR(DWORD,	GetEventMask,		() const								);
		REG_CONTROL_FUNPR(DWORD,	SetEventMask,		(DWORD dwEventMask)						);
		REG_CONTROL_FUNPR(CDuiString,GetTextRange,		(long nStartChar, long nEndChar) const	);
		REG_CONTROL_FUNPR(void,		HideSelection,		(bool bHide, bool bChangeStyle)			);
		REG_CONTROL_FUNPR(void,		ScrollCaret,		()										);
		REG_CONTROL_FUNPR(int,		InsertText,			(long nInsertAfterChar, LPCTSTR lpstrText, bool bCanUndo)	);
		REG_CONTROL_FUNPR(int,		AppendText,			(LPCTSTR lpstrText, bool bCanUndo)		);
		REG_CONTROL_FUNPR(bool,		CanUndo,			()	);
		REG_CONTROL_FUNPR(bool,		CanRedo,			()	);
		REG_CONTROL_FUNPR(bool,		CanPaste,			()	);
		REG_CONTROL_FUNPR(bool,		Redo,				()	);
		REG_CONTROL_FUNPR(bool,		Undo,				()	);
		REG_CONTROL_FUNPR(void,		Clear,				()	);
		REG_CONTROL_FUNPR(void,		Copy,				()	);
		REG_CONTROL_FUNPR(void,		Cut,				()	);
		REG_CONTROL_FUNPR(void,		Paste,				()	);
		REG_CONTROL_FUNPR(int,		GetLineCount,		() const							);
		REG_CONTROL_FUNPR(CDuiString,GetLine,			(int nIndex, int nMaxLength) const	);
		REG_CONTROL_FUNPR(int,		LineIndex,			(int nLine) const				);
		REG_CONTROL_FUNPR(int,		LineLength,			(int nLine) const				);
		REG_CONTROL_FUNPR(bool,		LineScroll,			(int nLines, int nChars)		);
		REG_CONTROL_FUNPR(CDuiPoint,GetCharPos,			(long lChar) const				);
		REG_CONTROL_FUNPR(long,		LineFromChar,		(long nIndex) const				);
		REG_CONTROL_FUNPR(CDuiPoint,PosFromChar,		(UINT nChar) const				);
		REG_CONTROL_FUNPR(void,		EmptyUndoBuffer,	()								);
		REG_CONTROL_FUNPR(UINT,		SetUndoLimit,		(UINT nLimit)					);
		REG_CONTROL_FUNPR(void,		SetAccumulateDBCMode,(bool bDBCMode)		);
		REG_CONTROL_FUNPR(bool,		IsAccumulateDBCMode,()						);

		REG_CONTROL_FUNPR(void,		SetTipValue,			(LPCTSTR pStrTipValue)	);
		REG_CONTROL_FUNPR(CDuiString,	GetTipValue,			()					);
		REG_CONTROL_FUNPR(void,		SetTipValueColor,		(CDuiColor pStrColor)	);
		REG_CONTROL_FUNPR(CDuiColor,	GetTipValueColor,		()					);
		REG_CONTROL_FUNPR(void,		SetTipValueAlign,		(UINT uAlign)		);
		REG_CONTROL_FUNPR(UINT,		GetTipValueAlign,		()					);

		REG_CONTROL_FUNPR(bool,		SetDropAcceptFile,		(bool bAccept)		);
	}
};

//////////////////////////////////////////////////////////////////////////
//CTabLayoutUI
template <typename T>
class regCTabLayoutUI : public regCContainerUI<T>
{
	DECL_CONTROL_FACTORY(CTabLayoutUI);
	DECL_CONTROL_REGFACT(CTabLayoutUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(int, GetCurSel, () const );
		REG_CONTROL_FUNPR(bool, SelectItem, (int iIndex) );
//		REG_CONTROL_FUNPR2("bool SelectItem(CControlUI@ pControl)", bool, SelectItem, (CControlUI* pControl) );
	}
};

//////////////////////////////////////////////////////////////////////////
//CAnimationTabLayoutUI
template <typename T>
class regCAnimationTabLayoutUI : public regCTabLayoutUI<T>
{
	DECL_CONTROL_FACTORY(CAnimationTabLayoutUI);
	DECL_CONTROL_REGFACT(CAnimationTabLayoutUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void, AnimationSwitch,()					);
		REG_CONTROL_FUNPR(void, SetFrameCount,	(int framecount)	);
		REG_CONTROL_FUNPR(int,  GetFrameCount,	() const			);
		REG_CONTROL_FUNPR(void, SetFrameDelay,	(int nDelay)		);
		REG_CONTROL_FUNPR(int,  GetFrameDelay,	() const			);
	}
};

//////////////////////////////////////////////////////////////////////////
//CTileLayoutUI
template <typename T>
class regCTileLayoutUI : public regCContainerUI<T>
{
	DECL_CONTROL_FACTORY(CTileLayoutUI);
	DECL_CONTROL_REGFACT(CTileLayoutUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(int, GetFixedColumns, () const	);
		REG_CONTROL_FUNPR(void, SetFixedColumns, (int iColums)	);
		REG_CONTROL_FUNPR(int, GetChildVPadding, () const	);
		REG_CONTROL_FUNPR(void, SetChildVPadding, (int iPadding)	);

		REG_CONTROL_FUNPR(CDuiSize, GetItemSize, () const	);
		REG_CONTROL_FUNPR(void, SetItemSize, (CDuiSize szSize)	);
		REG_CONTROL_FUNPR(int, GetColumns, () const	);
		REG_CONTROL_FUNPR(int, GetRows, () const	);
	}
};

//////////////////////////////////////////////////////////////////////////
//CButtonUI
template <typename T>
class regCButtonUI : public regCLabelUI<T>
{
	DECL_CONTROL_FACTORY(CButtonUI);
	DECL_CONTROL_REGFACT(CButtonUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void,		BindTabIndex,			(int _BindTabIndex)			);
		REG_CONTROL_FUNPR(void,		BindTabLayoutName,		(LPCTSTR _TabLayoutName)	);
		REG_CONTROL_FUNPR(void,		BindTriggerTabSel,		(int _SetSelectIndex)		);
		REG_CONTROL_FUNPR(void,		RemoveBindTabIndex,		()			);
		REG_CONTROL_FUNPR(int,		GetBindTabLayoutIndex,	()			);
		REG_CONTROL_FUNPR(CDuiString,	GetBindTabLayoutName,	()			);
	}
};

//////////////////////////////////////////////////////////////////////////
//CFadeButtonUI
template <typename T>
class regCFadeButtonUI : public regCButtonUI<T>
{
	DECL_CONTROL_FACTORY(CFadeButtonUI);
	DECL_CONTROL_REGFACT(CFadeButtonUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

	}
};

//////////////////////////////////////////////////////////////////////////
//COptionUI
template <typename T>
class regCOptionUI : public regCButtonUI<T>
{
	DECL_CONTROL_FACTORY(COptionUI);
	DECL_CONTROL_REGFACT(COptionUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(CDuiString,	GetGroup,					() const				);
		REG_CONTROL_FUNPR(void,		SetGroup,					(LPCTSTR pStrGroupName)	);
		REG_CONTROL_FUNPR(bool,		IsSelected,					() const				);
		REG_CONTROL_FUNPR(void,		Selected,					(bool bSelected, bool bTriggerEvent)	);
	}
};

//////////////////////////////////////////////////////////////////////////
//CCheckBoxUI
template <typename T>
class regCCheckBoxUI : public regCOptionUI<T>
{
	DECL_CONTROL_FACTORY(CCheckBoxUI);
	DECL_CONTROL_REGFACT(CCheckBoxUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void, SetCheck, (bool bCheck) );
		REG_CONTROL_FUNPR(bool, GetCheck, () const		);
	}
};

//////////////////////////////////////////////////////////////////////////
//CTabCtrlUI
template <typename T>
class regCTabCtrlUI : public regCOptionUI<T>
{
	DECL_CONTROL_FACTORY(CTabCtrlUI);
	DECL_CONTROL_REGFACT(CTabCtrlUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

	}
};

//////////////////////////////////////////////////////////////////////////
//CDateTimeUI
template <typename T>
class regCDateTimeUI : public regCLabelUI<T>
{
	DECL_CONTROL_FACTORY(CDateTimeUI);
	DECL_CONTROL_REGFACT(CDateTimeUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		//SYSTEMTIME& GetTime();
		//void SetTime(SYSTEMTIME* pst);

		REG_CONTROL_FUNPR(void, SetReadOnly, (bool bReadOnly)	);
		REG_CONTROL_FUNPR(bool, IsReadOnly, () const			);

		REG_CONTROL_FUNPR(void, SetFormatStyle, (UINT uStyle)	);
		REG_CONTROL_FUNPR(UINT, GetFormatStyle, ()				);
	}	
};

//////////////////////////////////////////////////////////////////////////
//CEditUI
template <typename T>
class regCEditUI : public regCLabelUI<T>
{
	DECL_CONTROL_FACTORY(CEditUI);
	DECL_CONTROL_REGFACT(CEditUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

// 		REG_CONTROL_FUNPR(void,		SetMaxChar,				(UINT uMax)				);
// 		REG_CONTROL_FUNPR(UINT,		GetMaxChar,				()	);
// 		REG_CONTROL_FUNPR(void,		SetReadOnly,			(bool bReadOnly	)		);
// 		REG_CONTROL_FUNPR(bool,		IsReadOnly,				() const				);
// 		REG_CONTROL_FUNPR(void,		SetPasswordMode,		(bool bPasswordMode)	);
// 		REG_CONTROL_FUNPR(bool,		IsPasswordMode,			() const				);
// 		REG_CONTROL_FUNPR(void,		SetPasswordChar,		(TCHAR cPasswordChar)	);
// 		REG_CONTROL_FUNPR(TCHAR,	GetPasswordChar,		() const				);
// 		REG_CONTROL_FUNPR(void,		SetNumberOnly,			(bool bNumberOnly)		);
// 		REG_CONTROL_FUNPR(bool,		IsNumberOnly,			() const				);
// 
// 		REG_CONTROL_FUNPR(void,		SetNativeEditBkColor,	(DWORD dwBkColor)		);
// 		REG_CONTROL_FUNPR(DWORD,	GetNativeEditBkColor,	() const				);
// 		REG_CONTROL_FUNPR(void,		SetNativeEditTextColor,	( LPCTSTR pStrColor)	);
// 		REG_CONTROL_FUNPR(DWORD,	GetNativeEditTextColor,	() const				);
// 
// 		REG_CONTROL_FUNPR(bool,		IsAutoSelAll,			()						);
// 		REG_CONTROL_FUNPR(void,		SetAutoSelAll,			(bool bAutoSelAll)		);
// 		REG_CONTROL_FUNPR(void,		SetSel,					(long nStartChar, long nEndChar)	);
// 		REG_CONTROL_FUNPR(void,		SetSelAll,				()						);
// 		REG_CONTROL_FUNPR(void,		SetReplaceSel,			(LPCTSTR lpszReplace)	);
// 
// 		REG_CONTROL_FUNPR(void,		SetTipValue,			(LPCTSTR pStrTipValue)	);
// 		REG_CONTROL_FUNPR(CDuiString,	GetTipValue,			()						);
// 		REG_CONTROL_FUNPR(void,		SetTipValueColor,		(LPCTSTR pStrColor)		);
// 		REG_CONTROL_FUNPR(DWORD,	GetTipValueColor,		()						);
	}
};

//////////////////////////////////////////////////////////////////////////
//CHotKeyUI
template <typename T>
class regCHotKeyUI : public regCLabelUI<T>
{
	DECL_CONTROL_FACTORY(CHotKeyUI);
	DECL_CONTROL_REGFACT(CHotKeyUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void, SetNativeBkColor, (CDuiColor dwBkColor)	);
		REG_CONTROL_FUNPR(CDuiColor, GetNativeBkColor, () const	);
	}
};

//////////////////////////////////////////////////////////////////////////
//CIPAddressUI
template <typename T>
class regCIPAddressUI : public regCLabelUI<T>
{
	DECL_CONTROL_FACTORY(CIPAddressUI);
	DECL_CONTROL_REGFACT(CIPAddressUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(DWORD, GetIP, () );
		REG_CONTROL_FUNPR(void, SetIP, (DWORD dwIP) );
	}
};

//////////////////////////////////////////////////////////////////////////
//CProgressUI
template <typename T>
class regCProgressUI : public regCLabelUI<T>
{
	DECL_CONTROL_FACTORY(CProgressUI);
	DECL_CONTROL_REGFACT(CProgressUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(bool, IsShowText, ()	);
		REG_CONTROL_FUNPR(void, SetShowText, (bool bShowText)	);
		REG_CONTROL_FUNPR(bool, IsHorizontal, ()	);
		REG_CONTROL_FUNPR(void, SetHorizontal, (bool bHorizontal)	);
		REG_CONTROL_FUNPR(bool, IsStretchForeImage, ()	);
		REG_CONTROL_FUNPR(void, SetStretchForeImage, (bool bStretchForeImage)	);
		REG_CONTROL_FUNPR(int, GetMinValue, () const	);
		REG_CONTROL_FUNPR(void, SetMinValue, (int nMin)	);
		REG_CONTROL_FUNPR(int, GetMaxValue, () const	);
		REG_CONTROL_FUNPR(void, SetMaxValue, (int nMax)	);
		REG_CONTROL_FUNPR(int, GetValue, () const	);
		REG_CONTROL_FUNPR(void, SetValue, (int nValue)	);
	}
};

//////////////////////////////////////////////////////////////////////////
//CSliderUI
template <typename T>
class regCSliderUI : public regCProgressUI<T>
{
	DECL_CONTROL_FACTORY(CSliderUI);
	DECL_CONTROL_REGFACT(CSliderUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(int, GetChangeStep, ()	);
		REG_CONTROL_FUNPR(void, SetChangeStep, (int step)	);
		REG_CONTROL_FUNPR(void, SetThumbSize, (CDuiSize szXY)	);
		//REG_CONTROL_FUNPR(CDuiRect, GetThumbRect, () const	);

		REG_CONTROL_FUNPR(void, SetCanSendMove, (bool bCanSend)	);
		REG_CONTROL_FUNPR(bool, GetCanSendMove, () const		);
	}
};

//////////////////////////////////////////////////////////////////////////
//CRingUI
template <typename T>
class regCRingUI : public regCLabelUI<T>
{
	DECL_CONTROL_FACTORY(CRingUI);
	DECL_CONTROL_REGFACT(CRingUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

	}
};

//////////////////////////////////////////////////////////////////////////
//CRollTextUI
template <typename T>
class regCRollTextUI : public regCLabelUI<T>
{
	DECL_CONTROL_FACTORY(CRollTextUI);
	DECL_CONTROL_REGFACT(CRollTextUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void, BeginRoll, (int nDirect, LONG lTimeSpan, LONG lMaxTimeLimited) );
		REG_CONTROL_FUNPR(void, EndRoll, () );
	}
};

//////////////////////////////////////////////////////////////////////////
//CTextUI
template <typename T>
class regCTextUI : public regCLabelUI<T>
{
	DECL_CONTROL_FACTORY(CTextUI);
	DECL_CONTROL_REGFACT(CTextUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

	}
};

//////////////////////////////////////////////////////////////////////////
//CGridHeaderUI
template <typename T>
class regCGridHeaderUI : public regCVerticalLayoutUI<T>
{
	DECL_CONTROL_FACTORY(CGridHeaderUI);
	DECL_CONTROL_REGFACT(CGridHeaderUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;
	}
};

//////////////////////////////////////////////////////////////////////////
//CGridBodyUI
template <typename T>
class regCGridBodyUI : public regCContainerUI<T>
{
	DECL_CONTROL_FACTORY(CGridBodyUI);
	DECL_CONTROL_REGFACT(CGridBodyUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;
	}
};

class regTCellData
{
protected:
	static TCellData *TCellData_Ref_Factory() { return new TCellData(); };

public:
	static bool Register(asIScriptEngine *engine)
	{
		int r = 0;
		r = engine->RegisterObjectType("TCellData", 0, asOBJ_REF|asOBJ_NOCOUNT); 
		r = engine->RegisterObjectBehaviour("TCellData", asBEHAVE_FACTORY, "TCellData@ f()", asFunctionPtr(TCellData_Ref_Factory), asCALL_CDECL);
		
		//REG_METHOD_FUNPR(TCellData, void,		SetCheckBoxCheck,	(BOOL bSelected));
		//REG_METHOD_FUNPR(TCellData, BOOL,		IsCheckBoxCheck,	() const);
		REG_METHOD_FUNPR(TCellData, CDuiString,	GetText,			() const);
		REG_METHOD_FUNPR(TCellData, void,		SetText,			(LPCTSTR pstrText));
		REG_METHOD_FUNPR(TCellData, void,		SetTextColor,		(CDuiColor dwColor));
		REG_METHOD_FUNPR(TCellData, CDuiColor,		GetTextColor,		() const);

		return r >= 0;
	}
};

//////////////////////////////////////////////////////////////////////////
//CGridCellUI
template <typename T>
class regCGridCellUI : public regCOptionLayoutUI<T>
{
	DECL_CONTROL_FACTORY(CGridCellUI);
	DECL_CONTROL_REGFACT(CGridCellUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;
	}
};

//////////////////////////////////////////////////////////////////////////
//CGridRowUI
template <typename T>
class regCGridRowUI : public regCOptionLayoutUI<T>
{
	DECL_CONTROL_FACTORY(CGridRowUI);
	DECL_CONTROL_REGFACT(CGridRowUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;
	}
};

//////////////////////////////////////////////////////////////////////////
//CGridUI
template <typename T>
class regCGridUI : public regCVerticalLayoutUI<T>
{
	DECL_CONTROL_FACTORY(CGridUI);
	DECL_CONTROL_REGFACT(CGridUI);
public:
	virtual void reg(asIScriptEngine *engine)
	{
		__super::reg(engine);
		int r = 0;

		REG_CONTROL_FUNPR(void, Refresh,		(bool bNeedUpdate));

		REG_CONTROL_FUNPR(BOOL, SetRowCount,	(int rows));
		REG_CONTROL_FUNPR(int, GetRowCount,	());

		REG_CONTROL_FUNPR(BOOL, SetColumnCount,	(int cols));
		REG_CONTROL_FUNPR(int, GetColumnCount,	());

		REG_CONTROL_FUNPR(BOOL, SetFixedRowCount,	(int rows));
		REG_CONTROL_FUNPR(int, GetFixedRowCount,	());

		REG_CONTROL_FUNPR(void, SetFixedColumnCount,	(int cols));
		REG_CONTROL_FUNPR(int, GetFixedColumnCount,	());

		REG_CONTROL_FUNPR(void, SetViewListNumber,	(BOOL bView));
		REG_CONTROL_FUNPR(BOOL, IsViewListNumber,	());

		REG_CONTROL_FUNPR(BOOL, SetRowHeight,	(int row, int height));
		REG_CONTROL_FUNPR(int,  GetRowHeight,	(int row, BOOL bScaleByDPI));

		REG_CONTROL_FUNPR(BOOL, SetColumnWidth,	(int col, int width));
		REG_CONTROL_FUNPR(int,  GetColumnWidth,	(int col, BOOL bScaleByDPI));

		//REG_CONTROL_FUNPR(TCellData &, Cell,	(int row, int col));
		r = engine->RegisterObjectMethod("CGridUI", "TCellData &Cell(int, int)", asMETHODPR(CGridUI, Cell, (int row, int col), TCellData&), asCALL_THISCALL); assert( r >= 0 );

		REG_CONTROL_FUNPR(int, InsertRow,		(int nIndex));
		REG_CONTROL_FUNPR(bool, DeleteRow,		(int nIndex));

		REG_CONTROL_FUNPR(int, InsertColumn,	(int nIndex));
		REG_CONTROL_FUNPR(void, DeleteColumn,	(int nIndex));

	}
};
} //namespace DuiLib

