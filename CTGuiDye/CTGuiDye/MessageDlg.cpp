// MessageDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "MessageDlg.h"


// CMessageDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMessageDlg, CDialog)

CMessageDlg::CMessageDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMessageDlg::IDD, pParent)
{
	theApp.m_ini = new XIni;
}

CMessageDlg::~CMessageDlg()
{
	delete theApp.m_ini;
	theApp.m_ini = NULL;
}

void CMessageDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_MESSAGE, m_Static_message);
}


BEGIN_MESSAGE_MAP(CMessageDlg, CDialog)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDOK, &CMessageDlg::OnBnClickedOk)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

HBRUSH CMessageDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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


	if(pWnd->GetDlgCtrlID() == IDC_STATIC_MESSAGE){
		CFont font;
		font.CreateFont( 20, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, 0, 0, 0, 0, 0, 0, _T("Letha") );
		CFont *Oldfont = (CFont*)pDC->SelectObject(&font);
	}

	return hbr;
}


// CMessageDlg 메시지 처리기입니다.

BOOL CMessageDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	initFont();
	MultiLangText();

 	m_Static_message.SetWindowText(theApp.Message);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CMessageDlg::initFont()
{
	GetDlgItem(IDOK)->GetFont()->GetLogFont(&LogFont);

	LogFont.lfWeight = 700;
	LogFont.lfHeight = 17;

	font.CreateFontIndirect(&LogFont);

	GetDlgItem(IDOK)->SetFont(&font);
}

void CMessageDlg::OnBnClickedOk()
{
	OnOK();
}

void CMessageDlg::MultiLangText()
{
	if(theApp.LanguageSelect == ENG){
		theApp.m_ini->Open(INI_ENGLISH_PATH);
	}
	else if(theApp.LanguageSelect == CHN){
		theApp.m_ini->Open(INI_CHINESE_PATH);
	}

	chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("IDOK"), _T(""));
	GetDlgItem(IDOK)->SetWindowText(chn);
// 	CButton* pButton;
// 	pButton =(CButton*)GetDlgItem(IDOK);
// 	pButton->SetWindowText(chn);

	//chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("IDC_STATIC_MESSAGE"), _T(""));
	//GetDlgItem(IDD_DIALOG_MESSAGE)->SetWindowText(chn);
// 	CDialog* pDlg;
// 	pDlg = (CDialog*)GetDlgItem(IDD_DIALOG_MESSAGE);
// 	pDlg->SetWindowText(chn);

	// 	chn = theApp.m_ini.GetStr(_T("IDD_DIALOG_OPER"), _T("IDCANCEL"), _T(""));
	// 
	// 	CButton* pButton2;
	// 	pButton2 =(CButton*)GetDlgItem(IDC_STATIC_MESSAGE);
	// 	pButton2->SetWindowText(chn);

}



