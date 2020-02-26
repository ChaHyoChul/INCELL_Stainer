#pragma once


// CSetupRecipeWnd

class CSetupRecipeWnd : public CWnd
{
	DECLARE_DYNAMIC(CSetupRecipeWnd)

public:
	CSetupRecipeWnd();
	virtual ~CSetupRecipeWnd();

	BOOL Create(CWnd* pParent, CRect rect);

	void StageDraw(int pos1, int pos2);
	void StageNumber();


protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();

	HDC dc;
	CDC hDC;
	CRect rect;
	CDC MemDC;
	CBitmap* pOldbmp;
	CBitmap m_Bitmap;
};


