// stdafx.h : 자주 사용하지만 자주 변경되지는 않는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이
// 들어 있는 포함 파일입니다.
//

#pragma once

#pragma comment(linker, "/nodefaultlib:libc.lib")
#pragma comment(linker, "/nodefaultlib:libcd.lib")

// 참고 - 이 값은 대상 Windows CE OS 버전과 깊은 관련이 없습니다.
#define WINVER _WIN32_WCE

#include <ceconfig.h>
#if defined(WIN32_PLATFORM_PSPC) || defined(WIN32_PLATFORM_WFSP)
#define SHELL_AYGSHELL
#endif

#ifdef _CE_DCOM
#define _ATL_APARTMENT_THREADED
#endif

#include <windows.h>
#include <commctrl.h>

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS	// 일부 CString 생성자는 명시적으로 선언됩니다.

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN		// ATLMFC 헤더에서 거의 사용되지 않는 항목을 제외합니다.
#endif


#include <afx.h>
#include <afxwin.h>         // MFC 핵심 및 표준 구성 요소입니다.



#if defined(WIN32_PLATFORM_PSPC) || defined(WIN32_PLATFORM_WFSP)
#ifndef _DEVICE_RESOLUTION_AWARE
#define _DEVICE_RESOLUTION_AWARE
#endif
#endif

#ifdef _DEVICE_RESOLUTION_AWARE
#include "DeviceResolutionAware.h"
#endif

#if _WIN32_WCE < 0x500 && ( defined(WIN32_PLATFORM_PSPC) || defined(WIN32_PLATFORM_WFSP) )
	#pragma comment(lib, "ccrtrtti.lib")
	#ifdef _X86_	
		#if defined(_DEBUG)
			#pragma comment(lib, "libcmtx86d.lib")
		#else
			#pragma comment(lib, "libcmtx86.lib")
		#endif
	#endif
#endif

#include <altcecrt.h>

// TODO: 프로그램에 필요한 추가 헤더는 여기에서 참조합니다.
#ifdef _WIN32
#include "C:/Program Files (x86)/Windows CE Tools/SDKs/IEC1000/Include/Armv4i/winsock2.h"
#endif
#ifdef _WIN64
#include "C:/Program Files (x86)/Windows CE Tools/SDKs/IEC1000/Include/Armv4i/winsock2.h"
#endif
#ifdef _WIN32
#pragma comment(lib, "C:/Program Files (x86)/Windows CE Tools/SDKs/IEC1000/Lib/Armv4i/ws2.lib")
#endif
#ifdef _WIN64
#pragma comment(lib, "C:/Program Files (x86)/Windows CE Tools/SDKs/IEC1000/Lib/Armv4i/ws2.lib")
#endif
#pragma comment(lib, "C:/staticSQLite_D.lib")

#define Pos_1st_X 0
#define Pos_1st_Y 3
#define Pos_2nd_X 0
#define Pos_2nd_Y 2
#define End_1st_X 5
#define End_1st_Y 2
#define End_2nd_X 5
#define End_2nd_Y 3

#define WaitDipping 5