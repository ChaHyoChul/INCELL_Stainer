#pragma once
#include "afxwin.h"
#include "ModeGuiWnd.h"
#include "PrcCtrWnd.h"
#include "OperGuiWnd.h"
#include "LogoWnd.h"
#include "CCustomProgressBar.h"
#include "TopBarWnd.h"
#include "InfoWnd.h"


// COperGui2Dlg 대화 상자입니다.

class COperGui2Dlg : public CDialogListPage
{
	DECLARE_DYNCREATE(COperGui2Dlg)

	CBrush	brhBath;
	CBrush	brhCassette;
	CPen	penCassette;
	CPen	penGuideLine;


	CModeGuiWnd* pModeGuiWnd_;
	CPrcCtrWnd* pPrcCtrWnd_;
	COperGuiWnd* pOperGuiWnd_;
	CLogoWnd* pLogoWnd_;

	CTopBarWnd* pTopBarWnd_;

	CInfoWnd* pInfoWnd_;

	CCustomProgressBar* pCustomProgressBar_;

	void initWnd();
	void deleteWnd();

public:
	COperGui2Dlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~COperGui2Dlg();

	virtual void StartPageWork();
	virtual void StopPageWork();



	void RecipeComboUpdate();

	void GetMatchedLayoutName();

	void deleteRcpName();
	void InitFont();
	void BtnShapeInit();
	void UpdateSolName();
	void UpdateState();
	void UpdateBath();
	void UpdateCassette();
	void EraseCassette(int pos1, int pos2);
	void RecipeNameUpdate();
	void LayoutNameUpdate();
	void UpdateCassetteLocationState();
	void InitCassetteLocationState();
	void InitCassetteLocationStateAndSolutionName();
	void UpdateProgressBar();



	void TimerCount();
// 대화 상자 데이터입니다.
	enum { IDD = IDD_OPER2_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:

	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	afx_msg void OnCbnSelchangeComboSelrcp();
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	afx_msg void OnDestroy();


	void CreateBmpWnd(int num, int staticBtn, int btnSelected, int rectnum );
	void DestroyBmpWnd(int num);


	afx_msg LRESULT OnStartBtn(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnStopBtn(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnStopBlinkBtn(WPARAM wparam, LPARAM lparam);

	afx_msg LRESULT OnResetBtn(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnPauseBtn(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnObackBtn(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnWaterSupplyBtn(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnWaterCloseBtn(WPARAM wparam, LPARAM lparam);
	
	afx_msg LRESULT OnRecipeLayoutChangeBtn(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnSettingsBtn(WPARAM wparam, LPARAM lparam);


	CReceipeMgr* m_pRecipeMgr;
	SharedMem* m_shmem;
	CComboBox m_Combo_SelRcp;

	int RcpIndex;
	CString TempWT[24];
	CString WorkTime;
	CString valueStr;
	CString LayoutName;

	CBitmapButton m_Button_Start;
	CBitmapButton m_Button_Stop;
	CBitmapButton m_Button_Pause;
	CBitmapButton m_Button_Oback;
	CBitmapButton m_Button_Reset2;

	UINT m_Radio;
	CString ContValue;
	int CassetteIndex;


	
};
