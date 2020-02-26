#pragma once
#include "threadmgr.h"
#include "SystemManagerConfig.h"
#include "prc_comm.h"
#include "SharedMem.h"
class CFillThread :
	public CGeneralThread
{
private:
	void Execute(void);
	
public:

	CSystemManagerConfig* config;
	prc_comm* prc_sock;
	SharedMem* shMem;

	CFillThread(void);
	~CFillThread(void);
};
