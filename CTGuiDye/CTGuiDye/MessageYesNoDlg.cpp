// MessageYesNoDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "MessageYesNoDlg.h"


// CMessageYesNoDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMessageYesNoDlg, CDialog)

CMessageYesNoDlg::CMessageYesNoDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMessageYesNoDlg::IDD, pParent)
{
	theApp.m_ini = new XIni;
}

CMessageYesNoDlg::~CMessageYesNoDlg()
{
	delete theApp.m_ini;
	theApp.m_ini = NULL;
}

void CMessageYesNoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_MESSAGE, m_Static_MessageYN);
}


BEGIN_MESSAGE_MAP(CMessageYesNoDlg, CDialog)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDOK, &CMessageYesNoDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CMessageYesNoDlg::OnBnClickedNo)
END_MESSAGE_MAP()

HBRUSH CMessageYesNoDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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
	return hbr;
}

// CMessageYesNoDlg 메시지 처리기입니다.

BOOL CMessageYesNoDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
		
	chnText();
	initFont();
// 
// 	CButton* pButton1;
// 	pButton1 =(CButton*)GetDlgItem(YNIDOK);
// 	m_ini.Open(INI_CHINESE_PATH);
// 	chn = m_ini.GetStr(_T("IDD_DIALOG_OPER"), _T("STR_OK"), _T(""));
// 	pButton1->SetWindowText(chn);
// 
// 	CButton* pButton2;
// 	pButton2 =(CButton*)GetDlgItem(YNIDNO);
// 	m_ini.Open(INI_CHINESE_PATH);
// 	chn = m_ini.GetStr(_T("IDD_DIALOG_OPER"), _T("STR_CANCEL"), _T(""));
// 	pButton2->SetWindowText(chn);
// 	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
void CMessageYesNoDlg::chnText()
{
// 	if(theApp.LanguageSelect == CHN)
// 		m_ini.Open(INI_CHINESE_PATH);
// 	else if(theApp.LanguageSelect == ENG)
// 		m_ini.Open(INI_ENGLISH_PATH);

	if(theApp.LanguageSelect == ENG){
		theApp.m_ini->Open(INI_ENGLISH_PATH);
	}
	else if(theApp.LanguageSelect == CHN){
		theApp.m_ini->Open(INI_CHINESE_PATH);
	}

	chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("STR_START"), _T(""));
	GetDlgItem(IDC_STATIC_MESSAGE)->SetWindowText(chn);

	chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("IDOK"), _T(""));
	GetDlgItem(IDOK)->SetWindowText(chn);

	chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("IDCANCEL"), _T(""));
	GetDlgItem(IDCANCEL)->SetWindowText(chn);

//	m_Static_MessageYN.SetWindowText( theApp.Message_YN );

}

void CMessageYesNoDlg::initFont()
{
	GetDlgItem(IDC_STATIC_MESSAGE)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDOK)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDCANCEL)->GetFont()->GetLogFont(&LogFont);

	LogFont.lfWeight = 700;
	LogFont.lfHeight = 15;

	font.CreateFontIndirect(&LogFont);

	GetDlgItem(IDC_STATIC_MESSAGE)->SetFont(&font);
	GetDlgItem(IDOK)->SetFont(&font);
	GetDlgItem(IDCANCEL)->SetFont(&font);
}
void CMessageYesNoDlg::OnBnClickedOk()
{
	OnOK();
}

void CMessageYesNoDlg::OnBnClickedNo()
{
	OnCancel();
}
