#include "stdafx.h"
#include "CTGuiDye.h"
#include "TopBarWnd.h"


IMPLEMENT_DYNAMIC(CTopBarWnd, CWnd)

CTopBarWnd::CTopBarWnd()
{
	theApp.m_ini = new XIni;
}

CTopBarWnd::~CTopBarWnd()
{
	delete theApp.m_ini;
	theApp.m_ini = NULL;
}

BOOL CTopBarWnd::Create(CWnd* pParent, CRect rect)
{
	return CWnd::Create(NULL, NULL, WS_VISIBLE|WS_CHILD, rect, pParent, 0, 0);
}

BEGIN_MESSAGE_MAP(CTopBarWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CModeGuiWnd 메시지 처리기입니다.


int CTopBarWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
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

	CRect rect;
	GetClientRect(&rect);
	MemDC.FillSolidRect( &rect, RGB( 54, 56, 71 ) );


	pFont_ = new CFont();
	ASSERT(pFont_);
	if(theApp.LanguageSelect == CHN){
		pFont_->CreateFont( 40, 22, 0, FW_BOLD,
			FW_DONTCARE, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			DEFAULT_QUALITY,DEFAULT_PITCH, _T("SimSun") );
	}
	else if( theApp.LanguageSelect == ENG){
		pFont_->CreateFont( 32, 18, 0, FW_EXTRABOLD,
			FW_DONTCARE, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			DEFAULT_QUALITY,DEFAULT_PITCH, _T("Arial") );
	}


	DrawDeviceName();

	return 0;
}

void CTopBarWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	::BitBlt( dc, 0, 0, rect.Width(), rect.Height(), MemDC, 0, 0, SRCCOPY );
}

void CTopBarWnd::DrawDeviceName()
{
	COLORREF clr[] = 
	{
		RGB( 216, 216, 191 ),        // Initial (gray)
		RGB( 255, 127, 0),			 // Stop (orange)
		RGB( 255, 0, 255),			 // To Stop	(Pink)
		RGB( 0, 255, 0 ),		     // Run	(Green)
		RGB( 105, 219, 147),		 // To Run (Light Green)
		RGB( 0, 255, 255),			 // Pause (bluish Green)
		RGB( 255, 0, 0 )			 // Error (Red)
	};

	CRect rect;
	GetClientRect(&rect);
//	MemDC.FillSolidRect( &rect, RGB( 255, 255, 255 ) );

	CFont*    pOldFont = (CFont*)MemDC.SelectObject( pFont_ );
	CRect rt = CRect( rect.left, rect.top+25, rect.right, rect.bottom-20 );
	MemDC.SetBkMode( TRANSPARENT );


	chn = _T("WisePrep Stainer");
//	MemDC.SetTextColor( clr[state] );
	MemDC.SetTextColor( RGB( 255, 255, 255 ) );
	MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );

	MemDC.SelectObject( pOldFont );
	InvalidateRect( rect, FALSE );

}


void CTopBarWnd::OnDestroy()
{
	CWnd::OnDestroy();

	if( pFont_ ){
		delete pFont_;
		pFont_ = NULL;
	}
}
