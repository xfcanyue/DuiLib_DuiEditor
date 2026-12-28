#include "StdAfx.h"

#include "../Render/UIRenderFactory_sdl.h"
#include "../Render/UIRender_sdl.h"
#include "../Render/UIObject_sdl.h"

#ifdef DUILIB_SDL
///////////////////////////////////////////////////////////////////////////////////////
namespace DuiLib {

//////////////////////////////////////////////////////////////////////////
//
//
UIRender *UIRenderFactory_sdl::CreateRenderTarget()
{
	return new UIRender_sdl();
}

UIFont *UIRenderFactory_sdl::CreateFont()
{
	return new UIFont_sdl;
}

UIPen *UIRenderFactory_sdl::CreatePen()
{
	return new UIPen_sdl;
}

UIBitmap *UIRenderFactory_sdl::CreateBitmap()
{
	return new UIBitmap_sdl;
}

UIBrush *UIRenderFactory_sdl::CreateBrush()
{
	return new UIBrush_sdl;
}

UIImage *UIRenderFactory_sdl::CreateImage()
{
	return new UIImage_sdl;
}

// 	UIPath *UIRenderFactory_sdl::CreatePath()
// 	{
// 		return new UIPath_Sdl;
// 	}


//////////////////////////////////////////////////////////////////////////
//
//



} // namespace DuiLib
#endif //#ifdef DUILIB_SDL

