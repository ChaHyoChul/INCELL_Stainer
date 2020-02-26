#pragma once


// CPrcCtrWnd

class CPrcCtrWnd : public CWnd
{
	DECLARE_DYNAMIC(CPrcCtrWnd)

public:
	CPrcCtrWnd();
	virtual ~CPrcCtrWnd();

	BOOL Create(CWnd* pParent, CRect rect);

	void ControlStateDraw(int state);
	void UpdateCtrState();

protected:
	DECLARE_MESSAGE_MAP()

public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);


	HDC dc;
	CDC hDC;
	CRect rect;
	CDC MemDC;
	CBitmap* pOldbmp;
	CBitmap m_Bitmap;
};


