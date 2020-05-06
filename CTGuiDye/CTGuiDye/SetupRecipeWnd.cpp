// SetupRecipeWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "SetupRecipeWnd.h"


#define NUMBER_OF_X 10

#define NUMBER_OF_Y 2

#define AddWidthHeight 5.5
// CSetupRecipeWnd

IMPLEMENT_DYNAMIC(CSetupRecipeWnd, CWnd)

CSetupRecipeWnd::CSetupRecipeWnd()
{

}

CSetupRecipeWnd::~CSetupRecipeWnd()
{

}
BOOL CSetupRecipeWnd::Create(CWnd* pParent, CRect rect)
{
	return CWnd::Create(NULL, NULL, WS_VISIBLE|WS_CHILD, rect, pParent, 0, 0);
}

BEGIN_MESSAGE_MAP(CSetupRecipeWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CSetupRecipeWnd 메시지 처리기입니다.



int CSetupRecipeWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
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
		pFont_->CreateFont( 15, 10, 0, 0, FW_BOLD,
			FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			DEFAULT_QUALITY,DEFAULT_PITCH, _T("SimSun") );
	}
	else if( theApp.LanguageSelect == ENG){
		pFont_->CreateFont( 10, 0, 0, 0, FW_HEAVY,
			FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			DEFAULT_QUALITY,DEFAULT_PITCH, _T("Arial") );
	}

	return 0;
}

void CSetupRecipeWnd::OnPaint()
{
 	CPaintDC dc(this); // device context for painting

	::BitBlt( dc, 0, 0, rect.Width(), rect.Height(), MemDC, 0, 0, SRCCOPY );

}

void CSetupRecipeWnd::StageDraw(int pos1, int pos2)
{
	CBrush brush, *oldBrush;
	brush.CreateSolidBrush( RGB(230, 232, 250) );
	oldBrush = MemDC.SelectObject(&brush);

	MemDC.RoundRect( (43+AddWidthHeight)*pos1, (51+AddWidthHeight)*pos2, ( (43+AddWidthHeight) *pos1)+42, ( (51+AddWidthHeight) *pos2)+50, 10, 10 );

	MemDC.SelectObject(oldBrush);
	brush.DeleteObject();
}

void CSetupRecipeWnd::StageNumber()
{
	MemDC.SetBkMode( TRANSPARENT );

	int i = 0;
	int cvti=0;
	CString str;
	CRect rect[10][2];

	for(int y=NUMBER_OF_Y; y>=0; y--){
		for(int x=0; x<NUMBER_OF_X; x++){
			i++;
			cvti = i;
			
			if(y==0)
			{
				cvti = (NUMBER_OF_X*NUMBER_OF_Y) - x;
			}


			str.Format(_T("0%d"), cvti);
			if(cvti > 9){
				str.Format(_T("%d"), cvti);
			}



			rect[x][y] = CRect( ( (37+AddWidthHeight)*x)+10, ( (37+AddWidthHeight)*y)+10, ( (37+AddWidthHeight)*x)+25, ( (37+AddWidthHeight)*y)+25);
			
			MemDC.DrawText(str, rect[x][y], DT_CENTER|DT_VCENTER|DT_WORDBREAK );


		}
	}

	Invalidate( FALSE );
}

void CSetupRecipeWnd::StageNumber(CString* LayoutList)
{
	MemDC.SetBkMode( TRANSPARENT );


	int i = 0;
	int cvti=0;
	int index = 0;
	CString str;
	CRect rect[10][2];

	CFont*    pOldFont = (CFont*)MemDC.SelectObject( pFont_ );

	for(int y=NUMBER_OF_Y - 1; y>=0; y--){
		for(int x=0; x<NUMBER_OF_X; x++){
			i++;
			cvti = i;
			index = y + 2*x;
			
			if(y==0)
			{
				cvti = (NUMBER_OF_X*NUMBER_OF_Y) - x;
			}


			str.Format(_T("0%d\n%s"), cvti, LayoutList[index]);
			
			if(cvti > 9){
				str.Format(_T("%d\n%s"), cvti, LayoutList[index]);
				

			}



			rect[x][y] = CRect( ( (43+AddWidthHeight)*x), ( (51+AddWidthHeight)*y), ( (43+AddWidthHeight)*x)+42, ( (51+AddWidthHeight)*y)+50);
			
			MemDC.DrawText(str, rect[x][y], DT_CENTER|DT_WORDBREAK );
		}
	}
	
	MemDC.SelectObject( pOldFont );
	Invalidate( FALSE );
}