#pragma once

class CMfcHelper
{
public:
	/** 
	 * 컨트롤의 영역을 리턴 한다
	 */
	static CRect GetControlRect( CWnd* pParent, UINT nControlID, BOOL bDeleteCtrl=TRUE );

public:
	CMfcHelper(void);
	~CMfcHelper(void);
};
