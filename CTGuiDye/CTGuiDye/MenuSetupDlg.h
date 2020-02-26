#pragma once
#include "afxwin.h"


// CMenuSetupDlg 대화 상자입니다.

class CMenuSetupDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CMenuSetupDlg)

public:
	CMenuSetupDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMenuSetupDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();

	void BtnShapeInit();
	void InitFont();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENUSETUP_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnSback();
	afx_msg void OnBnClickedBtnTeach();
	afx_msg void OnBnClickedBtnIo();
	afx_msg void OnBnClickedBtnRecipe();
	afx_msg void OnBnClickedBtnLayout();
	afx_msg void OnBnClickedBtnSwconfig();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();


	CBitmapButton m_btn_teach;
	CBitmapButton m_btn_io;
	CBitmapButton m_btn_recipe;
	CBitmapButton m_btn_layout;
	CBitmapButton m_btn_sw;
	CBitmapButton m_btn_sback;
};
