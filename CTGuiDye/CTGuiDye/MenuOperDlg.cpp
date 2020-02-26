// MenuOperDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "MenuOperDlg.h"
#include "MessageDlg.h"


// CMenuOperDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CMenuOperDlg, CDialogListPage)

CMenuOperDlg::CMenuOperDlg(CWnd* pParent /*=NULL*/)
: CDialogListPage(CMenuOperDlg::IDD, pParent)
{

}

CMenuOperDlg::~CMenuOperDlg()
{
}

void CMenuOperDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_OBACK, m_btn_oback);
	DDX_Control(pDX, IDC_BTN_RUN, m_btn_run);
	DDX_Control(pDX, IDC_BTN_STOP, m_btn_stop);
	DDX_Control(pDX, IDC_BTN_PAUSE, m_btn_pause);
	DDX_Control(pDX, IDC_BTN_LOAD, m_btn_load);
	DDX_Control(pDX, IDC_BTN_CSTMGR, m_btn_cstmgr);
}

void CMenuOperDlg::StartPageWork()
{
	SetTimer(1, 250, NULL);
}

void CMenuOperDlg::StopPageWork()
{
	KillTimer(1);
}

BEGIN_MESSAGE_MAP(CMenuOperDlg, CDialogListPage)
	ON_BN_CLICKED(IDC_BTN_OBACK, &CMenuOperDlg::OnBnClickedBtnOback)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_RUN, &CMenuOperDlg::OnBnClickedBtnRun)
	ON_BN_CLICKED(IDC_BTN_STOP, &CMenuOperDlg::OnBnClickedBtnStop)
	ON_BN_CLICKED(IDC_BTN_PAUSE, &CMenuOperDlg::OnBnClickedBtnPause)
	ON_BN_CLICKED(IDC_BTN_LOAD, &CMenuOperDlg::OnBnClickedBtnLoad)
	ON_BN_CLICKED(IDC_BTN_CSTMGR, &CMenuOperDlg::OnBnClickedBtnCstmgr)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CMenuOperDlg 메시지 처리기입니다.
BOOL CMenuOperDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();
	

	//BtnShapeInit();
	InitFont();
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


HBRUSH CMenuOperDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

void CMenuOperDlg::BtnShapeInit()
{
	 	m_btn_oback.LoadBitmaps(IDB_BITMAP_BACK, IDB_BITMAP_BACKD, NULL, NULL);
	 	m_btn_oback.SizeToContent();
	 
	 	m_btn_run.LoadBitmaps(IDB_BITMAP_RUN, IDB_BITMAP_RUND, NULL, IDB_BITMAP_RUNDD);
	 	m_btn_run.SizeToContent();
	 
	 	m_btn_pause.LoadBitmaps(IDB_BITMAP_PAUSE, IDB_BITMAP_PAUSED, NULL, IDB_BITMAP_PAUSEDD);
	 	m_btn_pause.SizeToContent();
	 
	 	m_btn_stop.LoadBitmaps(IDB_BITMAP_STOP, IDB_BITMAP_STOPD, NULL, IDB_BITMAP_STOPDD);
	 	m_btn_stop.SizeToContent();
	 
	 	m_btn_load.LoadBitmaps(IDB_BITMAP_LOAD,IDB_BITMAP_LOADD, NULL, IDB_BITMAP_LOADDD);
	 	m_btn_load.SizeToContent();

		m_btn_cstmgr.LoadBitmaps(IDB_BITMAP_CST,IDB_BITMAP_CSTD, NULL, IDB_BITMAP_CSTDD);
		m_btn_cstmgr.SizeToContent();
}
void CMenuOperDlg::InitFont()
{
	static CFont     font;
	LOGFONT          LogFont;

	GetDlgItem(IDC_BTN_RUN)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_STOP)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_PAUSE)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_LOAD)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_CSTMGR)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_OBACK)->GetFont()->GetLogFont(&LogFont);

	LogFont.lfWeight = 700;
	LogFont.lfHeight = 15;

	font.CreateFontIndirect(&LogFont);

	GetDlgItem(IDC_BTN_RUN)->SetFont(&font);
	GetDlgItem(IDC_BTN_STOP)->SetFont(&font);
	GetDlgItem(IDC_BTN_PAUSE)->SetFont(&font);
	GetDlgItem(IDC_BTN_LOAD)->SetFont(&font);
	GetDlgItem(IDC_BTN_CSTMGR)->SetFont(&font);
	GetDlgItem(IDC_BTN_OBACK)->SetFont(&font);

}
void CMenuOperDlg::OnBnClickedBtnOback()
{
	::SendMessage(GetParent()->GetSafeHwnd(), WM_OBACK, 0, 0);
}

void CMenuOperDlg::OnBnClickedBtnRun()
{
	CString strrun;
	int Message;
	CNumCstDlg dlg;
	CMessageDlg M_dlg;
	CString debug;

// 	CMotionThread* test;
// 	test = CMotionThread::Instance();
	CMotionThread::Instance()->DemoMode = false;
	/*test->DemoMode = 1;*/
// 	debug.Format(_T("%d"),(CMotionThread::Instance()->DemoMode)? 1:0 );
// 	TRACE(debug);
	if(CCasseteManager::Instance()->no_cassete != 0){
		Message = AfxMessageBox(_T("Are you running to keep going? "), MB_YESNO | MB_ICONINFORMATION);

		if( Message == IDYES ){
			CMotionThread::Instance()->selectContinue(true);
			if(!CMotionThread::Instance()->doRun(strrun)){
				theApp.Message = strrun;
				M_dlg.DoModal();
			}
		}
		else if( Message == IDNO ){

			CMotionThread::Instance()->selectContinue(false);

			int ret = dlg.DoModal();

			if(ret == IDOK){
				int numCst = dlg.m_Radio+1;
				CMotionThread::Instance()->loadCassete(numCst);
				
				if(!CMotionThread::Instance()->doRun(strrun)){
					theApp.Message = strrun;
					M_dlg.DoModal();
				}
			}						
		}
	}
	else{
		int ret = dlg.DoModal();
		if(ret == IDOK){
			int numCst = dlg.m_Radio+1;
			CMotionThread::Instance()->loadCassete(numCst);
			if(!CMotionThread::Instance()->doRun(strrun)){
				theApp.Message = strrun;
				M_dlg.DoModal();
			}
		}		
	}
}

void CMenuOperDlg::OnBnClickedBtnStop()
{
	CString strstop;
	CMessageDlg dlg;

	if(!CMotionThread::Instance()->doStop(strstop)){
		theApp.Message = strstop;
		dlg.DoModal();
	}

}

void CMenuOperDlg::OnBnClickedBtnPause()
{
	CString strpause;
	CMessageDlg dlg;

	if(!CMotionThread::Instance()->doPause(strpause)){
		theApp.Message = strpause;
		dlg.DoModal();
	}
}


void CMenuOperDlg::OnBnClickedBtnLoad()
{
	CNumCstDlg dlg;
	CMessageDlg M_dlg;

	if(SharedMem::Instance()->GetRunningInfo()->rthread_State == SharedMem::TRun){
		int ret = dlg.DoModal();
		if(ret == IDOK){
			int numCst = dlg.m_Radio+1;
			CMotionThread::Instance()->loadCassete(numCst);
		}	
	}
	else{
		theApp.Message = _T("Only Running Mode");
		M_dlg.DoModal();
	}
	//	AfxMessageBox(_T("Only Running Mode"), MB_OK | MB_ICONINFORMATION );


	//	CMotionThread::Instance()->deleteCassette(1);
	//	CMotionThread::Instance()->loadCassete();
}

void CMenuOperDlg::OnBnClickedBtnCstmgr()
{
	CCassetteMgrDlg dlg;
	CMessageDlg M_dlg;

	if(SharedMem::Instance()->GetRunningInfo()->rthread_State == SharedMem::TStop || SharedMem::Instance()->GetRunningInfo()->rthread_State == SharedMem::TPause){
		int ret = dlg.DoModal();
		CString str;
		str.Format(_T("CCassetteMgrDlg %d\n"), ret );
		TRACE( str );
	}
	else{
		theApp.Message = _T("Only Stop Mode");
		M_dlg.DoModal();
	}
	//	AfxMessageBox(_T("Only Stop Mode"), MB_OK | MB_ICONINFORMATION );

}



void CMenuOperDlg::OnTimer(UINT_PTR nIDEvent)
{
	static int BtnState = -1;
	int state = (int)(SharedMem::Instance()->GetRunningInfo()->nctrl_State);
	if( nIDEvent == 1){
		KillTimer(1);

		if(SharedMem::Instance()->GetRunningInfo()->nctrl_State != SharedMem::CNot_Ready ){

			if( BtnState != (int)( SharedMem::Instance()->GetRunningInfo()->rthread_State ) ){
				if(SharedMem::Instance()->GetRunningInfo()->rthread_State == SharedMem::TStop){
					GetDlgItem( IDC_BTN_RUN )->EnableWindow( TRUE );
					GetDlgItem( IDC_BTN_STOP )->EnableWindow( FALSE );
					GetDlgItem( IDC_BTN_PAUSE )->EnableWindow( FALSE );
					GetDlgItem( IDC_BTN_LOAD )->EnableWindow( FALSE );
					GetDlgItem( IDC_BTN_CSTMGR )->EnableWindow( TRUE );
				}
				else if(SharedMem::Instance()->GetRunningInfo()->rthread_State == SharedMem::TPause){
					GetDlgItem( IDC_BTN_RUN )->EnableWindow( TRUE );
					GetDlgItem( IDC_BTN_STOP )->EnableWindow( FALSE );
					GetDlgItem( IDC_BTN_PAUSE )->EnableWindow( FALSE );
					GetDlgItem( IDC_BTN_LOAD )->EnableWindow( FALSE );
					GetDlgItem( IDC_BTN_CSTMGR )->EnableWindow( TRUE );
				}
				else if(SharedMem::Instance()->GetRunningInfo()->rthread_State == SharedMem::TRun){
					GetDlgItem( IDC_BTN_RUN )->EnableWindow( FALSE );
					GetDlgItem( IDC_BTN_STOP )->EnableWindow( TRUE );
					GetDlgItem( IDC_BTN_PAUSE )->EnableWindow( TRUE );
					GetDlgItem( IDC_BTN_LOAD )->EnableWindow( TRUE );
					GetDlgItem( IDC_BTN_CSTMGR )->EnableWindow( FALSE );	
				}
				else if(SharedMem::Instance()->GetRunningInfo()->nctrl_State == SharedMem::TError){
					GetDlgItem( IDC_BTN_RUN )->EnableWindow( FALSE );
					GetDlgItem( IDC_BTN_STOP )->EnableWindow( FALSE );
					GetDlgItem( IDC_BTN_PAUSE )->EnableWindow( FALSE );
					GetDlgItem( IDC_BTN_LOAD )->EnableWindow( FALSE );
					GetDlgItem( IDC_BTN_CSTMGR )->EnableWindow( FALSE );
				}
			}
		}
		else{
			GetDlgItem( IDC_BTN_RUN )->EnableWindow( FALSE );
			GetDlgItem( IDC_BTN_STOP )->EnableWindow( FALSE );
			GetDlgItem( IDC_BTN_PAUSE )->EnableWindow( FALSE );
			GetDlgItem( IDC_BTN_LOAD )->EnableWindow( FALSE );
			GetDlgItem( IDC_BTN_CSTMGR )->EnableWindow( FALSE );
		}
		if( IsWindowVisible() ){
			SetTimer(1, 250, NULL);
		}
	}
	CDialogListPage::OnTimer(nIDEvent);
}





