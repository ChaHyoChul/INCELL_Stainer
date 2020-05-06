// CTGuiDye.h : PROJECT_NAME 응용 프로그램에 대한 주 헤더 파일입니다.
//

#pragma once

#ifndef __AFXWIN_H__
	#error "PCH에 대해 이 파일을 포함하기 전에 'stdafx.h'를 포함합니다."
#endif

#ifdef STANDARDSHELL_UI_MODEL
#include "resource.h"
// #include "LayoutMgr.h"
// #include "Layout.h"
#endif

// CCTGuiDyeApp:
// 이 클래스의 구현에 대해서는 CTGuiDye.cpp을 참조하십시오.
//

#include "XIni.h"

class CCTGuiDyeApp : public CWinApp
{
public:
	CCTGuiDyeApp();
	~CCTGuiDyeApp();
	
// 재정의입니다.
public:
	virtual BOOL InitInstance();

	//operating time variable
	unsigned int					hCount;
	unsigned int					mCount;
	unsigned int					sCount;
	unsigned int					dCount;

	CString strVersion;

	CString strRcp;
	//CString RecipeName;
	CString strLay;
	CString LayoutSol[24];
	CString LastRcp, LastLay;
	CString Pos1, Pos2;
	CLayoutMgr* m_pLayoutMgr;
	CLayout* m_pLayout;
	CReceipeMgr* m_pRecipeMgr;
	CString Message;
	CString Errmsg;
	int ClickPosition[2];
	CString inputLay, inputRcp, inputLayName;
	int KeyboardIndex_;
	int RcpNameIndex_;
	int LayNameIndex_;
	CString TeachValue_;
	CString SaveLayName_;
	bool isPassword_;
	bool isLimit_;

	// 비트맵 외부 경로 관련 선언 
	CBitmapWnd *pBitmapWnd[20];//Bitmap Window 객체
	CRect btnWndRT[20];// GUI에서 비트맵 객체의 위치를 받기 위한 Rect   
	CRect btnRT[20];// 윈도우 클래스 내에세 위치를 받기 위한 Rect 


	XIni* m_ini;
	int LanguageSelect;

	void LastRcpLayNameSave();
	void LastRcpLayNameLoad();
	
	void ConvertLayout();

// 구현입니다.

	DECLARE_MESSAGE_MAP()
};

extern CCTGuiDyeApp theApp;
