#pragma once
#include "afxwin.h"
#include "NumPad.h"

// CPasswordDlg 대화 상자입니다.

class CPasswordDlg : public CDialog
{
	DECLARE_DYNAMIC(CPasswordDlg)
	CFont      font;
	LOGFONT    LogFont;
	//CWnd* pParent_;
public:
	CPasswordDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CPasswordDlg();

	void NumKeyPad();
	void KeyDisplay(CString num);

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_PASSWORD };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_Edit_PW;
	CString PWstr;
	virtual BOOL OnInitDialog();
	CNumPad* pNumPad_;
	int DotCount;

	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
	afx_msg void OnBnClickedButton3();
	afx_msg void OnBnClickedButton4();
	afx_msg void OnBnClickedButton5();
	afx_msg void OnBnClickedButton6();
	afx_msg void OnBnClickedButton7();
	afx_msg void OnBnClickedButton8();
	afx_msg void OnBnClickedButton9();
	afx_msg void OnBnClickedButton0();
	afx_msg void OnBnClickedButtonBs();

	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	CString m_Edit_Str;
	afx_msg void OnBnClickedButton10();
};
