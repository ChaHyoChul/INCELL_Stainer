#pragma once
#include "afxcmn.h"
#include "afxwin.h"
#include "NumPad.h"
#include "SetupRecipeWnd.h"
#include "RecipeData.h"

// CSetupRecipeDlg 대화 상자입니다.
static CRITICAL_SECTION FileWorkSync;
static CRITICAL_SECTION RecipeDlgSync;
static CRITICAL_SECTION RecipeLoadSync;
static CRITICAL_SECTION RecipeSelectSync;
static bool RecipeLoadLock;

class CSetupRecipeDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CSetupRecipeDlg)
	


	CSetupRecipeWnd* pSetupRecipeWnd_;

	void initRcpWnd();
	void deleteRcpWnd();


public:
	CSetupRecipeDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSetupRecipeDlg();

	virtual void StartPageWork();
	virtual void StopPageWork();

	bool ValidDataCheck( CList<CRecipeData*,CRecipeData*>& List );

	void ReadTotalDriveInformation();
	void InitFont();
	void InsertHeaderItemData();
	void RecipeNumKeyPad();
	void RecipeNameUpdate();
	void DeleteItemListCtrl(CString s);
	void StageItemUpdate();

	void RecipeComboUpdate();
	void RecipeLoad(CString RcpName);
	void SolutionNameUpdate();
	void initStageDraw();
	void inputName();

	void initRecipe(CString selectedRecipeName_ );
	void initRecipe();

	void ExportRecipe();

	void ImportRecipe();

	void LayoutNameUpdate();

	void ConvertStagetoSolution(int listIndex);


// 대화 상자 데이터입니다.
	enum { IDD = IDD_SETUP_RECIPEDLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:

	afx_msg BOOL OnDeiceChange(UINT nEventType, DWORD_PTR dwData);

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	CList<CRecipeData*,CRecipeData*> RecipeDataList;


	CListCtrl m_List_Recipe;
	CReceipeMgr* m_pRecipeMgr;
	SharedMem* m_shmem;
	CNumPad* m_pRNumKey_;
	CComboBox m_Combo_work;
	CComboBox m_Combo_SRecipe;
	CString cStage[20];
	CString SolutionName[24];

	int RecipeListIndex;

	int RSavedItem, RSavedSubItem, ItemCount;
	afx_msg void OnNMClickListRecipe(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMDblclkListRecipe(NMHDR *pNMHDR, LRESULT *pResult);
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnLvnKeydownListRecipe(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnBnClickedButtonNew();
	afx_msg void OnBnClickedButtonStadd();
	afx_msg void OnBnClickedButtonStgadd();
	afx_msg void OnBnClickedButtonDelete();
	afx_msg void OnBnClickedButtonSave();
	afx_msg LRESULT OnRNumpad(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnRPadCancel(WPARAM wparam, LPARAM lparam);
	afx_msg void OnCbnSelchangeComboRecipe();
	afx_msg void OnCbnSelchangeComboWork();
	afx_msg void OnDestroy();
	afx_msg void OnBnClickedButtonRcpdel();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CComboBox m_Combo_Display;
	afx_msg void OnCbnSelchangeComboDisplay();
	afx_msg void OnBnClickedButtonRkeyboard();
	afx_msg void OnBnClickedButtonSetuprecipedlgRecipelistup();
	afx_msg void OnBnClickedButtonSetuprecipedlgRecipelistdown();
	afx_msg void OnBnClickedButtonRecipeselect();
	afx_msg void OnBnClickedButtonExport();
	afx_msg void OnBnClickedButtonImport();

	LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);

};
