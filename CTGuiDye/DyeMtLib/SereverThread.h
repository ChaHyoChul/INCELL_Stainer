#pragma once
#include "threadmgr.h"
#include "SystemManagerConfig.h"
#include "ServerSocket.h"
#include "SharedMem.h"

class CSereverThread :
	public CGeneralThread
{
private:
	void Execute(void);

public:
	
	CSystemManagerConfig* config;
	CServerSocket* server;
	SharedMem* shMem;

	CSereverThread(void);
	~CSereverThread(void);
};
