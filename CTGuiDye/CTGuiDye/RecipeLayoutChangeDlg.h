#pragma once


// CRecipeLayoutChangeDlg 대화 상자입니다.

class CRecipeLayoutChangeDlg : public CDialog
{
	DECLARE_DYNAMIC(CRecipeLayoutChangeDlg)

public:
	CRecipeLayoutChangeDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CRecipeLayoutChangeDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_RECIPELAYOUTCHANGE };

public:
	int getCurruntRecipeIndex();
	void InsertHeadItemInit();
	void InsertHeadItemInit2();
	void RecipeListUpdate();
	void LayoutListUpdate();

	void InitFont();

	void MatchedLayoutSelection();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:

	
	CFont font, bfont;
	LOGFONT	LogFont, LogBtn; 


	int RecipeListIndex;
	int LayoutListIndex;

	int m_NumLayout;
	int m_NumRecipe;

	CReceipe* m_pRecipe;
	CReceipeMgr* m_pRecipeMgr;

	CLayout* m_pLayout;
	CLayoutMgr* m_pLayoutMgr;

	CListCtrl m_List_RecipeList;
	CListCtrl m_List_LayoutList;

	CString* pRcpName;
	CString* pLayName;

	int LSavedItemRecipe, LSavedSubitemRecipe;

	int LSavedItemLayout, LSavedSubitemLayout;
	int ComboLayindex;

	virtual BOOL PreTranslateMessage(MSG* pMsg);

	virtual void OnDestroy();
	virtual BOOL OnInitDialog();

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnNMClickListRecipelayoutchangeRecipelist(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnLvnKeydownListRecipelayoutchangeRecipelist(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedButtonRecipelayoutchangeRecipelistdown();
	afx_msg void OnBnClickedButtonRecipelayoutchangeRecipelistup();


	afx_msg void OnBnClickedButtonRecipelayoutchangeLayoutlistup();
	afx_msg void OnBnClickedButtonRecipelayoutchangeLayoutlistdown();
	afx_msg void OnLvnKeydownListRecipelayoutchangeLayoutlist(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMClickListRecipelayoutchangeLayoutlist(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawListRecipelayoutchangeRecipelist(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawListRecipelayoutchangeLayoutlist(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
