/////////////////////////////////////////////////////////////////////////////////
//
//	BackgroundDC.h
//
/////////////////////////////////////////////////////////////////////////////////

#ifndef __BackgroundDC_h__2004_10_27__17_21__
#define __BackgroundDC_h__2004_10_27__17_21__
// #include <memory>

/** 
 *
 */
class CBackgroundDC : public CDC
{
private:
	CBitmap*	pBitmap;
	CBitmap*	pOldBmp;
	int			m_nWidth, m_nHeight;
	COLORREF	m_clrBK;

public:
	CBackgroundDC( void )
	{
		pBitmap	= pOldBmp = NULL;
		m_nWidth= m_nHeight = 0;
		m_clrBK = RGB( 0, 0, 0 );
	}

	~CBackgroundDC( void )
	{
		deleteBackgroundDC();
	}

	int  getWidth( void ) { 
		return m_nWidth;
	}

	int	 getHeight( void ) {
		return m_nHeight;
	}

	BOOL createBackgoundDC( CDC* pDC, int nWidth, int nHeight, COLORREF color = RGB( 0, 0, 0 ) )
	{
		m_nWidth	= nWidth;
		m_nHeight	= nHeight;
		m_clrBK		= color;

		pBitmap = new CBitmap();
		pBitmap->CreateCompatibleBitmap( pDC, m_nWidth, m_nHeight );
		CreateCompatibleDC( pDC );

		pOldBmp = (CBitmap *)SelectObject( pBitmap );
		FillSolidRect( 0, 0, m_nWidth, m_nHeight, m_clrBK );

		return TRUE;
	}

	void deleteBackgroundDC( void )
	{
		if( pBitmap != NULL )
		{
			SelectObject( pOldBmp );
			pBitmap->DeleteObject();
			delete pBitmap;
			pBitmap = NULL;
		}
	}
	
	void clear( void )
	{
		FillSolidRect( 0, 0, m_nWidth, m_nHeight, m_clrBK );
	}

	void clear( COLORREF clrBK )
	{
		m_clrBK = clrBK;
		FillSolidRect( 0, 0, m_nWidth, m_nHeight, m_clrBK );
	}

	void clear( CRect rcArea )
	{
		FillSolidRect( rcArea.left, rcArea.top, rcArea.Width(), rcArea.Height(), m_clrBK );
	}
	
	// 화면의 Rect영역을 Bitmap의 Rect영역으로 그린다.
	void draw( CDC* pDC, CRect rcRedraw )
	{
		pDC->StretchBlt( rcRedraw.left, rcRedraw.top, rcRedraw.Width(), rcRedraw.Height(),
						 this, 
						 rcRedraw.left, rcRedraw.top, rcRedraw.Width(), rcRedraw.Height(),
						 SRCCOPY );
	}
	void draw( CDC* pDC, CRect rcRedraw, int nSrcXPos, int nSrcYPos )
	{
		pDC->StretchBlt( rcRedraw.left, rcRedraw.top, 
						 rcRedraw.Width(), rcRedraw.Height(),
						 this, 
						 rcRedraw.left+nSrcXPos, rcRedraw.top+nSrcYPos,
						 rcRedraw.Width(), rcRedraw.Height(),
						 SRCCOPY );
	}
	
	// 이미지를 저장한다.
	void saveImage( CString szFilePath )
	{
		/*
		BITMAP	bmp; 
		BITMAPFILEHEADER	bmpFileHeader;
		BITMAPINFOHEADER	bmpInfoHeader;
		char*	pbuffer = NULL;

		pBitmap->GetBitmap( &bmp );
		
		bmpFileHeader.bfSize		= sizeof( BITMAPFILEHEADER ) + sizeof( BITMAPINFOHEADER ) + ( bmp.bmHeight * bmp.bmWidth * 3 );
		bmpFileHeader.bfType		= 0x4d42;
		bmpFileHeader.bfReserved1	= 0;
		bmpFileHeader.bfReserved2	= 0;
		bmpFileHeader.bfOffBits		= sizeof( BITMAPFILEHEADER ) + sizeof( BITMAPINFOHEADER );
		//
		bmpInfoHeader.biSize			= sizeof( BITMAPINFOHEADER );
		bmpInfoHeader.biWidth			= bmp.bmWidth;
		bmpInfoHeader.biHeight			= bmp.bmHeight;// * (-1);	// 화면에 출력할때는 (-)값으로 설정한다.
		bmpInfoHeader.biPlanes			= bmp.bmPlanes;
		bmpInfoHeader.biBitCount		= bmp.bmBitsPixel; //24;
		bmpInfoHeader.biClrImportant	= 0;
		bmpInfoHeader.biClrUsed			= 0;
		bmpInfoHeader.biCompression		= 0;
		bmpInfoHeader.biSizeImage		= 0;
		bmpInfoHeader.biXPelsPerMeter	= 0;
		bmpInfoHeader.biYPelsPerMeter	= 0;
		
		pbuffer = new char [ bmp.bmHeight * bmp.bmWidth * 4 ];

		GetDIBits( this->m_hDC, (HBITMAP)pBitmap->GetSafeHandle(), 0, bmp.bmHeight, (LPVOID)pbuffer, (LPBITMAPINFO)&bmpInfoHeader, DIB_RGB_COLORS );

		FILE*	pf = NULL;
		if( ( pf = _tfopen( szFilePath, _T("wb") ) ) == NULL ) return ;
		
		fwrite( (const void *)&bmpFileHeader, sizeof( BITMAPFILEHEADER ), 1, pf );
		fwrite( (const void *)&bmpInfoHeader, sizeof( BITMAPINFOHEADER ), 1, pf );
		fwrite( (const void *)pbuffer, (bmp.bmHeight * bmp.bmWidth * 4 ), 1, pf );

		fclose( pf );
		delete [] pbuffer;
		pbuffer = NULL;
		*/
	}

};

// typedef std::tr1::shared_ptr<CBackgroundDC>		SpBackgroundDC;
// typedef std::tr1::weak_ptr<CBackgroundDC>		WpBackgroundDC;

/*
class CBackgroundScrollDC : public CBackgroundDC
{
};
*/

#endif

