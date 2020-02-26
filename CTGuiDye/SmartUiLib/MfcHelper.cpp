#include "StdAfx.h"
#include "MfcHelper.h"

CMfcHelper::CMfcHelper(void)
{
}

CMfcHelper::~CMfcHelper(void)
{
}

CRect CMfcHelper::GetControlRect( CWnd* pParent, UINT nControlID, BOOL bDeleteCtrl/*=TRUE*/ )
{
	CWnd*	pCtrl = NULL;
	CRect	rcTemp( 0, 0, 0, 0 );

	if( !pParent || nControlID==0 ) {
		return rcTemp;
	} else {
		pCtrl = (CWnd *)(pParent->GetDlgItem( nControlID ));
		if( pCtrl == NULL ) {
			return rcTemp;
		} 
		pCtrl->GetWindowRect( &rcTemp );
		if( bDeleteCtrl == TRUE ) {
			pCtrl->DestroyWindow();
		}
		CPoint pt1 = CPoint( rcTemp.left, rcTemp.top );
		CPoint pt2 = CPoint( rcTemp.right, rcTemp.bottom );
		pParent->ScreenToClient( &pt1 );
		pParent->ScreenToClient( &pt2 );
		rcTemp = CRect( pt1.x, pt1.y, pt2.x, pt2.y );
	}

	return rcTemp;
}
