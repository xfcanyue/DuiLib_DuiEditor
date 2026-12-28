#ifndef __DPI_Win32_H__
#define __DPI_Win32_H__
#pragma once

#ifdef DUILIB_WIN32

#ifndef DPI_ENUMS_DECLARED
typedef enum PROCESS_DPI_AWARENESS {
	PROCESS_DPI_UNAWARE = 0,
	PROCESS_SYSTEM_DPI_AWARE = 1,
	PROCESS_PER_MONITOR_DPI_AWARE = 2
} PROCESS_DPI_AWARENESS;

typedef enum MONITOR_DPI_TYPE {
	MDT_EFFECTIVE_DPI = 0,
	MDT_ANGULAR_DPI = 1,
	MDT_RAW_DPI = 2,
	MDT_DEFAULT = MDT_EFFECTIVE_DPI
} MONITOR_DPI_TYPE;

#ifndef DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
#if !defined(DPI_AWARENESS_CONTEXT_UNAWARE)
DECLARE_HANDLE(DPI_AWARENESS_CONTEXT);
#define DPI_AWARENESS_CONTEXT_UNAWARE               ((DPI_AWARENESS_CONTEXT)-1)
#define DPI_AWARENESS_CONTEXT_SYSTEM_AWARE          ((DPI_AWARENESS_CONTEXT)-2)
#define DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE     ((DPI_AWARENESS_CONTEXT)-3)
#endif
#define DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2     ((DPI_AWARENESS_CONTEXT)-4)
#endif

#define DPI_ENUMS_DECLARED
#endif

namespace DuiLib
{
class UILIB_API CDpiWin32 : public CDPI
{
public:
	CDpiWin32();

	virtual int GetMainMonitorDPI() override;

	//返回百分比缩放值（100/125/150）
	virtual UINT GetScale() const override;

	int GetDPIOfMonitor(HMONITOR hMonitor);

	PROCESS_DPI_AWARENESS GetDPIAwareness();
	uiBool SetDPIAwareness(PROCESS_DPI_AWARENESS Awareness);

	// 设置 DPI awareness context
	static uiBool SetDPIAwarenessContext(DPI_AWARENESS_CONTEXT context);
	static uiBool SetPerMonitorV2Awareness();
private:
	void UpdateSDAScale();

private:
	PROCESS_DPI_AWARENESS m_Awareness;
	int m_nScaleSDA;
};


} // namespace DuiLib
#endif //#ifdef DUILIB_WIN32
#endif //__DPI_Win32_H__
