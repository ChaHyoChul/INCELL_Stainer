// SaveLayoutDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "SaveLayoutDlg.h"

#include "VirtualKeyBoardDlg.h"
#include "MessageDlg.h"
#include "SetupLayoutDlg.h"


// SaveLayoutDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSaveLayoutDlg, CDialog)

CSaveLayoutDlg::CSaveLayoutDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSaveLayoutDlg::IDD, pParent)
{

	m_SelectedLayoutName = _T("");

}

CSaveLayoutDlg::~CSaveLayoutDlg()
{
}

void CSaveLayoutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}



BEGIN_MESSAGE_MAP(CSaveLayoutDlg, CDialog)
	ON_WM_CTLCOLOR()
	ON_EN_SETFOCUS(IDC_EDIT_SAVELAYOUT_NAMETITLE, &CSaveLayoutDlg::OnEnSetfocusEditSavelayoutNametitle)
	ON_BN_CLICKED(IDOK, &CSaveLayoutDlg::OnBnClickedOk)
END_MESSAGE_MAP()



// CSetupLayoutDlg 메시지 처리기입니다.
BOOL CSaveLayoutDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	InitFont();
	GetDlgItem(IDC_EDIT_SAVELAYOUT_NAMETITLE)->SetWindowTextW(m_SelectedLayoutName);
//	m_SelectedLayoutName = _T("");
	
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
HBRUSH CSaveLayoutDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

void CSaveLayoutDlg::InitFont()
{

	GetDlgItem(IDC_EDIT_SAVELAYOUT_NAMETITLE)->GetFont()->GetLogFont(&LogFont);

	LogFont.lfWeight = 800;
	LogFont.lfHeight = 16;

	LogBtnFont.lfWeight = 600;
	LogBtnFont.lfHeight = 13;


	font.CreateFontIndirect(&LogFont);
	bfont.CreateFontIndirect(&LogBtnFont);

	GetDlgItem(IDC_EDIT_SAVELAYOUT_NAMETITLE)->SetFont(&font);

}


void CSaveLayoutDlg::OnEnSetfocusEditSavelayoutNametitle()
{
	CVirtualKeyBoardDlg dlg;
	theApp.KeyboardIndex_ = 0;
	int ret = dlg.DoModal();
	
	if(ret == IDOK)
	{
		m_SelectedLayoutName = dlg.m_ResultText;
	
		GetDlgItem(IDC_EDIT_SAVELAYOUT_NAMETITLE)->SetWindowTextW(m_SelectedLayoutName);
	}
}

void CSaveLayoutDlg::OnBnClickedOk()
{
	OnOK();
}
