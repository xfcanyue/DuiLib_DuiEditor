#pragma once

#ifdef DUILIB_SDL
namespace DuiLib {



class UILIB_API CUIApplicationSdl : public CUIApplicationBase
{
public:
	CUIApplicationSdl(void);
	virtual ~CUIApplicationSdl(void);

	virtual bool InitInstance(int argc, char* argv[])  override;
	virtual void Run() override;

protected:
	virtual int ExitInstance() override;
};
} // namespace DuiLib
#endif //#ifdef DUILIB_SDL
