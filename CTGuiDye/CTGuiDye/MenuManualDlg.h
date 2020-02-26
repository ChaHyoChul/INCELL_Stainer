#pragma once
#include "afxwin.h"


// CMenuManualDlg 대화 상자입니다.

class CMenuManualDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CMenuManualDlg)

public:
	CMenuManualDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMenuManualDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();

	void BtnShapeInit();
	void InitFont();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENUMANUAL_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnMback();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CBitmapButton m_btn_mback;
	virtual BOOL OnInitDialog();
};
