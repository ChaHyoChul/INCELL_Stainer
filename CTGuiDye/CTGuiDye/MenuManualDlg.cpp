// MenuManualDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "MenuManualDlg.h"


// CMenuManualDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CMenuManualDlg, CDialogListPage)

CMenuManualDlg::CMenuManualDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CMenuManualDlg::IDD, pParent)
{

}

CMenuManualDlg::~CMenuManualDlg()
{
}

void CMenuManualDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_MBACK, m_btn_mback);
}

void CMenuManualDlg::StartPageWork()
{

}

void CMenuManualDlg::StopPageWork()
{

}

BEGIN_MESSAGE_MAP(CMenuManualDlg, CDialogListPage)
	ON_BN_CLICKED(IDC_BTN_MBACK, &CMenuManualDlg::OnBnClickedBtnMback)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CMenuManualDlg 메시지 처리기입니다.

void CMenuManualDlg::OnBnClickedBtnMback()
{
	::SendMessage(GetParent()->GetSafeHwnd(), WM_MBACK, 0, 0);
}

HBRUSH CMenuManualDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

BOOL CMenuManualDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	//BtnShapeInit();
	InitFont();
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CMenuManualDlg::BtnShapeInit()
{
	m_btn_mback.LoadBitmaps(IDB_BITMAP_BACK, IDB_BITMAP_BACKD, NULL, NULL);
	m_btn_mback.SizeToContent();
}

void CMenuManualDlg::InitFont()
{
	static CFont     font;
	LOGFONT          LogFont;

	GetDlgItem(IDC_BTN_MBACK)->GetFont()->GetLogFont(&LogFont);

	LogFont.lfWeight = 600;
	LogFont.lfHeight = 17;

	font.CreateFontIndirect(&LogFont);

	GetDlgItem(IDC_BTN_MBACK)->SetFont(&font);

}
