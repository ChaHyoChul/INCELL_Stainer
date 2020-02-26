#pragma once
#include "afxwin.h"


// CMessageYNEx 대화 상자입니다.

class CMessageYNEx : public CDialog
{
	DECLARE_DYNAMIC(CMessageYNEx)
	CFont     font;
	LOGFONT   LogFont;
public:
	XIni m_ini;
	CString chn;
	void chnText(void);
public:
	CMessageYNEx(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMessageYNEx();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_MESSAGEYNEX };

	CString m_StrMessageYNEx;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	CStatic m_Static_MessageYN;
	void initFont();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedNo();

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
