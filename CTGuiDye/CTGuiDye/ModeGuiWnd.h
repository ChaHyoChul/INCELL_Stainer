#pragma once


// CModeGuiWnd

class CModeGuiWnd : public CWnd
{
	DECLARE_DYNAMIC(CModeGuiWnd)

//	CBitmap		hBitmap_[7];
	CFont*		pFont_;

public:
	CModeGuiWnd();
	virtual ~CModeGuiWnd();

	BOOL Create(CWnd* pParent, CRect rect);
	void UpdateUIState();
	void ModeStateDraw(int state);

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

	CString chn;
	XIni m_ini;



	afx_msg void OnDestroy();
};


