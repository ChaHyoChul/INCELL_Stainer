#pragma once
#include "afxwin.h"
#include "NumCstDlg.h"
#include "CassetteMgrDlg.h"


// CMenuOperDlg 대화 상자입니다.

class CMenuOperDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CMenuOperDlg)

public:
	CMenuOperDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMenuOperDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();
	void BtnShapeInit();
	void NumCasDlg();
	void CstMgrDlg();
	void InitFont();
// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENUOPER_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnOback();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBnClickedBtnRun();
	afx_msg void OnBnClickedBtnStop();
	afx_msg void OnBnClickedBtnPause();
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnLoad();

	CBitmapButton m_btn_oback;
	CBitmapButton m_btn_run;
	CBitmapButton m_btn_stop;
	CBitmapButton m_btn_pause;
	CBitmapButton m_btn_load;
	CBitmapButton m_btn_cstmgr;


// 	CNumCstDlg* pNumCst_;
// 	CCassetteMgrDlg* pCstMgr_;


	afx_msg void OnBnClickedBtnCstmgr();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};
