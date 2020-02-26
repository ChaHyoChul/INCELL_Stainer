#pragma once
#include "afxwin.h"


// CRecipeLayoutChange2Dlg 대화 상자입니다.

class CRecipeLayoutChange2Dlg : public CDialog
{
	DECLARE_DYNAMIC(CRecipeLayoutChange2Dlg)

public:
	CRecipeLayoutChange2Dlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CRecipeLayoutChange2Dlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_RECIPELAYOUTCHANGE2 };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CListBox m_ListBox_Recipe;
	CListBox m_ListBox_Layout;
	afx_msg void OnLbnSelchangeListRecipelayoutchange2Recipe();
	afx_msg void OnLbnSelchangeListRecipelayoutchange2Layout();
	afx_msg void OnBnClickedButtonRecipelayoutchange2RecipeUp();
	afx_msg void OnBnClickedButtonRecipelayoutchange2RecipeDown();
	afx_msg void OnBnClickedButtonRecipelayoutchange2LatoutUp();
	afx_msg void OnBnClickedButtonRecipelayoutchange2LatoutDown();
};
