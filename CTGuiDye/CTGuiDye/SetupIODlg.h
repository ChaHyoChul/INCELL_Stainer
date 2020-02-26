#pragma once
#include "afxcmn.h"


// CSetupIODlg 대화 상자입니다.

class CSetupIODlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupIODlg)

public:
	CSetupIODlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupIODlg();

	virtual void StartPageWork();
	virtual void StopPageWork();

	void InitListCtrl();
	void DisplayCtrInput();
	void DisplayCtrOutput();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_SETUP_IODLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_List_input;
	CListCtrl m_List_output;
	CMotion_Ctrl* MotionCtr;

	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnNMDblclkListOutput(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
