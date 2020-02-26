#pragma once
#include "afxwin.h"
#include "PasswordDlg.h"

// CMenuMainDlg 대화 상자입니다.

class CMenuMainDlg : public CDialogListPage
{
	DECLARE_DYNCREATE(CMenuMainDlg)

public:
	CMenuMainDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMenuMainDlg();
	
	virtual void StartPageWork();
	virtual void StopPageWork();
	void InitFont();
	void BtnShapeInit();
// 대화 상자 데이터입니다.
	enum { IDD = IDD_MENUMAIN_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	virtual BOOL OnInitDialog();


	
	CString password_;
	

	void CreateBmpWnd(int num, int staticBtn, int btnSelected, int rectnum );
	void DestroyBmpWnd(int num);

	LRESULT btnInit(WPARAM wparam, LPARAM lparam); 
	LRESULT btnReset(WPARAM wparam, LPARAM lparam); 
	LRESULT btnOper(WPARAM wparam, LPARAM lparam);
	LRESULT btnManual(WPARAM wparam, LPARAM lparam); 
	LRESULT btnSetup(WPARAM wparam, LPARAM lparam);

	afx_msg void OnDestroy();
	
};
