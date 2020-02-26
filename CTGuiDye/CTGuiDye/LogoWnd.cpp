// LogoWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "LogoWnd.h"


// CLogoWnd

IMPLEMENT_DYNAMIC(CLogoWnd, CWnd)

CLogoWnd::CLogoWnd()
{

}

CLogoWnd::~CLogoWnd()
{
}

BOOL CLogoWnd::Create(CWnd* pParent, CRect rect)
{
	return CWnd::Create(NULL, NULL, WS_VISIBLE|WS_CHILD, rect, pParent, 0, 0);
}

BEGIN_MESSAGE_MAP(CLogoWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CLogoWnd 메시지 처리기입니다.



int CLogoWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	return 0;
}

void CLogoWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	GetClientRect(&rect);
	::StretchBlt( dc, 0, 0, rect.Width(), rect.Height(), MemDC, 0, 0, bmpinfo.bmWidth, bmpinfo.bmHeight, SRCCOPY );
}

void CLogoWnd::LogoBmpDraw()
{
	dc = ::GetDC( GetSafeHwnd() );
	hDC.Attach(dc);

	GetClientRect(&rect);	

	MemDC.Attach( ::CreateCompatibleDC(dc) );
	HBITMAP hbmp;
	if(theApp.LanguageSelect == CHN){
		hbmp =(HBITMAP)::SHLoadDIBitmap(BMP_PATH_LOGO_CHN);
	}
	else if(theApp.LanguageSelect == ENG)
	{
		hbmp =(HBITMAP)::SHLoadDIBitmap(BMP_PATH_LOGO);
	}
	m_bitmap.Attach(hbmp);
	//m_bitmap.Attach( ::LoadBitmap(theApp.m_hInstance, MAKEINTRESOURCE(IDB_BITMAP_LOGO)) );
	m_bitmap.GetBitmap(&bmpinfo);
	pOldBmp = MemDC.SelectObject(&m_bitmap);

	Invalidate( FALSE );

	m_bitmap.DeleteObject();

	HDC hdc = hDC.Detach();
	::ReleaseDC(GetSafeHwnd(), hdc);
}