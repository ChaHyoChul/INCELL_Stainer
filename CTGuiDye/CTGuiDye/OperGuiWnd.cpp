// OperGuiWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "OperGuiWnd.h"
#include "OperSetupDlg.h"

#define HORIZONTALLENGTH 78.9
#define VERTICALLENGTH 90
#define BATH_WIDTH 75
#define BATH_HEIGHT 85
#define CASSETTE_WIDTH 75
#define CASSETTE_HEIGHT 85
#define NAME_WIDTH 75
//#define NAME_HEIGHT 35
#define NAME_HEIGHT 45
#define FONT_WIDTH 10
#define FONT_HEIGHT 14

#define LAYOUT_LEFT_MARGIN 0//5+5+5+10+20+10//10+5+10+20+20
#define LAYOUT_TOP_MARGIN 0//10+10+10+20
// COperGuiWnd

IMPLEMENT_DYNAMIC(COperGuiWnd, CWnd)

COperGuiWnd::COperGuiWnd()
{
}

COperGuiWnd::~COperGuiWnd()
{
	DeleteObject( brhBath );
	DeleteObject( brhCassette );
	DeleteObject( penCassette );
	DeleteObject( penGuideLine );
}

BOOL COperGuiWnd::Create(CWnd* pParent, CRect rect)
{
	return CWnd::Create(NULL, NULL, WS_VISIBLE|WS_CHILD, rect, pParent, 0, 0);
}
BEGIN_MESSAGE_MAP(COperGuiWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()

// COperGuiWnd 메시지 처리기입니다.

int COperGuiWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	dc = ::GetDC( GetSafeHwnd() );
	hDC.Attach( dc );

	GetClientRect( &rect );
	
	MemDC.Attach( ::CreateCompatibleDC(dc) );
	m_Bitmap.Attach( ::CreateCompatibleBitmap(dc, rect.Width(), rect.Height() ) );

	pOldbmp = MemDC.SelectObject(&m_Bitmap);
	MemDC.PatBlt(0,0,rect.Width(), rect.Height(), WHITENESS);

	HDC hdc = hDC.Detach();
	::ReleaseDC(GetSafeHwnd(), hdc);

	pFont_ = new CFont();
	ASSERT(pFont_);
//	pFont_->CreateFont( FONT_WIDTH, FONT_HEIGHT, 0, FW_HEAVY,
//		FW_DONTCARE, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
//		DEFAULT_QUALITY,DEFAULT_PITCH, _T("굴림") );
//	pFont_->CreateFont( FONT_HEIGHT, FONT_WIDTH, 0, 0, FW_BOLD,
//		FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
//		DEFAULT_QUALITY,DEFAULT_PITCH, _T("Times New Roman") );
	pFont_->CreateFont( FONT_HEIGHT, FONT_WIDTH, 0, 0, FW_BOLD,
		FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		DEFAULT_QUALITY,DEFAULT_PITCH, _T("Arial") );


	brhBath.CreateSolidBrush( RGB(230, 232, 250) );
	brhCassette.CreateSolidBrush( RGB(0, 0, 156) );
	penCassette.CreatePen( PS_SOLID, 2, RGB(255, 255, 255) );
	penGuideLine.CreatePen( PS_SOLID, 2, RGB(112, 147, 219) );

	return 0;
}

void COperGuiWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	::BitBlt( dc, 0, 0, rect.Width(), rect.Height(), MemDC, 0, 0, SRCCOPY );
}

void COperGuiWnd::BathDraw(int pos1, int pos2)
{
	CRect rt = CRect(HORIZONTALLENGTH*pos1+(LAYOUT_LEFT_MARGIN), (VERTICALLENGTH*pos2)+5+(LAYOUT_TOP_MARGIN), (HORIZONTALLENGTH*pos1+(LAYOUT_LEFT_MARGIN))+BATH_WIDTH, (VERTICALLENGTH*pos2+(LAYOUT_TOP_MARGIN))+BATH_HEIGHT);
	MemDC.FillSolidRect(rt, RGB(255, 255, 255));
	MemDC.Draw3dRect(&rt, RGB(192, 192, 192), RGB(0, 0, 0));
	Invalidate(FALSE);
}


void COperGuiWnd::CassetteDraw(int pos1, int pos2)
{
//	CRect rt = CRect( (HORIZONTALLENGTH*pos1)+3+(LAYOUT_LEFT_MARGIN), (VERTICALLENGTH*pos2)+55+(LAYOUT_TOP_MARGIN), (HORIZONTALLENGTH*pos1+(LAYOUT_LEFT_MARGIN))+CASSETTE_WIDTH, (VERTICALLENGTH*pos2+(LAYOUT_TOP_MARGIN))+CASSETTE_HEIGHT );
	CRect rt = CRect( (HORIZONTALLENGTH*pos1)+1+(LAYOUT_LEFT_MARGIN), (VERTICALLENGTH*pos2+(LAYOUT_TOP_MARGIN))+NAME_HEIGHT+1, (HORIZONTALLENGTH*pos1+(LAYOUT_LEFT_MARGIN))-1+CASSETTE_WIDTH, (VERTICALLENGTH*pos2+(LAYOUT_TOP_MARGIN))-1+CASSETTE_HEIGHT );

	MemDC.FillSolidRect( rt, RGB(0, 255, 0) );
	Invalidate(FALSE);
}

void COperGuiWnd::CassetteDraw(int pos1, int pos2, COLORREF clr)
{
//	CRect rt = CRect( (HORIZONTALLENGTH*pos1)+3+(LAYOUT_LEFT_MARGIN), (VERTICALLENGTH*pos2)+55+(LAYOUT_TOP_MARGIN), (HORIZONTALLENGTH*pos1+(LAYOUT_LEFT_MARGIN))+CASSETTE_WIDTH, (VERTICALLENGTH*pos2+(LAYOUT_TOP_MARGIN))+CASSETTE_HEIGHT );
	CRect rt = CRect( (HORIZONTALLENGTH*pos1)+1+(LAYOUT_LEFT_MARGIN), (VERTICALLENGTH*pos2+(LAYOUT_TOP_MARGIN))+NAME_HEIGHT+1, (HORIZONTALLENGTH*pos1+(LAYOUT_LEFT_MARGIN))-1+CASSETTE_WIDTH, (VERTICALLENGTH*pos2+(LAYOUT_TOP_MARGIN))-1+CASSETTE_HEIGHT );

	MemDC.FillSolidRect( rt, clr );
	Invalidate(FALSE);
}

void COperGuiWnd::SolNameBKDraw(int pos1, int pos2)
{
//    CRect rt = CRect( HORIZONTALLENGTH*pos1+(LAYOUT_LEFT_MARGIN), (VERTICALLENGTH*pos2)+5+(LAYOUT_TOP_MARGIN), (HORIZONTALLENGTH*pos1+(LAYOUT_LEFT_MARGIN))+NAME_WIDTH, (VERTICALLENGTH*pos2+(LAYOUT_TOP_MARGIN))+NAME_HEIGHT );
	CRect rt = CRect( (HORIZONTALLENGTH*pos1)+(LAYOUT_LEFT_MARGIN), (VERTICALLENGTH*pos2+(LAYOUT_TOP_MARGIN))+NAME_HEIGHT+1, (HORIZONTALLENGTH*pos1+(LAYOUT_LEFT_MARGIN))+CASSETTE_WIDTH, (VERTICALLENGTH*pos2+(LAYOUT_TOP_MARGIN))+CASSETTE_HEIGHT );
	//
	MemDC.FillSolidRect(&rt, RGB( 255, 255, 255 ) );
	MemDC.Draw3dRect(&rt, RGB(192, 192, 192), RGB(0, 0, 0));
	Invalidate( FALSE );
}
void COperGuiWnd::SolNameDisplay(int pos1, int pos2)
{
	MemDC.SetBkMode( TRANSPARENT );
	//MemDC.SetBkColor(RGB(255, 255, 255));

	//MemDC.SetBkMode(OPAQUE);


	CString str; // 레이아웃 이름
	str = theApp.strLay;
	
	CRect rt = CRect( (HORIZONTALLENGTH*pos1)+1+(LAYOUT_LEFT_MARGIN), (VERTICALLENGTH*pos2)+10+(LAYOUT_TOP_MARGIN), (HORIZONTALLENGTH*pos1+(LAYOUT_LEFT_MARGIN))-1+NAME_WIDTH, (VERTICALLENGTH*pos2+(LAYOUT_TOP_MARGIN))-1+NAME_HEIGHT );
	CFont*    pOldFont = (CFont*)MemDC.SelectObject( pFont_ );

	MemDC.FillSolidRect(&rt, RGB( 255, 255, 255 ) );

	if(pos1 == 0){
		int x = pos2;
		UINT nFormat = MakeFormat(x);
		MemDC.SetTextColor(RGB(0, 0, 0));
		::DrawText(MemDC.GetSafeHdc(), theApp.m_pLayout->Layout[x].solution_name, theApp.m_pLayout->Layout[x].solution_name.GetLength(), rt, nFormat );	
	}
	else if(pos1 == 1){
		int x = pos2 + 2;
		UINT nFormat = MakeFormat(x);
		MemDC.SetTextColor(RGB(0, 0, 0));
		::DrawText(MemDC.GetSafeHdc(), theApp.m_pLayout->Layout[x].solution_name, theApp.m_pLayout->Layout[x].solution_name.GetLength(), rt, nFormat );	
	}
	else if(pos1 == 2){
		int x = pos2 + 4;
		UINT nFormat = MakeFormat(x);
		MemDC.SetTextColor(RGB(0, 0, 0));
		::DrawText(MemDC.GetSafeHdc(), theApp.m_pLayout->Layout[x].solution_name, theApp.m_pLayout->Layout[x].solution_name.GetLength(), rt, nFormat );	
	}
	else if(pos1 == 3){
		int x = pos2 + 6;
		UINT nFormat = MakeFormat(x);
		MemDC.SetTextColor(RGB(0, 0, 0));
		::DrawText(MemDC.GetSafeHdc(), theApp.m_pLayout->Layout[x].solution_name, theApp.m_pLayout->Layout[x].solution_name.GetLength(), rt, nFormat );	
	}
	else if(pos1 == 4){
		int x = pos2 + 8;
		UINT nFormat = MakeFormat(x);
		MemDC.SetTextColor(RGB(0, 0, 0));
		::DrawText(MemDC.GetSafeHdc(), theApp.m_pLayout->Layout[x].solution_name, theApp.m_pLayout->Layout[x].solution_name.GetLength(), rt, nFormat );	
	}
	else if(pos1 == 5){
		int x = pos2 + 10;
		UINT nFormat = MakeFormat(x);
		MemDC.SetTextColor(RGB(0, 0, 0));
		::DrawText(MemDC.GetSafeHdc(), theApp.m_pLayout->Layout[x].solution_name, theApp.m_pLayout->Layout[x].solution_name.GetLength(), rt, nFormat );	
	}
	else if(pos1 == 6){
		int x = pos2 + 12;
		UINT nFormat = MakeFormat(x);
		MemDC.SetTextColor(RGB(0, 0, 0));
		::DrawText(MemDC.GetSafeHdc(), theApp.m_pLayout->Layout[x].solution_name, theApp.m_pLayout->Layout[x].solution_name.GetLength(), rt, nFormat );	
	}
	else if(pos1 == 7){
		int x = pos2 + 14;
		UINT nFormat = MakeFormat(x);
		MemDC.SetTextColor(RGB(0, 0, 0));
		::DrawText(MemDC.GetSafeHdc(), theApp.m_pLayout->Layout[x].solution_name, theApp.m_pLayout->Layout[x].solution_name.GetLength(), rt, nFormat );	
	}
	else if(pos1 == 8){
		int x = pos2 + 16;
		UINT nFormat = MakeFormat(x);
		MemDC.SetTextColor(RGB(0, 0, 0));
		::DrawText(MemDC.GetSafeHdc(), theApp.m_pLayout->Layout[x].solution_name, theApp.m_pLayout->Layout[x].solution_name.GetLength(), rt, nFormat );	
	}
	else if(pos1 == 9){
		int x = pos2 + 18;
		UINT nFormat = MakeFormat(x);
		MemDC.SetTextColor(RGB(0, 0, 0));
		::DrawText(MemDC.GetSafeHdc(), theApp.m_pLayout->Layout[x].solution_name, theApp.m_pLayout->Layout[x].solution_name.GetLength(), rt, nFormat );	
	}
	Invalidate( FALSE );
}


void COperGuiWnd::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	//COperSetupDlg dlg;

	//CRect rect[6][4] = { CRect(0, 5, 122, 90), CRect(0, 100, 122, 185), CRect(0, 195, 122, 280), CRect(0, 290, 122, 375),
	//	CRect(132, 5, 254, 90), CRect(132, 100, 254, 185), CRect(132, 195, 254, 280), CRect(132, 290, 254, 375),
	//	CRect(264, 5, 386, 90), CRect(264, 100, 386, 185), CRect(264, 195, 386, 280), CRect(264, 290, 386, 375),
	//	CRect(396, 5, 518, 90), CRect(396, 100, 518, 185), CRect(396, 195, 518, 280), CRect(396, 290, 518, 375),
	//	CRect(528, 5, 650, 90), CRect(528, 100, 650, 185), CRect(528, 195, 650, 280), CRect(528, 290, 650, 375),
	//	CRect(660, 5, 782, 90), CRect(660, 100, 782, 185), CRect(660, 195, 782, 280), CRect(660, 290, 782, 375) };

	//for(int x=0; x<6; x++){
	//	for(int y=0; y<4; y++){

	//		if(rect[x][y].PtInRect(point)){
	//			if(rect[x][y]){
	//				theApp.ClickPosition[0] = x;
	//				theApp.ClickPosition[1] = y;
	//			}
	//			dlg.DoModal();	
	//			break;
	//		}	
	//	}
	//}
	CWnd::OnLButtonDblClk(nFlags, point);
}


UINT COperGuiWnd::MakeFormat(int LayoutIndex)
{
	CString strSolution = theApp.m_pLayout->Layout[LayoutIndex].solution_name;
	int spaceIndex = strSolution.Find(_T(" "));

	UINT nFormat = DT_CENTER|DT_VCENTER;
	if(spaceIndex != -1)
	{
		nFormat = DT_CENTER|DT_WORDBREAK;
	}

	return nFormat;
}