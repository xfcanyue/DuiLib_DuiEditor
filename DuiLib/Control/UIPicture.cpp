#include "StdAfx.h"
#include "UIPicture.h"

namespace DuiLib
{

// static std::map<UINT_PTR, CControlUI *> g_MapTimerID_TO_CPictureUI;
// static void CALLBACK TimerProc(HWND hWnd, UINT nMsg, UINT_PTR idEvent, DWORD dwTime)  
// {
// 	std::map<UINT_PTR, CControlUI *>::iterator it = g_MapTimerID_TO_CPictureUI.find(idEvent);
// 	if(it != g_MapTimerID_TO_CPictureUI.end())
// 	{
// 		CPictureUI *pObject = (CPictureUI *)it->second;
// 		pObject->OnTimer(idEvent);
// 	}
// }

IMPLEMENT_DUICONTROL(CPictureUI)
//////////////////////////////////////////////////////////////////////////
CPictureUI::CPictureUI(void)
{
	m_bIsAutoPlay = true;
	m_bIsAutoSize = false;

	m_idEventTimer = 0;		//动画定时器
	m_nDelay = 0;			//循环毫秒数
	m_nFramePosition = 0;	//当前放到第几帧

	m_bTrackRect = false;
	m_dwTrackColor = 0xFF000000;
}


CPictureUI::~CPictureUI(void)
{
	StopAnim();
	RemoveAllImages();
}

LPCTSTR CPictureUI::GetClass() const
{
	return _T("Picture");
}

LPVOID	CPictureUI::GetInterface(LPCTSTR pstrName)
{
	if( _tcscmp(pstrName, DUI_CTR_PICTURE) == 0 ) return static_cast<CPictureUI*>(this);
	return CContainerUI::GetInterface(pstrName);
}

void CPictureUI::DoInit()
{
	
}

bool CPictureUI::Activate()
{
	if( !CContainerUI::Activate() ) return false;
	if( m_pManager != NULL )
	{
		m_pManager->SendNotify(this, DUI_MSGTYPE_CLICK);
	}
	return true;
}

void CPictureUI::DoEvent(TEventUI& event)
{
	if( !IsMouseEnabled() && event.Type > UIEVENT__MOUSEBEGIN && event.Type < UIEVENT__MOUSEEND ) {
		if( m_pParent != NULL ) m_pParent->DoEvent(event);
		else CContainerUI::DoEvent(event);
		return;
	}
	
	if( event.Type == UIEVENT_KEYDOWN )
	{
		if (IsKeyboardEnabled()) {
			if( event.chKey == VK_SPACE || event.chKey == VK_RETURN ) {
				Activate();
				return;
			}
		}
	}

	if( event.Type == UIEVENT_BUTTONDOWN )
	{
		if(m_rcItem.PtInRect(event.ptMouse))
		{
			SetCaptureState(true);
			if(IsEnableTrackRect())
			{
				m_rcTracker.SetRect(event.ptMouse, event.ptMouse);
				Invalidate();
			}
		}
	}

	if( event.Type == UIEVENT_MOUSEMOVE )
	{
		if( IsCaptureState() ) 
		{
			if(m_rcItem.PtInRect(event.ptMouse) && !m_rcTracker.IsNull())
			{
				m_rcTracker.right = event.ptMouse.x;
				m_rcTracker.bottom = event.ptMouse.y;
				Invalidate();
			}
		}
		return;
	}

	if( event.Type == UIEVENT_BUTTONUP )
	{
		if( IsCaptureState() ) 
		{
			SetCaptureState(false);
			if( m_rcItem.PtInRect(event.ptMouse) ) Activate();		
		}
	}

	if( event.Type == UIEVENT_TIMER )
		OnTimer( (UINT_PTR)event.wParam );

	CContainerUI::DoEvent(event);
}

void CPictureUI::PaintBkImage(UIRender *pRender)
{
	CContainerUI::PaintBkImage(pRender);
	if (m_frames.empty()) return;

	if(m_nFramePosition >= m_frames.size())
		m_nFramePosition = 0;
 
	RefUIImage &pImageInfo = m_frames[m_nFramePosition];

	CDuiRect rcItem = m_rcItem;
	CDuiRect rcDest = m_rcItem;
	CDuiRect rcSource(0,0,pImageInfo->GetWidth(), pImageInfo->GetHeight());
	CDuiRect rcCorner;
	pRender->DrawBitmap(pImageInfo->bitmap, rcDest, m_rcPaint, rcSource, rcCorner, GetManager()->IsLayered() ? true : pImageInfo->bAlpha, 255, false, false, false);

	if(IsAutoPlay() && m_idEventTimer == 0 && m_frames.size() > 1)
	{
		StartAnim();
	}

	if(m_rcTracker.IsNull()) return;
	if(m_rcTracker.GetWidth()==0 || m_rcTracker.GetHeight() == 0) return;

	CDuiRect rcRect = m_rcTracker;
	rcRect.Normalize();
	pRender->DrawRect(rcRect, 1, GetAdjustColor(GetTrackColor()), PS_SOLID);

	//绘制蒙版
	CDuiRect rcTop(m_rcPaint.left, m_rcPaint.top, m_rcPaint.right, rcRect.top);
	pRender->DrawColor(rcTop, CDuiSize(0,0), GetAdjustColor(0x77FFFFFF));

	CDuiRect rcLeft(m_rcPaint.left, rcRect.top, rcRect.left, rcRect.bottom);
	pRender->DrawColor(rcLeft, CDuiSize(0,0), GetAdjustColor(0x77FFFFFF));

	CDuiRect rcRight(rcRect.right, rcRect.top, m_rcPaint.right, rcRect.bottom);
	pRender->DrawColor(rcRight, CDuiSize(0,0), GetAdjustColor(0x77FFFFFF));

	CDuiRect rcBottom(m_rcPaint.left, rcRect.bottom, m_rcPaint.right, m_rcPaint.bottom);
	pRender->DrawColor(rcBottom, CDuiSize(0,0), GetAdjustColor(0x77FFFFFF));
}

void CPictureUI::SetAttribute(LPCTSTR pstrName, LPCTSTR pstrValue)
{
	if( _tcsicmp(pstrName, _T("fileimage")) == 0 ) 
	{
		LoadFile(pstrValue);
	}
	else if( _tcsicmp(pstrName, _T("framedelay")) == 0 ) 
	{
		SetFrameDelay(_ttoi(pstrValue));
	}
	else if( _tcsicmp(pstrName, _T("autoplay")) == 0 ) {
		SetAutoPlay(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcsicmp(pstrName, _T("autosize")) == 0 ) {
		SetAutoSize(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	else if( _tcsicmp(pstrName, _T("trackrect")) == 0 ) {
		EnableTrackRect(_tcsicmp(pstrValue, _T("true")) == 0);
	}
	else
		CContainerUI::SetAttribute(pstrName, pstrValue);
}

#ifdef DUILIB_WIN32

HBITMAP CPictureUI::GetHBitmap()
{
	if (m_frames.empty()) return NULL;
	if(m_nFramePosition >= m_frames.size())
		m_nFramePosition = 0;
	RefUIImage pImage = (RefUIImage)m_frames[m_nFramePosition];
	if(!pImage) return NULL;
	return pImage->bitmap->GetHBITMAP();
}

bool CPictureUI::LoadHBitmap(HBITMAP hBitmap)
{
	RemoveAllImages();
	return __SetHBitmap(hBitmap);
}

#endif //#ifdef DUILIB_WIN32

bool CPictureUI::LoadImageFromMemory(LPBYTE pData, DWORD dwSize)
{
	RemoveAllImages();
	return __LoadImageFromMemory(pData, dwSize);
}

bool CPictureUI::LoadFile(LPCTSTR pstrImage)
{
	RemoveAllImages();
	return __LoadFile(pstrImage);
}

void CPictureUI::RemoveAllImages()
{
	StopAnim();
	m_frames.clear();
}

void CPictureUI::SetFrameDelay(int nDelay)
{
	if(nDelay != m_nDelay)
	{
		m_nDelay = nDelay;
		StopAnim();

		if(IsAutoPlay())
			StartAnim();
	}
}

int  CPictureUI::GetFrameDelay()
{
	return m_nDelay;
}

void CPictureUI::SetAutoPlay(bool bIsAuto)	{ m_bIsAutoPlay = bIsAuto; }
bool CPictureUI::IsAutoPlay() const			{ return m_bIsAutoPlay; }
void CPictureUI::SetAutoSize(bool bIsAuto)	
{
	m_bIsAutoSize = bIsAuto; 
	if(m_bIsAutoSize)
	{
		CDuiSize sz;
		for (int i=0; i<m_frames.size(); i++)
		{
			RefUIImage &pImage = m_frames[i]; 
			if(pImage == NULL) continue;
			if(pImage->nWidth > sz.cx)	sz.cx = pImage->nWidth;
			if(pImage->nHeight > sz.cy)	sz.cy = pImage->nHeight;
		}
		SetFixedWidth(sz.cx);
		SetFixedHeight(sz.cy);
	}
}
bool CPictureUI::IsAutoSize() const			{ return m_bIsAutoSize; }

CDuiRect CPictureUI::GetTrackRect()
{
	CDuiRect rcPos = GetPos();
	CDuiRect rc = m_rcTracker;
	rc.Offset(-rcPos.left, -rcPos.top);
	return rc;
}

void CPictureUI::StartAnim()
{
	if(m_idEventTimer == 0 && m_frames.size() > 1)
	{
		int nDelay = m_nDelay;
		if(nDelay <= 0) 
		{
			if(m_frames.size() > 0) 
			{
				RefUIImage& pImage = m_frames[0];
				if(pImage != NULL) nDelay = pImage->delay;
			}
		}
		if(nDelay > 0)
		{
			m_idEventTimer = 100;
			GetManager()->SetTimer(this, m_idEventTimer, m_nDelay);
		}
	}
}

void CPictureUI::StopAnim()
{
	if(m_idEventTimer != 0)
	{
// 		::KillTimer(NULL, m_idEventTimer);
// 		std::map<UINT_PTR, CControlUI *>::iterator it = g_MapTimerID_TO_CPictureUI.find(m_idEventTimer);
// 		if(it != g_MapTimerID_TO_CPictureUI.end())
// 			g_MapTimerID_TO_CPictureUI.erase(it);
		GetManager()->KillTimer(this, m_idEventTimer);
		m_idEventTimer = 0;
	}
}

void CPictureUI::OnTimer(UINT_PTR idEvent)
{
	if(m_idEventTimer == idEvent)
	{
		++m_nFramePosition;
		if(m_nFramePosition >= m_frames.size())
			m_nFramePosition = 0;
		if(!IsVisible())return;
		Invalidate();
	}
}

//////////////////////////////////////////////////////////////////////////

#ifdef DUILIB_WIN32
bool CPictureUI::__SetHBitmap(HBITMAP hBitmap)
{
//	BITMAP bm;
//	::GetObject(hBitmap, sizeof(bm), &bm);

	RefUIImage data = MakeRefPtr<UIImage>(UIGlobal::CreateImage());
	data->CreateImage(hBitmap, false);
	m_frames.push_back(data);
	SetAutoSize(IsAutoSize());
	return true;
}
#endif

bool CPictureUI::__LoadImageFromMemory(LPBYTE pData, DWORD dwSize)
{
	//尝试解析GIF
	RefUIImage gifLoader = MakeRefPtr<UIImage>(UIGlobal::CreateImage());
	std::vector<RefUIImage> arrImageInfo;
	if(gifLoader->LoadGifImageFromMemory(pData, dwSize, arrImageInfo))
	{
		for (int i=0; i<arrImageInfo.size(); i++)
		{
			RefUIImage& pImage = arrImageInfo[i];
			m_frames.push_back(pImage);
		}
		return true;
	}

	RefUIImage pImage = MakeRefPtr<UIImage>(UIGlobal::CreateImage());
	pImage->LoadImageFromMemory(pData, dwSize, NULL, CDuiColor(), GetManager());
	if (!pImage) return false;
	m_frames.push_back(pImage);

	SetAutoSize(IsAutoSize());
	return true;
}

bool CPictureUI::__LoadFile(LPCTSTR pstrImage)
{
	CUIFile file;
	if(!file.LoadFile(pstrImage))
	{
		return false;
	}
	return LoadImageFromMemory(file.GetData(), file.GetSize());
}

} // namespace DuiLib
