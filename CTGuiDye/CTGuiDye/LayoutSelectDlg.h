#pragma once

#include "afxwin.h"
#include "afxcmn.h"

// CLayoutSelectDlg 대화 상자입니다.

class CLayoutSelectDlg : public CDialog
{
	DECLARE_DYNAMIC(CLayoutSelectDlg)

public:
	CLayoutSelectDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CLayoutSelectDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_LAYOUTSELECT };

	virtual void StartPageWork();
	virtual void StopPageWork();

	void InsertHeadItemInit();
	void LayoutListUpdate();
	void InitFont();


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	CFont      font, bfont;
	LOGFONT    LogFont, LogBtnFont; 

	CLayout* m_pLayout;
	CLayoutMgr* m_pLayoutMgr;
	CListCtrl m_List_LayoutSelect;

	int LSavedItem, LSavedSubitem;
	int LayoutListIndex;

	int iMaxCount;


//	afx_msg void OnBnClickedOk();
//	afx_msg void OnBnClickedCancel();
//	virtual BOOL OnInitDialog();
//	afx_msg void RadioCtrl(UINT ID);



	CString chn;
//	void MultiLangText();

//	UINT m_Radio;
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnLvnKeydownListLayoutselect(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickListLayoutselect(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedButtonLayoutselectup();
	afx_msg void OnBnClickedButtonLayoutselectdown();
	afx_msg void OnBnClickedOk();
};