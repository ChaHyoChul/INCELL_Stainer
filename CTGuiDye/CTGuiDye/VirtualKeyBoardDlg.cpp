// VirtualKeyBoardDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "VirtualKeyBoardDlg.h"


// CVirtualKeyBoardDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CVirtualKeyBoardDlg, CDialog)

CVirtualKeyBoardDlg::CVirtualKeyBoardDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CVirtualKeyBoardDlg::IDD, pParent)
	, m_Edit_base(_T(""))
{
	m_ResultText = _T("");
}

CVirtualKeyBoardDlg::~CVirtualKeyBoardDlg()
{
	font.DeleteObject();
}

void CVirtualKeyBoardDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_BASE, m_Edit_str);
}


BEGIN_MESSAGE_MAP(CVirtualKeyBoardDlg, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_NUM1, &CVirtualKeyBoardDlg::OnBnClickedButtonNum1)
	ON_BN_CLICKED(IDC_BUTTON_NUM2, &CVirtualKeyBoardDlg::OnBnClickedButtonNum2)
	ON_BN_CLICKED(IDC_BUTTON_NUM3, &CVirtualKeyBoardDlg::OnBnClickedButtonNum3)
	ON_BN_CLICKED(IDC_BUTTON_NUM4, &CVirtualKeyBoardDlg::OnBnClickedButtonNum4)
	ON_BN_CLICKED(IDC_BUTTON_NUM5, &CVirtualKeyBoardDlg::OnBnClickedButtonNum5)
	ON_BN_CLICKED(IDC_BUTTON_NUM6, &CVirtualKeyBoardDlg::OnBnClickedButtonNum6)
	ON_BN_CLICKED(IDC_BUTTON_NUM7, &CVirtualKeyBoardDlg::OnBnClickedButtonNum7)
	ON_BN_CLICKED(IDC_BUTTON_NUM8, &CVirtualKeyBoardDlg::OnBnClickedButtonNum8)
	ON_BN_CLICKED(IDC_BUTTON_NUM9, &CVirtualKeyBoardDlg::OnBnClickedButtonNum9)
	ON_BN_CLICKED(IDC_BUTTON_NUM0, &CVirtualKeyBoardDlg::OnBnClickedButtonNum0)
	ON_BN_CLICKED(IDC_BUTTON_Q, &CVirtualKeyBoardDlg::OnBnClickedButtonQ)
	ON_BN_CLICKED(IDC_BUTTON_W, &CVirtualKeyBoardDlg::OnBnClickedButtonW)
	ON_BN_CLICKED(IDC_BUTTON_E, &CVirtualKeyBoardDlg::OnBnClickedButtonE)
	ON_BN_CLICKED(IDC_BUTTON_R, &CVirtualKeyBoardDlg::OnBnClickedButtonR)
	ON_BN_CLICKED(IDC_BUTTON_T, &CVirtualKeyBoardDlg::OnBnClickedButtonT)
	ON_BN_CLICKED(IDC_BUTTON_Y, &CVirtualKeyBoardDlg::OnBnClickedButtonY)
	ON_BN_CLICKED(IDC_BUTTON_U, &CVirtualKeyBoardDlg::OnBnClickedButtonU)
	ON_BN_CLICKED(IDC_BUTTON_I, &CVirtualKeyBoardDlg::OnBnClickedButtonI)
	ON_BN_CLICKED(IDC_BUTTON_O, &CVirtualKeyBoardDlg::OnBnClickedButtonO)
	ON_BN_CLICKED(IDC_BUTTON_P, &CVirtualKeyBoardDlg::OnBnClickedButtonP)
	ON_BN_CLICKED(IDC_BUTTON_A, &CVirtualKeyBoardDlg::OnBnClickedButtonA)
	ON_BN_CLICKED(IDC_BUTTON_S, &CVirtualKeyBoardDlg::OnBnClickedButtonS)
	ON_BN_CLICKED(IDC_BUTTON_D, &CVirtualKeyBoardDlg::OnBnClickedButtonD)
	ON_BN_CLICKED(IDC_BUTTON_F, &CVirtualKeyBoardDlg::OnBnClickedButtonF)
	ON_BN_CLICKED(IDC_BUTTON_G, &CVirtualKeyBoardDlg::OnBnClickedButtonG)
	ON_BN_CLICKED(IDC_BUTTON_H, &CVirtualKeyBoardDlg::OnBnClickedButtonH)
	ON_BN_CLICKED(IDC_BUTTON_J, &CVirtualKeyBoardDlg::OnBnClickedButtonJ)
	ON_BN_CLICKED(IDC_BUTTON_K, &CVirtualKeyBoardDlg::OnBnClickedButtonK)
	ON_BN_CLICKED(IDC_BUTTON_L, &CVirtualKeyBoardDlg::OnBnClickedButtonL)
	ON_BN_CLICKED(IDC_BUTTON_Z, &CVirtualKeyBoardDlg::OnBnClickedButtonZ)
	ON_BN_CLICKED(IDC_BUTTON_X, &CVirtualKeyBoardDlg::OnBnClickedButtonX)
	ON_BN_CLICKED(IDC_BUTTON_C, &CVirtualKeyBoardDlg::OnBnClickedButtonC)
	ON_BN_CLICKED(IDC_BUTTON_V, &CVirtualKeyBoardDlg::OnBnClickedButtonV)
	ON_BN_CLICKED(IDC_BUTTON_B, &CVirtualKeyBoardDlg::OnBnClickedButtonB)
	ON_BN_CLICKED(IDC_BUTTON_N, &CVirtualKeyBoardDlg::OnBnClickedButtonN)
	ON_BN_CLICKED(IDC_BUTTON_M, &CVirtualKeyBoardDlg::OnBnClickedButtonM)
	ON_BN_CLICKED(IDC_BUTTON_DOT, &CVirtualKeyBoardDlg::OnBnClickedButtonDot)
	ON_BN_CLICKED(IDC_BUTTON_ENTER, &CVirtualKeyBoardDlg::OnBnClickedButtonEnter)
	ON_BN_CLICKED(IDC_BUTTON_BACKSPACE, &CVirtualKeyBoardDlg::OnBnClickedButtonBackspace)
	ON_BN_CLICKED(IDC_BUTTON_SHIFT, &CVirtualKeyBoardDlg::OnBnClickedButtonShift)
	ON_BN_CLICKED(IDC_BUTTON_SPACE, &CVirtualKeyBoardDlg::OnBnClickedButtonSpace)
	ON_BN_CLICKED(IDC_BUTTON_MINUS, &CVirtualKeyBoardDlg::OnBnClickedButtonMinus)
	ON_BN_CLICKED(IDC_BUTTON_KEYBOARDCLOSE, &CVirtualKeyBoardDlg::OnBnClickedButtonKeyboardclose)
END_MESSAGE_MAP()


// CVirtualKeyBoardDlg 메시지 처리기입니다.


BOOL CVirtualKeyBoardDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	DotCount = 0;
	altCount = 0;
	big_ = 1;

	GetDlgItem(IDC_EDIT_BASE)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_NUM0)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_NUM1)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_NUM2)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_NUM3)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_NUM4)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_NUM5)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_NUM6)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_NUM7)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_NUM8)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_NUM9)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_BUTTON_Q)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_W)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_E)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_R)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_T)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_Y)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_U)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_I)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_O)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_P)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_A)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_S)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_D)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_F)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_G)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_H)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_J)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_K)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_L)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_Z)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_X)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_C)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_V)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_B)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_N)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_M)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_BUTTON_DOT)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_ENTER)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_BACKSPACE)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_SHIFT)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_SPACE)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_MINUS)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_BUTTON_KEYBOARDCLOSE)->GetFont()->GetLogFont(&LogFont);


	
	LogFont.lfWeight = 700;
	LogFont.lfHeight = 17;

	font.CreateFontIndirect(&LogFont);

	GetDlgItem(IDC_EDIT_BASE)->SetFont(&font);

	GetDlgItem(IDC_BUTTON_NUM0)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_NUM1)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_NUM2)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_NUM3)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_NUM4)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_NUM5)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_NUM6)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_NUM7)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_NUM8)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_NUM9)->SetFont(&font);

	GetDlgItem(IDC_BUTTON_Q)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_W)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_E)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_R)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_T)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_Y)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_U)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_I)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_O)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_P)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_A)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_S)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_D)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_F)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_G)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_H)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_J)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_K)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_L)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_Z)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_X)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_C)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_V)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_B)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_N)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_M)->SetFont(&font);

	GetDlgItem(IDC_BUTTON_DOT)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_ENTER)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_BACKSPACE)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_SHIFT)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_SPACE)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_MINUS)->SetFont(&font);


	GetDlgItem(IDC_BUTTON_KEYBOARDCLOSE)->SetFont(&font);

	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
void CVirtualKeyBoardDlg::KeyDisplay(CString num)
{
	if( num == _T(".") ){
		m_Edit_base = m_Edit_base + num;
	} else {
		if(m_Edit_base == _T("0"))
		{
			m_Edit_base = num;
		}
		else
		{
			m_Edit_base = m_Edit_base + num;
		}
	}
	m_Edit_str.SetWindowText(m_Edit_base);
}

void CVirtualKeyBoardDlg::OnBnClickedButtonNum1()
{
	if(altCount == 1){
		KeyDisplay(_T("!"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("1"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonNum2()
{
	if(altCount == 1){
		KeyDisplay(_T("@"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("2"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonNum3()
{
	if(altCount == 1){
		KeyDisplay(_T("#"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("3"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonNum4()
{
	if(altCount == 1){
		KeyDisplay(_T("$"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("4"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonNum5()
{
	if(altCount == 1){
		KeyDisplay(_T("%"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("5"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonNum6()
{
	if(altCount == 1){
		KeyDisplay(_T("^"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("6"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonNum7()
{
	if(altCount == 1){
		KeyDisplay(_T("+"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("7"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonNum8()
{
	if(altCount == 1){
		KeyDisplay(_T("*"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("8"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonNum9()
{
	if(altCount == 1){
		KeyDisplay(_T("("));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("9"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonNum0()
{
	if(altCount == 1){
		KeyDisplay(_T(")"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("0"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonQ()
{
	if(altCount == 1){
		KeyDisplay(_T("Q"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("q"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonW()
{
	if(altCount == 1){
		KeyDisplay(_T("W"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("w"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonE()
{
	if(altCount == 1){
		KeyDisplay(_T("E"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("e"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonR()
{
	if(altCount == 1){
		KeyDisplay(_T("R"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("r"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonT()
{
	if(altCount == 1){
		KeyDisplay(_T("T"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("t"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonY()
{
	if(altCount == 1){
		KeyDisplay(_T("Y"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("y"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonU()
{
	if(altCount == 1){
		KeyDisplay(_T("U"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("u"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonI()
{
	if(altCount == 1){
		KeyDisplay(_T("I"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("i"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonO()
{
	if(altCount == 1){
		KeyDisplay(_T("O"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("o"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonP()
{
	if(altCount == 1){
		KeyDisplay(_T("P"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("p"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonA()
{
	if(altCount == 1){
		KeyDisplay(_T("A"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("a"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonS()
{
	if(altCount == 1){
		KeyDisplay(_T("S"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("s"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonD()
{
	if(altCount == 1){
		KeyDisplay(_T("D"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("d"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonF()
{
	if(altCount == 1){
		KeyDisplay(_T("F"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("f"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonG()
{
	if(altCount == 1){
		KeyDisplay(_T("G"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("g"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonH()
{
	if(altCount == 1){
		KeyDisplay(_T("H"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("h"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonJ()
{
	if(altCount == 1){
		KeyDisplay(_T("J"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("j"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonK()
{
	if(altCount == 1){
		KeyDisplay(_T("K"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("k"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonL()
{
	if(altCount == 1){
		KeyDisplay(_T("L"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("l"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonZ()
{
	if(altCount == 1){
		KeyDisplay(_T("Z"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("z"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonX()
{
	if(altCount == 1){
		KeyDisplay(_T("X"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("x"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonC()
{
	if(altCount == 1){
		KeyDisplay(_T("C"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("c"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonV()
{
	if(altCount == 1){
		KeyDisplay(_T("V"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("v"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonB()
{
	if(altCount == 1){
		KeyDisplay(_T("B"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("b"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonN()
{
	if(altCount == 1){
		KeyDisplay(_T("N"));
		DisplaySmall();
	}
	else{
		KeyDisplay(_T("n"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonM()
{
	if(altCount == 1){
		KeyDisplay(_T("M"));
		DisplaySmall();
	}

	else{
		KeyDisplay(_T("m"));
	}
	altCount = 0;
	big_ = 1;
}

void CVirtualKeyBoardDlg::OnBnClickedButtonDot()
{
	KeyDisplay(_T("."));
}

void CVirtualKeyBoardDlg::OnBnClickedButtonEnter()
{
	CString str;
	GetDlgItemText(IDC_EDIT_BASE, str);
	m_ResultText = str;

	if(theApp.KeyboardIndex_ == 1){
		m_Edit_str.GetWindowText(theApp.inputLay);
		if(theApp.inputLay != _T("")){
			::SendMessage(GetParent()->GetSafeHwnd(), WM_INPUTNAME, 0, 0);
		}
	}
	else if(theApp.KeyboardIndex_ == 2){
		m_Edit_str.GetWindowText(theApp.inputRcp);
		if(theApp.inputRcp != _T("")){
			::SendMessage(GetParent()->GetSafeHwnd(), WM_INPUTNAME, 0, 0);
		}
	}
	else if(theApp.KeyboardIndex_ == 3){
		m_Edit_str.GetWindowText(theApp.inputLayName);
		::SendMessage(GetParent()->GetSafeHwnd(), WM_INPUTNAME, 0, 0);		
	}
	OnOK();
}

void CVirtualKeyBoardDlg::OnBnClickedButtonSpace()
{
	KeyDisplay(_T(" "));
}


void CVirtualKeyBoardDlg::OnBnClickedButtonMinus()
{
	KeyDisplay(_T("-"));
}

void CVirtualKeyBoardDlg::OnBnClickedButtonBackspace()
{
	int length = m_Edit_base.GetLength();
	int n = m_Edit_base.Delete(length-1,1);

	if(length > 0){
		if ( m_Edit_base.GetAt(length-1)=='.'){
			DotCount--;
		}	
		if (m_Edit_base == _T("")){
			m_Edit_base = _T("");
		}
	}
	m_Edit_str.SetWindowText(m_Edit_base);
}

void CVirtualKeyBoardDlg::OnBnClickedButtonShift()
{
	if(big_ == 1){
		DisplayBig();
		altCount = 1;
		small_ = 1;
		big_ = 0;
	}
	else if(small_ = 1){
		DisplaySmall();
		altCount = 0;
		big_ = 1;
	}
}

void CVirtualKeyBoardDlg::DisplayBig()
{
	SetDlgItemText(IDC_BUTTON_NUM1, _T("!"));
	SetDlgItemText(IDC_BUTTON_NUM2, _T("@"));
	SetDlgItemText(IDC_BUTTON_NUM3, _T("#"));
	SetDlgItemText(IDC_BUTTON_NUM4, _T("$"));
	SetDlgItemText(IDC_BUTTON_NUM5, _T("%"));
	SetDlgItemText(IDC_BUTTON_NUM6, _T("^"));
	SetDlgItemText(IDC_BUTTON_NUM7, _T("+"));
	SetDlgItemText(IDC_BUTTON_NUM8, _T("*"));
	SetDlgItemText(IDC_BUTTON_NUM9, _T("("));
	SetDlgItemText(IDC_BUTTON_NUM0, _T(")"));

	SetDlgItemText(IDC_BUTTON_Q, _T("Q"));
	SetDlgItemText(IDC_BUTTON_W, _T("W"));
	SetDlgItemText(IDC_BUTTON_E, _T("E"));
	SetDlgItemText(IDC_BUTTON_R, _T("R"));
	SetDlgItemText(IDC_BUTTON_T, _T("T"));
	SetDlgItemText(IDC_BUTTON_Y, _T("Y"));
	SetDlgItemText(IDC_BUTTON_U, _T("U"));
	SetDlgItemText(IDC_BUTTON_I, _T("I"));
	SetDlgItemText(IDC_BUTTON_O, _T("O"));
	SetDlgItemText(IDC_BUTTON_P, _T("P"));
	SetDlgItemText(IDC_BUTTON_A, _T("A"));
	SetDlgItemText(IDC_BUTTON_S, _T("S"));
	SetDlgItemText(IDC_BUTTON_D, _T("D"));
	SetDlgItemText(IDC_BUTTON_F, _T("F"));
	SetDlgItemText(IDC_BUTTON_G, _T("G"));
	SetDlgItemText(IDC_BUTTON_H, _T("H"));
	SetDlgItemText(IDC_BUTTON_J, _T("J"));
	SetDlgItemText(IDC_BUTTON_K, _T("K"));
	SetDlgItemText(IDC_BUTTON_L, _T("L"));
	SetDlgItemText(IDC_BUTTON_Z, _T("Z"));
	SetDlgItemText(IDC_BUTTON_X, _T("X"));
	SetDlgItemText(IDC_BUTTON_C, _T("C"));
	SetDlgItemText(IDC_BUTTON_V, _T("V"));
	SetDlgItemText(IDC_BUTTON_B, _T("B"));
	SetDlgItemText(IDC_BUTTON_N, _T("N"));
	SetDlgItemText(IDC_BUTTON_M, _T("M"));
}
void CVirtualKeyBoardDlg::DisplaySmall()
{
	SetDlgItemText(IDC_BUTTON_NUM1, _T("1"));
	SetDlgItemText(IDC_BUTTON_NUM2, _T("2"));
	SetDlgItemText(IDC_BUTTON_NUM3, _T("3"));
	SetDlgItemText(IDC_BUTTON_NUM4, _T("4"));
	SetDlgItemText(IDC_BUTTON_NUM5, _T("5"));
	SetDlgItemText(IDC_BUTTON_NUM6, _T("6"));
	SetDlgItemText(IDC_BUTTON_NUM7, _T("7"));
	SetDlgItemText(IDC_BUTTON_NUM8, _T("8"));
	SetDlgItemText(IDC_BUTTON_NUM9, _T("9"));
	SetDlgItemText(IDC_BUTTON_NUM0, _T("0"));

	SetDlgItemText(IDC_BUTTON_Q, _T("q"));
	SetDlgItemText(IDC_BUTTON_W, _T("w"));
	SetDlgItemText(IDC_BUTTON_E, _T("e"));
	SetDlgItemText(IDC_BUTTON_R, _T("r"));
	SetDlgItemText(IDC_BUTTON_T, _T("t"));
	SetDlgItemText(IDC_BUTTON_Y, _T("y"));
	SetDlgItemText(IDC_BUTTON_U, _T("u"));
	SetDlgItemText(IDC_BUTTON_I, _T("i"));
	SetDlgItemText(IDC_BUTTON_O, _T("o"));
	SetDlgItemText(IDC_BUTTON_P, _T("p"));
	SetDlgItemText(IDC_BUTTON_A, _T("a"));
	SetDlgItemText(IDC_BUTTON_S, _T("s"));
	SetDlgItemText(IDC_BUTTON_D, _T("d"));
	SetDlgItemText(IDC_BUTTON_F, _T("f"));
	SetDlgItemText(IDC_BUTTON_G, _T("g"));
	SetDlgItemText(IDC_BUTTON_H, _T("h"));
	SetDlgItemText(IDC_BUTTON_J, _T("j"));
	SetDlgItemText(IDC_BUTTON_K, _T("k"));
	SetDlgItemText(IDC_BUTTON_L, _T("l"));
	SetDlgItemText(IDC_BUTTON_Z, _T("z"));
	SetDlgItemText(IDC_BUTTON_X, _T("x"));
	SetDlgItemText(IDC_BUTTON_C, _T("c"));
	SetDlgItemText(IDC_BUTTON_V, _T("v"));
	SetDlgItemText(IDC_BUTTON_B, _T("b"));
	SetDlgItemText(IDC_BUTTON_N, _T("n"));
	SetDlgItemText(IDC_BUTTON_M, _T("m"));
}
void CVirtualKeyBoardDlg::OnBnClickedButtonKeyboardclose()
{
	OnCancel();
}
