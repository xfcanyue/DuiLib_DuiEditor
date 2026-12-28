#ifndef __UICONTROL_H__
#define __UICONTROL_H__

#pragma once

namespace DuiLib {

	/////////////////////////////////////////////////////////////////////////////////////
	//

typedef CControlUI* (CALLBACK* FINDCONTROLPROC)(CControlUI*, LPVOID);

class UILIB_API CControlUI : public CUIAnimation
{
	DECLARE_DUICONTROL(CControlUI)
public:
	CControlUI();
	virtual ~CControlUI();

public:
	virtual CDuiString GetName() const;
	virtual void SetName(LPCTSTR pstrName);
	virtual LPCTSTR GetClass() const;
	virtual LPVOID GetInterface(LPCTSTR pstrName);
	virtual UINT GetControlFlags() const;

	virtual bool Activate();
	virtual CPaintManagerUI* GetManager() const;
	virtual void SetManager(CPaintManagerUI* pManager, CControlUI* pParent, bool bInit = true);
	virtual CControlUI* GetParent() const;

	// 定时器
	bool SetTimer(UINT nTimerID, UINT nElapse);
	void KillTimer(UINT nTimerID);

	// 文本内容
	virtual CDuiString GetText() const;
	virtual void SetText(LPCTSTR pstrText);

	//数字类型的文本内容
	virtual int  GetTextN();
	virtual void SetTextN(int n);

	//格式化文本内容
	virtual void SetTextV(LPCTSTR lpszFormat, ...);

	//文本对齐
	virtual void SetTextStyle(UINT uStyle);
	virtual UINT GetTextStyle() const;

	//文本外边距
	virtual CDuiRect GetTextPadding() const;	// (像素值)
	virtual void SetTextPadding(CDuiRect rc);	// (逻辑值)
	virtual CDuiRect GetPushedTextPadding() const;
	virtual void SetPushedTextPadding(CDuiRect rc);

	//是否使用资源替换文本
	virtual bool IsResourceText() const;
	virtual void SetResourceText(bool bResource);

	//////////////////////////////////////////////////////////////////////////
	//另一种的多语言方案

	//资源id
	virtual int  GetResourceID() const;
	virtual void SetResourceID(int resid);

	//多语言管理器
	virtual CLangPackageUI* GetLangPackage();

	//当前控件来自哪个xml文件
	virtual void SetSkinFile(LPCTSTR lpstrSkinFile);
	virtual CDuiString GetSkinFile();

	//////////////////////////////////////////////////////////////////////////
	//拖动

	//允许拖动
	virtual bool IsDragEnabled() const;
	virtual void SetDragEnable(bool bDrag);

	//接收拖动结果
	virtual bool IsDropEnabled() const;
	virtual void SetDropEnable(bool bDrop);

	//接受文件拖拽
	virtual bool IsAcceptDropFile() const;
	virtual void SetAcceptDropFile(bool bDrop);
	//////////////////////////////////////////////////////////////////////////
	//字体
	CDuiString GetFont() const;
	virtual void SetFont(LPCTSTR index);
	CDuiString GetHotFont() const;
	void SetHotFont(LPCTSTR index);
	CDuiString GetPushedFont() const;
	void SetPushedFont(LPCTSTR index);
	CDuiString GetFocusedFont() const;
	void SetFocusedFont(LPCTSTR index);
	CDuiString GetDisabledFont() const;
	void SetDisabledFont(LPCTSTR index);
	CDuiString GetSelectedFont() const;
	void SetSelectedFont(LPCTSTR index);

	UIFont* CloneFontObject() const;			//克隆控件当前字体，供内嵌原生窗口独立持有
	int GetFontHeight() const;					//控件当前字体的像素高度，不可用时返回默认值 12

	RefUIFont GetRuntimeFont() const;
	//////////////////////////////////////////////////////////////////////////
	//字体颜色
	virtual CDuiColor GetTextColor() const;
	virtual void SetTextColor(CDuiColor dwColor);
	CDuiColor GetHotTextColor() const;
	void SetHotTextColor(CDuiColor dwColor);
	CDuiColor GetPushedTextColor() const;
	void SetPushedTextColor(CDuiColor dwColor);
	CDuiColor GetFocusedTextColor() const;
	void SetFocusedTextColor(CDuiColor dwColor);
	CDuiColor GetDisabledTextColor() const;
	void SetDisabledTextColor(CDuiColor dwColor);
	CDuiColor GetSelectedTextColor() const;
	void SetSelectedTextColor(CDuiColor dwColor);

	CDuiColor GetRuntimeTextColor();

	//////////////////////////////////////////////////////////////////////////
	//背景渐变色

	//背景色渐变方向
	bool GetGradient();
	virtual void SetGradient(bool bVertical);

	//背景色，梯度
	CDuiColor GetBkColor2() const;
	void SetBkColor2(CDuiColor dwBackColor);

	//背景色，梯度
	CDuiColor GetBkColor3() const;
	void SetBkColor3(CDuiColor dwBackColor);

	//背景色
	CDuiColor GetBkColor() const;
	void SetBkColor(CDuiColor dwBackColor);
	CDuiColor GetHotBkColor() const;
	void SetHotBkColor(CDuiColor dwColor);
	CDuiColor GetFocusBkColor() const;
	void SetFocusBkColor(CDuiColor dwColor);
	CDuiColor GetPushedBkColor() const;
	void SetPushedBkColor(CDuiColor dwColor);
	CDuiColor GetDisabledBkColor() const;
	void SetDisabledBkColor(CDuiColor dwColor);
	CDuiColor GetSelectBkColor();
	void SetSelectedBkColor(CDuiColor dwBkColor);

	CDuiColor GetRuntimeBkColor();

	//////////////////////////////////////////////////////////////////////////
	//背景图
	CDuiString GetBkImage();
	virtual void SetBkImage(LPCTSTR pStrImage);

	//////////////////////////////////////////////////////////////////////////
	//前景色
	CDuiColor GetForeColor() const;
	void SetForeColor(CDuiColor dwForeColor);

	//////////////////////////////////////////////////////////////////////////
	//前景图
	CDuiString	GetForeImage() const;
	void		SetForeImage(LPCTSTR pStrImage);
	CDuiString	GetHotForeImage() const;
	void		SetHotForeImage(LPCTSTR pStrImage);
	CDuiString	GetPushedForeImage() const;
	void		SetPushedForeImage(LPCTSTR pStrImage);
	CDuiString	GetFocusedForeImage() const;
	void		SetFocusedForeImage(LPCTSTR pStrImage);
	CDuiString	GetDisabledForeImage() const;
	void		SetDisabledForeImage(LPCTSTR pStrImage);
	CDuiString	GetSelectedForeImage() const;
	void		SetSelectedForedImage(LPCTSTR pStrImage);

	UIImageAttr* GetRuntimeForeImage();

	//////////////////////////////////////////////////////////////////////////
	//状态相关
	CDuiString	GetNormalImage() const;
	virtual void SetNormalImage(LPCTSTR pStrImage);
	CDuiString	GetHotImage() const;
	void		SetHotImage(LPCTSTR pStrImage);
	CDuiString	GetPushedImage() const;
	void		SetPushedImage(LPCTSTR pStrImage);
	CDuiString	GetFocusedImage() const;
	void		SetFocusedImage(LPCTSTR pStrImage);
	CDuiString	GetDisabledImage() const;
	void		SetDisabledImage(LPCTSTR pStrImage);

	CDuiString	GetSelectedImage() const;
	void		SetSelectedImage(LPCTSTR pStrImage);
	CDuiString	GetSelectedHotImage() const;
	void		SetSelectedHotImage(LPCTSTR pStrImage);
	CDuiString	GetSelectedPushedImage() const;
	void		SetSelectedPushedImage(LPCTSTR pStrImage);
	CDuiString	GetSelectedFocusedImage() const;
	void		SetSelectedFocusedImage(LPCTSTR pStrImage);
	CDuiString	GetSelectedDisabledImage() const;
	void		SetSelectedDisabledImage(LPCTSTR pStrImage);

	UIImageAttr* GetRuntimeStatusImage();
	//////////////////////////////////////////////////////////////////////////
	//边框相关

	//边框size
	int GetBorderSize() const;		// (像素值)
	void SetBorderSize(int nSize);	// (逻辑值)

	//边框size，按照左上右下设置 (四边独立标量)
	CDuiRect GetBorderRectSize() const;		// (像素值)
	void SetBorderRectSize(CDuiRect rc);	// (逻辑值)

	//左边框
	int GetLeftBorderSize() const;		// (像素值)
	void SetLeftBorderSize(int nSize);	// (逻辑值)

	//上边框
	int GetTopBorderSize() const;		// (像素值)
	void SetTopBorderSize(int nSize);	// (逻辑值)

	//右边框
	int GetRightBorderSize() const;		// (像素值)
	void SetRightBorderSize(int nSize);	// (逻辑值)

	//下边框
	int GetBottomBorderSize() const;	// (像素值)
	void SetBottomBorderSize(int nSize);// (逻辑值)

	//边框样式
	int GetBorderStyle() const;
	void SetBorderStyle(int nStyle);

	//边框圆角
	CDuiSize GetBorderRound() const;		// (像素值)
	void SetBorderRound(CDuiSize cxyRound);	// (逻辑值)

	//边框颜色，普通状态
	CDuiColor GetBorderColor() const;
	void SetBorderColor(CDuiColor dwBorderColor);

	//边框颜色，鼠标悬停
	CDuiColor GetHotBorderColor() const;
	void SetHotBorderColor(CDuiColor dwBorderColor);

	//边框颜色，鼠标按下
	CDuiColor GetPushedBorderColor() const;
	void SetPushedBorderColor(CDuiColor dwBorderColor);

	//边框颜色，焦点状态
	CDuiColor GetFocusBorderColor() const;
	void SetFocusBorderColor(CDuiColor dwBorderColor);

	//边框颜色，禁用时
	CDuiColor GetDisableBorderColor() const;
	void SetDisableBorderColor(CDuiColor dwBorderColor);

	//边框颜色，选中时
	CDuiColor GetSelectedBorderColor() const;
	void SetSelectedBorderColor(CDuiColor dwBorderColor);

	CDuiColor GetRuntimeBorderColor();

	//////////////////////////////////////////////////////////////////////////

	//HSL颜色
	bool IsColorHSL() const;
	void SetColorHSL(bool bColorHSL);

	//绘图：附加绘制参数（dest/source 等）只对本次绘制生效
	bool DrawImage(UIRender* pRender, UIImageAttr* pAttr);

	// 相对(父控件)位置, 已弃用 (像素值)
	virtual CDuiRect GetRelativePos() const;

	// 客户区域（除去scrollbar和inset） (像素值)
	virtual CDuiRect GetClientPos();

	//控件位置大小 (像素值)
	virtual const CDuiRect& GetPos() const;
	virtual void SetPos(CDuiRect rc, bool bNeedInvalidate = true);

	//移动，仅float有效 (逻辑值)
	virtual void Move(CDuiSize szOffset, bool bNeedInvalidate = true);

	//子控件调用, 询问父控件，你将会给我分配多大的rect。 (像素值)
	virtual bool CalcPos(CControlUI* pChildControl, CDuiRect& rcChild);

	//实际宽度和高度 (像素值)
	virtual int GetWidth() const;
	virtual int GetHeight() const;

	//实际位置左上角坐标 (像素值)
	virtual int GetX() const;
	virtual int GetY() const;

	//外边距，由上层窗口绘制
	virtual CDuiRect GetPadding() const;			// (像素值)
	virtual void SetPadding(CDuiRect rcPadding);	// (逻辑值)

	//float控件左上角坐标，仅float为true时有效
	virtual CDuiSize GetFixedXY() const;	// (像素值)
	virtual void SetFixedXY(CDuiSize szXY);	// (逻辑值)

	//预设的宽度
	virtual int GetFixedWidth() const;		// (像素值)
	virtual void SetFixedWidth(int cx);		// (逻辑值)

	//预设的高度
	virtual int GetFixedHeight() const;		// (像素值)
	virtual void SetFixedHeight(int cy);	// (逻辑值)

	//预设的百分比宽度 (百分比)
	virtual int GetFixedWidthPercent() const;
	virtual void SetFixedWidthPercent(int cx);

	//预设的百分比高度 (百分比)
	virtual int GetFixedHeightPercent() const;
	virtual void SetFixedHeightPercent(int cy);

	//最小宽度
	virtual int GetMinWidth() const;	// (像素值)
	virtual void SetMinWidth(int cx);	// (逻辑值)
	//最大宽度
	virtual int GetMaxWidth() const;	// (像素值)
	virtual void SetMaxWidth(int cx);	// (逻辑值)
	//最小高度
	virtual int GetMinHeight() const;	// (像素值)
	virtual void SetMinHeight(int cy);	// (逻辑值)
	//最大高度
	virtual int GetMaxHeight() const;	// (像素值)
	virtual void SetMaxHeight(int cy);	// (逻辑值)

	//float控件百分比 (百分比)
	virtual TPercentInfo GetFloatPercent() const;
	virtual void SetFloatPercent(TPercentInfo piFloatPercent);

	//float控件对齐方式
	virtual void SetFloatAlign(UINT uAlign);
	virtual UINT GetFloatAlign() const;

	//float控件，相对左上角百分比位置 (百分比)
	virtual void SetFloatPosition(CDuiPoint ptPosition);
	virtual CDuiPoint GetFloatPosition() const;

	//根据子控件或者文本等等自动计算宽度
	virtual bool IsAutoCalcWidth() const;
	virtual void SetAutoCalcWidth(bool bAutoCalcWidth);

	//根据子控件或者文本等等自动计算高度
	virtual bool IsAutoCalcHeight() const;
	virtual void SetAutoCalcHeight(bool bAutoCalcHeight);

	// 鼠标提示
	virtual CDuiString GetToolTip() const;
	virtual void SetToolTip(LPCTSTR pstrText);
	// 多行ToolTip单行最长宽度
	virtual int GetToolTipWidth(void);			// (像素值)
	virtual void SetToolTipWidth(int nWidth);	// (逻辑值)

	// 光标
	virtual WORD GetCursor();
	virtual void SetCursor(WORD wCursor);

	// 快捷键
	virtual TCHAR GetShortcut() const;
	virtual void SetShortcut(TCHAR ch);

	// 响应菜单消息，DUI_MSGTYPE_MENU
	virtual bool IsContextMenuUsed() const;
	virtual void SetContextMenuUsed(bool bMenuUsed);

	//用户自定义数据
	virtual CDuiString GetUserData();
	virtual void SetUserData(LPCTSTR pstrText);

	//用户自定义数据
	virtual UINT_PTR GetTag() const;
	virtual void SetTag(UINT_PTR pTag);

	//是否显示
	virtual bool IsVisible() const;
	virtual void SetVisible(bool bVisible = true);

	// 仅供内部调用，有些UI拥有窗口句柄，需要重写此函数
	virtual void SetInternVisible(bool bVisible = true);

	//响应鼠标
	virtual bool IsMouseEnabled() const;
	virtual void SetMouseEnabled(bool bEnable = true);

	//响应键盘
	virtual bool IsKeyboardEnabled() const;
	virtual void SetKeyboardEnabled(bool bEnable = true);

	// 是否float控件
	virtual bool IsFloat() const;
	virtual void SetFloat(bool bFloat = true);

	//启用状态
	virtual bool IsEnabled() const;
	virtual void SetEnabled(bool bEnable = true);

	//焦点状态
	virtual bool IsFocused() const;
	virtual void SetFocusState(bool bFocus);
	virtual void SetFocus();

	//是否鼠标悬停状态
	virtual bool IsHotState() const;
	virtual void SetHotState(bool bHot = true);

	virtual bool IsCaptureState() const;
	virtual void SetCaptureState(bool bCaptured);

	//鼠标按下状态
	virtual void SetPushedState(bool bPushed);
	virtual bool IsPushedState() const;

	//选中状态
	virtual void SetSelectedState(bool bSelected);
	virtual bool IsSelectedState() const;

	//只读状态
	virtual void SetReadOnly(bool bSelected);
	virtual bool IsReadOnly() const;

	//特定主题，否则按照GetClass匹配
	void SetTheme(LPCTSTR sThemeName) { m_sThemeName = sThemeName; }
	CDuiString GetTheme() const { return m_sThemeName; }

	virtual CControlUI* FindControl(FINDCONTROLPROC Proc, LPVOID pData, UINT uFlags);

	//重画控件，但不会重新SetPos
	virtual void Invalidate();

	//调用SetPos，并且重画控件。，本控件的位置大小不会改变
	bool IsUpdateNeeded() const;
	void NeedUpdate();

	//父控件调用SetPos，并且重画控件。，本控件的位置大小会被父控件重新计算。
	void NeedParentUpdate();

	//调整HSL颜色
	CDuiColor GetAdjustColor(CDuiColor dwColor);

	virtual void Init();
	virtual void DoInit();

	virtual void Event(TEventUI& event);
	virtual void DoEvent(TEventUI& event);

	// 用户自定义的属性，UI内部并不处理
	void AddCustomAttribute(LPCTSTR pstrName, LPCTSTR pstrAttr);
	CDuiString GetCustomAttribute(LPCTSTR pstrName) const;
	bool RemoveCustomAttribute(LPCTSTR pstrName);
	void RemoveAllCustomAttribute();

	virtual void SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue);
	void ApplyAttributeList(LPCTSTR pstrList);

	//szAvailable（像素值），返回（像素值）
	virtual CDuiSize EstimateSize(CDuiSize szAvailable);
	//rcPaint（像素值）
	virtual bool Paint(UIRender* pRender, const CDuiRect& rcPaint, CControlUI* pStopControl = NULL); // 返回要不要继续绘制
	virtual bool DoPaint(UIRender* pRender, const CDuiRect& rcPaint, CControlUI* pStopControl);
	virtual void PaintBkColor(UIRender* pRender);
	virtual void PaintBkImage(UIRender* pRender);
	virtual void PaintStatusImage(UIRender* pRender);
	virtual void PaintForeColor(UIRender* pRender);
	virtual void PaintForeImage(UIRender* pRender);
	virtual void PaintText(UIRender* pRender);
	virtual void PaintBorder(UIRender* pRender);

	//绘制时不受控件本身大小的限制
	virtual void DoPostPaint(UIRender* pRender, const CDuiRect& rcPaint);

	//虚拟窗口参数
	void SetVirtualWnd(LPCTSTR pstrValue);
	CDuiString GetVirtualWnd() const;

	//控件获得焦点试，是否允许窗口响应默认按键事件，比如Enter和Esc关闭窗口
	virtual bool OnEnableResponseDefaultKeyEvent(WPARAM wParam) { return true; }

public:
	// 标量
	int LogicalToPixel(int v) const;
	int PixelToLogical(int v) const;

	// 尺寸（cx/cy 各自缩放）
	CDuiSize LogicalToPixel(const CDuiSize& sz) const;
	CDuiSize PixelToLogical(const CDuiSize& sz) const;

	// 点
	CDuiPoint LogicalToPixel(const CDuiPoint& pt) const;
	CDuiPoint PixelToLogical(const CDuiPoint& pt) const;

	// 坐标矩形：位置和尺寸都缩放，保宽度精确
	CDuiRect LogicalToPixelRect(const CDuiRect& rc) const;
	CDuiRect PixelToLogicalRect(const CDuiRect& rc) const;

	// 四边独立标量：left/top/right/bottom 各自缩放
	// 用于 Margin / Padding / BorderThickness / Inset / SizeBox
	CDuiRect LogicalToPixelThickness(const CDuiRect& rc) const;
	CDuiRect PixelToLogicalThickness(const CDuiRect& rc) const;
public:
	CEventSource OnInit;
	CEventSource OnDestroy;
	CEventSource OnSize;
	CEventSource OnEvent;
	CEventSource OnNotify;
	CEventSource OnPaint;

protected:
	void SetFontAttr(CStdRefPtr<UIFontAttr>& pAttr, LPCTSTR id);
	CDuiString GetFontId(const CStdRefPtr<UIFontAttr>& pAttr) const;

	void SetImageAttr(CStdRefPtr<UIImageAttr>& pAttr, LPCTSTR pStrImage);
	CDuiString GetImageString(const CStdRefPtr<UIImageAttr>& pAttr) const;

	CPaintManagerUI* m_pManager;	//所属管理器
	CControlUI* m_pParent;			//父控件
	CDuiString m_sVirtualWnd;		//虚拟窗口
	CDuiString m_sName;				//控件名字
	bool m_bUpdateNeeded;			//控件是否需要刷新
	bool m_bMenuUsed;				//是否响应菜单事件，DUI_MSGTYPE_MENU
	CDuiRect m_rcItem;				//控件的位置和大小，实际显示时。（像素值）
	CDuiRect m_rcPadding;			//外边距（逻辑值）
	CDuiSize m_cXY;					//绝对定位时，控件左上角坐标（逻辑值）
	CDuiSize m_cxyFixed;			//预设的控件大小（逻辑值）
	CDuiSize m_cxyFixedPercent;		//预设的控件大小百分比（百分比，非逻辑/像素）
	CDuiSize m_cxyMin;				//宽高最小值（逻辑值）
	CDuiSize m_cxyMax;				//宽高最大值（逻辑值）
	bool m_bVisible;				//是否显示
	bool m_bInternVisible;			//内部调用， m_bVisible && m_bInternVisible = 实际是否显示。
	bool m_bPaneVisible;			//是否显示，用于动画
	bool m_bMouseEnabled;			//响应鼠标
	bool m_bKeyboardEnabled;		//响应键盘
	TButtonState m_state;			//控件状态

	bool m_bFloat;					//是否绝对定位
	TPercentInfo m_piFloatPercent;	//绝对定位百分比（百分比，非逻辑/像素）
	UINT m_uFloatAlign;				//绝对定位，对齐样式
	CDuiPoint m_ptFloatPosition;	//绝对定位, 父控件左上角的百分比位置（百分比，非逻辑/像素）

	bool m_bSetPos;					// 防止SetPos循环调用

	bool m_bAutoCalcWidth;			//根据子控件或者文本等等自动计算宽度
	bool m_bAutoCalcHeight;			//根据子控件或者文本等等自动计算高度

	bool m_bDragEnabled;			//允许拖动
	bool m_bDropEnabled;			//接受其它控件被拖动时放下到当前控件
	bool m_bAcceptDropFile;			//是否接受文件拖拽

	bool m_bResourceText;			//是否使用资源替换文本

	int  m_nResourceID;				//资源id
	CDuiString m_sSkinFile;			//我来自哪个文件， add by liqs99
	CLangPackageUI* m_pLangPackage;

	CDuiString m_sUserData;			//用户自定义数据
	UINT_PTR m_pTag;				//用户自定义数据

	CDuiString m_sText;				//文本内容
	UINT m_uTextStyle;				//文本对齐
	CDuiRect m_rcTextPadding;		//文本外边距（逻辑值）
	CDuiRect m_rcPushedTextPadding;	//文本外边距（逻辑值）
	CDuiString m_sToolTip;			//浮动提示框文本
	int m_nTooltipWidth;			//浮动提示框宽度（逻辑值）
	TCHAR m_chShortcut;				//快捷键, Alt+字母

	CDuiPoint m_ptLastMouse;		//鼠标最后位置（像素值）

	//////////////////////////////////////////////////////////////////////////
	//字体
	CStdRefPtr<UIFontAttr>	m_pFont;			//字体
	CStdRefPtr<UIFontAttr>	m_pHotFont;			//字体，悬停
	CStdRefPtr<UIFontAttr>	m_pPushedFont;		//字体，鼠标按下
	CStdRefPtr<UIFontAttr>	m_pFocusedFont;		//字体，焦点
	CStdRefPtr<UIFontAttr>	m_pDisabledFont;	//字体，禁用时
	CStdRefPtr<UIFontAttr>	m_pSelectedFont;	//字体，选中时

	//////////////////////////////////////////////////////////////////////////
	//文本颜色
	CDuiColor m_dwTextColor;			//文本颜色
	CDuiColor m_dwHotTextColor;			//文本颜色，悬停
	CDuiColor m_dwPushedTextColor;		//文本颜色，鼠标按下
	CDuiColor m_dwFocusedTextColor;		//文本颜色，焦点
	CDuiColor m_dwDisabledTextColor;	//文本颜色，禁用时
	CDuiColor m_dwSelectedTextColor;	//文本颜色，选中时

	//////////////////////////////////////////////////////////////////////////
	bool m_bGradientVertical;			//是否纵向渐变
	CDuiColor m_dwBackColor2;			//背景色，梯度
	CDuiColor m_dwBackColor3;			//背景色，梯度

	CDuiColor m_dwBackColor;			//背景色
	CDuiColor m_dwHotBkColor;			//背景色，悬停
	CDuiColor m_dwFocusBkColor;			//背景色，焦点
	CDuiColor m_dwPushedBkColor;		//背景色，鼠标按下
	CDuiColor m_dwDisabledBkColor;		//背景色，禁用时
	CDuiColor m_dwSelectedBkColor;		//背景色，选中时

	//////////////////////////////////////////////////////////////////////////
	CDuiColor m_dwForeColor;		//前景色

	//////////////////////////////////////////////////////////////////////////
	CStdRefPtr<UIImageAttr> m_pBkImage;			//背景图片

	//////////////////////////////////////////////////////////////////////////
	CStdRefPtr<UIImageAttr> m_pForeImage;		//前景图片
	CStdRefPtr<UIImageAttr> m_pHotForeImage;	//前景图片，悬停
	CStdRefPtr<UIImageAttr> m_pPushedForeImage;	//前景图片，鼠标按下
	CStdRefPtr<UIImageAttr> m_pFocusedForeImage;//前景图片，焦点
	CStdRefPtr<UIImageAttr> m_pDisabledForeImage;//前景图片，禁用时
	CStdRefPtr<UIImageAttr> m_pSelectedForeImage;//前景图片，选中时

	//////////////////////////////////////////////////////////////////////////
	//状态图
	CStdRefPtr<UIImageAttr> m_pNormalImage;			//状态图，普通
	CStdRefPtr<UIImageAttr> m_pHotImage;			//状态图，悬停
	CStdRefPtr<UIImageAttr> m_pPushedImage;			//状态图，鼠标按下
	CStdRefPtr<UIImageAttr> m_pFocusedImage;		//状态图，焦点
	CStdRefPtr<UIImageAttr> m_pDisabledImage;		//状态图，禁用时

	CStdRefPtr<UIImageAttr> m_pSelectedImage;			//选中状态图，普通
	CStdRefPtr<UIImageAttr> m_pSelectedHotImage;		//选中状态图，悬停
	CStdRefPtr<UIImageAttr> m_pSelectedPushedImage;		//选中状态图，鼠标按下
	CStdRefPtr<UIImageAttr> m_pSelectedFocusedImage;	//选中状态图，焦点
	CStdRefPtr<UIImageAttr> m_pSelectedDisabledImage;	//选中状态图，禁用时

	//////////////////////////////////////////////////////////////////////////
	//边框
	int m_nBorderSize;					//边框大小（逻辑值）
	CDuiRect m_rcBorderSize;			//边框大小, 分别设置左上右下边框大小（逻辑值，四边独立标量）
	CDuiSize m_cxyBorderRound;			//边框圆角（逻辑值）
	int m_nBorderStyle;					//边框样式
	CDuiColor m_dwBorderColor;			//边框颜色, 普通状态
	CDuiColor m_dwHotBorderColor;		//边框颜色, 悬停
	CDuiColor m_dwPushedBorderColor; 	//边框颜色, 鼠标按下
	CDuiColor m_dwFocusBorderColor;		//边框颜色, 焦点
	CDuiColor m_dwDisableBorderColor;	//边框颜色, 禁用
	CDuiColor m_dwSelectedBorderColor;	//边框颜色，选中时

	bool m_bColorHSL;					//HSL颜色

	WORD m_wCursor;						//鼠标样式

	CDuiRect m_rcPaint;					//实际需要绘制的区域（像素值）

	CStdStringPtrMap m_mCustomAttrHash;	//自定义属性列表

	CDuiString m_sThemeName;			// 特定的主题名字
public:
	virtual void SetPaneVisible(bool bVisible = true);
	virtual bool IsPaneVisible() const;
	virtual void SetAnimation(DuiAnim emAnim);
	virtual DuiAnim GetAnimation() const;
	virtual void SetFrameCount(int framecount);
	virtual int GetFrameCount() const;
	virtual void SetFrameDelay(int nDelay);
	virtual int GetFrameDelay() const;
	virtual void OnAnimationStart(int nAnimationID, uiBool bFirstLoop) override;
	virtual void OnAnimationStep(int nTotalFrame, int nCurFrame, int nAnimationID) override;
	virtual void OnAnimationStop(int nAnimationID) override;

protected:
	DuiAnim m_animation;			//动画类型
	int m_nFrameCount;				//动画总帧数
	int m_nFrameDelay;				//动画帧延时
	CDuiSize m_szAnimationTotal;		//总的动画区域（像素值）
	CDuiSize m_szAnimationCurrect;		//当前动画区域（像素值）

public:
	CDuiString m_asOnInit;		//事件发生时，调用脚本的函数指针
	CDuiString m_asOnEvent;
	CDuiString m_asOnNotify;
	CDuiString m_asOnDestroy;
	CDuiString m_asOnSize;
	CDuiString m_asOnPaint;
	CDuiString m_asOnPaintBkColor;
	CDuiString m_asOnPaintBkImage;
	CDuiString m_asOnPaintStatusImage;
	CDuiString m_asOnPaintForeColor;
	CDuiString m_asOnPaintForeImage;
	CDuiString m_asOnPaintText;
	CDuiString m_asOnPaintBorder;

	void __AddRef();
	void __ReleaseRef();
private:
	int m_refCount;

public:
	void SetExtraParent(CControlUI* pControl);
	CControlUI* GetExtraParent() const;
protected:
	CControlUI* m_pExtraParent;
};

} // namespace DuiLib

#endif // __UICONTROL_H__

