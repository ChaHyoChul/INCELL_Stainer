// MessageYNEx.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "MessageYNEx.h"


// CMessageYNEx 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMessageYNEx, CDialog)

CMessageYNEx::CMessageYNEx(CWnd* pParent /*=NULL*/)
	: CDialog(CMessageYNEx::IDD, pParent)
{
	m_StrMessageYNEx = _T("");
}

CMessageYNEx::~CMessageYNEx()
{
}

void CMessageYNEx::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CMessageYNEx, CDialog)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDOK, &CMessageYNEx::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CMessageYNEx::OnBnClickedNo)
END_MESSAGE_MAP()

HBRUSH CMessageYNEx::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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


BOOL CMessageYNEx::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	chnText();
	initFont();

	return TRUE;  // return TRUE unless you set the focus to a control
}

void CMessageYNEx::chnText()
{
	GetDlgItem(IDC_STATIC_MESSAGEYNEX)->SetWindowText(m_StrMessageYNEx);

	//chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("IDOK"), _T(""));
	//GetDlgItem(IDOK)->SetWindowText(chn);

	//chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("IDCANCEL"), _T(""));
	//GetDlgItem(IDCANCEL)->SetWindowText(chn);

//	m_Static_MessageYN.SetWindowText( theApp.Message_YN );

}

void CMessageYNEx::initFont()
{
	GetDlgItem(IDC_STATIC_MESSAGEYNEX)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDOK)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDCANCEL)->GetFont()->GetLogFont(&LogFont);

	LogFont.lfWeight = 700;
	LogFont.lfHeight = 15;

	font.CreateFontIndirect(&LogFont);

	GetDlgItem(IDC_STATIC_MESSAGEYNEX)->SetFont(&font);
	GetDlgItem(IDOK)->SetFont(&font);
	GetDlgItem(IDCANCEL)->SetFont(&font);
}
void CMessageYNEx::OnBnClickedOk()
{
	OnOK();
}

void CMessageYNEx::OnBnClickedNo()
{
	OnCancel();
}

