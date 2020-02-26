#include "stdafx.h"
#include "ServerSocket.h"
#include "SystemManagerConfig.h"


CServerSocket::CServerSocket(void)
{
}

CServerSocket::~CServerSocket(void)
{
	closesocket(client);
}

void CServerSocket::serverInit(CString hostport)
{	
	int retval;
	u_short hport;
	logMgr = CLogManager::Instance();
	logMgr->InitLog();
	logTxt.Format(_T("serverInit "+hostport));
	logMgr->WriteLog(CLogManager::Socket, logTxt);

	hport = _wtoi(hostport);
	memset(buf,0,BUFFERSIZE);

	if(WSAStartup(MAKEWORD(2,2),&wsadata)!= 0)
	{
		logMgr->WriteLog(CLogManager::Exception,_T("Server socket failed SocketStartup()"));
		throw CMtException(CMtException::Socket,"Server socket failed SocketStartup()");
			
	}
	server = socket(AF_INET, SOCK_STREAM,0);
	if(server == SOCKET_ERROR)
	{
		logMgr->WriteLog(CLogManager::Exception,_T("Server socket failed SocketCreate()"));
		throw CMtException(CMtException::Socket,"Server socket failed SocketCreate()");
	}
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_port = htons(hport);
	serverAddress.sin_addr.s_addr = INADDR_ANY;

	retval = bind(server,(SOCKADDR*)&serverAddress,sizeof(serverAddress));
	if(retval == SOCKET_ERROR) 
	{
		logMgr->WriteLog(CLogManager::Exception,_T("Server socket failed Bind()"));
		//throw CMtException(CMtException::Socket,"Server socket failed Bind()");
	}

	retval = listen(server,SOMAXCONN);
	if(retval == SOCKET_ERROR)
	{
		logMgr->WriteLog(CLogManager::Exception,_T("Server socket failed Listen()"));
		//throw CMtException(CMtException::Socket,"Server socket failed Listen()");
	}
	
	addrlen = sizeof(clientAddress);
	client = accept(server,(SOCKADDR*)&clientAddress, &addrlen);
		if (client == INVALID_SOCKET)
		{
			logMgr->WriteLog(CLogManager::Exception,_T("Server socket failed Accept()"));
			//throw CMtException(CMtException::Socket,"Server socket failed Accept()");
		}
	int nTimeout = 3000; // 3 seconds
	//::setsockopt(server,SOL_SOCKET, SO_RCVTIMEO, (const char*)&nTimeout, sizeof(int));
	//::setsockopt(client,SOL_SOCKET, SO_RCVTIMEO, (const char*)&nTimeout, sizeof(int));
}

void CServerSocket::ReceivePacket(char* rBuffer, int size)
{
	logMgr->WriteLog(CLogManager::Socket, _T("ReceivePacket"));
	int ret = recv(client,rBuffer,size*sizeof(char),0);
	if(ret==INVALID_SOCKET) 
	{
		logMgr->WriteLog(CLogManager::Exception,_T("Server socket failed ReceivePacket"));
		throw CMtException(CMtException::Socket,"Server socket failed ReceivePacket");
	}
}

void CServerSocket::GetState(void)
{	
	
	logMgr->WriteLog(CLogManager::Socket, _T("GetState"));
	sprintf_s(buf,BUFFERSIZE,"GetState\r\n");	
	int ret = send(client,buf,BUFFERSIZE,0);
	if(ret==INVALID_SOCKET) 
	{
		logMgr->WriteLog(CLogManager::Exception,_T("Server socket failed GetState"));
		throw CMtException(CMtException::Socket,"Server socket failed GetState");
	}
	ReceivePacket(buf,BUFFERSIZE);
	response=buf;
	ZeroMemory(buf,BUFFERSIZE);
	if (strstr(buf,"SendState")==NULL)
	GetState();
}

void CServerSocket::Take_OUT(int nslide)
{	
	logTxt.Format(_T("Take_OUT %d"),nslide);
	logMgr->WriteLog(CLogManager::Socket, logTxt);
	sprintf_s(buf,BUFFERSIZE,"Take_OUT %d\r\n",nslide);	
	int ret = send(client,buf,BUFFERSIZE,0);
	if(ret==INVALID_SOCKET) 
	{
		logMgr->WriteLog(CLogManager::Exception,_T("Server socket failed Take_OUT"));
		throw CMtException(CMtException::Socket,"Server socket failed Take_OUT");
	}
	ReceivePacket(buf,BUFFERSIZE);
	response = buf;
	ZeroMemory(buf,BUFFERSIZE);
	if (strstr(buf,"OK")==NULL)
		Take_OUT(nslide);
}

void CServerSocket::Take_IN(void)
{	
	logMgr->WriteLog(CLogManager::Socket, _T("Take_IN"));
	sprintf_s(buf,BUFFERSIZE,"Take_IN\r\n");	
	int ret = send(client,buf,BUFFERSIZE,0);
	if(ret==INVALID_SOCKET) 
	{
		logMgr->WriteLog(CLogManager::Exception,_T("Server socket failed Take_IN"));
		throw CMtException(CMtException::Socket,"Server socket failed Take_IN");
	}
	ReceivePacket(buf,BUFFERSIZE);
	response = buf;
	ZeroMemory(buf,BUFFERSIZE);
	if (strstr(buf,"OK")==NULL)
		Take_IN();
}

void CServerSocket::Take_OUT_COMPLETE(void)
{	
	logMgr->WriteLog(CLogManager::Socket, _T("TakeOutComplete"));
	sprintf_s(buf,BUFFERSIZE,"TakeOutComplete\r\n");	
	int ret = send(client,buf,BUFFERSIZE,0);
	if(ret==INVALID_SOCKET) 
	{
		logMgr->WriteLog(CLogManager::Exception,_T("Server socket failed Take_OUT_COMPLETE"));
		throw CMtException(CMtException::Socket,"Server socket failed Take_OUT_COMPLETE");
	}
	/*
	ReceivePacket(buf,BUFFERSIZE);
	response = buf;
	ZeroMemory(buf,BUFFERSIZE);
	if (!strcmp((LPSTR)(LPCTSTR)response,"OK"))
		Take_OUT_COMPLETE();
		*/
}

