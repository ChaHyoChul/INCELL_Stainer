#pragma once


// CManualDlg 대화 상자입니다.

class CManualDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CManualDlg)

public:
	CManualDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CManualDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();

	void InitFont();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MANUAL_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();


};
