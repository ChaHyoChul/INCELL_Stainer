#pragma once
#include "afxwin.h"
#include "ModeGuiWnd.h"
#include "PrcCtrWnd.h"


// CTitleBarDlg 대화 상자입니다.

class CTitleBarDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CTitleBarDlg)

	CModeGuiWnd* pModeGuiWnd_;
 	CPrcCtrWnd* pPrcCtrWnd_;
 
	void initWnd();
	void deleteWnd();

public:
	CTitleBarDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CTitleBarDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();

	void TitleComboUpdate();
	void InitFont();
	void BtnShapeInit();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_TITLEBAR_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnCbnSelchangeComboTitle();
	afx_msg void OnBnClickedBtnEmg();
	afx_msg void OnBnClickedBtnReset();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();

	CComboBox m_Combo_Title;
	CString strRecipeName;
	CReceipeMgr* m_pRcpMgr_s;
	CBitmapButton m_btn_emg;
	CBitmapButton m_btn_reset;
};
