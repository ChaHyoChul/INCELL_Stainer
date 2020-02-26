// JogSet.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGUIDye.h"
#include "JogSet.h"
#include "SetupTeachDlg.h"


// CJogSet 대화 상자입니다.

IMPLEMENT_DYNAMIC(CJogSet, CDialog)

CJogSet::CJogSet(CWnd* pParent /*=NULL*/)
	: CDialog(CJogSet::IDD, pParent)
{

}

CJogSet::~CJogSet()
{
}

void CJogSet::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CHECK1, m_Check_X);
	DDX_Control(pDX, IDC_CHECK2, m_Check_Y);
	DDX_Control(pDX, IDC_CHECK3, m_Check_Z);
}


BEGIN_MESSAGE_MAP(CJogSet, CDialog)
	ON_BN_CLICKED(IDOK, &CJogSet::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CJogSet::OnBnClickedCancel)
END_MESSAGE_MAP()


// CJogSet 메시지 처리기입니다.

BOOL CJogSet::OnInitDialog()
{
	CDialog::OnInitDialog();

	initFont();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CJogSet::PostNcDestroy()
{
	( (CSetupTeachDlg*)GetActiveWindow() )->m_pJogSet_ = NULL;
	delete this;
	CDialog::PostNcDestroy();
}

void CJogSet::initFont()
{
	GetDlgItem(IDC_CHECK1)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_CHECK2)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_CHECK3)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_DX)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_DY)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_DZ)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_PNAME)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDOK)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDCANCEL)->GetFont()->GetLogFont(&LogFont);

	LogFont.lfWeight = 700;
	LogFont.lfHeight = 17;

	font.CreateFontIndirect(&LogFont);

	GetDlgItem(IDC_CHECK1)->SetFont(&font);
	GetDlgItem(IDC_CHECK2)->SetFont(&font);
	GetDlgItem(IDC_CHECK3)->SetFont(&font);
	GetDlgItem(IDC_STATIC_DX)->SetFont(&font);
	GetDlgItem(IDC_STATIC_DY)->SetFont(&font);
	GetDlgItem(IDC_STATIC_DZ)->SetFont(&font);
	GetDlgItem(IDC_STATIC_PNAME)->SetFont(&font);
	GetDlgItem(IDOK)->SetFont(&font);
	GetDlgItem(IDCANCEL)->SetFont(&font);
}
void CJogSet::SetPosition(double* fPos)
{
	for(int x=0; x<3; x++)
	{
		fposition[x] = fPos[x];
	}
}

void CJogSet::SetListCtrValue(CString* strTeach)
{
	for(int x=0; x<4; x++){
		fStr[x] = strTeach[x];
	}
}
void CJogSet::OnBnClickedOk()
{
	CSetupTeachDlg* pTeach_ = (CSetupTeachDlg*)pParent_;

	if(IDNO == AfxMessageBox(_T("Do you want to save present input value?\nIf you want it, you have to choice 예(Y), and you have to click Apply button."), MB_YESNO | MB_ICONMASK | MB_APPLMODAL)){
		pTeach_->m_List_Teach.DeleteAllItems();
		pTeach_->CtrTeachDisplay();
	}
	else{
		if(m_Check_X.GetCheck()){
			GetDlgItemText(IDC_STATIC_DX, SaveStr[0]);
		}
		else{
			SaveStr[0] = fStr[1]; 
		}
		if(m_Check_Y.GetCheck()){
			GetDlgItemText(IDC_STATIC_DY, SaveStr[1]);
		}
		else{
			SaveStr[1] = fStr[2]; 
		}
		if(m_Check_Z.GetCheck()){
			GetDlgItemText(IDC_STATIC_DZ, SaveStr[2]);
		}
		else{
			SaveStr[2] = fStr[3];
		}
		pTeach_->SendMessage(WM_SETJOG, 0, 0);
		ShowWindow(SW_HIDE);
	}
}

void CJogSet::OnBnClickedCancel()
{
	ShowWindow(SW_HIDE);
}

void CJogSet::SetJogCtrItem()
{
	CString str;
	for(int x=0; x<4; x++){
		if(fStr[x] != _T(" ")){
			switch(x){
				case 0:
					SetDlgItemText(IDC_STATIC_PNAME, fStr[0]);
					break;
				case 1:
					str.Format(_T("%.3f"), fposition[0]);
					SetDlgItemText(IDC_STATIC_DX, str);
					m_Check_X.SetCheck(TRUE);
					m_Check_X.EnableWindow(TRUE);
					break;
				case 2:
					str.Format(_T("%.3f"), fposition[1]);
					SetDlgItemText(IDC_STATIC_DY, str);
					m_Check_Y.SetCheck(TRUE);
					m_Check_Y.EnableWindow(TRUE);
					break;
				case 3:
					str.Format(_T("%.3f"), fposition[2]);
					SetDlgItemText(IDC_STATIC_DZ, str);
					m_Check_Z.SetCheck(TRUE);
					m_Check_Z.EnableWindow(TRUE);
					break;
			}
		}
		else{
			switch(x){
					case 1:
						str.Format(_T("%.3f"), fposition[0]);
						SetDlgItemText(IDC_STATIC_DX, str);
						m_Check_X.SetCheck(FALSE);
						m_Check_X.EnableWindow(FALSE);
						break;
					case 2:
						str.Format(_T("%.3f"), fposition[1]);
						SetDlgItemText(IDC_STATIC_DY, str);
						m_Check_Y.SetCheck(FALSE);
						m_Check_Y.EnableWindow(FALSE);
						break;
					case 3:
						str.Format(_T("%.3f"), fposition[2]);
						SetDlgItemText(IDC_STATIC_DZ, str);
						m_Check_Z.SetCheck(FALSE);
						m_Check_Z.EnableWindow(FALSE);
						break;
			}			
		}
	}
}

