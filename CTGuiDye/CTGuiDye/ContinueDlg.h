#pragma once
#include "afxwin.h"


// CContinueDlg 대화 상자입니다.

class CContinueDlg : public CDialog
{
	DECLARE_DYNAMIC(CContinueDlg)

	CFont      font, font2, comboFont, message2Font;
	LOGFONT    LogFont, LogFont2, LogComboFont, LogMessage2Font;

public:
	CContinueDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CContinueDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_CONTINUE };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	void RecipeComboUpdate();

	void SetDropDownHeight(CComboBox* pMyComboBox, int itemsToShow);
	CString GetWorkName(int order);
	CString GetStepNumber(int order);
	CString GetStageNumber(int order);

	CComboBox m_Combo_Rack1;
	CComboBox m_Combo_Rack2;

	int m_nSelRack1;
	int m_nSelRack2;

	int dlgResult;

	afx_msg void OnCbnSelchangeComboContinueRack2();
	afx_msg void OnCbnSelchangeComboContinueRack1();
	afx_msg void OnBnClickedNo();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
