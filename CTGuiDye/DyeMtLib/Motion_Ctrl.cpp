#include "StdAfx.h"
#include "Motion_Ctrl.h"
#include <fstream>
#include <iostream>
#include <string>
#include "prc_comm.h"
#include "SystemManagerConfig.h"

using namespace std;

CMotion_Ctrl::CMotion_Ctrl(void)
{
	shMem = SharedMem::Instance();
	log = CLogManager::Instance();
	log->InitLog();
	PRC = new prc_comm;
}

CMotion_Ctrl::~CMotion_Ctrl(void)
{
	delete log;
	delete PRC;
}

void CMotion_Ctrl::InitializePRC(char* path)
{
	config = new CSystemManagerConfig;
	config->ReadConfig(path);

	comport = config->map[_T("CTS_COM")];
	boudrate = config->map[_T("CTS_Boudrate")];
	input = config->map[_T("CTS_Input_No")];
	output = config->map[_T("CTS_Output_No")];
	motor = config->map[_T("CTS_Motor_No")];

	row = shMem->ROW;
	column = shMem->COLUMN;


	//나머지 teaching point도 똑같이 
	for(int i=0;i < NUMBER_OF_TEACH;i++)
	{
		TP[i] = *(shMem->GetTeachPoint()+i);
	}
	
	PRC->initialize(comport,boudrate,output,input,motor);
	shMem->smRunInfo.isPRCConnect = PRC->connect();

	if(!shMem->smRunInfo.isPRCConnect)
	{
		log->WriteLog(CLogManager::Exception,_T("Not Connected"));
	}
	else
	{
		log->WriteLog(CLogManager::Exception,_T("Connection Complete"));
	}
	
	
}

void CMotion_Ctrl::InitializePRC(void)
{
	/*
	config.ReadConfig("/CNTDye2Config.txt");

	addr = config.map[_T("PRC_IP_Address")];
	port = config.map[_T("PRC_PORT")];
	input = config.map[_T("PRC_Input_No")];
	output = config.map[_T("PRC_Output_No")];
	motor = config.map[_T("PRC_Motor_No")];


	//나머지 teaching point도 똑같이 
	for(int i=0;i < NUMBER_OF_TEACH;i++)
	{
		TP[i] = *(shMem->GetTeachPoint()+i);
	}

	PRC->initialize(addr,port,output,input,motor);


	PRC->connect();
	*/
	InitializePRC("/CNTDye2Config.txt");
}

void CMotion_Ctrl::_offsetAdd(SharedMem::Teach_Point* dstTP, int index, SharedMem::Teach_Point offset)
{
	for (int i=0;i<NUMBER_OF_AXIS;i++)
	{
		dstTP->point[i]+=index*offset.point[i];
	} 
}

bool CMotion_Ctrl::ORGTransRobot()
{
	bool rtn = true;
	SharedMem::Teach_Point tp = shMem->smTP[ORG];
	
	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);
	return rtn;
}

bool CMotion_Ctrl::MoveToTank(int x, int y, bool grab)
{
	bool rtn = true;
	
		SharedMem::Teach_Point tp;
		switch(x)
		{
			case 0:
				tp = shMem->smTP[LOADER];
				_offsetAdd(&tp,-((row-1)-y),shMem->smTP[OFFSET_Y]);
				break;
//			case column:
//				tp = shMem->smTP[UNLOADER];
//				_offsetAdd(&tp,-((row-1)-y),shMem->smTP[OFFSET_Y]);
				break;
			default:
				tp = shMem->smTP[TANK1ST];
				_offsetAdd(&tp,x-1,shMem->smTP[OFFSET_X]);
				_offsetAdd(&tp,-((row-1)-y),shMem->smTP[OFFSET_Y]);
				break;
		}


		if (grab)
		{
			_offsetAdd(&tp,1,shMem->smTP[OFFSET_CLAMP]);
		}

	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);
	

	return rtn;
}

bool CMotion_Ctrl::MoveToBuff(int index,bool grab)
{
	bool rtn = true;
	SharedMem::Teach_Point tp = shMem->smTP[BUFFER1ST];
	_offsetAdd(&tp,index-1,shMem->smTP[OFFSET_BUFFER]);

	if (!grab)
	{
		_offsetAdd(&tp,-1,shMem->smTP[OFFSET_CLAMP]);
	}
	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);

	return rtn;
}

bool CMotion_Ctrl::DownTransRobot(int Diptype)
{
	bool rtn = true;
	SharedMem::Teach_Point tp;
	if (Diptype==1)
	{
		tp = shMem->smTP[DIPDOWN];
	} 
	else if(Diptype==0)
	{
		tp = shMem->smTP[DOWNZ];
	}
	else if (Diptype==2)
	{	
		tp = shMem->smTP[DIPDOWN];
		_offsetAdd(&tp,-1,shMem->smTP[OFFSET_GAUZE]);
	}
	
	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);

	return rtn;
}

bool CMotion_Ctrl::UpTransRobot(int Diptype)
{
	bool rtn = true;
	SharedMem::Teach_Point tp;
	if (Diptype == 1)
	{
		tp = shMem->smTP[DIPUP];
	} 
	else if (Diptype == 0)
	{
		tp = shMem->smTP[UPZ];
	}
	else if (Diptype == 2)
	{
		tp = shMem->smTP[DIPUP];
		_offsetAdd(&tp,-1,shMem->smTP[OFFSET_GAUZE]);
	}

	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);

	return rtn;
}

bool CMotion_Ctrl::GrabCassete(int x, int y)
{
	bool rtn = true;
	SharedMem::Teach_Point tp;

	switch(x)
	{
	case 0:
		tp = shMem->smTP[LOADER];
		_offsetAdd(&tp,-((row-1)-y),shMem->smTP[OFFSET_Y]);
		break;
//	case column:
//		tp = shMem->smTP[UNLOADER];
//		_offsetAdd(&tp,-((row-1)-y),shMem->smTP[OFFSET_Y]);
		break;
	default:
		tp = shMem->smTP[TANK1ST];
		_offsetAdd(&tp,x-1,shMem->smTP[OFFSET_X]);
		_offsetAdd(&tp,-((row-1)-y),shMem->smTP[OFFSET_Y]);
		break;
	}
	
	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);
	
	return rtn;
}

bool CMotion_Ctrl::GrabCassete(int index)
{
	bool rtn = true;
	SharedMem::Teach_Point tp = shMem->smTP[BUFFER1ST];
	_offsetAdd(&tp,index-1,shMem->smTP[OFFSET_BUFFER]);
	//_offsetAdd(&tp,1,shMem->smTP[OFFSET_CLAMP]);
	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);
	return rtn;
}

bool CMotion_Ctrl::ReleaseCassete(int index)
{
	bool rtn = true;
	SharedMem::Teach_Point tp = shMem->smTP[BUFFER1ST];
	_offsetAdd(&tp,index-1,shMem->smTP[OFFSET_BUFFER]);
	_offsetAdd(&tp,-1,shMem->smTP[OFFSET_CLAMP]);
	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);
	return rtn;
}

bool CMotion_Ctrl::ReleaseCassete(int x, int y)
{
	bool rtn = true;
	SharedMem::Teach_Point tp;
	
// 		tp = shMem->smTP[TANK1ST];
// 		_offsetAdd(&tp,x,shMem->smTP[OFFSET_X]);
// 		_offsetAdd(&tp,y,shMem->smTP[OFFSET_Y]);
		switch(x)
		{
		case 0:
			tp = shMem->smTP[LOADER];
			_offsetAdd(&tp,-((row-1)-y),shMem->smTP[OFFSET_Y]);
			break;
//		case column:
//			tp = shMem->smTP[UNLOADER];
//			_offsetAdd(&tp,-((row-1)-y),shMem->smTP[OFFSET_Y]);
			break;
		default:
			tp = shMem->smTP[TANK1ST];
			_offsetAdd(&tp,x-1,shMem->smTP[OFFSET_X]);
			_offsetAdd(&tp,-((row-1)-y),shMem->smTP[OFFSET_Y]);
			break;
		}
		_offsetAdd(&tp,1,shMem->smTP[OFFSET_CLAMP]);
		
	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);

	return rtn;
}
/*
bool CMotion_Ctrl::CheckWaterHeight(void)
{
	
	//return PRC->chi(1,6);
	return true;
}

bool CMotion_Ctrl::ChangeDir(int x, int y)
{
	bool rtn = true;
	int timeout=0;
	SharedMem::Teach_Point tp = shMem->smTP[TANK1ST];
	_offsetAdd(&tp,x,shMem->smTP[OFFSET_X]);
	_offsetAdd(&tp,y,shMem->smTP[OFFSET_Y]);
	_offsetAdd(&tp,-1,shMem->smTP[OFFSET_SHIFT]);
	IOTST out;
		out.ch = 1;
		out.bit = 1;
		out.sign = '+';
		rtn &= PRC->iot(&out,1);
	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);
	return rtn;
}
*/
bool CMotion_Ctrl::MoveManual(CString tpName)
{
	bool rtn = true;
	SharedMem::Teach_Point tp = shMem->GetTeachPoint(tpName);
	//index = (index < 25)? index : index - 24 ;	
	//_offsetAdd(&tp, offset-1,shMem->smTP[OFFSET_LOADER_PITCH]);

	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);
	return rtn;
}

bool CMotion_Ctrl::MoveManual(CString tpName, CString offset, int index)
{
	bool rtn = true;
	SharedMem::Teach_Point tp = shMem->GetTeachPoint(tpName);
	//index = (index < 25)? index : index - 24 ;	
	_offsetAdd(&tp, index-1,shMem->GetTeachPoint(offset));

	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);
	return rtn;
}

bool CMotion_Ctrl::MoveManual(CString tpName, CString offset1, int index1, CString offset2, int index2)
{
	bool rtn = true;
	SharedMem::Teach_Point tp = shMem->GetTeachPoint(tpName);
	//index = (index < 25)? index : index - 24 ;	
	_offsetAdd(&tp, index1-1,shMem->GetTeachPoint(offset1));
	_offsetAdd(&tp, index2-1,shMem->GetTeachPoint(offset2));
	
	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);
	return rtn;
}

bool CMotion_Ctrl::MoveManual(CString tpName, CString offset1, int index1, CString offset2, int index2, CString offset3, int index3)
{
	bool rtn = true;
	SharedMem::Teach_Point tp = shMem->GetTeachPoint(tpName);
	//index = (index < 25)? index : index - 24 ;	
	_offsetAdd(&tp, index1-1,shMem->GetTeachPoint(offset1));
	_offsetAdd(&tp, index2-1,shMem->GetTeachPoint(offset2));
	_offsetAdd(&tp, index3-1,shMem->GetTeachPoint(offset3));

	rtn &= PRC->mma(tp.point,tp.using_axis,NUMBER_OF_AXIS);
	return rtn;
}

void CMotion_Ctrl::OperSol( int Channel,int Bit, bool isOn )
{
//	IOID oid;

	IOTST iot;
	iot.ch = Channel;
	iot.bit = Bit;
	iot.sign = (isOn)? '+':'-';

	PRC->iot(&iot, 1);
}