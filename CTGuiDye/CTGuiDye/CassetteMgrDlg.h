#pragma once
#include "afxcmn.h"


// CCassetteMgrDlg 대화 상자입니다.

class CCassetteMgrDlg : public CDialog
{
	DECLARE_DYNAMIC(CCassetteMgrDlg)
	CWnd* pParent_;

public:
	CCassetteMgrDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CCassetteMgrDlg();


	void InsertHeaderItemData();
	void UpdateCst();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_CSTMGR };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();

	void SetParentWnd(CWnd* pParent) {pParent_ = pParent;}
	virtual BOOL OnInitDialog();
	CListCtrl m_List_Cstmgr;
};
