#pragma once
#include "afxwin.h"
#include "resource.h"

// CVirtualKeyBoardDlg 대화 상자입니다.

class CVirtualKeyBoardDlg : public CDialog
{
	DECLARE_DYNAMIC(CVirtualKeyBoardDlg)
// 	CWnd* pParent_;
	CFont      font;
	LOGFONT    LogFont;

public:
	CVirtualKeyBoardDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CVirtualKeyBoardDlg();


// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_KEYBOARD };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
//	void SetParentWnd(CWnd* pParent) {pParent_ = pParent;}
	void KeyDisplay(CString num);
	void DisplayBig();
	void DisplaySmall();
	int DotCount;

	afx_msg void OnBnClickedButtonNum1();
	afx_msg void OnBnClickedButtonNum2();
	afx_msg void OnBnClickedButtonNum3();
	afx_msg void OnBnClickedButtonNum4();
	afx_msg void OnBnClickedButtonNum5();
	afx_msg void OnBnClickedButtonNum6();
	afx_msg void OnBnClickedButtonNum7();
	afx_msg void OnBnClickedButtonNum8();
	afx_msg void OnBnClickedButtonNum9();
	afx_msg void OnBnClickedButtonNum0();
	afx_msg void OnBnClickedButtonQ();
	afx_msg void OnBnClickedButtonW();
	afx_msg void OnBnClickedButtonE();
	afx_msg void OnBnClickedButtonR();
	afx_msg void OnBnClickedButtonT();
	afx_msg void OnBnClickedButtonY();
	afx_msg void OnBnClickedButtonU();
	afx_msg void OnBnClickedButtonI();
	afx_msg void OnBnClickedButtonO();
	afx_msg void OnBnClickedButtonP();
	afx_msg void OnBnClickedButtonA();
	afx_msg void OnBnClickedButtonS();
	afx_msg void OnBnClickedButtonD();
	afx_msg void OnBnClickedButtonF();
	afx_msg void OnBnClickedButtonG();
	afx_msg void OnBnClickedButtonH();
	afx_msg void OnBnClickedButtonJ();
	afx_msg void OnBnClickedButtonK();
	afx_msg void OnBnClickedButtonL();
	afx_msg void OnBnClickedButtonZ();
	afx_msg void OnBnClickedButtonX();
	afx_msg void OnBnClickedButtonC();
	afx_msg void OnBnClickedButtonV();
	afx_msg void OnBnClickedButtonB();
	afx_msg void OnBnClickedButtonN();
	afx_msg void OnBnClickedButtonM();
	afx_msg void OnBnClickedButtonDot();
	afx_msg void OnBnClickedButtonEnter();
	afx_msg void OnBnClickedButtonBackspace();
	afx_msg void OnBnClickedButtonShift();
	afx_msg void OnBnClickedButtonSpace();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedButtonMinus();

	CString m_ResultText;
	CString m_Edit_base;
	CString EditText;
	CEdit m_Edit_str;
	CButton m_btn_Alt;
	int altCount;
	int small_, big_;
	afx_msg void OnBnClickedButtonKeyboardclose();
};
