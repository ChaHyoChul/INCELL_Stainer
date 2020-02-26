#pragma once
#include "afxwin.h"


// CNumPad 대화 상자입니다.

class CNumPad : public CDialog
{
	DECLARE_DYNAMIC(CNumPad)
	CWnd* pParent_;
	CFont      font;
	LOGFONT    LogFont;

public:
	CNumPad(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CNumPad();

	virtual void PostNcDestroy();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_NUMPAD };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	void SetParentWnd(CWnd* pParent) {pParent_ = pParent;}
	void KeyDisplay(CString num);
	CString m_NumEdit;
	CString str;
	CString RStr;
	CString pwStr;
	int DotCount;
	virtual BOOL OnInitDialog();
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
	afx_msg void OnBnClickedButtonDot();
	afx_msg void OnBnClickedBtnOk();
	afx_msg void OnBnClickedBtnCancel();
	afx_msg void OnBnClickedButton10();
	afx_msg void OnBnClickedBs();
	afx_msg void OnBnClickedButtonBs();
	afx_msg void OnBnClickedBtnMinus();
	CEdit m_Edit;
};
