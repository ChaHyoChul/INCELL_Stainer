// PrcCtrWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "PrcCtrWnd.h"


// CPrcCtrWnd

IMPLEMENT_DYNAMIC(CPrcCtrWnd, CWnd)

CPrcCtrWnd::CPrcCtrWnd()
{

}

CPrcCtrWnd::~CPrcCtrWnd()
{
}

BOOL CPrcCtrWnd::Create(CWnd* pParent, CRect rect)
{
	return CWnd::Create(NULL, NULL, WS_VISIBLE|WS_CHILD, rect, pParent, 0, 0);
}

BEGIN_MESSAGE_MAP(CPrcCtrWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

// CPrcCtrWnd 메시지 처리기입니다.

int CPrcCtrWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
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

	return 0;
}

HBRUSH CPrcCtrWnd::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CWnd::OnCtlColor(pDC, pWnd, nCtlColor);

	// 다이얼로그 배경은 흰색으로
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

void CPrcCtrWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	::BitBlt( dc, 0, 0, rect.Width(), rect.Height(), MemDC, 0, 0, SRCCOPY );

}

void CPrcCtrWnd::ControlStateDraw(int state)
{
	COLORREF clr[] = 
	{
		RGB( 192, 192, 192 ),		// Not Connection
		RGB( 142, 35, 107),		// Not Ready (purple)
		RGB( 50, 50, 205),		// Ready (blue)
		RGB( 0, 255, 0),		// Run (Green)
		RGB( 255, 0, 0)			// Error (Red)
	};

	CRect rect;
	GetClientRect(&rect);
	MemDC.FillSolidRect( &rect, clr[state] );
	InvalidateRect( rect, FALSE );
	
}

void CPrcCtrWnd::UpdateCtrState()
{
	ControlStateDraw( (int)(SharedMem::Instance()->GetRunningInfo()->nctrl_State) );
}