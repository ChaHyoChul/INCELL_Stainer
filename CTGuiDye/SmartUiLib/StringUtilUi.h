#pragma once

class CStringUtilUi
{
public:
	/** 
	 * Unicode를 Ascii로 변환한다.
	 */
	static void UniCodeToAscii( LPCTSTR pSrcUni, LPSTR pRetAscii, int nRetBuffSize );
	/** 
	 * Ascii를 Unicode로 변환한다.
	 */
	static void AsciiToUnicode( LPSTR pSrcAscii, LPTSTR pRetUni, int nRetBuffSize );

public:
	CStringUtilUi(void);
	~CStringUtilUi(void);
};
