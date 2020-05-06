// SplashDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "SplashDlg.h"


CSplashDlg* CSplashDlg::PSPLASH_DLG = NULL;

void CSplashDlg::START_SPLASH()
{
	PSPLASH_DLG = new CSplashDlg();
//	PSPLASH_DLG->SetParentHWND(hwnd);
	PSPLASH_DLG->Create(IDD_SPLASH_DLG, NULL);
	PSPLASH_DLG->ShowWindow(SW_SHOW);
}

void CSplashDlg::STOP_SPLASH()
{
	if(PSPLASH_DLG != NULL){
		PSPLASH_DLG->DestroyWindow();
		PSPLASH_DLG = NULL;
	}
}

// CSplashDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSplashDlg, CDialog)

CSplashDlg::CSplashDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSplashDlg::IDD, pParent)
{

}

CSplashDlg::~CSplashDlg()
{
	KillTimer(1);
}

void CSplashDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}



BEGIN_MESSAGE_MAP(CSplashDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CSplashDlg 메시지 처리기입니다.

BOOL CSplashDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	//m_bitmap.LoadBitmap(IDB_BITMAP_CNT);

	SplashDisplay();
	nStep_ = 1;
	SetTimer(1, 500, NULL);

	SetWindowPos(&wndTopMost, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

HBRUSH CSplashDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);


	// Dialog 배경 흰색으로
	if (nCtlColor == CTLCOLOR_DLG) {
		return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	}

	// Static Control 배경 흰색으로
// 	if(nCtlColor == CTLCOLOR_STATIC)
// 	{
// 		pDC->SetBkMode(TRANSPARENT);
// 		return (HBRUSH)GetStockObject(LTGRAY_BRUSH);
// 	}

	return hbr;
}

void CSplashDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	GetClientRect(&rect);
	::StretchBlt( dc, 0, 0, rect.Width(), rect.Height(), MemDC, 0, 0, bmpinfo.bmWidth, bmpinfo.bmHeight, SRCCOPY );
}

void CSplashDlg::OnTimer(UINT nIDEvent)
{
	if(nIDEvent == 1){
		KillTimer(1);

		doStart();

		if(nStep_ != 0){
			SetTimer(1, 500, NULL);
		}
	}

	CDialog::OnTimer(nIDEvent);
}

void CSplashDlg::OnDestroy()
{
	CDialog::OnDestroy();
	MemDC.SelectObject(pOldBmp);
	MemDC.DeleteDC();
	KillTimer(1);
}

void CSplashDlg::doStart()
{
	static int COUNT = 0;
	int& step = nStep_;
	CString errmsg;

	switch (step)
	{
	case 1:
		DisplayMessage(_T("Log Manager Loading..."));
		if(!CMotionThread::Instance()->initLogManager(errmsg)){
	
			DisplayMessage(errmsg);
		}
		step = 2;
		break;
	case 2:
		DisplayMessage(_T("SharedMemory Loading..."));
		if(!CMotionThread::Instance()->initSharedMem(errmsg)){
			
			DisplayMessage(errmsg);
		}
		step = 3;
		break;
	case 3:
		DisplayMessage(_T("Config Loading..."));
		if(!CMotionThread::Instance()->initConfig(errmsg)){

			DisplayMessage(errmsg);
		}
 		step = 4;
		
		break;
	case 4:
		DisplayMessage(_T("Recipe and Layout Loading..."));
		theApp.LastRcpLayNameLoad();
		step = 5;
//		step = 12;
		break;
	case 5:
		DisplayMessage(_T("Cassette Manager Loading..."));
		if(!CMotionThread::Instance()->initCasManager(errmsg)){

			
			DisplayMessage(errmsg);
			OutputDebugString(errmsg);
		}		

		if(CCasseteManager::Instance()->no_cassete >= 1)
		{
			if(CCasseteManager::Instance()->no_cassete == 1)
			{
				CCasseteManager::Instance()->DeleteCassete(0);
			}
			else
			{
				CCasseteManager::Instance()->DeleteCassete(0);
				CCasseteManager::Instance()->DeleteCassete(0);
			}
		}

		step = 6;
//		step = 12;
		break;

	case 6:
		DisplayMessage(_T("Motion Control Loading..."));
		//Sleep(3000);
		if(!CMotionThread::Instance()->initMotionCtrl(errmsg)){

			DisplayMessage(errmsg);
			
		}
		//bychoong
		step = 7;
		break;

#if S_TEST == 1
	case 7:
		DisplayMessage(_T("Skip Origin when TEST Mode..."));
		step = 11;
		break;
#else
	case 7:
		try {
		DisplayMessage(_T("Origin Check..."));
		if (CMotionThread::Instance()->checkORG(errmsg))
		{
			step = 11;
		}
		else
		{
			DisplayMessage(_T("Origin..."));
			step = 8;
		}
 		} 
		catch(...) {
			CMotionThread::Instance()->MotionCtrl->PRC->disconnect();
			CMotionThread::Instance()->MotionCtrl->InitializePRC(Config_path);
 		//step = 6;
 		}
#endif
		/*
		DisplayMessage(_T("Client Socket Loading..."));
		if(!CMotionThread::Instance()->initClientSock(errmsg)){

			DisplayMessage(errmsg);
		}
		*/
		//step = 6;		
		break;

	case 8:
		CMotionThread::Instance()->updateState();
		if(CMotionThread::Instance()->Motion_Done(Robot_ORG)&&CMotionThread::Instance()->Motion_Done())
		{
			step = 11;
		}
		/*
		DisplayMessage(_T("Server Thread Loading..."));
		if(!CMotionThread::Instance()->initServerThread(errmsg)){

			DisplayMessage(errmsg);
		}*/
		//step = 7;		
		break;
	//case 7:
		//if(!CMotionThread::Instance()->servoOn(errmsg)){

		//	DisplayMessage(errmsg);
		//}
		//step = 8;
		//break;
	//case 8:
		//CMotionThread::Instance()->updateState();
		//if (CMotionThread::Instance()->Motion_Done())
		//{
		//	DisplayMessage(_T("Servo On !!"));
			//step = 9;
		//}
		//break;

	case 11:
		CMotionThread::Instance()->Start();
		step = 12;
		break;
	case 12:
		::PostMessage(AfxGetMainWnd()->GetSafeHwnd(), WM_SPLASH, NULL, NULL); 
		ShowWindow(SW_HIDE);
		step = 0;
		break;
	}
}

void CSplashDlg::DisplayMessage(CString str)
{
	SetDlgItemText(IDC_STATIC_STATE, str);
}

void CSplashDlg::SplashDisplay()
{
	HANDLE bmp;

	if(theApp.LanguageSelect == CHN){
		bmp =(HBITMAP)::SHLoadDIBitmap(BMP_PATH_MAIN_CHN);
	}
	else if(theApp.LanguageSelect == ENG)
	{
		bmp =(HBITMAP)::SHLoadDIBitmap(BMP_PATH_MAIN);
	}

	//bmp = (HBITMAP)SHLoadDIBitmap( (CString)SPLASH_PATH );	

	dc = ::GetDC( GetSafeHwnd() );
	hDC.Attach(dc);

	GetClientRect(&rect);	

	MemDC.Attach( ::CreateCompatibleDC(dc) );
	m_bitmap.Attach( bmp );
	m_bitmap.GetBitmap(&bmpinfo);
	pOldBmp = MemDC.SelectObject(&m_bitmap);

	Invalidate( FALSE );

	m_bitmap.DeleteObject();

	HDC hdc = hDC.Detach();
	::ReleaseDC(GetSafeHwnd(), hdc);

// 	dc = ::GetDC( GetSafeHwnd() );
// 	hDC.Attach(dc);
// 
// 	GetClientRect(&rect);	
// 
// 	MemDC.Attach( ::CreateCompatibleDC(dc) );
// 	m_bitmap.GetBitmap(&bmpinfo);
// 	pOldBmp = MemDC.SelectObject(&m_bitmap);
// 
// 	Invalidate( FALSE );
// 
// 	m_bitmap.DeleteObject();
// 
// 	HDC hdc = hDC.Detach();
// 	::ReleaseDC(GetSafeHwnd(), hdc);
}