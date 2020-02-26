#pragma once
#include "afxwin.h"


// CMessageDlg 대화 상자입니다.

class CMessageDlg : public CDialog
{
	DECLARE_DYNAMIC(CMessageDlg)
	CFont      font;
	LOGFONT    LogFont;

public:
	CMessageDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMessageDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_MESSAGE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();

	CStatic m_Static_message;

	void initFont();

	CString chn;
	void MultiLangText();

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
