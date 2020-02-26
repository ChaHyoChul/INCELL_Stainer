#pragma once
#include "afxsock.h"
#include "LogManager.h"
#include "MtException.h"
#include "SharedMem.h"

class CClientSocket
{

private:
	CString IpAddress;
	int Port;
	CSocket client;
	char buffer[1000];
	CLogManager* log;
	CString logTxt;


public:
	CClientSocket(void);
	~CClientSocket(void);
	void initialize(CString _ipaddr, CString _port);
	bool connect(void);
	void disconnect(void);
	void SendState(void);
	void SendOK(void);
	void TakeOutComplete(void);
	void TakeInComplete(void);
	void ReceivePacket(char* rBuffer, int size);

	

};
