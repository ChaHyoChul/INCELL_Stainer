// WorkMainDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "WorkMainDlg.h"


// CWorkMainDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CWorkMainDlg, CDialogListPage)

CWorkMainDlg::CWorkMainDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CWorkMainDlg::IDD, pParent)
{

}

CWorkMainDlg::~CWorkMainDlg()
{
}

void CWorkMainDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
}

void CWorkMainDlg::StartPageWork()
{

}

void CWorkMainDlg::StopPageWork()
{

}

BEGIN_MESSAGE_MAP(CWorkMainDlg, CDialogListPage)
	ON_WM_DESTROY()
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CWorkMainDlg 메시지 처리기입니다.

BOOL CWorkMainDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

// 	m_bitmap.LoadBitmap(IDB_BITMAP_MAIN);
	MainBmpDisplay();


	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CWorkMainDlg::OnDestroy()
{
	CDialogListPage::OnDestroy();
	
	DeleteObject( m_bitmap.Detach() );
	MemDC.SelectObject(pOldBmp);
	MemDC.DeleteDC();
}

void CWorkMainDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	GetClientRect(&rect);
	//dc.StretchBlt( 0, 0, rect.Width(), rect.Height(), &MemDC, 0, 0,  bmpinfo.bmWidth, bmpinfo.bmHeight, SRCCOPY );
 	::StretchBlt( dc, 0, 0, rect.Width(), rect.Height(), MemDC, 0, 0, bmpinfo.bmWidth, bmpinfo.bmHeight, SRCCOPY );
}

void CWorkMainDlg::MainBmpDisplay()
{
// 	HDC dc;
// 	CDC hDC;
// 	CRect rect;
// 	CDC MemDC;
// 	BITMAP bmpinfo;
// 	CBitmap* pOldBmp;
// 	CBitmap m_bitmap;

    dc = ::GetDC( GetSafeHwnd() );
	hDC.Attach(dc);

	GetClientRect(&rect);	

	MemDC.Attach( ::CreateCompatibleDC(dc) );
	/////////////////////////////////////////
	HBITMAP hbmp;

	if(theApp.LanguageSelect == CHN){
		hbmp =(HBITMAP)::SHLoadDIBitmap(BMP_PATH_MAIN_CHN);
	}
	else if(theApp.LanguageSelect == ENG)
	{
		hbmp =(HBITMAP)::SHLoadDIBitmap(BMP_PATH_MAIN);
	}
	
	m_bitmap.Attach(hbmp);
	//////////////////////////////////////////////////
	//m_bitmap.Attach( ::LoadBitmap(theApp.m_hInstance, MAKEINTRESOURCE(IDB_BITMAP_MAIN)) );
	
	m_bitmap.GetBitmap(&bmpinfo);
	pOldBmp = MemDC.SelectObject(&m_bitmap);

	Invalidate( FALSE );

	m_bitmap.DeleteObject();

	HDC hdc = hDC.Detach();
	::ReleaseDC(GetSafeHwnd(), hdc);
}

