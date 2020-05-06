#pragma once


// COperGuiWnd

class COperGuiWnd : public CWnd
{
	DECLARE_DYNAMIC(COperGuiWnd)
	CFont*	pFont_;
	CBrush	brhBath;
	CBrush	brhCassette;
	CPen	penCassette;
	CPen	penGuideLine;

public:
	COperGuiWnd();
	virtual ~COperGuiWnd();
	BOOL Create(CWnd* pParent, CRect rect);

	void BathDraw(int pos1, int pos2); //, BOOL bRedraw);
	void CassetteDraw(int pos1, int pos2); //, BOOL bRedraw);
	void CassetteDraw(int pos1, int pos2, COLORREF clr);

	void SolNameBKDraw(int pos1, int pos2);
	void SolNameDisplay(int pos1, int pos2); //, BOOL bRedraw);

	UINT MakeFormat(int LayoutIndex);
	
protected:
	DECLARE_MESSAGE_MAP()
public:

	HDC dc;
	CDC hDC;
	CRect rect;
	CDC MemDC;
	CBitmap* pOldbmp;
	CBitmap m_Bitmap;

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
};


