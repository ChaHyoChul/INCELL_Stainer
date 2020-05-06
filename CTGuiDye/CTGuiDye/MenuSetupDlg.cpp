// MenuSetupDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "MenuSetupDlg.h"
#include "PasswordDlg.h"
#include "MessageDlg.h"


// CMenuSetupDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CMenuSetupDlg, CDialogListPage)

CMenuSetupDlg::CMenuSetupDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CMenuSetupDlg::IDD, pParent)
{
	
}

CMenuSetupDlg::~CMenuSetupDlg()
{
}

void CMenuSetupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_TEACH, m_btn_teach);
	DDX_Control(pDX, IDC_BTN_IO, m_btn_io);
	DDX_Control(pDX, IDC_BTN_RECIPE, m_btn_recipe);
	DDX_Control(pDX, IDC_BTN_LAYOUT, m_btn_layout);
	DDX_Control(pDX, IDC_BTN_SWCONFIG, m_btn_sw);
	DDX_Control(pDX, IDC_BTN_SBACK, m_btn_sback);
}

void CMenuSetupDlg::StartPageWork()
{

}

void CMenuSetupDlg::StopPageWork()
{

}

BEGIN_MESSAGE_MAP(CMenuSetupDlg, CDialogListPage)
	ON_BN_CLICKED(IDC_BTN_SBACK, &CMenuSetupDlg::OnBnClickedBtnSback)
	ON_BN_CLICKED(IDC_BTN_TEACH, &CMenuSetupDlg::OnBnClickedBtnTeach)
	ON_BN_CLICKED(IDC_BTN_IO, &CMenuSetupDlg::OnBnClickedBtnIo)
	ON_BN_CLICKED(IDC_BTN_RECIPE, &CMenuSetupDlg::OnBnClickedBtnRecipe)
	ON_BN_CLICKED(IDC_BTN_LAYOUT, &CMenuSetupDlg::OnBnClickedBtnLayout)
	ON_BN_CLICKED(IDC_BTN_SWCONFIG, &CMenuSetupDlg::OnBnClickedBtnSwconfig)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CMenuSetupDlg 메시지 처리기입니다.

BOOL CMenuSetupDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	BtnShapeInit();
	InitFont();
	GetDlgItem(IDC_BTN_SWCONFIG)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_STATIC_VERSION)->SetWindowTextW(theApp.strVersion);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

HBRUSH CMenuSetupDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

void CMenuSetupDlg::BtnShapeInit()
{
	m_btn_teach.LoadBitmaps(IDB_BITMAP_TEACH, IDB_BITMAP_TEACHD, NULL, NULL);
	m_btn_teach.SizeToContent();

	m_btn_io.LoadBitmaps(IDB_BITMAP_IO, IDB_BITMAP_IOD, NULL, NULL);
	m_btn_io.SizeToContent();
	
	m_btn_recipe.LoadBitmaps(IDB_BITMAP_RECIPE, IDB_BITMAP_RECIPED, NULL, NULL);
	m_btn_recipe.SizeToContent();

	m_btn_layout.LoadBitmaps(IDB_BITMAP_LAYOUT, IDB_BITMAP_LAYOUTD, NULL, NULL);
	m_btn_layout.SizeToContent();

	m_btn_sw.LoadBitmaps(IDB_BITMAP_SW, IDB_BITMAP_SWD, NULL, NULL);
	m_btn_sw.SizeToContent();

	m_btn_sback.LoadBitmaps(IDB_BITMAP_BACK, IDB_BITMAP_BACKD, NULL, NULL);
	m_btn_sback.SizeToContent();
}

void CMenuSetupDlg::InitFont()
{
	static CFont     font;
	LOGFONT          LogFont;

	GetDlgItem(IDC_BTN_TEACH)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_IO)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_LAYOUT)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_RECIPE)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_SBACK)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_SWCONFIG)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_STATIC_VERSION)->GetFont()->GetLogFont(&LogFont);

	LogFont.lfWeight = 700;
	LogFont.lfHeight = 15;

	font.CreateFontIndirect(&LogFont);

	GetDlgItem(IDC_BTN_TEACH)->SetFont(&font);
	GetDlgItem(IDC_BTN_IO)->SetFont(&font);
	GetDlgItem(IDC_BTN_LAYOUT)->SetFont(&font);
	GetDlgItem(IDC_BTN_RECIPE)->SetFont(&font);
	GetDlgItem(IDC_BTN_SBACK)->SetFont(&font);
	GetDlgItem(IDC_BTN_SWCONFIG)->SetFont(&font);

	GetDlgItem(IDC_STATIC_VERSION)->SetFont(&font);

}

void CMenuSetupDlg::OnBnClickedBtnSback()
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Back Button Click"));
	::SendMessage(GetParent()->GetSafeHwnd(), WM_SBACK, 0, 0);
	::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);
	::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 0, 0);
}

void CMenuSetupDlg::OnBnClickedBtnTeach()
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Teach Button Click"));

	CPasswordDlg dlg;
	CMessageDlg M_dlg;

	if(theApp.isPassword_ == false){
		int ret = dlg.DoModal();
		if(ret == IDCANCEL){
			return;
		}

		if( dlg.PWstr == _T("2684") ){
//			theApp.isPassword_ = true;
			//CCTGuiDyeDlg dlg;

			::SendMessage(GetParent()->GetSafeHwnd(), WM_TEACH, 0, 0);
		}
		else{
			theApp.Message = _T("Passwords do not match.");
			M_dlg.DoModal();
		}
	}
	else if(theApp.isPassword_ == true){

		::SendMessage(GetParent()->GetSafeHwnd(), WM_TEACH, 0, 0);
	}

}

void CMenuSetupDlg::OnBnClickedBtnIo()
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("IO Button Click"));

	CPasswordDlg dlg;
	CMessageDlg M_dlg;

	if(theApp.isPassword_ == false){
		int ret = dlg.DoModal();
		if(ret == IDCANCEL){
			return;
		}

		if( dlg.PWstr == _T("2684") ){
//			theApp.isPassword_ = true;
			//CCTGuiDyeDlg dlg;

			::SendMessage(GetParent()->GetSafeHwnd(), WM_IO, 0, 0);
		}
		else{
			theApp.Message = _T("Passwords do not match.");
			M_dlg.DoModal();
		}
	}
	else if(theApp.isPassword_ == true){

		::SendMessage(GetParent()->GetSafeHwnd(), WM_IO, 0, 0);
	}
	
}

void CMenuSetupDlg::OnBnClickedBtnRecipe()
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Recipe Button Click"));

	::SendMessage(GetParent()->GetSafeHwnd(), WM_RECIPE, 0, 0);
	//::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);
}

void CMenuSetupDlg::OnBnClickedBtnLayout()
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Layout Button Click"));
	::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYOUT, 0, 0);
}

void CMenuSetupDlg::OnBnClickedBtnSwconfig()
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Config Button Click"));

	CPasswordDlg dlg;
	CMessageDlg M_dlg;

	if(theApp.isPassword_ == false){
		int ret = dlg.DoModal();
		if(ret == IDCANCEL){
			return;
		}

		if( dlg.PWstr == _T("2684") ){
//			theApp.isPassword_ = true;
			//CCTGuiDyeDlg dlg;

			AfxGetMainWnd()->PostMessage(WM_COMMAND,ID_APP_EXIT);	// 프로그램 종료하기
		}
		else{
			theApp.Message = _T("Passwords do not match.");
			M_dlg.DoModal();
		}
	}
	else if(theApp.isPassword_ == true){

		AfxGetMainWnd()->PostMessage(WM_COMMAND,ID_APP_EXIT);	// 프로그램 종료하기
	}

	//CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Config Button Click"));
	//::SendMessage(GetParent()->GetSafeHwnd(), WM_SW, 0, 0);
}



