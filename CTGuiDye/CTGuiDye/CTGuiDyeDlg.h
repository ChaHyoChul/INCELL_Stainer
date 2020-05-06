// CTGuiDyeDlg.h : 헤더 파일
//

#pragma once


// CCTGuiDyeDlg 대화 상자
class CCTGuiDyeDlg : public CDialog
{
	CDialogMap* pDlgMap_;

	void initDlgMap();
	void deleteDlgMap();


// 생성입니다.
public:
	CCTGuiDyeDlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_MAIN };


	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.

// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
#if defined(_DEVICE_RESOLUTION_AWARE) && !defined(WIN32_PLATFORM_WFSP)
	afx_msg void OnSize(UINT /*nType*/, int /*cx*/, int /*cy*/);
#endif
	DECLARE_MESSAGE_MAP()

public:
	void TimerCount();


public:
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	afx_msg BOOL OnDeviceChange(UINT nEventType, DWORD_PTR dwData);

	afx_msg LRESULT OnMBack(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnManual(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnOper(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnSetup(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnOBack(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnSBack(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnTeach(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnIO(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnRecipe(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnLayout(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnSWConfig(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnRcpload(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnRcpUpdate(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnExit(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT Onsplash(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnLayload(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnPos(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnPos2(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnFinal(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnSol(WPARAM wparam, LPARAM lparam);
	afx_msg LRESULT OnInputName(WPARAM wparam, LPARAM lparam);

	afx_msg LRESULT OnSettings(WPARAM wparam, LPARAM lparam);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	
};
