#include "StdAfx.h"
#include "ClientSocket.h"

CClientSocket::CClientSocket(void)
{
	IpAddress = "\0";
	Port = 0;
	log = CLogManager::Instance();
	log->InitLog();
}

CClientSocket::~CClientSocket(void)
{
	delete log;
}

void CClientSocket::initialize(CString _ipaddr, CString _port)
{

	logTxt="Initialize ";
	logTxt+=_ipaddr;
	logTxt+=" ,";
	logTxt+=_port;

	log->WriteLog(CLogManager::PRC,logTxt);
	IpAddress = _ipaddr;
	Port = _wtoi(_port);

	if( !client.Create() )
	{
		log->WriteLog(CLogManager::Exception,_T("Client Socket Create Fail"));
		throw CMtException(CMtException::Socket,"Client Socket Create Fail");
	}

}

bool CClientSocket::connect()
{
	log->WriteLog(CLogManager::PRC,_T("Connect"));
	
	fd_set fdset;
	FD_ZERO( &fdset );
	FD_SET( client.m_hSocket, &fdset );
	timeval timeOut;
	timeOut.tv_sec = 3;
	timeOut.tv_usec = 0;
	log->WriteLog(CLogManager::PRC,_T("Connect"));
	int ret = client.Connect(IpAddress, Port);

	if(ret == SOCKET_ERROR && WSAGetLastError() != WSAEWOULDBLOCK)
		return FALSE;
	// 여기서 3초간 블럭
	if(select(0, NULL, &fdset, NULL, &timeOut) == SOCKET_ERROR)
		return FALSE;
	// 3초 후에 블럭이 플렸다면 현재 소켓이 열려 있는지 확인
	if ( !FD_ISSET(client.m_hSocket, &fdset ) )
	{
		/// 3초만에 안열린 것이고
		closesocket(client.m_hSocket);
		client.m_hSocket = INVALID_SOCKET;
		log->WriteLog(CLogManager::Socket,_T("Smaer Socket Connect Fail"));
//		throw CMtException(CMtException::Socket,"Smear Socket Connect Fail");
		return false;
		
	}

	return true;
}

void CClientSocket::disconnect(void)
{
	log->WriteLog(CLogManager::Socket,_T("Disconnect"));
	client.Close();

}
//보내야 할 정보 확인 후 수정
void CClientSocket::SendState()
{
	int rtn;
	logTxt.Format(_T("SendState"));
	log->WriteLog(CLogManager::PRC,logTxt);
	
	rtn = client.Send("SendState\r\n", 12);
	
	if(rtn == INVALID_SOCKET)
	{
		log->WriteLog(CLogManager::Exception,_T("Send State Transmission Fail"));
		throw CMtException(CMtException::Socket,"Send State Transmition Fail");
	}
	
}

void CClientSocket::SendOK()
{
	int rtn;
	logTxt.Format(_T("OK"));
	log->WriteLog(CLogManager::PRC,logTxt);

	rtn = client.Send("OK\r\n", 5);

	if(rtn == INVALID_SOCKET)
	{
		log->WriteLog(CLogManager::Exception,_T("Send OK Transmission Fail"));
		throw CMtException(CMtException::Socket,"Send OK Transmition Fail");
	}

}

void CClientSocket::TakeOutComplete()
{
	int rtn;
	logTxt.Format(_T("TakeOutComplete"));
	log->WriteLog(CLogManager::PRC,logTxt);

	rtn = client.Send("TakeOutComplete\r\n", 18);

	if(rtn == INVALID_SOCKET)
	{
		log->WriteLog(CLogManager::Exception,_T("Send TakeOutComplete Transmission Fail"));
		throw CMtException(CMtException::Socket,"Send TakeOutComplete Transmition Fail");
	}

}

void CClientSocket::TakeInComplete()
{
	int ret;
	logTxt.Format(_T("TakeInComplete"));
	log->WriteLog(CLogManager::PRC,logTxt);

	ret = client.Send("TakeInComplete\r\n", 17);

	if(ret == INVALID_SOCKET)
	{
		log->WriteLog(CLogManager::Exception,_T("Send TakeInComplete Transmission Fail"));
		throw CMtException(CMtException::Socket,"Send TakeInComplete Transmition Fail");
	}

}

void CClientSocket::ReceivePacket(char* rBuffer, int size)
{
	/*
	ZeroMemory(buffer,sizeof(buffer));
	int ret;
	ret = client.Receive(buffer,sizeof(buffer));
	if(ret == INVALID_SOCKET) 
	{
		log->WriteLog(CLogManager::Exception,_T("Receive Fail"));
		throw CMtException(CMtException::Socket,"Receive Fail");
	}
	memcpy_s(rBuffer,size*sizeof(char),buffer,sizeof(buffer));
	*/
	char	sztemp[128];
	int		index = 0;
	DWORD	dwTime = GetTickCount();
	bool	bRet = true;

	ZeroMemory(rBuffer, size);
	Sleep(10);
	while( true ) {
		ZeroMemory(sztemp, 128);
		int len = ::recv(client.m_hSocket, sztemp, 128, 0);	//(Prc_sock.m_hSocket, sztemp, 128);
		if( len > 0 ) {
			memcpy((void*)(rBuffer+index), (const void*)sztemp, size);
			index += size;
			if( rBuffer[index-2]=='\r' && rBuffer[index-1]=='\n') {
				break;
			}
		}
		if( (GetTickCount()-dwTime) > 200 ) {
			//bRet = false;
			break;
		}
		Sleep(0);
	}

}

