#pragma once

#include "OperGuiWnd.h"


// COperGuiDlg 대화 상자입니다.

class COperGuiDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(COperGuiDlg)

	COperGuiWnd* pOperGuiWnd_;

	void initOperWnd();
	void deleteOperWnd();

public:
	COperGuiDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~COperGuiDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();

	void initBathDraw();
	void initGuideLineDraw();
	void EraseOperWnd();
	void initSolNameDispaly();
	void EraseCassette(int pos1, int pos2);
	void initCassetteDraw();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_OPER_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	CString LayoutStr;
	CString preSolName;

};
