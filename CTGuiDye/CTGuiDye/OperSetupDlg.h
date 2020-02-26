#pragma once
#include "afxcmn.h"
#include "afxwin.h"



// COperSetupDlg 대화 상자입니다.

class COperSetupDlg : public CDialog
{
	DECLARE_DYNAMIC(COperSetupDlg)

	CFont     font, sFont;
	LOGFONT   LogFont, sLogFont;

public:
	COperSetupDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~COperSetupDlg();

	void InsertHeaderItemData();
	void RecipeLoad(CString RcpName);
	CString chn;
	void MultiLangText();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_EDIT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedButtonExite();
	afx_msg void OnBnClickedButtonOk();
	afx_msg void OnBnClickedButtonCancel();
	afx_msg void OnNMDblclkListEdit(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickListEdit(NMHDR *pNMHDR, LRESULT *pResult);
	//afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDeltaposSpin1(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDestroy();

	CListCtrl m_List_Edit;
	int ESaveditem, ESavedSubitem;
	CReceipeMgr* m_pRecipeMgrE;
	SharedMem* m_shmem_e;
	CEdit m_Edit_Display;
	int RecipleIndex;
	CStatic m_Static_Display;
	CSpinButtonCtrl m_Spin_con;

};
