// ManualDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "ManualDlg.h"


// CManualDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CManualDlg, CDialogListPage)

CManualDlg::CManualDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CManualDlg::IDD, pParent)
{

}

CManualDlg::~CManualDlg()
{
}

void CManualDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
}

void CManualDlg::StartPageWork()
{

}

void CManualDlg::StopPageWork()
{

}


BEGIN_MESSAGE_MAP(CManualDlg, CDialogListPage)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CManualDlg 메시지 처리기입니다.

BOOL CManualDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	InitFont();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

HBRUSH CManualDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

void CManualDlg::InitFont()
{
	static CFont     font;
	LOGFONT          LogFont;

	GetDlgItem(IDC_BTN_GETPAL)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_PUTPAL)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_GETPP)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_SUCTION)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_MF1)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_MF2)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_FSG)->GetFont()->GetLogFont(&LogFont);


	GetDlgItem(IDC_STATIC_SMEAR)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_BATH)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_BUFFER)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_DIP)->GetFont()->GetLogFont(&LogFont);

	LogFont.lfWeight = 600;
	LogFont.lfHeight = 17;

	font.CreateFontIndirect(&LogFont);
	
	GetDlgItem(IDC_BTN_GETPAL)->SetFont(&font);
	GetDlgItem(IDC_BTN_PUTPAL)->SetFont(&font);
	GetDlgItem(IDC_BTN_GETPP)->SetFont(&font);
	GetDlgItem(IDC_BTN_SUCTION)->SetFont(&font);
	GetDlgItem(IDC_BTN_MF1)->SetFont(&font);
	GetDlgItem(IDC_BTN_MF2)->SetFont(&font);
	GetDlgItem(IDC_BTN_FSG)->SetFont(&font);

	GetDlgItem(IDC_STATIC_SMEAR)->SetFont(&font);
	GetDlgItem(IDC_STATIC_BATH)->SetFont(&font);
	GetDlgItem(IDC_STATIC_BUFFER)->SetFont(&font);
	GetDlgItem(IDC_STATIC_DIP)->SetFont(&font);
}

