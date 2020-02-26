#pragma once

#include "afxwin.h"
#include "afxcmn.h"

// SaveLayoutDlg 대화 상자입니다.

class CSaveLayoutDlg : public CDialog
{
	DECLARE_DYNAMIC(CSaveLayoutDlg)

public:
	CSaveLayoutDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSaveLayoutDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_SAVELAYOUT };

	void InsertHeadItemInit();
	void LayoutListUpdate();
	void InitFont();


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()


public:
	CFont      font,bfont;
	LOGFONT    LogFont, LogBtnFont; 

	CString m_SelectedLayoutName;

	int LSavedItem, LSavedSubitem;
	int ComboLayindex;

	//	UINT m_Radio;
//	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnEnSetfocusEditSavelayoutNametitle();
	afx_msg void OnBnClickedOk();
};