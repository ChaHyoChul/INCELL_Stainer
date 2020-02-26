#pragma once


// CBitmapWnd

class CBitmapWnd : public CWnd
{
	DECLARE_DYNAMIC(CBitmapWnd)

public:
	CBitmapWnd();
	virtual ~CBitmapWnd();





protected:
	DECLARE_MESSAGE_MAP()

public:


	HDC dc;
	CDC hDC;
	CDC MemDC;  // 출력할 DC 
	CDC MemDC2; // MemDC2(DC)에 Load한 비트맵 정보를 복사하고 MemDC2를 MemDC에 Stretch함

	CDC *pDC;

	CBitmap *pOldbmp;
	CBitmap m_Bitmap;	// 출력될 CBItmap 객체 
	CBitmap m_Bitmap2; // MemDC2에 복사할 비트맵 
	BITMAP bmpinfo;

	CRect rect;

	int staticBtn_; // 절대위치(rect) 기준  버튼 구분 변수
	int btnSelected_; // 같은 Wnd에서 표시 비트맵 결정 변수
	CRect btnRect_[20]; // 각 윈도우 객체의 rect좌표 저장 변수 

	CString BitmapPathSelected_;
	BOOL bIsUpDownFlag;


	BOOL Create( CWnd* pParent, CRect &rect ); // 윈도우 생성 함수
	void ReDraw(int btn, int btnSelected);	//Dlg에 윈도우를 다시 그리는 함수 
	void StretchDCtoDC(HBITMAP hbmp);			//다시 그리기 모듈 
	void BitmapDisplayOption(HBITMAP &hbmp, int btn, int btnSelected);//(int btn, int btnSelected, LPCTSTR BitmapPath);
	void OnLBtnUpDownFunction(int isUpDown, HBITMAP &hbmp, CPoint &point, int btn, int btnSelected );

	void ChangePath(LPCTSTR path);

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
};


