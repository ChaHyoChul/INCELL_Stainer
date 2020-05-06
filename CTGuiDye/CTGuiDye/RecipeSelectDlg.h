#pragma once

#include "afxwin.h"
#include "afxcmn.h"

// CRecipeSelectDlg 대화 상자입니다.

class CRecipeSelectDlg : public CDialog
{
	DECLARE_DYNAMIC(CRecipeSelectDlg)

public:
	CRecipeSelectDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CRecipeSelectDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_RECIPESELECT };

	virtual void StartPageWork();
	virtual void StopPageWork();
	
	void OnDestroy();

	void InsertHeadItemInit();
	void RecipeListUpdate();
	void InitFont();


protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:

	CFont font, bfont;
	LOGFONT	LogFont, LogBtn; 


	int RecipeListIndex;

	CReceipe* m_pRecipe;
	CReceipeMgr* m_pRecipeMgr;
	CListCtrl m_List_RecipeSelect;

	int LSavedItem, LSavedSubitem;
	int ComboLayindex;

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
	afx_msg void OnLvnKeydownListRecipeselect(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickListRecipeselect(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedButtonRecipeselectup();
	afx_msg void OnBnClickedButtonRecipeselectdown();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};