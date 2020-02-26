#include "stdafx.h"
#include "ServerThread.h"
#include "ServerSocket.h"

CServerThread::CServerThread(void)
{
	//config = new CSystemManagerConfig;
	
	server = new CServerSocket;

	shMem = SharedMem::Instance();
	//shMem->smRunInfo.sealConnection = false;
	shMem->psock = NULL;
}

CServerThread::~CServerThread(void)
{
	delete server;

}

void CServerThread::_setConfig(CSystemManagerConfig* pconfig)
{
	config = pconfig;	
}

void CServerThread::Execute()
{
	server->serverInit(config->map[_T("Host_Port")]);
	if (server->client != INVALID_SOCKET)
	{
		//shMem->smRunInfo.sealConnection = true;
		shMem->psock = server;
	}
}