// ModeGuiWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "ModeGuiWnd.h"


// CModeGuiWnd

IMPLEMENT_DYNAMIC(CModeGuiWnd, CWnd)

CModeGuiWnd::CModeGuiWnd()
{
	theApp.m_ini = new XIni;
}

CModeGuiWnd::~CModeGuiWnd()
{
	delete theApp.m_ini;
	theApp.m_ini = NULL;
}

BOOL CModeGuiWnd::Create(CWnd* pParent, CRect rect)
{
	return CWnd::Create(NULL, NULL, WS_VISIBLE|WS_CHILD, rect, pParent, 0, 0);
}

BEGIN_MESSAGE_MAP(CModeGuiWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CModeGuiWnd 메시지 처리기입니다.


int CModeGuiWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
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
		pFont_->CreateFont( 40, 22, 0, FW_BOLD,
			FW_DONTCARE, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			DEFAULT_QUALITY,DEFAULT_PITCH, _T("SimSun") );
	}
	else if( theApp.LanguageSelect == ENG){
		pFont_->CreateFont( 32, 18, 0, FW_BOLD,
			FW_DONTCARE, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			DEFAULT_QUALITY,DEFAULT_PITCH, _T("Times New Roman") );
	}
	return 0;
}

void CModeGuiWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting

	::BitBlt( dc, 0, 0, rect.Width(), rect.Height(), MemDC, 0, 0, SRCCOPY );
}

void CModeGuiWnd::ModeStateDraw(int state)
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
	MemDC.FillSolidRect( &rect, RGB( 0, 0, 0 ) );

	CFont*    pOldFont = (CFont*)MemDC.SelectObject( pFont_ );
	CRect rt = CRect( rect.left, rect.top+20, rect.right, rect.bottom-20 );
	MemDC.SetBkMode( TRANSPARENT );

// 	BOOL ret1=FALSE;
// 	ret1 = m_ini.Open(INI_CHINESE_PATH);
	
	if(theApp.LanguageSelect == ENG){
		 m_ini.Open(INI_ENGLISH_PATH);
	}
	else if(theApp.LanguageSelect == CHN){
		 m_ini.Open(INI_CHINESE_PATH);
	}

	if(state == 0){
		chn = m_ini.GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_INIT"), _T(""));
		MemDC.SetTextColor( clr[state] );
		MemDC.DrawText(chn, &rt, DT_CENTER|DT_WORDBREAK );
	}
	else if( state == 1 ){
		chn = m_ini.GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_STOP"), _T(""));
		MemDC.SetTextColor( clr[state] );
		MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );
	}
	else if( state == 2 ){
		chn = m_ini.GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_TOSTOP"), _T(""));
		MemDC.SetTextColor( clr[state] );
		MemDC.DrawText( chn, CRect( rect.left, rect.top, rect.right, rect.bottom ), DT_CENTER|DT_WORDBREAK );
	}
	else if( state == 3 ){
		chn = m_ini.GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_RUN"), _T(""));
		MemDC.SetTextColor( clr[state] );
		MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );
	}
	else if( state == 4 ){
		chn = m_ini.GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_TORUN"), _T(""));
		MemDC.SetTextColor( clr[state] );
		MemDC.DrawText( chn, CRect( rect.left, rect.top, rect.right, rect.bottom ), DT_CENTER|DT_WORDBREAK );
	}
	else if( state == 5 ){
		chn = m_ini.GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_PAUSE"), _T(""));
		MemDC.SetTextColor( clr[state] );
		MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );
	}
	else if( state == 6 ){
		chn = m_ini.GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_ERROR"), _T(""));
		MemDC.SetTextColor( clr[state] );
		MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );
	}
	else if( state == 7 ){
		chn = m_ini.GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_ROTATE"), _T(""));
		MemDC.SetTextColor( clr[state] );
		MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );
	}
	else if( state == 8 ){
		chn = m_ini.GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_CLEAN"), _T(""));
		MemDC.SetTextColor( clr[state] );
		MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );
	}
	MemDC.SelectObject( pOldFont );
	InvalidateRect( rect, FALSE );

// 	if(theApp.LanguageSelect == ENG){
// 		theApp.m_ini->Open(INI_ENGLISH_PATH);
// 	}
// 	else if(theApp.LanguageSelect == CHN){
// 		theApp.m_ini->Open(INI_CHINESE_PATH);
// 	}
// 
// 
// 	if(state == 0){
// 		chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_INIT"), _T(""));
// 		MemDC.SetTextColor( clr[state] );
// 		MemDC.DrawText(chn, &rt, DT_CENTER|DT_WORDBREAK );
// 	}
// 	else if( state == 1 ){
// 		chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_STOP"), _T(""));
// 		MemDC.SetTextColor( clr[state] );
// 		MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );
// 	}
// 	else if( state == 2 ){
// 		chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_TOSTOP"), _T(""));
// 		MemDC.SetTextColor( clr[state] );
// 		MemDC.DrawText( chn, CRect( rect.left, rect.top, rect.right, rect.bottom ), DT_CENTER|DT_WORDBREAK );
// 	}
// 	else if( state == 3 ){
// 		chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_RUN"), _T(""));
// 		MemDC.SetTextColor( clr[state] );
// 		MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );
// 	}
// 	else if( state == 4 ){
// 		chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_TORUN"), _T(""));
// 		MemDC.SetTextColor( clr[state] );
// 		MemDC.DrawText( chn, CRect( rect.left, rect.top, rect.right, rect.bottom ), DT_CENTER|DT_WORDBREAK );
// 	}
// 	else if( state == 5 ){
// 		chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_PAUSE"), _T(""));
// 		MemDC.SetTextColor( clr[state] );
// 		MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );
// 	}
// 	else if( state == 6 ){
// 		chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_ERROR"), _T(""));
// 		MemDC.SetTextColor( clr[state] );
// 		MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );
// 	}
// 	else if( state == 7 ){
// 		chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_ROTATE"), _T(""));
// 		MemDC.SetTextColor( clr[state] );
// 		MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );
// 	}
// 	else if( state == 8 ){
// 		chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("STR_MODE_CLEAN"), _T(""));
// 		MemDC.SetTextColor( clr[state] );
// 		MemDC.DrawText( chn, &rt, DT_CENTER|DT_WORDBREAK );
// 	}
// 	MemDC.SelectObject( pOldFont );
// 	InvalidateRect( rect, FALSE );
}

void CModeGuiWnd::UpdateUIState()
{
	ModeStateDraw( (int)(SharedMem::Instance()->GetRunningInfo()->rthread_State) );
}
void CModeGuiWnd::OnDestroy()
{
	CWnd::OnDestroy();

	if( pFont_ ){
		delete pFont_;
		pFont_ = NULL;
	}
}
