#pragma once


// CNumCstDlg 대화 상자입니다.

class CNumCstDlg : public CDialog
{
	DECLARE_DYNAMIC(CNumCstDlg)

	struct CHECKBOX_DIMS{
    int nWidthPx;
    int nHeightPx;
    int nSpacePx;       //Space between checkbox and text

    CHECKBOX_DIMS()
    {
        nWidthPx = 0;
        nHeightPx = 0;
        nSpacePx = 0;
    }
};


	CFont      font, font2;
	LOGFONT    LogFont, LogFont2;
	CHECKBOX_DIMS dimsRadioBox1, dimsRadioBox2;


public:
	CNumCstDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CNumCstDlg();

	

// 대화 상자 데이터입니다.
	enum { IDD = IDD_DIALOG_NUMCST };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	virtual BOOL OnInitDialog();
	afx_msg void RadioCtrl(UINT ID);

	CString chn;
	void MultiLangText();

	UINT m_Radio;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
