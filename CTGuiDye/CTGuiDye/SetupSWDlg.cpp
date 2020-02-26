// SetupSWDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "SetupSWDlg.h"


// CSetupSWDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupSWDlg, CDialogListPage)

CSetupSWDlg::CSetupSWDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupSWDlg::IDD, pParent)
{

}

CSetupSWDlg::~CSetupSWDlg()
{
}

void CSetupSWDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
}

void CSetupSWDlg::StartPageWork()
{

}

void CSetupSWDlg::StopPageWork()
{

}

BEGIN_MESSAGE_MAP(CSetupSWDlg, CDialogListPage)
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CSetupSWDlg 메시지 처리기입니다.

HBRUSH CSetupSWDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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
