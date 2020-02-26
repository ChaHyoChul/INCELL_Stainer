// SaveRecipeDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "SaveRecipeDlg.h"

#include "VirtualKeyBoardDlg.h"
#include "MessageDlg.h"
#include "SetupRecipeDlg.h"
// CSaveRecipeDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSaveRecipeDlg, CDialog)

CSaveRecipeDlg::CSaveRecipeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSaveRecipeDlg::IDD, pParent)
{
	m_SelectedRecipeName = _T("");
}

CSaveRecipeDlg::~CSaveRecipeDlg()
{
}


void CSaveRecipeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CSaveRecipeDlg, CDialog)

	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDOK, &CSaveRecipeDlg::OnBnClickedOk)
	ON_EN_SETFOCUS(IDC_EDIT_SAVERECIPE, &CSaveRecipeDlg::OnEnSetfocusEditSaverecipe)
END_MESSAGE_MAP()


BOOL CSaveRecipeDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	InitFont();

	GetDlgItem(IDC_EDIT_SAVERECIPE)->SetWindowTextW(m_SelectedRecipeName);
//	m_SelectedLayoutName = _T("");
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

HBRUSH CSaveRecipeDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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


void CSaveRecipeDlg::InitFont()
{

	GetDlgItem(IDC_EDIT_SAVERECIPE)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_SAVERECIPETITLE)->GetFont()->GetLogFont(&LogFont);
	LogFont.lfWeight = 800;
	LogFont.lfHeight = 16;

	LogBtnFont.lfWeight = 600;
	LogBtnFont.lfHeight = 13;


	font.CreateFontIndirect(&LogFont);
	bfont.CreateFontIndirect(&LogBtnFont);

	GetDlgItem(IDC_EDIT_SAVERECIPE)->SetFont(&font);
	GetDlgItem(IDC_STATIC_SAVERECIPETITLE)->SetFont(&font);
}

void CSaveRecipeDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnOK();
}

void CSaveRecipeDlg::OnEnSetfocusEditSaverecipe()
{
	CVirtualKeyBoardDlg dlg;
	theApp.KeyboardIndex_ = 0;
	int ret = dlg.DoModal();
	
	if(ret == IDOK)
	{
		m_SelectedRecipeName = dlg.m_ResultText;
	
		GetDlgItem(IDC_EDIT_SAVERECIPE)->SetWindowTextW(m_SelectedRecipeName);
	}
}
