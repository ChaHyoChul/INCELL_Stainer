#include "StdAfx.h"
#include "StringUtilUi.h"

CStringUtilUi::CStringUtilUi(void)
{
}

CStringUtilUi::~CStringUtilUi(void)
{
}


/** 
 * Unicode를 Ascii로 변환한다.
 * WideCharToMultiByte( CP_ACP, 0, (LPCTSTR)szTemp, -1, (LPSTR)szChannelName, 32, NULL, NULL );
 */
void CStringUtilUi::UniCodeToAscii( LPCTSTR pSrcUni, LPSTR pRetAscii, int nRetBuffSize )
{
	memset( (void*)pRetAscii, 0, sizeof(char)*nRetBuffSize );
	WideCharToMultiByte( CP_ACP, 0, pSrcUni, -1, (LPSTR)pRetAscii, nRetBuffSize, NULL, NULL );	
}

/** 
 * Ascii를 Unicode로 변환한다.
 * MultiByteToWideChar( CP_ACP, 0, (LPCSTR)szChannelName, -1, szTemp, 32 );
 */
void CStringUtilUi::AsciiToUnicode( LPSTR pSrcAscii, LPTSTR pRetUni, int nRetBuffSize )
{
	memset( (void*)pRetUni, 0, sizeof(TCHAR)*nRetBuffSize );
	MultiByteToWideChar( CP_ACP, 0, pSrcAscii, -1, pRetUni, nRetBuffSize );
}

