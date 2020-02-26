#include "StdAfx.h"
#include "CantopsIO.h"

BYTE CCantopsIO::STX_CODE = 0x02;
BYTE CCantopsIO::ETX_CODE = 0x03;

CCantopsIO::CCantopsIO(void)
{
	::InitializeCriticalSection( &hCS_ );
	strIpAddr_.Format("");
	nPortNo_ = 0;
	pLogMgr_ = CLogManager::Instance();
	pLogMgr_->InitLog();
}

CCantopsIO::~CCantopsIO(void)
{
	::DeleteCriticalSection( &hCS_ );
}

void CCantopsIO::initialize(char* addr)
{	
	strLogMsg_.Format( _T("Initialize %s"), addr );
	pLogMgr_->WriteLog( CLogManager::PRC, strLogMsg_ );

	char	buffer[128];
	char	temp[10];
	int		i;

	ifstream sfile(addr, std::ios::in); 
	ZeroMemory( buffer, 128 );
	sfile.getline( buffer, 30 ); 
	if( strstr( buffer, "IP" ) )
	{
		strIpAddr_  = buffer + 3;
	}
	ZeroMemory( buffer, 128 );
	sfile.getline( buffer, 30 ); 
	if( strstr( buffer, "Port" ) )
	{
		i=0;
		while( buffer[i+5] != '\0' )
		{
			temp[i]=buffer[i+5];
		}
		nPortNo_ = atoi(temp);
	}
	ZeroMemory( buffer, 128 );
	sfile.getline(buffer, 30); 
	if( strstr( buffer, "Input" ) )
	{
		i=0;
		while(buffer[i+6]!='\0')
		{
			temp[i]=buffer[i+6];

		}
		nNumInput_ = atoi(temp);

	}
	ZeroMemory( buffer, 128 );
	sfile.getline( buffer, 30 ); 
	if( strstr( buffer, "Output" ) )
	{
		i=0;
		while(buffer[i+7]!='\0')
		{
			temp[i]=buffer[i+7];
		}
		nNumOutput_ = atoi(temp);

	}

	if( !hSock_.Create() )
	{
		sfile.close();
		pLogMgr_->WriteLog( CLogManager::Exception, _T( "Cantops I/O Module Socket Create Fail") );
//  	throw CMtException(CMtException::CantopsIO,"PRC Socket Create Fail");
	}

	sfile.close(); 
}

void CCantopsIO::initialize( CString strIpAddr, CString strPortNo, CString strNumInput, CString strNumOutput )
{
	strLogMsg_ =  CString( _T("Initialize ") );
	strLogMsg_ += strIpAddr;
	strLogMsg_ += CString( _T(" ,") );
	strLogMsg_ += strPortNo;
	strLogMsg_ += CString( _T(" ,") );
	strLogMsg_ += strNumInput;
	strLogMsg_ += CString( _T(" ,") );
	strLogMsg_ += strNumOutput;

	pLogMgr_->WriteLog( CLogManager::PRC, strLogMsg_ );
	strIpAddr_	= strIpAddr_;
	nPortNo_	= strPortNo;
	nNumInput_	= atoi( strNumInput );
	nNumOutput_	= atoi( strNumOutput );


	if( !hSock_.Create() )
	{
		pLogMgr_->WriteLog(CLogManager::Exception,_T("CantopsIO Socket Create Fail"));
// 		throw CMtException(CMtException::CantopsIO,"CantopsIO Socket Create Fail");
	}
}

bool CCantopsIO::connect(void)
{
	fd_set fdset;
	FD_ZERO( &fdset );
	FD_SET( hSock_.m_hSocket, &fdset );
	timeval timeOut;
	timeOut.tv_sec = 3;
	timeOut.tv_usec = 0;
	pLogMgr_->WriteLog(CLogManager::CantopsIO,_T("Connect"));
	int ret =hSock_.Connect( strIpAddr_, nPortNo_ );

	if(ret == SOCKET_ERROR && WSAGetLastError() != WSAEWOULDBLOCK)
		return FALSE;

	// 여기서 3초간 블럭
	if(select(0, NULL, &fdset, NULL, &timeOut) == SOCKET_ERROR)
		return FALSE;

	// 3초 후에 블럭이 플렸다면 현재 소켓이 열려 있는지 확인
	if ( !FD_ISSET(Prc_sock.m_hSocket, &fdset ) )
	{
		/// 3초만에 안열린 것이고
		closesocket( hSock_ );
		hSock_.m_hSocket = INVALID_SOCKET;

		pLogMgr_->WriteLog(CLogManager::Exception,_T("CantopsIO Socket Connect Fail"));
// 		throw CMtException(CMtException::CantopsIO,"CantopsIO Socket Connect Fail");
		return false;
	}

	return true;
}

void CCantopsIO::disconnect(void)
{
	pLogMgr_->WriteLog(CLogManager::CantopsIO,_T("Disconnect"));
	hSock_.Close();
}

//////////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////////

// <STX> cmd <ETX> 형태로 만등어서 명령을 전송 한다 
int CCantopsIO::sendCommand( char* cmd )
{
	char szTemp[128];

	memset( (void*)szTemp, 0, sizeof(char)*128 );

	sprintf_s( szTemp, "%c%s%c", CCantopsIO::STX_CODE, cmd, CCantopsIO::ETX_CODE );
	int len = strlen( szTemp );

	return ::send( hSock_, szTemp, strlen(szTemp), 0 );
}

bool CCantopsIO::receive( char* buffer, int buflen )
{
	bool	bRet = true;
	char	sztemp[64];
	int		idxtemp = 0;
	DWORD	dwTime = GetTickCount();

	memset( (void*)buffer, 0, sizeof(char)*buflen );

	Sleep(10);

	while( true ) {
		memset( (void*)sztemp, 0, sizeof(char)*64 );
		int len = ::recv( hSock_, sztemp, 64, 0 );
		if( len > 0 ) {
			memcpy( (void*)(buffer+idxtemp), (const void*)sztemp, len );
			idxtemp += len;
			if( buffer[idxtemp-1] == CCantopsIO::ETX_CODE ) {
				break;
			}
		}
		if( (GetTickCount() - dwTime) > 3000 ) {
			bRet = false;
			break;
		}
		Sleep( 0 );
	}

	return bRet;
}

// system initialize (reset)
// send : 'PPB00'
// recv : 'ppb000' 
void CCantopsIO::reset( void )
{
	char szReceive[128];

	::EnterCriticalSection( &hCS_ );
	
	sendCommand( "PPB00" );
	if( !receive( szReceive, 128 ) ) {
		// error 
		::LeaveCriticalSection( &hCS_ );
		pLogMgr_->WriteLog(CLogManager::Exception,_T(""));
// 		throw CMtException(CMtException::CantopsIO,"");
	}

	// Checking ACK-CODE
	if( szReceive[3] != '0' ) {
		// error 
		::LeaveCriticalSection( &hCS_ );
		pLogMgr_->WriteLog(CLogManager::Exception,_T(""));
// 		throw CMtException(CMtException::CantopsIO,"");
	}

	::LeaveCriticalSection( &hCS_ );
}

// read input/output (input 40bits, output 16bits로 고정)
// send : 'PII00'
// recv : 'pii00801234567'
void CCantopsIO::idi_ido( byte inp[2], byte outp[2] )
{
	char szReceive[128];

	::EnterCriticalSection( &hCS_ );

	sendCommand( "PII00" );
	if( !receive( szReceive, 128 ) ) {
		// error 
		::LeaveCriticalSection( &hCS_ );
		pLogMgr_->WriteLog(CLogManager::Exception,_T(""));
// 		throw CMtException(CMtException::CantopsIO,"");
	} 

	// Checking ACK-CODE
	if( szReceive[3] != '0' ) {
		// error 
		::LeaveCriticalSection( &hCS_ );
		pLogMgr_->WriteLog(CLogManager::Exception,_T(""));
// 		throw CMtException(CMtException::CantopsIO,"");
	}

	// HEX를 BIN으로 변환해서, inp, outp에 저장한다 
	char* pi = (char*)szReceive+6;
	for( int i = 0; i<2; i++ ) {
		inp[i] = ((int)(pi[i*2]-'0'))<<8 | ((int)(pi[i*2+1]-'0'));
	}

	char* po = (char*)szReceive+10;
	for( int i = 0; i<2; i++ ) {
		outp[i] = ((int)(po[i*2]-'0'))<<8 | ((int)(po[i*2+1]-'0'));
	}

	::LeaveCriticalSection( &hCS_ );
}

// output signal 
void CCantopsIO::iot( IOTST* iotarr, int num )
{
	char szSend[64];
	char szReceive[128];

	::EnterCriticalSection( &hCS_ );
	
	memset( (void*)szSend, 0, sizeof(char)*64 );
	int bitNo = ( (iotarr->ch-1)*8 + iotarr->bit );
	sprintf_s( szSend, "PIW03%02d%d", bitNo, (iotarr->sign ? 1 : 0) );

	sendCommand( szSend );
	if( !receive( szReceive, 128 ) ) {
		// error 
		::LeaveCriticalSection( &hCS_ );
		pLogMgr_->WriteLog(CLogManager::Exception,_T(""));
// 		throw CMtException(CMtException::CantopsIO,"");
	} 
	
	// Checking ACK-CODE 
	if( szReceive[3] != '0' ) {
		// error 
		::LeaveCriticalSection( &hCS_ );
		pLogMgr_->WriteLog(CLogManager::Exception,_T(""));
// 		throw CMtException(CMtException::CantopsIO,"");
	}

	::LeaveCriticalSection( &hCS_ );
}


