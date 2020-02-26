// TitleBarDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "TitleBarDlg.h"
#include "CTGuiDyeDlg.h"
#include "MessageDlg.h"


// CTitleBarDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CTitleBarDlg, CDialogListPage)

CTitleBarDlg::CTitleBarDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CTitleBarDlg::IDD, pParent)
{
	pModeGuiWnd_ = NULL;
	pPrcCtrWnd_ = NULL;
	m_pRcpMgr_s = new CReceipeMgr;
	m_pRcpMgr_s->InitReceipeMgr();
}

CTitleBarDlg::~CTitleBarDlg()
{
	delete m_pRcpMgr_s;
}

void CTitleBarDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_TITLE, m_Combo_Title);
	DDX_Control(pDX, IDC_BTN_EMG, m_btn_emg);
	DDX_Control(pDX, IDC_BTN_RESET, m_btn_reset);
}

void CTitleBarDlg::StartPageWork()
{
	SetTimer(1, 250, NULL);
}

void CTitleBarDlg::StopPageWork()
{
	KillTimer(1);
}

BEGIN_MESSAGE_MAP(CTitleBarDlg, CDialogListPage)
	ON_WM_CTLCOLOR()
	ON_CBN_SELCHANGE(IDC_COMBO_TITLE, &CTitleBarDlg::OnCbnSelchangeComboTitle)
	ON_BN_CLICKED(IDC_BTN_EMG, &CTitleBarDlg::OnBnClickedBtnEmg)
	ON_BN_CLICKED(IDC_BTN_RESET, &CTitleBarDlg::OnBnClickedBtnReset)
	ON_WM_TIMER()
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CTitleBarDlg 메시지 처리기입니다.

BOOL CTitleBarDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	InitFont();
	//TitleComboUpdate();
	
	initWnd();
	//BtnShapeInit();

	pModeGuiWnd_->UpdateUIState();
	pPrcCtrWnd_->UpdateCtrState();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


HBRUSH CTitleBarDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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
void CTitleBarDlg::BtnShapeInit()
{
// 	m_btn_emg.LoadBitmaps(IDB_BITMAP_EMG,IDB_BITMAP_EMGD,NULL,NULL);
// 	m_btn_emg.SizeToContent();

	m_btn_reset.LoadBitmaps(IDB_BITMAP_RESET,IDB_BITMAP_RESETD,NULL,NULL);
	m_btn_reset.SizeToContent();
}
void CTitleBarDlg::InitFont()
{
	static CFont     font;
	LOGFONT          LogFont;

	GetDlgItem(IDC_COMBO_TITLE)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_EMG)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_RESET)->GetFont()->GetLogFont(&LogFont);

	LogFont.lfWeight = 700;
	LogFont.lfHeight = 15;

	font.CreateFontIndirect(&LogFont);

	GetDlgItem(IDC_COMBO_TITLE)->SetFont(&font);
	GetDlgItem(IDC_BTN_EMG)->SetFont(&font);
	GetDlgItem(IDC_BTN_RESET)->SetFont(&font);

}
void CTitleBarDlg::initWnd()
{
	CRect rect1, rect2;

	rect1 = CMfcHelper::GetControlRect(this, IDC_STATIC_MODE, TRUE);
	rect2 = CMfcHelper::GetControlRect(this, IDC_STATIC_CTRL, TRUE);

	pModeGuiWnd_ = new CModeGuiWnd();
	pModeGuiWnd_->Create(this, rect1);

	pPrcCtrWnd_ = new CPrcCtrWnd();
	pPrcCtrWnd_->Create(this, rect2);

}

void CTitleBarDlg::deleteWnd()
{
	if(pModeGuiWnd_)
	{
		pModeGuiWnd_->DestroyWindow();
		delete pModeGuiWnd_;
		pModeGuiWnd_ = NULL;
	}

	if(pPrcCtrWnd_)
	{
		pPrcCtrWnd_->DestroyWindow();
		delete pPrcCtrWnd_;
		pPrcCtrWnd_ = NULL;
	}
}
void CTitleBarDlg::OnCbnSelchangeComboTitle()
{
	if( SharedMem::Instance()->GetRunningInfo()->NumCassete == 0){
		m_Combo_Title.GetLBText(m_Combo_Title.GetCurSel(), theApp.strRcp);
		strRecipeName = theApp.strRcp;
		theApp.LastRcpLayNameSave();
		::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);
	}
	else{
		//AfxMessageBox( _T("There are Cassettes working on now."), MB_OK | MB_ICONINFORMATION );		
	}
}

void CTitleBarDlg::TitleComboUpdate()
{
	m_Combo_Title.ResetContent();

	int buff = 20;
	CString* pRcpName = new CString[buff];
	CString RcpName;
	m_pRcpMgr_s->GetNameList(pRcpName, buff);
	for(int i=0; i<buff; i++){
		if(pRcpName[i] != _T("")){
			m_Combo_Title.AddString(pRcpName[i]);
		}
	}
	delete [] pRcpName;
	m_Combo_Title.SetWindowText(theApp.strRcp);

	::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);
	
}
void CTitleBarDlg::OnBnClickedBtnEmg()
{
	CString stremg;
	CMessageDlg dlg;

	if(!CMotionThread::Instance()->doEmergency(stremg)){
		theApp.Message;
		dlg.DoModal();
	}
}

void CTitleBarDlg::OnBnClickedBtnReset()
{
	CString strreset;
	CMessageDlg dlg;

	if(!CMotionThread::Instance()->doErrorReset(strreset)){
		theApp.Message;
		dlg.DoModal();
	}
}

void CTitleBarDlg::OnTimer(UINT_PTR nIDEvent)
{
	static int numcassette = -1;

	if(nIDEvent == 1){
		pModeGuiWnd_->UpdateUIState();
		pPrcCtrWnd_->UpdateCtrState();

		if( SharedMem::Instance()->GetRunningInfo()->NumCassete == 0) //|| numcassette < 1)
		{
			GetDlgItem(IDC_COMBO_TITLE)->EnableWindow(TRUE);
		}
		else{
			numcassette = SharedMem::Instance()->GetRunningInfo()->NumCassete;
			GetDlgItem(IDC_COMBO_TITLE)->EnableWindow(FALSE);
		}
	}

	CDialogListPage::OnTimer(nIDEvent);
}


void CTitleBarDlg::OnDestroy()
{
	CDialogListPage::OnDestroy();

	deleteWnd();

}


