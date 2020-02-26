#include "StdAfx.h"
#include "FillThread.h"

CFillThread::CFillThread(void)
{
	config = new CSystemManagerConfig;
	config->ReadConfig(Config_path);
	prc_sock = new prc_comm;
	prc_sock->initialize(config->map[_T("PRC_IP_Address")],config->map[_T("PRC_PORT")],config->map[_T("PRC_Output_No")],config->map[_T("PRC_Input_No")],config->map[_T("PRC_Motor_No")]);
	shMem = SharedMem::Instance();
	
}

CFillThread::~CFillThread(void)
{
}

void CFillThread::Execute()
{
	
	int IO = (int)shMem->smRunInfo.BathIndextoFill;
	int ch = IO/10;
	int bit = IO-(ch*10);
	DWORD time = (DWORD)_wtoi(config->map[_T("Operating Time")]);
	IOTST out;
	out.ch = ch;
	out.bit = bit;
	out.sign = '+';
	prc_sock->iot(&out,1);
	Sleep(time);
	out.sign= '-';
	prc_sock->iot(&out,1);
	if ((int)shMem->smRunInfo.BathIndextoFill == IO )
	{
		shMem->smRunInfo.BathIndextoFill = None;
	}
}