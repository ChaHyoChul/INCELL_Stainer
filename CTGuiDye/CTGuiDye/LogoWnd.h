#pragma once


// CLogoWnd

class CLogoWnd : public CWnd
{
	DECLARE_DYNAMIC(CLogoWnd)

public:
	CLogoWnd();
	virtual ~CLogoWnd();

	BOOL Create(CWnd* pParent, CRect rect);
	void LogoBmpDraw();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();

	HDC dc;
	CDC hDC;
	CRect rect;
	CDC MemDC;
	BITMAP bmpinfo;
	CBitmap* pOldBmp;
	CBitmap m_bitmap;
};


