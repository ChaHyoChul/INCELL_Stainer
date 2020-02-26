#pragma once

struct IOTST {
	int ch;
	int bit;
	char sign;
};

class CCantopsIO
{
	// Attribute
private:
	CSocket				hSock_;
	CRITICAL_SECTION	hCS_;
	CString				strIpAddr_;
	int					nPortNo_;
	int					nNumInput_;
	int					nNumOutput_;

	CLogManager*	pLogMgr_;
	CString			strLogMsg_;

	// Implement 
private:
	int sendCommand( char* cmd );
	bool receive( char* buffer, int buflen );

public:
	void initialize( char* addr );
	void initialize( CString strIpAddr, CString strPortNo, CString strNumInput, CString strNumOutput )

	bool connect( void );
	void disconnect( void );

	void reset( void );								// system initialize (reset)
	void idi_ido( byte inp[2], byte outp[2] );		// read input/output 
	void iot( IOTST* iotarr, int num );				// output signal 

public:
	CCantopsIO(void);
	~CCantopsIO(void);

	static BYTE STX_CODE;
	static BYTE ETX_CODE;
};
