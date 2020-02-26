// NumPad.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGUIDye.h"
#include "NumPad.h"
#include "SetupTeachDlg.h"
#include "SetupRecipeDlg.h"
#include "PasswordDlg.h"


// CNumPad 대화 상자입니다.

IMPLEMENT_DYNAMIC(CNumPad, CDialog)

CNumPad::CNumPad(CWnd* pParent /*=NULL*/)
	: CDialog(CNumPad::IDD, pParent)
	, m_NumEdit(_T(""))
{
}

CNumPad::~CNumPad()
{
}

void CNumPad::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_NUMPAD, m_NumEdit);
	DDX_Control(pDX, IDC_EDIT_NUMPAD, m_Edit);
}


BEGIN_MESSAGE_MAP(CNumPad, CDialog)
	ON_BN_CLICKED(IDC_BUTTON1, &CNumPad::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, &CNumPad::OnBnClickedButton2)
	ON_BN_CLICKED(IDC_BUTTON3, &CNumPad::OnBnClickedButton3)
	ON_BN_CLICKED(IDC_BUTTON4, &CNumPad::OnBnClickedButton4)
	ON_BN_CLICKED(IDC_BUTTON5, &CNumPad::OnBnClickedButton5)
	ON_BN_CLICKED(IDC_BUTTON6, &CNumPad::OnBnClickedButton6)
	ON_BN_CLICKED(IDC_BUTTON7, &CNumPad::OnBnClickedButton7)
	ON_BN_CLICKED(IDC_BUTTON8, &CNumPad::OnBnClickedButton8)
	ON_BN_CLICKED(IDC_BUTTON9, &CNumPad::OnBnClickedButton9)
	ON_BN_CLICKED(IDC_BUTTON0, &CNumPad::OnBnClickedButton0)
	ON_BN_CLICKED(IDC_BUTTON_DOT, &CNumPad::OnBnClickedButtonDot)
	ON_BN_CLICKED(IDC_BTN_OK, &CNumPad::OnBnClickedBtnOk)
	ON_BN_CLICKED(IDC_BTN_CANCEL, &CNumPad::OnBnClickedBtnCancel)
	ON_BN_CLICKED(IDC_BUTTON_BS, &CNumPad::OnBnClickedButtonBs)
	ON_BN_CLICKED(IDC_BTN_MINUS, &CNumPad::OnBnClickedBtnMinus)
END_MESSAGE_MAP()


// CNumPad 메시지 처리기입니다.

BOOL CNumPad::OnInitDialog()
{
   	CDialog::OnInitDialog();
	DotCount = 0;
	m_Edit.SetWindowText(theApp.TeachValue_);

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

	GetDlgItem(IDC_BUTTON_DOT)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_MINUS)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_BS)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_CANCEL)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_OK)->GetFont()->GetLogFont(&LogFont);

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

	GetDlgItem(IDC_BUTTON_DOT)->SetFont(&font);
	GetDlgItem(IDC_BTN_MINUS)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_BS)->SetFont(&font);
	GetDlgItem(IDC_BTN_CANCEL)->SetFont(&font);
	GetDlgItem(IDC_BTN_OK)->SetFont(&font);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CNumPad::KeyDisplay(CString num)
{
	if(m_NumEdit == _T("0")){
		m_NumEdit = num;
	}
	else
	{
		m_NumEdit = m_NumEdit + num;
	}
	UpdateData(FALSE);
}
void CNumPad::OnBnClickedButton1()
{
	KeyDisplay(_T("1"));
}

void CNumPad::OnBnClickedButton2()
{
	KeyDisplay(_T("2"));
}

void CNumPad::OnBnClickedButton3()
{
	KeyDisplay(_T("3"));
}

void CNumPad::OnBnClickedButton4()
{
	KeyDisplay(_T("4"));
}

void CNumPad::OnBnClickedButton5()
{
	KeyDisplay(_T("5"));
}

void CNumPad::OnBnClickedButton6()
{
	KeyDisplay(_T("6"));
}

void CNumPad::OnBnClickedButton7()
{
	KeyDisplay(_T("7"));
}

void CNumPad::OnBnClickedButton8()
{
	KeyDisplay(_T("8"));
}

void CNumPad::OnBnClickedButton9()
{
	KeyDisplay(_T("9"));
}

void CNumPad::OnBnClickedButton0()
{
	KeyDisplay(_T("0"));
}

void CNumPad::OnBnClickedButtonDot()
{
	KeyDisplay(_T("."));
}

void CNumPad::OnBnClickedBtnMinus()
{
	KeyDisplay(_T("-"));
}

void CNumPad::OnBnClickedBtnOk()
{
	CSetupTeachDlg* pTeachDlg = (CSetupTeachDlg*)pParent_;
	CSetupRecipeDlg* pRecipe = (CSetupRecipeDlg*)pParent_;	
	CPasswordDlg* pPassword = (CPasswordDlg*)pParent_;
	
	if(pTeachDlg->pNumKey_){
		str = m_NumEdit;
		pTeachDlg->SendMessage(WM_NUMPAD, 0, 0);
	}
	if(pRecipe->m_pRNumKey_){
		RStr = m_NumEdit;
		pRecipe->SendMessage(WM_RNUMPAD, 0, 0);
	}
	if(pPassword->pNumPad_){
		pwStr = m_NumEdit;
		pPassword->SendMessage(WM_PWNUMPAD, 0, 0);
	}
	DestroyWindow();
}

void CNumPad::OnBnClickedBtnCancel()
{
	CSetupTeachDlg* pTeach = (CSetupTeachDlg*)pParent_;
	CSetupRecipeDlg* pRecipe = (CSetupRecipeDlg*)pParent_;	

	if(pTeach->pNumKey_){
		pTeach->SendMessage(WM_PADCANCEL, 0, 0);
	}
	if(pRecipe->m_pRNumKey_){
		pRecipe->SendMessage(WM_RPADCANCEL, 0, 0);
	}
	DestroyWindow();
}

void CNumPad::OnBnClickedButtonBs()
{
	int length = m_NumEdit.GetLength();
	int n = m_NumEdit.Delete(length-1,1);

	if(length > 0){
		if ( m_NumEdit.GetAt(length-1)=='.'){
			DotCount--;
		}	
		if (m_NumEdit == _T("")){
			m_NumEdit = _T("");
		}
	}
	UpdateData(FALSE);
}

void CNumPad::PostNcDestroy()
{
	( (CSetupTeachDlg*)GetActiveWindow() )->pNumKey_ = NULL;
	( (CSetupRecipeDlg*)GetActiveWindow() )->m_pRNumKey_ = NULL;

	delete this;
	CDialog::PostNcDestroy();
}
