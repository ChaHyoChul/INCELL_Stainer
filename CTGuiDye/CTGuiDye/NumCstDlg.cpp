// NumCstDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "NumCstDlg.h"
#include "MessageDlg.h"


// CNumCstDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CNumCstDlg, CDialog)

CNumCstDlg::CNumCstDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNumCstDlg::IDD, pParent), m_Radio(0)
{
	theApp.m_ini = new XIni;
}

CNumCstDlg::~CNumCstDlg()
{
	delete theApp.m_ini;
	theApp.m_ini = NULL;
}

void CNumCstDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO_CST1, (int&)m_Radio);
}


BEGIN_MESSAGE_MAP(CNumCstDlg, CDialog)
	ON_WM_CTLCOLOR()
	ON_CONTROL_RANGE(BN_CLICKED, IDC_RADIO_CST1,IDC_RADIO_CST2, RadioCtrl)

	ON_BN_CLICKED(IDOK, &CNumCstDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CNumCstDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// CNumCstDlg 메시지 처리기입니다.
HBRUSH CNumCstDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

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

	if(pWnd->GetDlgCtrlID() == IDC_RADIO_CST1){
		CFont font;
		font.CreateFont( 25, 10, 0, 0, FW_BOLD, FALSE, FALSE, 0, 0, 0, 0, 0, 0, _T("Times New Roman") );
		CFont *Oldfont = (CFont*)pDC->SelectObject(&font);
	}

	if(pWnd->GetDlgCtrlID() == IDC_RADIO_CST2){
		CFont font;
		font.CreateFont( 25, 10, 0, 0, FW_BOLD, FALSE, FALSE, 0, 0, 0, 0, 0, 0, _T("Times New Roman") );
		CFont *Oldfont = (CFont*)pDC->SelectObject(&font);
	}

	if(pWnd->GetDlgCtrlID() == IDC_STATIC_SELECT){
		CFont font;
		font.CreateFont( 20, 10, 0, 0, FW_BOLD, FALSE, FALSE, 0, 0, 0, 0, 0, 0, _T("Times New Roman") );
		CFont *Oldfont = (CFont*)pDC->SelectObject(&font);
	}

	return hbr;
}

BOOL CNumCstDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_STATIC_SELECT)->GetFont()->GetLogFont(&LogFont2);
	GetDlgItem(IDC_RADIO_CST1)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_RADIO_CST2)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDOK)->GetFont()->GetLogFont(&LogFont2);
	GetDlgItem(IDCANCEL)->GetFont()->GetLogFont(&LogFont2);

	LogFont.lfWeight = 700;
	LogFont.lfHeight = 25;

	LogFont2.lfWeight = 700;
	LogFont2.lfHeight = 20;

	font.CreateFontIndirect(&LogFont);
	font2.CreateFontIndirect(&LogFont2);

	GetDlgItem(IDC_STATIC_SELECT)->SetFont(&font2);
	GetDlgItem(IDC_RADIO_CST1)->SetFont(&font);
	GetDlgItem(IDC_RADIO_CST2)->SetFont(&font);
	GetDlgItem(IDOK)->SetFont(&font2);
	GetDlgItem(IDCANCEL)->SetFont(&font2);
	MultiLangText();

	RadioCtrl(m_Radio);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CNumCstDlg::MultiLangText()
{
	if(theApp.LanguageSelect == ENG){
		theApp.m_ini->Open(INI_ENGLISH_PATH);
	}
	else if(theApp.LanguageSelect == CHN){
		theApp.m_ini->Open(INI_CHINESE_PATH);
	}
	

	// 	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_NUMCST"), _T("IDD_DIALOG_NUMCST"), _T(""));
	// 	pDlg = (CDialog*)GetDlgItem(IDD_DIALOG_NUMCST);
	// 	pDlg->SetWindowText(chn);

// 	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_NUMCST"), _T("IDD_DIALOG_NUMCST"), _T(""));
// 	this->SetWindowText(chn);

	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_NUMCST"), _T("IDOK"), _T(""));
	GetDlgItem(IDOK)->SetWindowText(chn);
// 	pButton =(CButton*)GetDlgItem(IDOK);
// 	pButton->SetWindowText(chn);

	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_NUMCST"), _T("IDCANCEL"), _T(""));
	GetDlgItem(IDCANCEL)->SetWindowText(chn);
	// 	pButton =(CButton*)GetDlgItem(IDCANCEL);
// 	pButton->SetWindowText(chn);


	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_NUMCST"), _T("IDD_DIALOG_NUMCST"), _T(""));
	GetDlgItem(IDC_STATIC_SELECT)->SetWindowText(chn);
	// 	pStatic = (CStatic*)GetDlgItem(IDC_STATIC_SELECT);
// 	pStatic->SetWindowText(chn);

	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_NUMCST"), _T("IDC_RADIO_CST1"), _T(""));
	GetDlgItem(IDC_RADIO_CST1)->SetWindowText(chn);
	// 	pStatic = (CStatic*)GetDlgItem(IDC_RADIO_CST1);
// 	pStatic->SetWindowText(chn);

	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_NUMCST"), _T("IDC_RADIO_CST2"), _T(""));
	GetDlgItem(IDC_RADIO_CST2)->SetWindowText(chn);
	// 	pStatic = (CStatic*)GetDlgItem(IDC_RADIO_CST2);
// 	pStatic->SetWindowText(chn);
}

void CNumCstDlg::OnBnClickedOk()
{
	UpdateData( FALSE );
	CDialog::OnOK();
}

void CNumCstDlg::OnBnClickedCancel()
{
	UpdateData( FALSE );
	CDialog::OnCancel();
}



void CNumCstDlg::RadioCtrl(UINT ID)
{
	UpdateData(TRUE);

	switch(m_Radio){
		case 0:
			break;

		case 1:
			break;
	}
}
