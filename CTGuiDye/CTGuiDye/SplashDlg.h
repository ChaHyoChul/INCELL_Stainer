#pragma once
#include "afxwin.h"



// CSplashDlg 대화 상자입니다.

class CSplashDlg : public CDialog
{
	DECLARE_DYNAMIC(CSplashDlg)

	int nStep_;
	
	void doStart();

public:
	CSplashDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSplashDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_SPLASH_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();

	static CSplashDlg* PSPLASH_DLG;
	static void START_SPLASH();
	static void STOP_SPLASH();
	void DisplayMessage(CString str);
	void SplashDisplay();

	HDC dc;
	CDC hDC;
	CRect rect;
	CDC MemDC;
	BITMAP bmpinfo;
	CBitmap* pOldBmp;
	CBitmap m_bitmap;
};
