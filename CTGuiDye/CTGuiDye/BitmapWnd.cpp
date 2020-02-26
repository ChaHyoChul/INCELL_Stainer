// BitmapWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "BitmapWnd.h"


// CBitmapWnd

IMPLEMENT_DYNAMIC(CBitmapWnd, CWnd)

CBitmapWnd::CBitmapWnd()
{
	staticBtn_= 0;
	btnSelected_ = 0;
	bIsUpDownFlag = FALSE;
}

CBitmapWnd::~CBitmapWnd()
{
}


BEGIN_MESSAGE_MAP(CBitmapWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()



// CBitmapWnd 메시지 처리기입니다.



int CBitmapWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	dc = ::GetDC(GetSafeHwnd());
	hDC.Attach(dc);
	GetClientRect(&rect);// 위치 정보 얻어 오기 rect
	//ScreenToClient(&rect);
	MemDC.Attach( ::CreateCompatibleDC(dc) );
	m_Bitmap.Attach( ::CreateCompatibleBitmap( dc, rect.Width(), rect.Height() ) );
	pOldbmp = MemDC.SelectObject( &m_Bitmap );

	MemDC2.Attach(::CreateCompatibleDC(dc));
	HBITMAP hbmp;

	BitmapDisplayOption(hbmp, staticBtn_, btnSelected_);
	StretchDCtoDC(hbmp);
	HDC hdc = hDC.Detach();
	::ReleaseDC( GetSafeHwnd(), hdc );

	return 0;
}

void CBitmapWnd::OnDestroy()
{
	CWnd::OnDestroy();
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

void CBitmapWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	::BitBlt( dc, 0, 0, rect.Width(), rect.Height(), MemDC, 0, 0, SRCCOPY );
}


BOOL CBitmapWnd::Create(CWnd* pParent, CRect &rect)
{
	return CWnd::Create(NULL, NULL, WS_VISIBLE|WS_CHILD, rect, pParent, 0, 0);
}


void CBitmapWnd::BitmapDisplayOption(HBITMAP &hbmp, int btn, int btnSelected)
{

	if( btn == BTN_FIRST){

		switch(btnSelected)
		{
		case START:
			ChangePath(BMP_PATH_START);
			hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
			theApp.btnWndRT[0] = rect;
			//BitmapPathSelected_= BMP_PATH_START;
			break;
		case STOP:
			ChangePath(BMP_PATH_STOP);
			hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
			theApp.btnWndRT[0] = rect;
			//BitmapPathSelected_= BMP_PATH_STOP;
			break;
		case STOPBLINK:
			ChangePath(BMP_PATH_STOPBLINK);
			hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
			theApp.btnWndRT[0] = rect;
			//BitmapPathSelected_= BMP_PATH_STOP;
			break;
		case RESET:
			ChangePath(BMP_PATH_RESET);
			hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
			theApp.btnWndRT[0] = rect;
			//BitmapPathSelected_= BMP_PATH_RESET;
			break;
		}
	}
	else if (btn == BTN_SECOND){
		ChangePath(BMP_PATH_PauseButton);
		hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
		theApp.btnWndRT[1] = rect;
		//BitmapPathSelected_= BMP_PATH_PauseButton;

	}
	else if (btn == BTN_THIRD){
		ChangePath(BMP_PATH_OBackButton);
		hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
		theApp.btnWndRT[2] = rect;
		//BitmapPathSelected_= BMP_PATH_OBackButton;

	}

	
	else if (btn == BTN_WATERSUPPLY){
		ChangePath(BMP_PATH_BTNWATERSUPPLY);
		hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
		theApp.btnWndRT[3] = rect;
		//BitmapPathSelected_= BMP_PATH_BTNSETUP;
	}

	else if (btn == BTN_WATERCLOSE){
		ChangePath(BMP_PATH_BTNWATERCLOSE);
		hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
		theApp.btnWndRT[4] = rect;
		//BitmapPathSelected_= BMP_PATH_BTNSETUP;
	}


	else if (btn == BTN_INIT){
		ChangePath(BMP_PATH_BTNINIT);
		hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
		theApp.btnWndRT[5] = rect;
		//BitmapPathSelected_= BMP_PATH_BTNINIT;
	}
	else if (btn == BTN_RESET){
		ChangePath(BMP_PATH_BTNRESET);
		hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
		theApp.btnWndRT[6] = rect;
		//BitmapPathSelected_= BMP_PATH_BTNRESET;
	}
	else if (btn == BTN_OPER){
		ChangePath(BMP_PATH_BTNOPER);
		hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
		theApp.btnWndRT[7] = rect;
		//BitmapPathSelected_= BMP_PATH_BTNOPER;
	}
	else if (btn == BTN_MANUAL){
		ChangePath(BMP_PATH_BTNMANUAL);
		hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
		theApp.btnWndRT[8] = rect;
		//BitmapPathSelected_= BMP_PATH_BTNMANUAL;
	}
	else if (btn == BTN_SETUP){
		ChangePath(BMP_PATH_BTNSETUP);
		hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
		theApp.btnWndRT[9] = rect;
		//BitmapPathSelected_= BMP_PATH_BTNSETUP;
	}


	else if (btn == BTN_SETTINGS){
		ChangePath(BMP_PATH_BTNSETTINGS);
		hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
		theApp.btnWndRT[10] = rect;
		//BitmapPathSelected_= BMP_PATH_BTNSETUP;
	}
	
		else if (btn == BTN_RECIPELAYOUTCHANGE){
		ChangePath(BMP_PATH_BTNRECIPELAYOUTCHANGE);
		hbmp =(HBITMAP)::SHLoadDIBitmap(BitmapPathSelected_);
		theApp.btnWndRT[11] = rect;
		//BitmapPathSelected_= BMP_PATH_BTNSETUP;
	}
}

void CBitmapWnd::OnLBtnUpDownFunction(int isUpDown, HBITMAP &hbmp, CPoint &point, int btn, int btnSelected )
{
	bIsUpDownFlag = isUpDown;
	if(theApp.btnWndRT[btn].PtInRect(point))
	{
		CString strBmpPath, strBuffer;
		strBmpPath = BitmapPathSelected_;
		if(!bIsUpDownFlag){
			::AfxExtractSubString(strBuffer, strBmpPath, 0,'.');
			strBuffer += _T("D.bmp");
			strBmpPath = strBuffer;
		}


		hbmp =(HBITMAP)::SHLoadDIBitmap(strBmpPath);
		StretchDCtoDC(hbmp);
	}
	if(bIsUpDownFlag){
		::SendMessage(GetParent()->GetSafeHwnd(), (WM_USER+btnSelected) , 0, 0);

	}
}


void CBitmapWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	HBITMAP hbmp;
	OnLBtnUpDownFunction(LBTN_DOWN, hbmp, point, staticBtn_, btnSelected_);
	CWnd::OnLButtonDown(nFlags, point);
}

void CBitmapWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	HBITMAP hbmp;
	OnLBtnUpDownFunction(LBTN_UP, hbmp, point, staticBtn_, btnSelected_);
	CWnd::OnLButtonUp(nFlags, point);
}

void CBitmapWnd::ReDraw(int btn, int btnSelected)
{
	HBITMAP hbmp;
	BitmapDisplayOption(hbmp, btn, btnSelected);
	StretchDCtoDC(hbmp);
}



void CBitmapWnd::StretchDCtoDC(HBITMAP hbmp)
{

	m_Bitmap2.DeleteObject();
	m_Bitmap2.Attach(hbmp);
	m_Bitmap2.GetBitmap( &bmpinfo );
	MemDC2.SelectObject( &m_Bitmap2 );
	::StretchBlt( MemDC, 0, 0, rect.Width(), rect.Height(), MemDC2, 0, 0, bmpinfo.bmWidth, bmpinfo.bmHeight, SRCCOPY );
	Invalidate( FALSE );
}

void CBitmapWnd::ChangePath(LPCTSTR path)
{
	CString str1, str2, str3, str4, str5, str6;
	

	if(theApp.LanguageSelect == CHN)
	{
		AfxExtractSubString(str1, path, 0, '\\');
		AfxExtractSubString(str2, path, 1, '\\');
		AfxExtractSubString(str3, path, 2, '\\');
		AfxExtractSubString(str4, path, 3, '\\');
		AfxExtractSubString(str5, path, 4, '\\');
		AfxExtractSubString(str6, path, 5, '\\');

		path = str1+_T("\\")+str2+_T("\\")+str3+_T("\\")+str4+_T("\\")+str5+_T("_CHN\\")+str6;
		
	}
	else if(theApp.LanguageSelect == ENG)
	{
		
	}
	else
	{

	}
	BitmapPathSelected_= path;

}