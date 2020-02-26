#pragma once
#include "afxwin.h"
#include "afxcmn.h"


// CSetupLayoutDlg 대화 상자입니다.
static CRITICAL_SECTION LayoutDlgSync;

static CRITICAL_SECTION LayoutLoadSync;
static bool LayoutLoadLock;
static bool InitLayoutLock;

class CSetupLayoutDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupLayoutDlg)

public:
	CSetupLayoutDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupLayoutDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();

	void InsertHeadItemInit();
	void LayoutComboUpdate();
	void LayoutLoad();
	void LayoutLoad(CString layoutname);
	void InitFont();
	void inputName();
	void inputLayout();
	void initLayout();
	void initLayout( CString selectedLayoutName_ );

	void initLayoutSelect( CString selectedLayoutName_);

	void deleteLayName();

	void LayoutClear();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_SETUP_LAYOUTDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnNMDblclkListLayout(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickListLayout(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownListLayout(NMHDR *pNMHDR, LRESULT *pResult);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnCbnSelchangeComboLayout();
	afx_msg void OnBnClickedBtnLaysave();
	afx_msg void OnBnClickedBtnLaydel();
	
	CString SelectedLayoutName;

	CComboBox m_Combo_Layout;
	CLayout* m_pLayout_s;
	CLayoutMgr* m_pLayoutMgr_s;
	CListCtrl m_List_Layout;
	CString LaySolution[24];
	int LSavedItem, LSavedSubitem;
	int ComboLayindex;

	afx_msg void OnBnClickedBtnLkeyboard();
	afx_msg void OnBnClickedButtonLayoutdel();
	afx_msg void OnBnClickedButtonAddlayout();
	afx_msg void OnBnClickedButtonLayoutname();
};
