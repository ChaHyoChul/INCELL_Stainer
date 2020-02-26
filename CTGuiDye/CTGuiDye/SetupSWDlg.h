#pragma once


// CSetupSWDlg 대화 상자입니다.

class CSetupSWDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupSWDlg)

public:
	CSetupSWDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupSWDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_SETUP_SWDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
