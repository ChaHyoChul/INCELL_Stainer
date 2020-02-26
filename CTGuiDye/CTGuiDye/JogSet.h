#pragma once
#include "afxwin.h"


// CJogSet 대화 상자입니다.

class CJogSet : public CDialog
{
	DECLARE_DYNAMIC(CJogSet)
	CFont      font;
	LOGFONT    LogFont;
	CWnd* pParent_;
	double fposition[3];
	CString fStr[4];

public:
	CJogSet(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CJogSet();
	virtual void PostNcDestroy( );

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_JOGSET };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	void SetJogParentWnd( CWnd* pParent ){ pParent_ = pParent; }
	void SetPosition(double* fPos);
	void SetListCtrValue(CString* strTeach);
	void SetJogCtrItem();
	void initFont();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	CButton m_Check_X;
	CButton m_Check_Y;
	CButton m_Check_Z;
	CString SaveStr[3];
	virtual BOOL OnInitDialog();
};
