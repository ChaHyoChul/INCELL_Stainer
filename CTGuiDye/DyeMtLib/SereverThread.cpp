#include "stdafx.h"
#include "SereverThread.h"
#include "ServerSocket.h"

CSereverThread::CSereverThread(void)
{
	config = new CSystemManagerConfig;
	config->ReadConfig(Config_path);
	server = new CServerSocket;
	shMem = SharedMem::Instance();
	shMem->smRunInfo.sealConnection = false;
	shMem->psock = NULL;
}

CSereverThread::~CSereverThread(void)
{
}

void CSereverThread::Execute()
{
	if (server->client == INVALID_SOCKET)
	{
		server->serverInit(config->map[_T("Host_Port")]);
		shMem->smRunInfo.sealConnection = true;
		shMem->psock = server;
	}
}