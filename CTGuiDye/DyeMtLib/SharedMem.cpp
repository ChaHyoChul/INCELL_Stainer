#include "StdAfx.h"
#include "SharedMem.h"

SharedMem* SharedMem::pinstance = NULL;

SharedMem* SharedMem::Instance(void)
{
	if(pinstance==NULL)
	{
		pinstance = new SharedMem();
	}
	return pinstance;
}
//SharedMem 초기화 코드 : main함수 밖에서 정의 SharedMem SharedMem::pinstance = NULL;
//SharedMem 객체 생성 코드 : SharedMem* sharedMemory = SharedMem::Instance();

SharedMem::SharedMem(void)
{
	bIsContinueFirstRackStart = false;
	bIsContinueSecondRackStart = false;

	isRunning = false;
	isRunningStarted = false;

	UnloaderPosExistError = false;
	numSensingCassetteInStartEndBaths = 0;

	hCount = 0;
	mCount = 0;
	sCount = 0;
	dCount = 0;

	progressRack1 = 0;
	progressRack2 = 0;
	bIsFirstRackFinishCheck = false;
	bIsFirstRackFinishCheck_ForProgressBar = false;

	numCasetteInserted = 0;

	bIsUpdateCasseteLocationState = false;

	systemmanagerconfig = new CSystemManagerConfig;
	systemmanagerconfig->ReadConfig(Config_path);
	smRunInfo.rthread_State = TStop;
	smCmd.command_No = Command_None;
	
	CassetteStepInterval =  _wtoi(systemmanagerconfig->map[_T("CassetteStepInterval")]);

	LoaderPos[0][0] =  _wtoi(systemmanagerconfig->map[_T("Loader_Position_1st_X")]);
	LoaderPos[0][1] =  _wtoi(systemmanagerconfig->map[_T("Loader_Position_1st_Y")]);
	LoaderPos[1][0] =  _wtoi(systemmanagerconfig->map[_T("Loader_Position_2nd_X")]);
	LoaderPos[1][1] =  _wtoi(systemmanagerconfig->map[_T("Loader_Position_2nd_Y")]);
	UnloaderPos[0][0] =  _wtoi(systemmanagerconfig->map[_T("Unloader_Position_1st_X")]);
	UnloaderPos[0][1] =  _wtoi(systemmanagerconfig->map[_T("Unloader_Position_1st_Y")]);
	UnloaderPos[1][0] =  _wtoi(systemmanagerconfig->map[_T("Unloader_Position_2nd_X")]);
	UnloaderPos[1][1] =  _wtoi(systemmanagerconfig->map[_T("Unloader_Position_2nd_Y")]);

	ROW = _wtoi(systemmanagerconfig->map[_T("ROW")]);
	COLUMN = _wtoi(systemmanagerconfig->map[_T("COLUMN")]);
	//int inputNo = (_wtoi(systemmanagerconfig->map[_T("PRC_Input_No")]))/8;
	//int outputNo = (_wtoi(systemmanagerconfig->map[_T("PRC_Output_No")]))/8;
	//smCtrl.input_byte = new byte[inputNo];
	//smCtrl.output_byte = new byte[outputNo];

	smTP[ORG].point_name = "ORG";
	smTP[LOADER].point_name = "LOADER";
	smTP[TANK1ST].point_name = "TANK";
	smTP[UPZ].point_name = "UPZ";
	smTP[DOWNZ].point_name = "DOWNZ";
	smTP[DIPUP].point_name = "DIPUP";
	smTP[DIPDOWN].point_name = "DIPDOWN";
	smTP[BUFFER1ST].point_name = "BUFFER1ST";
	smTP[UNLOADER].point_name = "UNLOADER";

	smTP[9].point_name = "OFFSET_X";
	smTP[10].point_name = "OFFSET_Y";
	smTP[11].point_name = "OFFSET_BUFFER";
	smTP[12].point_name = "OFFSET_SHIFT";
	smTP[13].point_name = "OFFSET_CLAMP";
	smTP[14].point_name = "OFFSET_GAUZE";	
		
	
	//티칭 포인트에서 사용하는 축 번호 설정, 축 번호 정해지면 나머지와 Offset의 사용하는 축도
	_set_Axis(ORG,true,true,true);
	_set_Axis(LOADER,true,true,false);
	_set_Axis(TANK1ST,true,true,false);
	_set_Axis(UPZ,false,false,true);
	_set_Axis(DOWNZ,false,false,true);
	_set_Axis(DIPUP,false,false,true);
	_set_Axis(DIPDOWN,false,false,true);
	_set_Axis(BUFFER1ST,true,true,false);
	_set_Axis(UNLOADER,true,true,false);

	_set_Axis(OFFSET_X,true,false,false);
	_set_Axis(OFFSET_Y,false,true,false);
	_set_Axis(OFFSET_BUFFER,false,true,false);
	_set_Axis(OFFSET_SHIFT,true,false,false);
	_set_Axis(OFFSET_CLAMP,true,false,false);
	_set_Axis(OFFSET_GAUZE,false,false,true);
	

	//TP 값 config에서 읽어오기,나머지 축 결정되면 똑같이 다 설정하기
	
	smRcp = CReceipe::Instance();
	smRcp->InitializeReceipe();

	smTP[ORG].point[X_Axis] = _wtof(systemmanagerconfig->map[_T("ORG_X")]);
	smTP[ORG].point[Y_Axis] = _wtof(systemmanagerconfig->map[_T("ORG_Y")]);
	smTP[ORG].point[Z_Axis] = _wtof(systemmanagerconfig->map[_T("ORG_Z")]);
	smTP[LOADER].point[X_Axis] = _wtof(systemmanagerconfig->map[_T("LOADER_X")]);
	smTP[LOADER].point[Y_Axis] = _wtof(systemmanagerconfig->map[_T("LOADER_Y")]);
	smTP[TANK1ST].point[X_Axis] = _wtof(systemmanagerconfig->map[_T("TANK_X")]);
	smTP[TANK1ST].point[Y_Axis] = _wtof(systemmanagerconfig->map[_T("TANK_Y")]);
	smTP[UPZ].point[Z_Axis] = _wtof(systemmanagerconfig->map[_T("UPZ")]);
	smTP[DOWNZ].point[Z_Axis] = _wtof(systemmanagerconfig->map[_T("DOWNZ")]);
	smTP[DIPUP].point[Z_Axis] = _wtof(systemmanagerconfig->map[_T("DIPUP")]);
	smTP[DIPDOWN].point[Z_Axis] = _wtof(systemmanagerconfig->map[_T("DIPDOWN")]);
	smTP[BUFFER1ST].point[X_Axis] = _wtof(systemmanagerconfig->map[_T("BUFFER1ST_X")]);
	smTP[BUFFER1ST].point[Y_Axis] = _wtof(systemmanagerconfig->map[_T("BUFFER1ST_Y")]);
	smTP[UNLOADER].point[X_Axis] = _wtof(systemmanagerconfig->map[_T("UNLOADER_X")]);
	smTP[UNLOADER].point[Y_Axis] = _wtof(systemmanagerconfig->map[_T("UNLOADER_Y")]);
	
	//Offset 값 설정
	_set_Offset(OFFSET_X,X_Axis,_wtof(systemmanagerconfig->map[_T("OFFSET_X")]));
	_set_Offset(OFFSET_Y,Y_Axis,_wtof(systemmanagerconfig->map[_T("OFFSET_Y")]));
	_set_Offset(OFFSET_BUFFER,Y_Axis,_wtof(systemmanagerconfig->map[_T("OFFSET_BUFFER")]));
	_set_Offset(OFFSET_SHIFT,X_Axis,_wtof(systemmanagerconfig->map[_T("OFFSET_SHIFT")]));
	_set_Offset(OFFSET_CLAMP,X_Axis,_wtof(systemmanagerconfig->map[_T("OFFSET_CLAMP")]));
	_set_Offset(OFFSET_GAUZE,Z_Axis,_wtof(systemmanagerconfig->map[_T("OFFSET_GAUZE")]));
	for (int i = 0; i<NUMBER_OF_TEACH; i++)
	{
		TPMap[smTP[i].point_name] = smTP+i;
	}

	smCtrl.mot_pos_flag = false;
	//smRunInfo.sealConnection = false;
	//smRunInfo.smearConnection = false;
	::InitializeCriticalSection( &SSync );
}

SharedMem::~SharedMem(void)
{
	//delete(smCtrl.input_byte);
	//delete(smCtrl.output_byte);

	::DeleteCriticalSection( &SSync );
}
/*
void SharedMem::_setConfig(int _input, int _output)
{
	inputNo = _input;
	outputNo = _output;
	smCtrl[0].input_byte = (byte*)malloc(sizeof(byte)*inputNo);
	smCtrl[0].output_byte = (byte*)malloc(sizeof(byte)*outputNo);
	smCtrl[1].input_byte = (byte*)malloc(sizeof(byte)*inputNo);
	smCtrl[1].output_byte = (byte*)malloc(sizeof(byte)*outputNo);
	smCtrl[2].input_byte = (byte*)malloc(sizeof(byte)*inputNo);
	smCtrl[2].output_byte = (byte*)malloc(sizeof(byte)*outputNo)
	
}
*/
void SharedMem::_set_Offset(int index, int axis, double val)
{
	for (int i=0; i<NUMBER_OF_AXIS;i++)
	{
		if(i == axis)
		smTP[index].point[i]=val;
		else
		smTP[index].point[i]=0;
	}
}

void SharedMem::_set_Axis(int index, bool x, bool y, bool z)
{
	smTP[index].using_axis[0] = x;
	smTP[index].using_axis[1] = y;
	smTP[index].using_axis[2] = z;
}

bool SharedMem::Command_Write(Command cmd)
{
	bool rtn;

	::EnterCriticalSection(&SSync);
	if (smCmd.command_No == Command_None)
	{
		smCmd = cmd	;
		rtn = true;
	}
	else
		rtn =  false;//남은 커맨드가 있어서 실행 안됨
	::LeaveCriticalSection(&SSync);
	
	return rtn;
}

SharedMem::Command SharedMem::Command_Read(void)
{
	::EnterCriticalSection(&SSync);
	Command tmp;
	tmp = smCmd;
	smCmd.command_No = Command_None;
	
	return tmp;
	::LeaveCriticalSection(&SSync);
}

void SharedMem::Ctrl_Write(Ctrl ctrlSt)
{
	smCtrl = ctrlSt;

}

SharedMem::Ctrl SharedMem::Ctrl_Read(void)
{
	return smCtrl;
}


SharedMem::Running_Info* SharedMem::GetRunningInfo(void)
{
	return &smRunInfo;
}

void SharedMem::SetRunningInfo(Running_Info runInfo)
{
	smRunInfo = runInfo;
}

void SharedMem::SetErrorInfo(Error_Info errInfo)
{
	smErrInfo = errInfo;
}

SharedMem::Error_Info* SharedMem::GetErrorInfo(void)
{
	return &smErrInfo;
}

void SharedMem::SetTeachPoint(SharedMem::Teach_Point* tp)
{
	int i=0, k=0;
	CString temp_name, temp_val;
	while (i<NUMBER_OF_TEACH)
	{
		smTP[i] = tp[i];
		//사용하는 축갯수 검색
		k=0;
		for(int j = 0; j<NUMBER_OF_AXIS; j++)
		{
			if(smTP[i].using_axis[j])
				k++;
		}
		//축갯수가 1개일 때와 3개일 때로 나눠서 Config Map에 저장
		if (k  == 1)
		{
			for(int j = 0; j<NUMBER_OF_AXIS; j++)
			{
				if(smTP[i].using_axis[j])
					{
					temp_val.Format(_T("%.3f"), smTP[i].point[j]);
					systemmanagerconfig->map[smTP[i].point_name] = temp_val;
					}
			}
		}
		else if(k == 2) //Unload 로봇 3축의 모터 번호에 따라 수정해야함
		{
			temp_name = smTP[i].point_name + _T("_X");
			temp_val.Format(_T("%.3f"), smTP[i].point[0]);
			systemmanagerconfig->map[temp_name] = temp_val;

			temp_name = smTP[i].point_name + _T("_Y");
			temp_val.Format(_T("%.3f"), smTP[i].point[1]);
			systemmanagerconfig->map[temp_name] = temp_val;
			
		}
		else if(k == 3) //Unload 로봇 3축의 모터 번호에 따라 수정해야함
		{
			temp_name = smTP[i].point_name + _T("_X");
			temp_val.Format(_T("%.3f"), smTP[i].point[0]);
			systemmanagerconfig->map[temp_name] = temp_val;
			
			temp_name = smTP[i].point_name + _T("_Y");
			temp_val.Format(_T("%.3f"), smTP[i].point[1]);
			systemmanagerconfig->map[temp_name] = temp_val;

			temp_name = smTP[i].point_name + _T("_Z");
			temp_val.Format(_T("%.3f"), smTP[i].point[2]);
			systemmanagerconfig->map[temp_name] = temp_val;
		}
		i++;
	}
	systemmanagerconfig->UpdateConfig(Config_path);
}

SharedMem::Teach_Point* SharedMem::GetTeachPoint(void)
{
	return smTP;
}

SharedMem::Teach_Point SharedMem::GetTeachPoint(CString tpName)
{
	return *(Teach_Point*)TPMap[tpName];
}


void SharedMem::UpdateTeachPoint(SharedMem::Teach_Point tp, int index)
{
	smTP[index] = tp;
}


void SharedMem::UpdateTeachPoint(SharedMem::Teach_Point tp, CString tpName)
{
	*(Teach_Point*)TPMap[tpName] = tp;
}

void SharedMem::UpdateTPConfigFile()
{
	int i=0, k;
	CString temp_name, temp_val;
	while (i<NUMBER_OF_TEACH)
	{
		k=0;
		//사용하는 축갯수 검색
		for(int j = 0; j<NUMBER_OF_AXIS; j++)
		{
				
			if(smTP[i].using_axis[j])
				k++;
		}
		//축갯수가 1개일 때와 3개일 때로 나눠서 Config Map에 저장
		if (k  == 1)
		{
			for(int j = 0; j<NUMBER_OF_AXIS; j++)
			{
				if(smTP[i].using_axis[j])
				{
					temp_val.Format(_T("%.3f"), smTP[i].point[j]);
					systemmanagerconfig->map[smTP[i].point_name] = temp_val;
				}
			}
		}
		else if(k == 2) //Unload 로봇 3축의 모터 번호에 따라 수정해야함
		{
			temp_name = smTP[i].point_name + _T("_X");
			temp_val.Format(_T("%.3f"), smTP[i].point[0]);
			systemmanagerconfig->map[temp_name] = temp_val;

			temp_name = smTP[i].point_name + _T("_Y");
			temp_val.Format(_T("%.3f"), smTP[i].point[1]);
			systemmanagerconfig->map[temp_name] = temp_val;

		}
		else if(k == 3) //Unload 로봇 3축의 모터 번호에 따라 수정해야함
		{
			temp_name = smTP[i].point_name + _T("_X");
			temp_val.Format(_T("%.3f"), smTP[i].point[0]);
			systemmanagerconfig->map[temp_name] = temp_val;

			temp_name = smTP[i].point_name + _T("_Y");
			temp_val.Format(_T("%.3f"), smTP[i].point[1]);
			systemmanagerconfig->map[temp_name] = temp_val;

			temp_name = smTP[i].point_name + _T("_Z");
			temp_val.Format(_T("%.3f"), smTP[i].point[2]);
			systemmanagerconfig->map[temp_name] = temp_val;
		}
		i++;
	}
	systemmanagerconfig->UpdateConfig(Config_path);
}
/*
SharedMem::Step_Info SharedMem::GetSampleStep(void)
{
	return sampleStep;
}

void SharedMem::SetSampleStep(Step_Info sample)
{
	sampleStep = sample;
}

SharedMem::Step_Info SharedMem::GetStampStep(void)
{
	return StampStep;
}

void SharedMem::SetStampStep(Step_Info stamp)
{
	StampStep = stamp;
}*/