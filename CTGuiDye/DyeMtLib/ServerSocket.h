#pragma once
//#include <string.h>
#include "LogManager.h"
#include "MtException.h"

#define BUFFERSIZE 512

class CServerSocket
{
	
public:
	void serverInit(CString hostport);
	CServerSocket(void);
	~CServerSocket(void);
	void GetState(void);
	void Take_OUT(int nslide);
	void Take_OUT_COMPLETE(void);
	void Take_IN(void);
	void ReceivePacket(char* rBuffer, int size);
public:

	CLogManager *logMgr;
	CString logTxt;
	WSADATA wsadata;
	SOCKADDR_IN serverAddress, clientAddress;
	SOCKET server, client;
	int addrlen;
	char buf[BUFFERSIZE];
	CString response;
};
