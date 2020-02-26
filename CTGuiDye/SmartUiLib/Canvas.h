#pragma once

//////////////////////////////////////////////////////////////////////////

#define MaxNumCanvasLayers	(10)

class CCanvasLayer;
class CCanvasLayerMgr;
class CCanvas;

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

class CCanvasLayer : public CDC 
{
	// Attribute
private:
	CCanvasLayerMgr*	pParent_;

	CBitmap*	pBitmap_;
	CBitmap*	pOldBmp_;

	COLORREF	clrTransparent_;	// 투명색을 지정한다
	int			nWidth_;			// Layer의 크기 
	int			nHeight_;
	BOOL		bIsDrawing_;		// 화면에 그릴지 여부를 저장한다

	// Implement 
private:
	void init( CCanvasLayerMgr* pParent );
	void destroy( void );

public:
	/** 
	 * CanvasLayer 객체를 생성한다
	 */
	BOOL Create( COLORREF clrTransparent );

	/** 
	 * Layer의 이미지를 Bitmap 파일에서 Loading 한다 
	 */
	BOOL LoadImageFormFile( LPCTSTR strBitmapImageFilePath );

	/** 
	 * CanvasLayer 영역을 클리어 한다
	 */
	void Clear( BOOL bRedraw );

	/** 
	 * CanvasLayer의 rect 영역을 갱신한다
	 */
	void Update( const CRect& rect, BOOL bRedraw );

	/** 
	 * Layer를 화면에 그릴지 설정한다
	 */
	void SetIsDrawing( BOOL bIsDrawing ) {
		bIsDrawing_ = bIsDrawing;
	}
	BOOL GetIsDrawing( void ) {
		return bIsDrawing_;
	}

	/** 
	 * 투명색을 리턴 한다
	 */
	COLORREF GetTransparentColor( void ) {
		return clrTransparent_;
	}

	// Constructor & Destructor
public:
	CCanvasLayer( CCanvasLayerMgr* pParent );
	~CCanvasLayer( void );

	friend class CCanvasLayerMgr;
};

//////////////////////////////////////////////////////////////////////////
// class LayerMgr
//////////////////////////////////////////////////////////////////////////

class CCanvasLayerMgr
{
private:
	CCanvas*					pParent_;
	CCanvasLayer*				pCanvasLayers_[MaxNumCanvasLayers];
	int							nLayerCount_;		// Add() 함수에서 Layer를 Count 한다

private:
	void init( CCanvas* pCanvas );
	void destroy( void );

public:
	// 새로운 Layer를 추가 한다
	// Layer Index를 리턴. 만약 에러가 발생했을 경우 -1 리턴 
	int Add( COLORREF clrTransparent );

	// Layer를 삭제 한다
	void RemoveAll( void );

	// CanvasLayer 정보를 리턴한다
	int GetCount( void );
	CCanvasLayer* Get( int nIndex );

	// 
	void Draw( CDC* pDC, const CRect& rcRedraw );


public:
	CCanvasLayerMgr( CCanvas* pCanvas );
	~CCanvasLayerMgr( void );

	friend CCanvasLayer;
};

//////////////////////////////////////////////////////////////////////////
//	class Canvas 
//////////////////////////////////////////////////////////////////////////

class CCanvas : public CDC
{
	// Attribute
private:
	CWnd*		pParent_;
	CBitmap*	pBitmap_;
	CBitmap*	pOldBmp_;
	int			nWidth_, nHeight_;
	COLORREF	clrBackground_;

	CCanvasLayerMgr*		pCanvasLayerMgr_;

protected:
public:


	// Implement 
private:
	void init( void );
	void destroy( void );

	void update_CanvasLayer( const CRect& rect, BOOL bRedraw );

public:
	/** 
	 * Canvas 객체를 만들고 초기화 한다
	 */
	BOOL Create( CWnd* pParent_, CDC* pDC, int nWidth, int nHeight, COLORREF clrBackground );

	/** 
	 * Parent Window를 리턴한다
	 */
	CWnd* GetParent( void ) { return pParent_; }

	/** 
	 * Canvas 영역을 모두 지운다
	 */
	void Clear( void ) {
		FillSolidRect( 0, 0, nWidth_, nHeight_, clrBackground_ );
	}
	void Clear( COLORREF color ) {
		FillSolidRect( 0, 0, nWidth_, nHeight_, color );
	}
	void Clear( const CRect& rc ) {
		FillSolidRect( rc.left, rc.top, rc.right, rc.bottom, clrBackground_ );
	}

	/** 
	 * CanvasLayerMgr을 리턴한다
	 */
	CCanvasLayerMgr* GetCanvasLayerMgr( void ) {
		return pCanvasLayerMgr_;
	}

	/** 
	 * 특정 영역을 새로 그린다.
	 */ 
	void Draw( CDC* pDC, const CRect& rcRedraw );

	/** 
	 *
	 */
	int GetWidth( void ) { return nWidth_; }
	int GetHeight( void ) { return nHeight_; }


// Constructor & Destructor
public:
	CCanvas( void );
	virtual ~CCanvas( void );

	friend CCanvasLayerMgr;
	friend CCanvasLayer;
};

