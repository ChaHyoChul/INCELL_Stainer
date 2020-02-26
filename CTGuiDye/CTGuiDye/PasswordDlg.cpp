// PasswordDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "PasswordDlg.h"
#include "MenuMainDlg.h"


// CPasswordDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CPasswordDlg, CDialog)

CPasswordDlg::CPasswordDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPasswordDlg::IDD, pParent)
	, m_Edit_Str(_T(""))
{

}

CPasswordDlg::~CPasswordDlg()
{
}

void CPasswordDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_PW, m_Edit_PW);
	DDX_Text(pDX, IDC_EDIT_PW, m_Edit_Str);
}


BEGIN_MESSAGE_MAP(CPasswordDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CPasswordDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CPasswordDlg::OnBnClickedCancel)
	ON_BN_CLICKED(IDC_BUTTON1, &CPasswordDlg::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, &CPasswordDlg::OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON3, &CPasswordDlg::OnBnClickedButton3)
	ON_BN_CLICKED(IDC_BUTTON4, &CPasswordDlg::OnBnClickedButton4)
	ON_BN_CLICKED(IDC_BUTTON5, &CPasswordDlg::OnBnClickedButton5)
	ON_BN_CLICKED(IDC_BUTTON6, &CPasswordDlg::OnBnClickedButton6)
	ON_BN_CLICKED(IDC_BUTTON7, &CPasswordDlg::OnBnClickedButton7)
	ON_BN_CLICKED(IDC_BUTTON8, &CPasswordDlg::OnBnClickedButton8)
	ON_BN_CLICKED(IDC_BUTTON9, &CPasswordDlg::OnBnClickedButton9)
	ON_BN_CLICKED(IDC_BUTTON0, &CPasswordDlg::OnBnClickedButton0)
	ON_BN_CLICKED(IDC_BUTTON_BS, &CPasswordDlg::OnBnClickedButtonBs)
	ON_BN_CLICKED(IDC_BUTTON10, &CPasswordDlg::OnBnClickedButton10)
END_MESSAGE_MAP()


// CPasswordDlg 메시지 처리기입니다.

void CPasswordDlg::OnBnClickedOk()
{
	m_Edit_PW.GetWindowText(PWstr);
	CDialog::OnOK();
}

void CPasswordDlg::OnBnClickedCancel()
{
	CDialog::OnCancel();
}

BOOL CPasswordDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	DotCount = 0;

	GetDlgItem(IDC_BUTTON0)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON1)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON2)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON3)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON4)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON5)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON6)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON7)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON8)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON9)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_BUTTON_BS)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDCANCEL)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDOK)->GetFont()->GetLogFont(&LogFont);

	LogFont.lfWeight = 700;
	LogFont.lfHeight = 17;

	font.CreateFontIndirect(&LogFont);

	GetDlgItem(IDC_BUTTON0)->SetFont(&font);
	GetDlgItem(IDC_BUTTON1)->SetFont(&font);
	GetDlgItem(IDC_BUTTON2)->SetFont(&font);
	GetDlgItem(IDC_BUTTON3)->SetFont(&font);
	GetDlgItem(IDC_BUTTON4)->SetFont(&font);
	GetDlgItem(IDC_BUTTON5)->SetFont(&font);
	GetDlgItem(IDC_BUTTON6)->SetFont(&font);
	GetDlgItem(IDC_BUTTON7)->SetFont(&font);
	GetDlgItem(IDC_BUTTON8)->SetFont(&font);
	GetDlgItem(IDC_BUTTON9)->SetFont(&font);

	GetDlgItem(IDC_BUTTON_BS)->SetFont(&font);
	GetDlgItem(IDCANCEL)->SetFont(&font);
	GetDlgItem(IDOK)->SetFont(&font);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CPasswordDlg::KeyDisplay(CString num)
{
	if(m_Edit_Str == _T("0")){
		m_Edit_Str = num;
	}
	else
	{
		m_Edit_Str = m_Edit_Str + num;
	}
	UpdateData(FALSE);
}

void CPasswordDlg::OnBnClickedButton1()
{
	KeyDisplay(_T("1"));
}

void CPasswordDlg::OnBnClickedButton2()
{
	KeyDisplay(_T("2"));
}

void CPasswordDlg::OnBnClickedButton3()
{
	KeyDisplay(_T("3"));
}

void CPasswordDlg::OnBnClickedButton4()
{
	KeyDisplay(_T("4"));
}

void CPasswordDlg::OnBnClickedButton5()
{
	KeyDisplay(_T("5"));
}

void CPasswordDlg::OnBnClickedButton6()
{
	KeyDisplay(_T("6"));
}

void CPasswordDlg::OnBnClickedButton7()
{
	KeyDisplay(_T("7"));
}

void CPasswordDlg::OnBnClickedButton8()
{
	KeyDisplay(_T("8"));
}

void CPasswordDlg::OnBnClickedButton9()
{
	KeyDisplay(_T("9"));
}

void CPasswordDlg::OnBnClickedButton0()
{
	KeyDisplay(_T("0"));
}

void CPasswordDlg::OnBnClickedButtonBs()
{
	int length = m_Edit_Str.GetLength();

	if(length <= 0){return;}
	int n = m_Edit_Str.Delete(length-1,1);

	if ( m_Edit_Str.GetAt(length-1)=='.'){
		DotCount--;
	}	
	if (m_Edit_Str == _T("")){
		m_Edit_Str = _T("");
	}
	UpdateData(FALSE);
}

void CPasswordDlg::OnBnClickedButton10()
{
}
