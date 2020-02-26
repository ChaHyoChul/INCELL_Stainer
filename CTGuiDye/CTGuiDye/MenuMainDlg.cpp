// MenuMainDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "MenuMainDlg.h"
#include "PasswordDlg.h"
#include "MessageDlg.h"


// CMenuMainDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CMenuMainDlg, CDialogListPage)

CMenuMainDlg::CMenuMainDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CMenuMainDlg::IDD, pParent)
{
}

CMenuMainDlg::~CMenuMainDlg()
{
}

void CMenuMainDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	
}

void CMenuMainDlg::StartPageWork()
{

}

void CMenuMainDlg::StopPageWork()
{

}

BEGIN_MESSAGE_MAP(CMenuMainDlg, CDialogListPage)
	
	ON_WM_CTLCOLOR()
	ON_MESSAGE(WM_BTN_INIT,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CMenuMainDlg::btnInit)
	ON_MESSAGE(WM_BTN_RESET,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CMenuMainDlg::btnReset)
	ON_MESSAGE(WM_BTN_OPER,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CMenuMainDlg::btnOper)
	ON_MESSAGE(WM_BTN_MANUAL,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CMenuMainDlg::btnManual)
	ON_MESSAGE(WM_BTN_SETUP,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CMenuMainDlg::btnSetup)
	ON_WM_DESTROY()	

	
END_MESSAGE_MAP()


// CMenuMainDlg 메시지 처리기입니다.

BOOL CMenuMainDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();
	//InitFont();
	BtnShapeInit();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


HBRUSH CMenuMainDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	// Dialog 배경 흰색으로
	if (nCtlColor == CTLCOLOR_DLG) {
		return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	}

	// Static Control 배경 흰색으로
	if(nCtlColor == CTLCOLOR_STATIC)
	{
		pDC->SetBkMode(TRANSPARENT);
		hbr = (HBRUSH)::GetStockObject(WHITE_BRUSH);
	}

	return hbr;
}

void CMenuMainDlg::BtnShapeInit()
{
	theApp.btnRT[5] = CMfcHelper::GetControlRect(this, IDC_STATIC_BTNINIT, TRUE);
	theApp.btnRT[6] = CMfcHelper::GetControlRect(this, IDC_STATIC_BTNRESET, TRUE);
	theApp.btnRT[7] = CMfcHelper::GetControlRect(this, IDC_STATIC_BTNOPER, TRUE);
	theApp.btnRT[8] = CMfcHelper::GetControlRect(this, IDC_STATIC_BTNMANUAL, TRUE);
	theApp.btnRT[9] = CMfcHelper::GetControlRect(this, IDC_STATIC_BTNSETUP, TRUE);	

	CreateBmpWnd(5, BTN_INIT, INITBTN, 5);
	CreateBmpWnd(6, BTN_RESET, RESETBTN, 6);
	CreateBmpWnd(7, BTN_OPER, OPERBTN, 7);
	CreateBmpWnd(8, BTN_MANUAL, MANUALBTN, 8);
	CreateBmpWnd(9, BTN_SETUP, SETUPBTN, 9);
}
void CMenuMainDlg::InitFont()
{
	static CFont     font;
	LOGFONT          LogFont;

	

	LogFont.lfWeight = 700;
	LogFont.lfHeight = 15;

	font.CreateFontIndirect(&LogFont);


}

void CMenuMainDlg::CreateBmpWnd(int num, int staticBtn, int btnSelected, int rectnum)
{
	theApp.pBitmapWnd[num] = new CBitmapWnd();
	theApp.pBitmapWnd[num]->staticBtn_ = staticBtn;
	theApp.pBitmapWnd[num]->btnSelected_ = btnSelected;
	theApp.pBitmapWnd[num]->Create(this,  theApp.btnRT[rectnum]);

}

void CMenuMainDlg::DestroyBmpWnd(int num)
{
	if(theApp.pBitmapWnd[num]){
		theApp.pBitmapWnd[num]->DestroyWindow();
		delete theApp.pBitmapWnd[num];
		theApp.pBitmapWnd[num]= NULL;
	}
}

LRESULT CMenuMainDlg::btnInit(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Init Button Click"));
	CString initStr;
	CMessageDlg dlg;

	if(!CMotionThread::Instance()->doInit(initStr))
	{
		theApp.Message = initStr;
		dlg.DoModal();
	}
	return 0;

}

LRESULT CMenuMainDlg::btnReset(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Reset Button Click"));
	CString errReset;
	CMessageDlg dlg;

	if(!CMotionThread::Instance()->doErrorReset(errReset))
	{
		theApp.Message = errReset;
		dlg.DoModal();
	}
	return 0;

}

LRESULT CMenuMainDlg::btnOper(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Operation Button Click"));
	::SendMessage(GetParent()->GetSafeHwnd(), WM_OPER, 0, 0);
	return 0;

}

LRESULT CMenuMainDlg::btnManual(WPARAM wparam, LPARAM lparam) 
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Manual Button Click"));
	CPasswordDlg dlg;
	CMessageDlg M_dlg;

	if(theApp.isPassword_ == false){
		int ret = dlg.DoModal();
		if(ret == IDCANCEL){
			return 0;
		}

		if( dlg.PWstr == _T("2684") ){
//			theApp.isPassword_ = true;
			//CCTGuiDyeDlg dlg;

			::SendMessage(GetParent()->GetSafeHwnd(), WM_MANUAL, 0, 0);
		}
		else{
			theApp.Message = _T("Passwords do not match.");
			M_dlg.DoModal();
		}
	}
	else if(theApp.isPassword_ == true){
		::SendMessage(GetParent()->GetSafeHwnd(), WM_MANUAL, 0, 0);
	}
	return 0;

}

LRESULT CMenuMainDlg::btnSetup(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Setup Button Click"));
	CPasswordDlg dlg;
	CMessageDlg M_dlg;

	//if(theApp.isPassword_ == false){
	//	int ret = dlg.DoModal();
	//	if(ret == IDCANCEL){
	//		return 0;
	//	}
	//	if( dlg.PWstr == _T("2684") ){
	//		theApp.isPassword_ = true;
	//		::SendMessage( GetParent()->GetSafeHwnd(), WM_SETUP, 0, 0 );
	//	}
	//	else{
	//		theApp.Message = _T("Passwords do not match.");
	//		M_dlg.DoModal();
	//	}
	//}
	//else if(theApp.isPassword_ == true){
	//	::SendMessage( GetParent()->GetSafeHwnd(), WM_SETUP, 0, 0 );
	//}
	::SendMessage( GetParent()->GetSafeHwnd(), WM_SETUP, 0, 0 );

	return 0;

}

void CMenuMainDlg::OnDestroy()
{
	CDialogListPage::OnDestroy();

	CDialogListPage::OnDestroy();

	for(int i =5; i<10; i++)
	{
		DestroyBmpWnd(i);
	}
}
