// stdafx.h : 자주 사용하지만 자주 변경되지는 않는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이
// 들어 있는 포함 파일입니다.

#pragma once

#pragma comment(linker, "/nodefaultlib:libc.lib")
#pragma comment(linker, "/nodefaultlib:libcd.lib")

// 참고 - 이 값은 대상 Windows CE OS 버전과 밀접한 관련은 없습니다.
#define WINVER _WIN32_WCE

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN		// 거의 사용되지 않는 내용은 Windows 헤더에서 제외합니다.
#endif

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS	// 일부 CString 생성자는 명시적으로 선언됩니다.
#ifdef _CE_DCOM
#define _ATL_APARTMENT_THREADED
#endif

// MFC의 공통 부분과 무시 가능한 경고 메시지에 대한 숨기기를 해제합니다.
#define _AFX_ALL_WARNINGS

#include <ceconfig.h>
#if defined(WIN32_PLATFORM_PSPC) || defined(WIN32_PLATFORM_WFSP)
#define SHELL_AYGSHELL
#endif

#include <afxwin.h>         // MFC 핵심 및 표준 구성 요소입니다.
#include <afxext.h>         // MFC 확장입니다.

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>		// Internet Explorer 4 공용 컨트롤에 대한 MFC 지원입니다.
#endif



#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// Windows 공용 컨트롤에 대한 MFC 지원입니다.
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxsock.h>        // MFC 소켓 확장입니다.

#if defined(WIN32_PLATFORM_PSPC) || defined(WIN32_PLATFORM_WFSP)
#ifndef _DEVICE_RESOLUTION_AWARE
#define _DEVICE_RESOLUTION_AWARE
#endif
#endif

#ifdef _DEVICE_RESOLUTION_AWARE
#include "DeviceResolutionAware.h"
#endif


#if (_WIN32_WCE < 0x500) && ( defined(WIN32_PLATFORM_PSPC) || defined(WIN32_PLATFORM_WFSP) )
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

/*********
*********/

#include "../SmartUiLib/SmartUiLibHeader.h"
#ifdef _WIN32
#include <C:/Program Files (x86)/Windows CE Tools/SDKs/IEC1000/Include/Armv4i/math.h>
#endif
#ifdef _WIN64
#include <C:/Program Files (x86)/Windows CE Tools/SDKs/IEC1000/Include/Armv4i/math.h>
#endif
#pragma comment (lib, "SmartUiLib.lib")

#include "../DyeMtLib/Motion_Ctrl.h"
#include "../DyeMtLib/Layout.h"
#include "../DyeMtLib/LayoutMgr.h"
#include "../DyeMtLib/Receipe.h"
#include "../DyeMtLib/ReceipeMgr.h"
#include "../DyeMtLib/MotionThread.h"
#include "../DyeMtLib/SharedMem.h"
#include "../DyeMtLib/CasseteManager.h"
#pragma comment (lib, "DyeMtLib.lib")
#pragma comment (lib, "mmtimer.lib")

#define WM_OPER (WM_USER+10+10)
#define WM_EXIT (WM_USER+20+10)
#define WM_SETUP (WM_USER+30+10)
#define WM_OBACK (WM_USER+40+10)
#define WM_SBACK (WM_USER+50+10)
#define WM_TEACH (WM_USER+60+10)
#define WM_IO (WM_USER+70+10)
#define WM_SW (WM_USER+80+10)
#define WM_RECIPE (WM_USER+90+10)
#define WM_NUMPAD (WM_USER+100+10)
#define WM_PADCANCEL (WM_USER+110+10)
#define WM_SETJOG (WM_USER+120+10)
#define WM_LAYOUT (WM_USER+130+10)
#define WM_RNUMPAD (WM_USER+140+10)
#define WM_RPADCANCEL (WM_USER+150+10)
#define WM_RCPLOAD (WM_USER+160+10)
#define WM_LAYOUTNAME (WM_USER+170+10)
#define WM_MANUAL (WM_USER+180+10)
#define WM_MBACK (WM_USER+190+10)
#define WM_RCPUPDATE (WM_USER+200+10)
#define WM_SPLASH (WM_USER+210+10)
#define WM_PAINTMSG (WM_USER+220+10)
#define WM_SETUPPW (WM_USER+230+10)
#define WM_MANUALPW (WM_USER+240+10)
#define WM_LAYLOAD (WM_USER+250+10)
#define WM_POS (WM_USER+260+10)
#define WM_PWNUMPAD (WM_USER+270+10)
#define WM_MOUSELEAVE (WM_USER+400+10)
#define WM_MOUSEHOVER (WM_USER+410+10)
#define WM_INPUTNAME (WM_USER+420+10)

#define WM_STARTBTN (WM_USER+START)
#define WM_STOPBTN (WM_USER+STOP)
#define WM_RESETBTN (WM_USER+RESET)
#define WM_PAUSEBTN (WM_USER+PAUSE)
#define WM_OBACKBTN (WM_USER+OBACK)

#define WM_BTN_INIT (WM_USER+INITBTN)
#define WM_BTN_RESET (WM_USER+RESETBTN)
#define WM_BTN_OPER (WM_USER+OPERBTN)
#define WM_BTN_MANUAL (WM_USER+MANUALBTN)
#define WM_BTN_SETUP (WM_USER+SETUPBTN)



#define WM_SETTINGSBTN (WM_USER+SETTINGSBTN)

#define WM_WATERSUPPLYBTN (WM_USER+WATERSUPPLYBTN)
#define WM_WATERCLOSEBTN (WM_USER+WATERCLOSEBTN)

#define WM_RECIPELAYOUTCHANGEBTN (WM_USER+RECIPELAYOUTCHANGEBTN)

#define WM_STOPBLINKBTN (WM_USER+STOPBLINK)

////////////////////////////////////////////////
#define CTLCOLOR_MSGBOX         0
#define CTLCOLOR_EDIT           1
#define CTLCOLOR_LISTBOX        2
#define CTLCOLOR_BTN            3
#define CTLCOLOR_DLG            4
// #define CTLCOLOR_SCROLLBAR      5
#define CTLCOLOR_STATIC         6
#define CTLCOLOR_MAX            7

#define WHITE_BRUSH         0
#define LTGRAY_BRUSH        1
#define GRAY_BRUSH          2
#define DKGRAY_BRUSH        3
#define BLACK_BRUSH         4
#define NULL_BRUSH          5
#define HOLLOW_BRUSH        NULL_BRUSH
#define WHITE_PEN           6
#define BLACK_PEN           7
#define NULL_PEN            8
#define OEM_FIXED_FONT      10
#define ANSI_FIXED_FONT     11
#define ANSI_VAR_FONT       12
#define SYSTEM_FONT         13
#define DEVICE_DEFAULT_FONT 14
#define DEFAULT_PALETTE     15
#define SYSTEM_FIXED_FONT   16



#include "BitmapWnd.h"


#define LBTN_UP TRUE
#define LBTN_DOWN FALSE

//mode 부분 중국어 텍스트 파일 경로 

enum langSelect
{
	ENG = 0, CHN
};

#define INI_CHINESE_PATH _T("\\SD Card\\Program Files\\CTA200S_CHN.ini")
#define INI_ENGLISH_PATH _T("\\SD Card\\Program Files\\CTA200S_ENG.ini")

enum STATICBTN
{ 
	BTN_FIRST = 0, BTN_SECOND, BTN_THIRD, 
	BTN_INIT, BTN_RESET, BTN_OPER, BTN_MANUAL, BTN_SETUP, BTN_SETTINGS, BTN_WATERSUPPLY, BTN_WATERCLOSE, BTN_RECIPELAYOUTCHANGE
};

enum BTNSELECTED
{
	START = 0, STOP, RESET,
	PAUSE, OBACK,


	INITBTN, RESETBTN, OPERBTN, MANUALBTN, SETUPBTN, SETTINGSBTN, WATERSUPPLYBTN, WATERCLOSEBTN, RECIPELAYOUTCHANGEBTN, STOPBLINK
};
// enum{ PAUSE = 0};
// enum{ OBACK = 0};
// enum{ BTNINIT = 0, BTNRESET, BTNOPER, BTNMANUAL, BTNSETUP };

#define BMP_PATH_BackButton _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\BackButton.bmp")
#define BMP_PATH_BackButtonD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\BackButtonD.bmp")

#define BMP_PATH_LEDGRAY _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\bitmap_LedGray.bmp")
#define BMP_PATH_LEDGREEN _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\bitmap_LedGreen.bmp")
#define BMP_PATH_LEDRED _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\bitmap_LedRed.bmp")

#define BMP_PATH_EMG _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\ButtonEmg.bmp")
#define BMP_PATH_EMGD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\ButtonEmgD.bmp")

#define BMP_PATH_CSTMGR _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\CSTMGRButton.bmp")
#define BMP_PATH_CSTMGRD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\CSTMGRButtonD.bmp")
#define BMP_PATH_CSTMGRDD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\CSTMGRButtonDD.bmp")

#define BMP_PATH_ERRORMODE _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\ErrorMode.bmp")
#define BMP_PATH_INITMODE _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\InitMode.bmp")
#define BMP_PATH_PAUSEMODE _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\PauseMode.bmp")
#define BMP_PATH_RUNMODE _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\RunMode.bmp")
#define BMP_PATH_STOPMODE _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\StopMode.bmp")
#define BMP_PATH_TORUNMODE _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\ToRunMode.bmp")
#define BMP_PATH_TOSTOPMODE _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\ToStopMode.bmp")

#define BMP_PATH_IOButton _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\IOButton.bmp")
#define BMP_PATH_IOButtonD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\IOButtonD.bmp")

#define BMP_PATH_LayoutButton _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\LayoutButton.bmp")
#define BMP_PATH_LayoutButtonD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\LayoutButtonD.bmp")

#define BMP_PATH_LOAD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\LoadButton.bmp")
#define BMP_PATH_LOADD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\LoadButtonD.bmp")
#define BMP_PATH_LOADDD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\LoadButtonDD.bmp")

#define BMP_PATH_OBackButton _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\OBackButton.bmp")
#define BMP_PATH_OBackButtonD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\OBackButtonD.bmp")
#define BMP_PATH_OBackButtonDD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\OBackButtonD.bmp")

#define BMP_PATH_PauseButton _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\PauseButton.bmp")
#define BMP_PATH_PauseButtonD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\PauseButtonD.bmp")
#define BMP_PATH_PauseButtonDD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\PauseButtonDD.bmp")


#define BMP_PATH_RecipeButton _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\RecipeButton.bmp")
#define BMP_PATH_RecipeButtonD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\RecipeButtonD.bmp") 

#define BMP_PATH_RESET _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\ResetButton.bmp")
#define BMP_PATH_RESETD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\ResetButtonD.bmp")

#define BMP_PATH_RUN _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\RunButton.bmp")
#define BMP_PATH_RUND _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\RunButtonD.bmp")
#define BMP_PATH_RUNDD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\RunButtonDD.bmp")

#define BMP_PATH_START _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\btn_start.bmp")
#define BMP_PATH_STARTD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\btn_start_p.bmp")

#define BMP_PATH_STOP _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\btn_stop.bmp")
#define BMP_PATH_STOPBLINK _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\btn_stop_blink.bmp")
#define BMP_PATH_STOPD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\btn_stopD.bmp")
#define BMP_PATH_STOPDD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\StopButtonDD.bmp")

#define BMP_PATH_SW _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\SWButton.bmp")
#define BMP_PATH_SWD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\SWButtonD.bmp")

#define BMP_PATH_TeachButton _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\TeachButton.bmp")
#define BMP_PATH_TeachButtonD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBmp\\TeachButtonD.bmp") 



#define BMP_PATH_BTNINIT _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\ButtonInit.bmp")
#define BMP_PATH_BTNINITD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\ButtonInitD.bmp")
#define BMP_PATH_BTNMANUAL _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\ButtonManual.bmp")
#define BMP_PATH_BTNMANUALD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\ButtonManualD.bmp")
#define BMP_PATH_BTNOPER _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\ButtonOper.bmp")
#define BMP_PATH_BTNOPERD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\ButtonOperD.bmp")
#define BMP_PATH_BTNRESET _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\ButtonReset.bmp")
#define BMP_PATH_BTNRESETD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\ButtonResetD.bmp")
#define BMP_PATH_BTNSETUP _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\ButtonSetup.bmp")
#define BMP_PATH_BTNSETUPD _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\ButtonSetupD.bmp")


#define BMP_PATH_BTNWATERSUPPLY _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\btn_water_supply_open.bmp")
#define BMP_PATH_BTNWATERCLOSE _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\btn_water_supply_close.bmp")

#define BMP_PATH_BTNRECIPELAYOUTCHANGE _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\btn_recipe_layout_change.bmp")


#define BMP_PATH_BTNSETTINGS _T("\\SD Card\\Program Files\\CTDyeBMP\\ButtonBMP\\btn_settings.bmp")


#define BMP_PATH_LOGO _T("\\SD Card\\Program Files\\CTDyeBMP\\INCELLLOGO2.bmp")
#define BMP_PATH_MAIN _T("\\SD Card\\Program Files\\CTDyeBMP\\INCELLLOGO3.bmp")


#define BMP_PATH_LOGO_CHN _T("\\SD Card\\Program Files\\CTDyeBMP\\WEGOLOGO.bmp")
#define BMP_PATH_MAIN_CHN _T("\\SD Card\\Program Files\\CTDyeBMP\\WEGOMAIN.bmp")
