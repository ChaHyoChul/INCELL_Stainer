#pragma once

class CTopBarWnd :
	public CWnd
{
	DECLARE_DYNAMIC(CTopBarWnd)

//	CBitmap		hBitmap_[7];
	CFont*		pFont_;

public:
	CTopBarWnd();
	virtual ~CTopBarWnd();

	BOOL Create(CWnd* pParent, CRect rect);
	void UpdateUIState();
//	void ModeStateDraw(int state);
	void DrawDeviceName();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();

	HDC dc;
	CDC hDC;
	CRect _rect;
	CDC MemDC;
	CBitmap* pOldbmp;
	CBitmap m_Bitmap;

	CString chn;
	XIni m_ini;



	afx_msg void OnDestroy();
};
