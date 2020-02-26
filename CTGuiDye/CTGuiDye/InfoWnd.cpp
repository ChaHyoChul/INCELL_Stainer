#include "stdafx.h"
#include "CTGuiDye.h"
#include "InfoWnd.h"

IMPLEMENT_DYNAMIC(CInfoWnd, CWnd)

CInfoWnd::CInfoWnd()
{
	theApp.m_ini = new XIni;
}

CInfoWnd::~CInfoWnd()
{
	delete theApp.m_ini;
	theApp.m_ini = NULL;
}

BOOL CInfoWnd::Create(CWnd* pParent, CRect rect)
{
	return CWnd::Create(NULL, NULL, WS_VISIBLE|WS_CHILD, rect, pParent, 0, 0);
}

BEGIN_MESSAGE_MAP(CInfoWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CModeGuiWnd 메시지 처리기입니다.


int CInfoWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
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
	if(theApp.LanguageSelect == CHN){
		pFont_->CreateFont( 25, 22, 0, FW_BOLD,
			FW_DONTCARE, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			DEFAULT_QUALITY,DEFAULT_PITCH, _T("SimSun") );
	}
	else if( theApp.LanguageSelect == ENG){
		pFont_->CreateFont( 15, 10, 0, FW_EXTRABOLD,
			FW_DONTCARE, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			DEFAULT_QUALITY,DEFAULT_PITCH, _T("Arial") );
	}


	DrawRecipeLayoutName();

	return 0;
}

void CInfoWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	::BitBlt( dc, 0, 0, rect.Width(), rect.Height(), MemDC, 0, 0, SRCCOPY );
}

void CInfoWnd::DrawRecipeLayoutName()
{
	CRect rect1;
	GetClientRect(&rect1);
	MemDC.FillSolidRect(&rect1, RGB( 255, 255, 255 ) );
	MemDC.Draw3dRect( &rect1, RGB( 0, 0, 0 ) , RGB( 0, 0, 0 ) );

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

	CRect rect2;
	GetClientRect(&rect2);
//	MemDC.FillSolidRect( &rect, RGB( 255, 255, 255 ) );

	CFont*    pOldFont = (CFont*)MemDC.SelectObject( pFont_ );

	double divideNum = 4;
	
	double topBottomMargin = 10;

	double leftRightMargin = 20;
	double contentsLeftMargin = 20;

	double lineMargin = 0;

	double areaWidth = rect2.Width()-(leftRightMargin*2);

	double areaHeight = rect2.Height()-(topBottomMargin*2);

	double eachLineHeight = areaHeight/4.0;

	double Top[4];

	Top[0] = rect2.top+topBottomMargin;
	Top[1] = rect2.top+(topBottomMargin+eachLineHeight*1)+lineMargin;
	Top[2] = rect2.top+(topBottomMargin+eachLineHeight*2)+lineMargin;
	Top[3] = rect2.top+(topBottomMargin+eachLineHeight*3)+lineMargin;

	CRect rt[4];

	//rt[0] = CRect( rect.left, Top1, rect.right, Top1+eachLineHeight );
	//rt[1] = CRect( rect.left, Top2, rect.right, Top2+eachLineHeight );
	//rt[2] = CRect( rect.left, Top3, rect.right, Top3+eachLineHeight );
	//rt[3] = CRect( rect.left, Top4, rect.right, Top4+eachLineHeight );

	MemDC.SetBkMode( TRANSPARENT );

	CString str[4];

	str[0] = _T("Recipe");
	str[1] = theApp.strRcp;
	str[2] = _T("Layout");
	str[3] = theApp.strLay;

	for(int i = 0 ; i < 4 ; i++)
	{
		rt[i] = CRect( 
			( (i%2)==0 )? (rect.left + leftRightMargin) : (rect.left+leftRightMargin + contentsLeftMargin)
		, Top[i]
		, rect.right-leftRightMargin	
		, Top[i]+eachLineHeight );

		MemDC.SetTextColor( RGB( 0, 0, 0 ) );

		MemDC.DrawText( str[i], &rt[i], DT_LEFT|DT_WORDBREAK );
	}

	MemDC.SelectObject( pOldFont );
			
	InvalidateRect( rect, FALSE );
}


void CInfoWnd::OnDestroy()
{
	CWnd::OnDestroy();

	if( pFont_ ){
		delete pFont_;
		pFont_ = NULL;
	}
}
