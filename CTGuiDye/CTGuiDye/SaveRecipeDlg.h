#pragma once

#include "afxwin.h"
#include "afxcmn.h"

// CSaveRecipeDlg 대화 상자입니다.

class CSaveRecipeDlg : public CDialog
{
	DECLARE_DYNAMIC(CSaveRecipeDlg)

public:
	CSaveRecipeDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSaveRecipeDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SAVERECIPE };

	void InsertHeadItemInit();
	void LayoutListUpdate();
	void InitFont();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CFont      font,bfont;
	LOGFONT    LogFont, LogBtnFont; 

	CString m_SelectedRecipeName;


	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	afx_msg void OnEnSetfocusEditSaverecipe();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
