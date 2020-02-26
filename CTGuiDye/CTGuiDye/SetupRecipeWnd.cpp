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

	MemDC.RoundRect( (37+AddWidthHeight)*pos1, (37+AddWidthHeight)*pos2, ( (37+AddWidthHeight) *pos1)+35, ( (37+AddWidthHeight) *pos2)+35, 10, 10 );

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

	for(int y=NUMBER_OF_Y-1; y>=0; y--){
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
			
			MemDC.DrawText(str, rect[x][y], DT_CENTER|DT_WORDBREAK );


		}
	}
}