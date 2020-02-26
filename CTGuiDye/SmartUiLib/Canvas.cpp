#include "StdAfx.h"
#include "Canvas.h"

//////////////////////////////////////////////////////////////////////////
// CCanvasLayer Method 
//////////////////////////////////////////////////////////////////////////

CCanvasLayer::CCanvasLayer( CCanvasLayerMgr* pParent )
{
	init( pParent );
}

CCanvasLayer::~CCanvasLayer( void )
{
	destroy();
}

void CCanvasLayer::init( CCanvasLayerMgr* pParent )
{
	pParent_	= pParent;
	pBitmap_	= NULL;
	pOldBmp_	= NULL;

	nWidth_		= 0;
	nHeight_	= 0;
	bIsDrawing_		= TRUE;
}

void CCanvasLayer::destroy( void )
{
	pParent_ = NULL;
	if( pBitmap_ ) {
		pBitmap_->DeleteObject();
		delete pBitmap_;
		pBitmap_ = NULL;
	}
	pOldBmp_ = NULL;
}

BOOL CCanvasLayer::Create( COLORREF clrTransparent )
{
	clrTransparent_ = clrTransparent;
	bIsDrawing_	= TRUE;
	nWidth_		= pParent_->pParent_->nWidth_;
	nHeight_	= pParent_->pParent_->nHeight_;

	if( pBitmap_ ) {
		delete pBitmap_; pBitmap_ = NULL;
	}	
	pBitmap_ = new CBitmap;
	if( !pBitmap_ ) {
		return FALSE;
	}

	CDC* pDC = (CDC *)(pParent_->pParent_);
	pBitmap_->CreateCompatibleBitmap( pDC, nWidth_, nHeight_ );
	CreateCompatibleDC( pDC );
	pOldBmp_ = (CBitmap *)SelectObject( pBitmap_ );

	FillSolidRect( 0, 0, nWidth_, nHeight_, clrTransparent_ );

	return TRUE;
}

/** 
 * Layer의 이미지를 Bitmap 파일에서 Loading 한다 
 */
BOOL CCanvasLayer::LoadImageFormFile( LPCTSTR strBitmapImageFilePath )
{
// 	HBITMAP		hbmp = (HBITMAP)LoadImage( NULL, strBitmapImageFilePath, IMAGE_BITMAP, 0, 0, LR_DEFAULTCOLOR );
	HBITMAP		hbmp = (HBITMAP)SHLoadDIBitmap( strBitmapImageFilePath );
	CBitmap		bmp;
	BITMAP		bitmap;
	CDC	hMemDC;

	if( hbmp ) {
		bmp.Attach( hbmp );
		bmp.GetBitmap( &bitmap );
		hMemDC.CreateCompatibleDC( this );
		hMemDC.SelectObject( hbmp );

		BitBlt( 0, 0, bitmap.bmWidth, bitmap.bmHeight, &hMemDC, 0, 0, SRCCOPY );

		DeleteObject( hbmp );
		hMemDC.DeleteDC();
	}

	return TRUE;
}

/** 
 *
 */
void CCanvasLayer::Clear( BOOL bRedraw )
{
	FillSolidRect( 0, 0, nWidth_,nHeight_, clrTransparent_ );
	Update( CRect( 0, 0, nWidth_, nHeight_ ), bRedraw );
}

void CCanvasLayer::Update( const CRect& rect, BOOL bRedraw )
{
	pParent_->pParent_->update_CanvasLayer( rect, bRedraw );
}

//////////////////////////////////////////////////////////////////////////
// CCanvasLayerMgr Method
//////////////////////////////////////////////////////////////////////////

CCanvasLayerMgr::CCanvasLayerMgr( CCanvas* pCanvas )
{
	init( pCanvas );
}

CCanvasLayerMgr::~CCanvasLayerMgr( void )
{
	destroy();
}

void CCanvasLayerMgr::init( CCanvas* pCanvas )
{
	pParent_ = pCanvas;

	for( int i = 0; i<MaxNumCanvasLayers; i++ ) {
		pCanvasLayers_[i] = NULL;
	}

	nLayerCount_ = 0;
}

void CCanvasLayerMgr::destroy( void )
{
	pParent_ = NULL;

	for( int i = 0; i<MaxNumCanvasLayers; i++ ) {
		if( pCanvasLayers_[i] ) {
			delete pCanvasLayers_[i];
			pCanvasLayers_[i] = NULL;
		}
	}

	nLayerCount_ = 0;
}

// 새로운 Layer를 추가 한다
int CCanvasLayerMgr::Add( COLORREF clrTransparent )
{
	if( nLayerCount_ >= MaxNumCanvasLayers ) {
		return -1;
	}

	CCanvasLayer*	pNewLayer = new CCanvasLayer( this );
	int				ret = nLayerCount_;

	if( pNewLayer == NULL ) {
		return -1;
	}
	
	if( pNewLayer->Create( clrTransparent ) == FALSE ) {
		delete pNewLayer;
		pNewLayer = NULL;
		return -1;
	}

	pCanvasLayers_[nLayerCount_++] = pNewLayer;

	return ret;
}

// Layer를 삭제 한다
void CCanvasLayerMgr::RemoveAll( void )
{
	for( int i = 0; i<MaxNumCanvasLayers; i++ ) {
		if( pCanvasLayers_[i] ) {
			delete pCanvasLayers_[i];
			pCanvasLayers_[i] = NULL;
		}
	}
	nLayerCount_ = 0;

	if( pParent_->pParent_ ) {
		pParent_->pParent_->Invalidate( FALSE );
	}
}

// CanvasLayer 정보를 리턴한다
int CCanvasLayerMgr::GetCount( void )
{
	return nLayerCount_;
}

CCanvasLayer* CCanvasLayerMgr::Get( int nIndex )
{
	CCanvasLayer* pRet = NULL;

	if( nIndex < 0 || nIndex >= MaxNumCanvasLayers ) {
		pRet = NULL;
	} else {
		pRet = pCanvasLayers_[nIndex];
	}

	return pRet;
}

void CCanvasLayerMgr::Draw( CDC* pDC, const CRect& rcRedraw )
{
	if( nLayerCount_ > 0 ) {
		for( int i = 0; i<MaxNumCanvasLayers; i++ ) {
			if( pCanvasLayers_[i] && pCanvasLayers_[i]->bIsDrawing_ ) {
				TransparentBlt(
					pDC->GetSafeHdc(),
					rcRedraw.left, rcRedraw.top, rcRedraw.Width(), rcRedraw.Height(),
					((CDC*)pCanvasLayers_[i])->GetSafeHdc(),
					rcRedraw.left, rcRedraw.top, rcRedraw.Width(), rcRedraw.Height(), 
					pCanvasLayers_[i]->GetTransparentColor() );
			}
		}
	}
}

//////////////////////////////////////////////////////////////////////////
// CCanvas Method
//////////////////////////////////////////////////////////////////////////

CCanvas::CCanvas( void )
{
	init();
}

CCanvas::~CCanvas( void )
{
	destroy();
}

void CCanvas::init( void )
{
	pParent_	= NULL;
	pBitmap_	= NULL;
	pOldBmp_	= NULL;
	nWidth_		= 0;
	nHeight_	= 0;
	clrBackground_ = RGB( 0, 0, 0 );
	pCanvasLayerMgr_ = NULL;
}

void CCanvas::destroy( void )
{
	if( pBitmap_ ) {
		pBitmap_->DeleteObject();
		delete pBitmap_;
		pBitmap_ = NULL;
	}
	pOldBmp_ = NULL;
	if( pCanvasLayerMgr_ ) {
		delete pCanvasLayerMgr_;
		pCanvasLayerMgr_ = NULL;
	}
}

BOOL CCanvas::Create( CWnd* pParent, CDC* pDC, int nWidth, int nHeight, COLORREF clrBackground )
{
	pParent_	= pParent;
	nWidth_		= nWidth;
	nHeight_	= nHeight;
	clrBackground_ = clrBackground;

	destroy();

	// CREATE : Background Bitmap
	pBitmap_ = new CBitmap();
	if( !pBitmap_ ) { 
		return FALSE; 
	}
	if( !pBitmap_->CreateCompatibleBitmap( pDC, nWidth_, nHeight_ ) ) {
		return FALSE;
	}
	if( !CreateCompatibleDC( pDC ) ) {
		return FALSE;
	}
	pOldBmp_ = (CBitmap *)SelectObject( pBitmap_ );
	FillSolidRect( 0, 0, nWidth_, nHeight_, clrBackground_ );

	// CREATE : CanvasLayerMgr
	pCanvasLayerMgr_ = new CCanvasLayerMgr( this );
	if( !pCanvasLayerMgr_ ) {
		destroy();
		return FALSE;
	}

	return TRUE;
}

/** 
 * rect 영역을 다시 그린다
 */
void CCanvas::update_CanvasLayer( const CRect& rect, BOOL bRedraw )
{
	if( pParent_ && bRedraw ) {
		pParent_->InvalidateRect( &rect, FALSE );
	}
}

/** 
 * 더블-버퍼를 쓰는 것이 화면 갱신때 깜박임이 없다
 */
void CCanvas::Draw( CDC* pDC, const CRect& rcRedraw )
{
	if( pDC ) {
		CDC		hMemDC;
		CBitmap	hBmp, *pBmp = NULL;

		hMemDC.CreateCompatibleDC( pDC );
		hBmp.CreateCompatibleBitmap( pDC, nWidth_, nHeight_ );
		pBmp = (CBitmap *)hMemDC.SelectObject( &hBmp ); 

		// background를 그린다
		hMemDC.StretchBlt( rcRedraw.left, rcRedraw.top, rcRedraw.Width(), rcRedraw.Height(),
			this, 
			rcRedraw.left, rcRedraw.top, rcRedraw.Width(), rcRedraw.Height(),
			SRCCOPY );

		// CanvasLayer 영역을 그린다
		if( pCanvasLayerMgr_ ) {
			pCanvasLayerMgr_->Draw( &hMemDC, rcRedraw );
		}
		
		//
		pDC->StretchBlt( rcRedraw.left, rcRedraw.top, rcRedraw.Width(), rcRedraw.Height(),
						 &hMemDC,
						 rcRedraw.left, rcRedraw.top, rcRedraw.Width(), rcRedraw.Height(), 
						 SRCCOPY );

		hBmp.DeleteObject();
		hMemDC.DeleteDC();
	}
}

