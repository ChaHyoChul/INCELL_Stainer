#pragma once
#include "afxcmn.h"
#include "NumPad.h"
#include "JogSet.h"
#include "afxwin.h"


// CSetupTeachDlg 대화 상자입니다.

class CSetupTeachDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupTeachDlg)

public:
	CSetupTeachDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupTeachDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();

	void InitFont();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_SETUP_TEACHDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_List_Teach;
	int iSavedItem, iSavedSubItem;
	CMotion_Ctrl* MotionCtrl;
	UINT m_Radio;
	CNumPad* pNumKey_;
	CJogSet* m_pJogSet_;


	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnNMDblclkListTeach(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickListTeach(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownListTeach(NMHDR *pNMHDR, LRESULT *pResult);
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	void InsertHeaderItemData();
	void CtrTeachDisplay();
	void MotorPos();
	void NumKeyPad();
	void JogSetDlg();

	HWND hwndparent;
	void setparenthwnd(HWND hwnd){hwndparent = hwnd;}

	afx_msg void RadioCtrl(UINT ID);
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnXplus2();
	afx_msg void OnBnClickedBtnXminus2();
	afx_msg void OnBnClickedBtnYplus2();
	afx_msg void OnBnClickedBtnYminus2();
	afx_msg void OnBnClickedBtnZplus2();
	afx_msg void OnBnClickedBtnZminus2();
	afx_msg void OnBnClickedBtnSet();
	afx_msg void OnBnClickedBtnApply();

	afx_msg LRESULT OnNumpad(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnPadCancel(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnSetJog(WPARAM wparam, LPARAM lparam);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CButton m_Demo;
	afx_msg void OnBnClickedCheck1();
	afx_msg void OnBnClickedBtnHold();
	afx_msg void OnBnClickedBtnExit();
	afx_msg void OnBnClickedCheckDemoCont();
	CButton m_Continue;
};
