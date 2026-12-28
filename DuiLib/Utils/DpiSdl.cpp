#include "StdAfx.h"

#ifdef DUILIB_SDL
namespace DuiLib
{

CDpiSdl::CDpiSdl()
{	
}

int CDpiSdl::GetMainMonitorDPI()
{
	SDL_DisplayID displayID = SDL_GetPrimaryDisplay();
	if (displayID == 0) return 96;

	float scale = SDL_GetDisplayContentScale(displayID);
	if (scale <= 0.0f) return 96;

	return (int)(96.0f * scale + 0.5f);
}

} // namespace DuiLib
#endif //#ifdef DUILIB_SDL

