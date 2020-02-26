#pragma once
#include "threadmgr.h"
#include "SystemManagerConfig.h"
#include "ServerSocket.h"
#include "SharedMem.h"

class CServerThread :
	public CGeneralThread
{
private:
	void Execute(void);

public:
	
	CSystemManagerConfig* config;
	CServerSocket* server;
	SharedMem* shMem;
	void _setConfig(CSystemManagerConfig* config);
	CServerThread(void);
	~CServerThread(void);
};
