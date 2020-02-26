#pragma once


// CWorkMainDlg 대화 상자입니다.

class CWorkMainDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CWorkMainDlg)

public:
	CWorkMainDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CWorkMainDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();

	void MainBmpDisplay();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_WORK_MAIN };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	
	HDC dc;
	CDC hDC;
	CRect rect;
	CDC MemDC;
	BITMAP bmpinfo;
	CBitmap* pOldBmp;
	CBitmap m_bitmap;
};
