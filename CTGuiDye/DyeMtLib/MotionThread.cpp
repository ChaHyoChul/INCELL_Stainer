#include "StdAfx.h"
#include "MotionThread.h"
#include "SharedMem.h"
CMotionThread* CMotionThread::pinstance = NULL;

CMotionThread* CMotionThread::Instance(void)
{
	if(pinstance == NULL)
	{
		pinstance = new CMotionThread();
		pinstance->Create( 100, IThread::ThreadType_Continue );
	}
	return pinstance;
}

CMotionThread::CMotionThread(void)
{
	//공유 메모리 초기화 및 runmode 연결
		
	fillLoader = false;
	isAddCassete = false;
	//readyTakeInCommand = false;
	//emptybufIndex = 0;
	
	DemoMode = false;
	DemoContinueMode = false;
	OffsetTime = 0;
	curTime = 0;
	stTime = 0;
	CString temp;
	for (int i=0;i<8;i++)
	{
		nStep_[i] = 0;
	}
	hwndparent = NULL;
	isGrab = false;
	stopTime = 0;
	restartTime = 0;
	bIsShutdownContinueStart = false;

	// hccha.22.04.29
	is_running_start_button = false;
}

CMotionThread::~CMotionThread(void)
{
	delete shMemory;
	delete config;
	delete log;
	delete MotionCtrl;
	delete CasMgr;
	//delete ServerThread;
	//ServerThread->Stop();
	ClientSock->disconnect();
}
/*
void CMotionThread::checkWaterHeight()
{
	for (int i=0;i<PumpNo;i++)
	{
		autoFillPump[i].isFill = shMemory->smRunInfo.IsFilledSol[autoFillPump[i].X_Pos][autoFillPump[i].Y_Pos];
		
	}
}
*/

bool CMotionThread::Motion_Done()
{
	return Motion_Done(Robot_Stop);
}

bool CMotionThread::Motion_Done(IOID MID)
{
	int mid = (int)MID;
	int ctrlID = mid/100;
	int ch = (mid-(ctrlID*100))/10;
	int bit = (mid-(ctrlID*100)-(ch*10));
	bool rtn;
	if (ctrlID == 1)
	{
		if((shMemory->smCtrl.input_byte[ch-1]>>(bit))&0x01) rtn = true;
		else rtn = false;
		//return MotionCtrl->PRC->chi(ch,bit);
	} 
	else if(ctrlID == 2)
	{
		if((shMemory->smCtrl.output_byte[ch-1]>>(bit))&0x01) rtn = true;
		else rtn = false;
		//return !MotionCtrl->PRC->cho(ch,bit);
	}

	else
		rtn = false;
		//return false;
	if (MID == Exist_Check)
	{
	
		if (Exsist_Senosr)
		{
			rtn = !rtn;
		}

	}
	return rtn;

}

void CMotionThread::Execute(void)
{
	//상태 체크 함수
	//cmd = shMemory->Command_Read();
	//doCommand(cmd);
	
#if S_TEST==1
		return;
#else
	try
	{

		updateState();
		/*
		if (shMemory->smRunInfo.smearConnection)
		{

			clientSockCommand();

		}
		if (shMemory->smRunInfo.sealConnection)
		{
			shMemory->psock->GetState();
			serverSockCommand();
		}
		*/
		if ((runMode != SharedMem::TStop && runMode != SharedMem::To_Stop))
		{
			if (Motion_Done(ExternEMO))
			{
				changeRunMode(SharedMem::To_Stop,true);
			}
		}
		if ((runMode == SharedMem::To_Run || runMode == SharedMem::TRun) && DemoMode != true)
		{
			if(!Motion_Done(DoorSensor_L) || !Motion_Done(DoorSensor_R))
			{
				log->WriteLog(CLogManager::Exception,_T("Door is open."));
				throw CMtException(CMtException::Thread,"Door is open. Please close the door.");
			}

			if (isGrab && Motion_Done(Exist_Check))
			{
				log->WriteLog(CLogManager::Exception,_T("Missing Cassette"));
				throw CMtException(CMtException::Thread,"Missing Cassette");
			}
		}

		switch(runMode)
		{

		case SharedMem::TInit: executeInit();  break;
		case SharedMem::To_Stop: executeToStop(); break;
		case SharedMem::TStop: executeStop(); break;
		case SharedMem::TRun: executeRun(); break;
		case SharedMem::To_Run: executeToRun(); break;
		case SharedMem::TPause: executePause(); break;
		case SharedMem::TError: executeError(); break;
		case SharedMem::Demo: executeDemo();break;
		
		}

		

	}
	catch (CMtException& e)
	{
		errProc(e);
	}

#endif

}

void CMotionThread::doCommand(SharedMem::Command cmd)
{

	switch(cmd.command_No)
	{
	case Command_None:
		break;
	case Command_Reset:
		if(!doErrorReset(logTxt))
			log->WriteLog(CLogManager::Exception,logTxt);
		break;
	case Command_Emergency:
		if(!doEmergency(logTxt))
			log->WriteLog(CLogManager::Exception,logTxt);
		break;
	case Command_Stop:
		if(!doStop(logTxt))
			log->WriteLog(CLogManager::Exception,logTxt);
		break;
	case Command_Pause:
		if(!doPause(logTxt))
			log->WriteLog(CLogManager::Exception,logTxt);
		break;
	case Command_Run:
	
			if(!doRun(logTxt))
			{
					log->WriteLog(CLogManager::Exception,logTxt);
			}
				break;
	case Command_Initialize:
		if(!doInit(logTxt))
			log->WriteLog(CLogManager::Exception,logTxt);
		break;
	case Command_StartMotorPositionUpload:
		shMemory->smCtrl.mot_pos_flag = true;
		break;
	case Command_StopMotorPositionUpload:
		shMemory->smCtrl.mot_pos_flag = false;
		break;
	case Command_Load:
		if (runMode == SharedMem::TStop ||SharedMem::TPause)
		{
			log->WriteLog(CLogManager::Thread,_T("Cassette Load Start"));
			nSG = cmd.param;
			//loadCassete();
		}
		break;

	case Command_DemoMode:
		if (DemoMode)
		{
			//DemoMode = false;
			shMemory->smRunInfo.Operating_Mode = 0;
		} 
		else
		{
			DemoMode = true;
			shMemory->smRunInfo.Operating_Mode = 1;
		}
		
		break;
	}
}

/*
bool CMotionThread::reStart(CString& strErrMsg)
{
	bool brtn = true;

	if(runMode == SharedMem::TPause && runMode == SharedMem::TStop)
	{
		log->WriteLog(CLogManager::Thread,_T("Restart"));
		if(((nStep_[SharedMem::TRun]-100)%1000)==0)
		{
			nStep_[SharedMem::TRun]-=100;
			changeRunMode(SharedMem::To_Run,true);
		}
		else
		{
			changeRunMode(SharedMem::To_Run,true);

		}
	}
	else
	{
		strErrMsg=_T("Current Mode must not be Run or To Run mode");
		brtn = false;
	}
	return brtn;
}
*/
bool CMotionThread::doInit(CString& strErrMsg)
{
	bool bRtn;
	strErrMsg=_T("");
	if(runMode == SharedMem::TStop||runMode==SharedMem::TPause)
	{
		log->WriteLog(CLogManager::Thread,_T("Do Init Mode"));
		changeRunMode(SharedMem::TInit,true);
		bRtn = true;
	}
	else
	{
		strErrMsg=_T("Current Mode is not Stop Mode");
		bRtn = false;
	}
	return bRtn;

}

bool CMotionThread::doStop(CString& strErrMsg)
{
	bool bRtn = true;
	strErrMsg=_T("");
	if(runMode != SharedMem::TRun && runMode != SharedMem::To_Stop)
	{
		strErrMsg=_T("Current Mode is not To_Stop or Run Mode");
		bRtn = false;
	}
	else
	{
		log->WriteLog(CLogManager::Thread, _T("Do Stop Mode"));
		changeRunMode(SharedMem::To_Stop, true);
		bRtn = true;
	}
	return bRtn;
}

bool CMotionThread::doPause(CString& strErrMsg)
{
	bool bRtn = true;
	strErrMsg=_T("");
	if(runMode != SharedMem::TRun )
	{
		strErrMsg=_T("Current Mode is not Run Mode");
		bRtn = false;
	}
	else
	{
		log->WriteLog(CLogManager::Thread, _T("Do Pause Mode"));
		changeRunMode(SharedMem::TPause, true);
		bRtn = true;
	}
	return bRtn;
}

bool CMotionThread::doRun(CString& strErrMsg)
{
	bool bRtn;
	strErrMsg=_T("");
	if(runMode == SharedMem::TStop || runMode == SharedMem::TPause)
	{
		if (Motion_Done(ExternEMO))
		{
			log->WriteLog(CLogManager::Exception,_T("Current State is Stop"));
			CMessage = _T("Release Stop Button");
			// hccha. 22.04.30 
			::PostMessage(hwndparent, WM_FINAL, 0, 0);
			//::SendMessage(hwndparent, WM_FINAL, 0, 0);
			bRtn = true;
		}
		else
		{
			if(SharedMem::Instance()->isRunningStarted)
			{
				SharedMem::Instance()->isRunning = true;
			}

			log->WriteLog(CLogManager::Thread,_T("Do Run Mode"));
			changeRunMode(SharedMem::To_Run,true);
	//		SharedMem::Instance()->isRunning = true;
			bRtn = true;
		}
	}
	else
	{
		strErrMsg=_T("Current Mode is not Stop Mode");
		bRtn = false;
	}
	return bRtn;

}

bool CMotionThread::doDemo(CString& strErrMsg)
{
	bool bRtn;
	strErrMsg=_T("");
	if(runMode == SharedMem::TStop || runMode == SharedMem::TPause)
	{
		log->WriteLog(CLogManager::Thread,_T("Do Demo Mode"));
		changeRunMode(SharedMem::Demo,true);
		bRtn = true;
	}
	else
	{
		strErrMsg=_T("Current Mode is not Stop Mode");
		bRtn = false;
	}
	return bRtn;

}

bool CMotionThread::doEmergency(CString& strErrMsg)
{
	bool rtn = true;
	
	strErrMsg=_T("");
	prc_comm& PRC = *(MotionCtrl->PRC);

	try
	{
		log->WriteLog(CLogManager::Thread,_T("User Emergency"));
		strErrMsg = "User Emergency";
		//1번 제어기 EMG: 정지 후 서보 오프
		//PRC.ass();
		//PRC.iot(&err, 1);
		shMemory->smRunInfo.nctrl_State = SharedMem::CError;
	
		changeRunMode(SharedMem::TError,true);
	}
	catch (CMtException& e)
	{
		errProc(e);
	}

	return rtn;

}

bool CMotionThread::doErrorReset(CString& strErrMsg)
{
	bool rtn = true;
	strErrMsg=_T("");
	prc_comm& PRC = *(MotionCtrl->PRC);
	try
	{
		if(runMode == SharedMem::To_Run || runMode == SharedMem::TRun){
			strErrMsg = "Can not Error Reset in Run/To Run mode";
			rtn = false;
		}
		else
		{
			log->WriteLog(CLogManager::Thread,_T("Error Reset"));
			strErrMsg = "Error Reset";
			PRC.drt();
			//PRC.enable();
			shMemory->smRunInfo.nctrl_State = SharedMem::CError;

			changeRunMode(SharedMem::To_Stop,true);
		}

	}
	catch (CMtException& e)
	{
		errProc(e);
	}
	return rtn;
}

void CMotionThread::updateState()
{

	prc_comm& PRC = *(MotionCtrl->PRC);


	//logTxt.Format(_T("Update Controller State"));
	//log->WriteLog(CLogManager::Thread,logTxt);
	
	//RUN Mode update
	shMemory->smRunInfo.rthread_State = runMode;
	//Step 정보 update
	//MotionCtrl->isFillBuffer(shMemory->smRunInfo.EmptyBuffer,BufferNumber);
	/*
	for (int i=0;i<BufferNumber;i++)
	{
		if(!(shMemory->smRunInfo.EmptyBuffer[i]))
		{
			emptybufIndex = i+1;
			break;
		}
		else
			emptybufIndex = 0;
	}
	*/
	//1번 제어기 업데이트
	PRC.idi(shMemory->smCtrl.input_byte);
	PRC.ido(shMemory->smCtrl.output_byte);
	if(shMemory->smCtrl.mot_pos_flag){
		PRC.mps(&(shMemory->smCtrl.mot_pos_x),
			&(shMemory->smCtrl.mot_pos_y),
			&(shMemory->smCtrl.mot_pos_z));

	}
	//PRC.rps(&(shMemory->smCtrl.servo_state));
	
	//PRC.erd(&strerd);

	if(!(shMemory->smRunInfo.isPRCConnect))
	{
		shMemory->smRunInfo.nctrl_State=SharedMem::CNot_Connect;
	}
	else if (Motion_Done(Robot_Err))
	{
		PRC.err(&(shMemory->smCtrl.err_code));
		shMemory->smRunInfo.nctrl_State=SharedMem::CError;
// 		cherr = new char[strerd.GetLength()+1];
// 		WideCharToMultiByte(CP_ACP,0,strerd,-1,cherr,strerd.GetLength()+1,NULL,NULL);
// 
// 		
// 		throw CMtException(CMtException::PRC,cherr);
		
		string cherr;
		cherr = CT2CA(shMemory->smCtrl.err_code.operator LPCWSTR());	
		if (runMode != SharedMem::TError)
		{
			cherr = "Controller Error " + cherr;
			log->WriteLog(CLogManager::Exception,_T("Controller Error"));
			throw CMtException(CMtException::PRC,(LPSTR)(LPCSTR)cherr.data());
		}		

	}
	else if (!Motion_Done(Robot_ORG))
	{
		shMemory->smRunInfo.nctrl_State=SharedMem::CNot_Ready;

	}
	else if (Motion_Done(Robot_Run))
	{
		shMemory->smRunInfo.nctrl_State=SharedMem::CRun;
	}	
	else
	{
		shMemory->smRunInfo.nctrl_State=SharedMem::CReady;
	}
		
}

bool CMotionThread::loadCassete(int num)
{
		//CString strErr;
	//if(shMemory->smRunInfo.NumCassete <shMemory->smRunInfo.maxCassete)
	//{
		CReceipe& rcp = *(shMemory->smRcp);
		//fillLoader = true;
		//isAddCassete = true;
		SharedMem::Instance()->bIsFirstRackFinishCheck = false;
		SharedMem::Instance()->bIsFirstRackFinishCheck_ForProgressBar = false;

		if (num == 1)
		{
			CCassete* newcas = new CCassete(rcp.stepTime,1,shMemory->LoaderPos[0][0],shMemory->LoaderPos[0][1]);
			CasMgr->AddCassete(newcas);
			CasMgr->updateCasseteInfo();
			//shMemory->smRunInfo.NumCassete=CasMgr->no_cassete;
			shMemory->numCasetteInserted = num;	
			return true;
		} 
		else if(num == 2) 
		{
			CCassete* newcas1 = new CCassete(rcp.stepTime,1,shMemory->LoaderPos[0][0],shMemory->LoaderPos[0][1]);
			CasMgr->AddCassete(newcas1);
			CCassete* newcas2 = new CCassete(rcp.stepTime,2,shMemory->LoaderPos[1][0],shMemory->LoaderPos[1][1]);
			CasMgr->AddCassete(newcas2);
			CasMgr->updateCasseteInfo();
			//shMemory->smRunInfo.NumCassete=CasMgr->no_cassete;
			shMemory->numCasetteInserted = num;
			return true;
		}
		else
		{
			log->WriteLog(CLogManager::Exception,_T("Max Cassette Number Exceeds"));
			throw CMtException(CMtException::Thread,"Max Cassette Number Exceeds");
			return false;
		}

		

		
	//}
		/*
	else
	{
		strErr.Format(_T("The Maximum Number of Loadable Cassettes Exceed - Max No. Cassette : %d"),shMemory->smRunInfo.maxCassete );
		::AfxMessageBox(strErr);
		}*/
}
/*
void CMotionThread::clientSockCommand()
{
	char buf[BUFFERSIZE];
	CString rsp;
	CString tmp;
	ClientSock->ReceivePacket(buf,BUFFERSIZE);
	rsp=buf;
	ZeroMemory(buf,BUFFERSIZE);
	if (strstr(buf,"Take_OUT")!=NULL)
	{
		::AfxExtractSubString(rsp,rsp,0,'\n');
		::AfxExtractSubString(rsp,rsp,0,'\r');
		::AfxExtractSubString(tmp,rsp,1,' ');
		nSG = _wtoi(tmp);
		loadCassete();
		ClientSock->SendOK();
	} 
	else if (strstr(buf,"Take_IN")!=NULL)
	{	
		
		readyTakeInCommand = true;
		ClientSock->SendOK();
		
	}
	else if (strstr(buf,"GetState")!=NULL)
	{
		ClientSock->SendState();
	}

}

void CMotionThread::serverSockCommand()
{
	char buf[BUFFERSIZE];
	CString rsp;
	CString tmp;
	int state;
	shMemory->psock->ReceivePacket(buf,BUFFERSIZE);
	rsp=buf;
	ZeroMemory(buf,BUFFERSIZE);
	if (strstr(buf,"Take_OUT")!=NULL)
	{
		log->WriteLog(CLogManager::Thread,_T("Take_OUT Command Received"));
		if (emptybufIndex<BufferNumber)
		{

			doTakeOutBufferFill = true;
		}
		else
		{
			log->WriteLog(CLogManager::Thread,_T("No More Buffers"));
			throw CMtException(CMtException::Thread,"No More Buffers");
		}
	} 
	else if (strcmp((LPSTR)(LPCTSTR)rsp,"Take_IN\r\n"))
	{	

		
	}
	else if (strstr(buf,"SendState")!=NULL)
	{
		
		::AfxExtractSubString(rsp,rsp,0,'\n');
		::AfxExtractSubString(rsp,rsp,0,'\r');
		log->WriteLog(CLogManager::Thread,_T("Received")+rsp);
		::AfxExtractSubString(tmp,rsp,1,' ');
		state = _wtoi(tmp);
		if (state == 0)
		{
			readySeal = true;
		} 
		else if(state == 1)
		{
			readySeal = false;
		}
	}

}
*/

void CMotionThread::changeRunMode(SharedMem::RUNNING_THREAD_STATE _runMode, bool resetStep)
{
	if(runMode == _runMode)
	{
		return ;
	}

	runMode = _runMode;
	if(resetStep){
		nStep_[(int)runMode] = 1;
	}
	CString strMsg;
	switch( runMode ) 
	{
	case SharedMem::TStop:		strMsg.Format( _T("Change RunMode [Stop]") );	break;	
	case SharedMem::To_Stop:	strMsg.Format( _T("Change RunMode [ToStop]") ); break;
	case SharedMem::TInit:		strMsg.Format( _T("Change RunMode [Init]") );	break;
	case SharedMem::TRun:		strMsg.Format( _T("Change RunMode [Run]") );	break;
	case SharedMem::To_Run:		strMsg.Format( _T("Change RunMode [ToRun]") );	break;
	case SharedMem::TError:		strMsg.Format( _T("Change RunMode [Error]") );	break;
	case SharedMem::Demo:		strMsg.Format( _T("Change RunMode [Demo]") );	break;
	default: strMsg.Format( _T("Change RunMode [None]") ); break;
	}
	log->WriteLog(CLogManager::Thread,strMsg);
}

void CMotionThread::deleteCassette(int index)
{
	int tmppos[2];
	isGrab = false;
	tmppos[0] = CasMgr->GetCassete(index)->pos[0];
	tmppos[1] = CasMgr->GetCassete(index)->pos[1];
	CasMgr->deleteCasseteInfo(index);
	::PostMessage(hwndparent, WM_POS2, tmppos[0],tmppos[1] );
	nStep_[SharedMem::TRun] = 0;
		
}

void CMotionThread::resetStep()
{
	nStep_[SharedMem::TRun] = 1;
}

void CMotionThread::executeStop()
{
	int& step = nStep_[SharedMem::TStop];

	switch(step)
	{
	case 0: break;
	case 1:
		SharedMem::Instance()->isRunning = false;
		step = 0;
		break;
	}

}

void CMotionThread::executeToStop()
{
	int& step = nStep_[SharedMem::To_Stop];

	switch(step)
	{
	case 0: break;
	case 1:
		CloseWaterSol();
		::PostMessage(hwndparent, WM_SOL, 2, 0);

		if (stopTime == 0)
		{
			stopTime = GetTickCount();
		}	
		//IOTST out;
		//out.ch = 1;
		//out.bit = 6;
		//out.sign = '-';
		//MotionCtrl->PRC->iot(&out,1);
		step = 100;
		break;
	case 100:
		if(Motion_Done() == true) 
		{
			MotionCtrl->UpTransRobot(0);
			step = 1000;
		}
		break;
	case 1000:
		if(Motion_Done() == true)
			step = 2000;
		break;
	case 2000:
		// hccha.22.04.29 
		if (CMotionThread::Instance()->DemoMode == true && 
			CMotionThread::Instance()->is_running_start_button == true) 
		{
			changeRunMode(SharedMem::To_Run, true);
			break;
		}
		// 
		step = 0;
		changeRunMode(SharedMem::TStop, true);
		break;
	}

}

void CMotionThread::executeToRun()
{
	int& step = nStep_[SharedMem::To_Run];
	int isHandle = -1;
	switch(step)
	{
	case 0: break;
	case 1:
		if(CasMgr->no_cassete == 0){
 		CasMgr->readCasseteInfo();
		}
		step = 1000;
		break;
	case 1000:
		
		for(int i=0;i<CasMgr->no_cassete;i++){
			if (CasMgr->GetCassete(i)->IsHandle)
			{
				isHandle = i;
				break;
			} 			
		}
		if (isHandle != -1)
		{
			if(!(CasMgr->readRunstep(&nStep_[SharedMem::TRun],&oprTime,&curTime,&OffsetTime,&stTime,&isGrab)))
			{
				CMessage = _T("Running Information Load Fails");
				// hccha.22.04.30 
				::PostMessage(hwndparent, WM_FINAL, 0,0 );
				//::SendMessage(hwndparent, WM_FINAL, 0,0 );
// 				int tmppos[2];
// 				tmppos[0] = CasMgr->GetCassete(isHandle)->pos[0];
// 				tmppos[1] = CasMgr->GetCassete(isHandle)->pos[1];
// 				//deleteCassette(isHandle);
// 				CasMgr->updateCasseteInfo();
// 				//nStep_[SharedMem::TRun] = 0;
// 				changeRunMode(SharedMem::TStop,true);
// 				::PostMessage(hwndparent, WM_POS2, tmppos[0],tmppos[1] );
				//return;

			}
// 			else
// 			{
			shMemory->smRunInfo.runningCassete = isHandle;
//			}
		}
	
		step = 2000;
		break;	
	case 2000:
		//IOTST out;
		//out.ch = 1;
		//out.bit = 6;
		//out.sign = '+';
		//MotionCtrl->PRC->iot(&out,1);
		if (CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(0))->stage != 0)
		{
		
		restartTime = GetTickCount();
		for (int i=0; i<CasMgr->no_cassete;i++)
		{
			POSITION lstpos;
			lstpos = CasMgr->casseteset.FindIndex(i);
			CasMgr->casseteset.GetAt(lstpos)->_endTime += (restartTime - stopTime);
		}	
			
		}
		stopTime = 0;
		step = 5000;
		break;
	case 5000:
		
		OpenWaterSol();
		::PostMessage(hwndparent, WM_SOL, 1, 0);

		if( nStep_[SharedMem::TRun] < 1000 ) {
			changeRunMode( SharedMem::TRun, true);
		} else {
			//changeRunMode( SharedMem::TRun, FALSE );
			if(((nStep_[SharedMem::TRun]-100)%1000)==0)
			{
				nStep_[SharedMem::TRun]-=100;
				changeRunMode(SharedMem::TRun,false);
			}
			else if(((nStep_[SharedMem::TRun]-200)%1000)==0)
			{
				OffsetTime = curTime  - stTime;
				nStep_[SharedMem::TRun]-=200;
				changeRunMode(SharedMem::TRun,false);
			}
			else
			{
				changeRunMode(SharedMem::TRun,false);

			}
			
		}
		step = 0;
		break;
	}

}

void CMotionThread::executePause()
{
	int& step = nStep_[SharedMem::TPause];

	switch(step)
	{
	case 0: break;
	case 1:
		if (stopTime == 0)
		{
			stopTime = GetTickCount();
		}		
		MotionCtrl->PRC->ass();		
		step = 0;
		break;

	}

}

void CMotionThread::executeInit()
{
	int& step = nStep_[SharedMem::TInit];
	prc_comm& PRC = *(MotionCtrl->PRC);
	switch(step)
	{
	case 0: break;
	case 1: 
		
		step = 1000;
		break;
	case 1000:
		if(Motion_Done())
			step = 2000;
		break;
	case 2000:
		checkCtrl();
		step = 3000;
		break;
	case 3000:
		
		CloseWaterSol();
		::PostMessage(hwndparent, WM_SOL, 2, 0);
		PRC.org();
		
		step = 4000;
		break;
	case 4000:
		if(Motion_Done() == true)
		{
			step = 5000;
		}
		break;
	case 5000:
		initRunInfo();
		step = 6000;
		break;

	case 6000:
		
		if(CasMgr->no_cassete >= 1)
		{
			if (CasMgr->no_cassete==1)
			{
				deleteCassette(0);
			} 
			else
			{
				deleteCassette(0);
				deleteCassette(0);
			}
		}
		changeRunMode(SharedMem::To_Stop,true);
		step = 0;
		break;

	}

}

void CMotionThread::executeError()
{
	int& step = nStep_[SharedMem::TError];

	switch( step )
	{
	case 0: break;
	case 1: 
		CloseWaterSol();
		::PostMessage(hwndparent, WM_SOL, 2, 0);
		

		if (stopTime == 0)
		{
			stopTime = GetTickCount();
		}	
		MotionCtrl->PRC->ass();
		step = 100;
		break;
	case 100:	
		if (Motion_Done())
		{
			step = 1000;
		}
		break;
	case 1000:
		MotionCtrl->PRC->drt();
		MotionCtrl->UpTransRobot(0);
		step = 1100;
		break;
	case 1100:
		if (Motion_Done())
		{
			step = 0;
		}
		break;	

	}
}

void CMotionThread::checkCtrl(void)
{
	prc_comm& PRC = *(MotionCtrl->PRC);

	logTxt.Format(_T("Check Controller"));
	log->WriteLog(CLogManager::Thread,logTxt);
	
	shMemory->smRunInfo.rthread_State = runMode;
	PRC.ver(&(shMemory->smCtrl.ver));
	PRC.idi(shMemory->smCtrl.input_byte);
	PRC.ido(shMemory->smCtrl.output_byte);
	shMemory->smCtrl.mot_pos_flag = false;
	shMemory->smCtrl.mot_pos_x = 0;
	shMemory->smCtrl.mot_pos_y = 0;
	shMemory->smCtrl.mot_pos_z = 0;
	//PRC.rps(&(shMemory->smCtrl.servo_state));
	shMemory->smCtrl.err_code = _T("");
	if(!(shMemory->smRunInfo.isPRCConnect))
	{
		shMemory->smRunInfo.nctrl_State=SharedMem::CNot_Connect;
	}
	else if (Motion_Done(Robot_Err))
	{
		shMemory->smRunInfo.nctrl_State=SharedMem::CError;
		string cherr;
		cherr = CT2CA(shMemory->smCtrl.err_code.operator LPCWSTR());
		cherr = "Controller Error " + cherr;
		throw CMtException(CMtException::PRC,(LPSTR)(LPCSTR)cherr.data());
		
		//doEmergency(logTxt);
	}
	else if (!Motion_Done(Robot_ORG))
	{
		shMemory->smRunInfo.nctrl_State=SharedMem::CNot_Ready;
	}
	else if (Motion_Done(Robot_Run))
	{
		shMemory->smRunInfo.nctrl_State=SharedMem::CRun;
	}	
	else
	{
		shMemory->smRunInfo.nctrl_State=SharedMem::CReady;
	}
		
		
}
void  CMotionThread::initRunInfo(void)
{
	logTxt.Format(_T("Initiate Running Information"));
	log->WriteLog(CLogManager::Thread,logTxt);
	SharedMem::Running_Info& runInfo = shMemory->smRunInfo;
	
	runInfo.rthread_State = SharedMem::TInit;
	runInfo.runningCassete = 0;
	runInfo.NumCassete = 0;
	//runInfo.pCassete = NULL;
	/*
	runInfo.maxCassete = 0;
	runInfo.smearConnection = false;
	runInfo.sealConnection = false;
	runInfo.BathIndextoFill = None;
	for (int i=0;i<NUMBER_OF_X;i++)
	{
		for (int j=0;j<NUMBER_OF_Y;j++)
		{
			runInfo.IsFilledSol[i][j] = true;
		}
	}
	for (int k=0;k<BufferNumber;k++)
	{
		runInfo.EmptyBuffer[k] = false;
	}
	*/

}



void CMotionThread::errProc(CMtException e)
{
	
	MotionCtrl->PRC->ass();//로봇정지
	
	shMemory->smErrInfo.module_ID = e.EX_ID;
	shMemory->smErrInfo.strError = e.EX_Str;
	
	if(runMode != SharedMem::TError)
	{
		CMessage = e.EX_Str;
		if(hwndparent != NULL){
			// hccha.22.04.30 
			::PostMessage(hwndparent, WM_FINAL, 0, 0);
			//::SendMessage(hwndparent, WM_FINAL, 0, 0);
		}
	}
	changeRunMode(SharedMem::TError,true);//에러모드
	
}

void CMotionThread::executeDemo()
{
	int& step = nStep_[SharedMem::Demo];
	SharedMem::Running_Info& runInfo = shMemory->smRunInfo;
	
	switch(step)
	{
	case 0: break;
	case 1: 

		MotionCtrl->ORGTransRobot();
		//grabCnt = 0;
		step = 1000;
		break;
	case 1000:
		if(Motion_Done())
			step = 20000;
		break;
	case 20000:
		MotionCtrl->MoveToTank(0,0,true);
		step = 20100;
		break;
	case 20100:
		if(Motion_Done(Robot_Run))
			step = 21000;
		break;
	case 21000:
		MotionCtrl->DownTransRobot(0);
		step = 21100;
		break;
	case 21100:
		if(Motion_Done())
			step = 22000;
		break;
	case 22000:
		MotionCtrl->GrabCassete(0,0);
		step = 22100;
		break;
	case 22100:
		if(Motion_Done()&&!Motion_Done(Exist_Check))
		{
			
				step = 24000;
			
		}
		break;
		/*
	case 23000:
		MotionCtrl->ReleaseCassete(DemoStepX,DemoStepY);
		step = 23100;
		break;
	case 23100:
		if(Motion_Done())
			step = 24000;
		break;
		*/
	case 24000:
		MotionCtrl->UpTransRobot(0);
		step = 24100;
		break;
	case 24100:
		if(Motion_Done())
		{
			step = 25000;
		}
		break;
	case 25000:
		MotionCtrl->MoveToTank(2,0,false);
		step = 25100;
		break;
	case 25100:
		if(Motion_Done(Robot_Run))
			step = 26000;
		break;
	case 26000:
		MotionCtrl->DownTransRobot(0);
		step = 26100;
		break;
	case 26100:
		if(Motion_Done())
			step = 27000;
		break;
	case 27000:
		MotionCtrl->UpTransRobot(0);
		step = 27100;
		break;
	case 27100:
		if(Motion_Done())
			step = 28000;
		break;
	case 28000:
		MotionCtrl->MoveToTank(2,1,false);
		step = 28100;
		break;
	case 28100:
		if(Motion_Done(Robot_Run))
			step = 29000;
		break;
	case 29000:
		MotionCtrl->DownTransRobot(0);
		step = 29100;
		break;
	case 29100:
		if(Motion_Done())
			step = 30000;
		break;
	case 30000:
		MotionCtrl->UpTransRobot(0);
		step = 30100;
		break;
	case 30100:
		if(Motion_Done())
			step = 31000;
		break;
	case 31000:
		MotionCtrl->MoveToTank(0,1,false);
		step = 31100;
		break;
	case 31100:
		if(Motion_Done(Robot_Run))
			step = 32000;
		break;
	case 32000:
		MotionCtrl->DownTransRobot(0);
		step = 32100;
		break;
	case 32100:
		if(Motion_Done())
			step = 33000;
		break;
	case 33000:
		MotionCtrl->UpTransRobot(0);
		step = 33100;
		break;
	case 33100:
		if(Motion_Done())
			step = 34000;
		break;
	case 34000:
		MotionCtrl->MoveToTank(0,0,false);
		step = 34100;
		break;
	case 34100:
		if(Motion_Done())
			step = 35000;
		break;
	case 35000:
		MotionCtrl->DownTransRobot(0);
		isGrab = false;
		step = 35100;
		break;
	case 35100:
		if(Motion_Done())
			step = 36000;
		break;
	case 36000:
		MotionCtrl->ReleaseCassete(0,0);
		
		step = 36100;
		break;
	case 36100:
		if(Motion_Done()){
			
			step = 37000;
		}
		break;
	case 37000:
		MotionCtrl->UpTransRobot(0);
		step = 37100;
		break;
	case 37100:
		if(Motion_Done())
			step = 1;
		break;
		

	}
}

void CMotionThread::executeRun()
{
	int& step = nStep_[SharedMem::TRun];
	SharedMem::Running_Info& runInfo = shMemory->smRunInfo;
	CReceipe& rcp = *(shMemory->smRcp);
	//CCassete*& casSet = CasMgr->CasMgr->casseteseteset;
	int& casIndex = runInfo.runningCassete;
	int cassetteStageIndex = 0;

	switch(step)
	{
	case 0: break;

	case 1000000:
		MotionCtrl->UpTransRobot(0);
		step = 1000100;
		break;
	case 1000100:
		if(Motion_Done())
		{
			if (Motion_Done(Exist_Check)||DemoMode)
			{
				step = 1001000;			
			} 
			else
			{
				log->WriteLog(CLogManager::Thread,_T("Please remove the rack from handler."));
				throw CMtException(CMtException::Thread,"Please remove the rack from handler.");
			}	
		}

		break;
	case 1001000:
		
		switch(shMemory->numSensingCassetteInStartEndBaths)
		{
			case 0:
				MotionCtrl->MoveToTank(shMemory->UnloaderPos[0][0],shMemory->UnloaderPos[0][1],true);	// UnLoader 1st_X , 1st_Y, grap = true
			break;

			case 1:
				MotionCtrl->MoveToTank(shMemory->UnloaderPos[1][0],shMemory->UnloaderPos[1][1],true);	// UnLoader 2nd_X , 2nd_Y, grap = true
			break;
				
			case 3:
				MotionCtrl->MoveToTank(shMemory->LoaderPos[0][0],shMemory->LoaderPos[0][1],true);		// Loader 1st_X , 1st_Y, grap = true
			break;

			case 2:
				MotionCtrl->MoveToTank(shMemory->LoaderPos[1][0],shMemory->LoaderPos[1][1],true);		// Loader 2nd_X , 2nd_Y, grap = true
			break;
		}

		step = 1001100;
		break;
	case 1001100:
		if(Motion_Done())
		{
			if (Motion_Done(Exist_Check)||DemoMode)
			{
				step = 1002000;		
			} 
			else
			{
				log->WriteLog(CLogManager::Thread,_T("Please remove the rack from handler."));
				throw CMtException(CMtException::Thread,"Please remove the rack from handler.");
			}	
		}	
		break;
	case 1002000:
		MotionCtrl->DownTransRobot(0);
		step = 1002100;
		break;
	case 1002100:
		if(Motion_Done())
			step = 1003000;
		break;
	case 1003000:
		switch(shMemory->numSensingCassetteInStartEndBaths)
		{
			case 0:
				MotionCtrl->GrabCassete(shMemory->UnloaderPos[0][0],shMemory->UnloaderPos[0][1]);
			break;

			case 1:
				MotionCtrl->GrabCassete(shMemory->UnloaderPos[1][0],shMemory->UnloaderPos[1][1]);
			break;
				
			case 3:
				MotionCtrl->GrabCassete(shMemory->LoaderPos[0][0],shMemory->LoaderPos[0][1]);
			break;

			case 2:
				MotionCtrl->GrabCassete(shMemory->LoaderPos[1][0],shMemory->LoaderPos[1][1]);
			break;
		}
		
		step = 1003100;
		break;
	case 1003100:
		if(Motion_Done())
			step = 1004000;
		break;
	case 1004000:
		MotionCtrl->UpTransRobot(0);
		step = 1004100;
		break;
	case 1004100:
		if(Motion_Done())
			step = 1004110;
		break;
	case 1004110:
		if(shMemory->numSensingCassetteInStartEndBaths < 2) // numSensingCassetteInStartEndBaths 센서감지 횟수가 2 미만인경우(0, 1인 경우) Unloader check
		{
			if (Motion_Done(Exist_Check)||DemoMode)
			{
				if(shMemory->numCasetteInserted == 2)	// numCasetteInserted(카세트(Rack)개수)가 2인경우
				{
					shMemory->numSensingCassetteInStartEndBaths++;	// shMemory->numCasetteInserted 2이고, shMemory->numSensingCassetteInStartEndBaths 2 미만인경우
				}
				else	// numCasetteInserted(카세트(Rack)개수)가 1인경우
				{
					shMemory->numSensingCassetteInStartEndBaths = shMemory->numSensingCassetteInStartEndBaths+3;	// shMemory->numCasetteInserted 1인 경우 바로 Loader로 넘어가기 위해서 3을 입력. (0,1 = UnLoader Check, 2,3 = Loader Check)
				}

				step = 1000000;
			}
			else
			{
				step = 1005000;		// Release 카세트(카세트를 재자리에 놓기 위해)
				shMemory->UnloaderPosExistError = true;				
			}
		}
		else		// numSensingCassetteInStartEndBaths 센서감지 횟수가 와 2 이상인경우 Loader Check
		{
			if (!Motion_Done(Exist_Check)||DemoMode)
			{

				if(shMemory->numSensingCassetteInStartEndBaths > 2)
				{
					step = 2000;	// shMemory->numSensingCassetteInStartEndBaths 3인경우(마지막 Loader Check가 끝난 상황) -> Recipe대로 동작 시작.
				}
				else
				{
					step = 1005000; // shMemory->numSensingCassetteInStartEndBaths 2인경우 -> Release 카세트(카세트를 재자리에 놓기 위해)
				}
			}
			else
			{
				step = 1000000;

				//error
				CString tempMsg(_T(""));
				tempMsg.Format(_T("Please enter a rack in LoaderPos #%d"), (shMemory->numSensingCassetteInStartEndBaths-1==1)?2:1 );
				log->WriteLog(CLogManager::Thread, tempMsg);
				throw CMtException(CMtException::Thread, CT2CA(tempMsg));
			}
		}

		break;
	case 1005000:
		MotionCtrl->DownTransRobot(0);
		step = 1005100;
		break;
	case 1005100:
		if(Motion_Done())
			step = 1006000;
		break;
	case 1006000:		// 카세트를 원래 위치에 놓기.

		switch(shMemory->numSensingCassetteInStartEndBaths)
		{
			case 0:
				MotionCtrl->ReleaseCassete(shMemory->UnloaderPos[0][0],shMemory->UnloaderPos[0][1]);
			break;

			case 1:
				MotionCtrl->ReleaseCassete(shMemory->UnloaderPos[1][0],shMemory->UnloaderPos[1][1]);
			break;
				
			case 3:
				MotionCtrl->ReleaseCassete(shMemory->LoaderPos[0][0],shMemory->LoaderPos[0][1]);
			break;

			case 2:
				MotionCtrl->ReleaseCassete(shMemory->LoaderPos[1][0],shMemory->LoaderPos[1][1]);
			break;
		}
		
		step = 1006100;
		break;
	case 1006100:
		if(Motion_Done())
			step = 1007000;
		break;
	case 1007000:
		MotionCtrl->UpTransRobot(0);
		step = 1007100;
		break;
	case 1007100:
		if(Motion_Done())
		{
			if (Motion_Done(Exist_Check)||DemoMode)
			{
				step = 1008000;	
			} 
			else
			{
				log->WriteLog(CLogManager::Thread,_T("Cassette Release Fail"));
				throw CMtException(CMtException::Thread,"Cassette Release Fail");
			}	
		}		
		break;
	case 1008000:

		if(shMemory->UnloaderPosExistError)
		{
			shMemory->UnloaderPosExistError = false;
			step = 1000000;
			CString tempMsg(_T(""));
			tempMsg.Format(_T("Please remove the rack from UnloaderPos #%d"),shMemory->numSensingCassetteInStartEndBaths+1);
			log->WriteLog(CLogManager::Thread, tempMsg);
			throw CMtException(CMtException::Thread, CT2CA(tempMsg));
		}

		if(shMemory->numCasetteInserted == 2)
		{
			shMemory->numSensingCassetteInStartEndBaths++;
		}
		else
		{
			shMemory->numSensingCassetteInStartEndBaths = shMemory->numSensingCassetteInStartEndBaths+3;
		}

		if(shMemory->numSensingCassetteInStartEndBaths > 3)
		{
			step = 1000;
		}
		else
		{
			step = 1000000;		
		}
		break;

	//case 1007000:
	//	break;
	//case 1007100:
	//	break;
	//case 1008000:
	//	break;
	//case 1008100:
	//	break;
	//case 1009000:
	//	break;
	//case 1009100:
	//	break;
	//case 1010000:
	//	break;
	//case 1010100:
	//	break;
	
	// Start Run
	case 1: 
		MotionCtrl->UpTransRobot(0);
		orgCnt = 0;
		step = 10;

		break;
	case 10:
		if(Motion_Done())
			step = 20;
		break;
	case 20:
		MotionCtrl->ORGTransRobot();
		//grabCnt = 0;
		orgCnt++;
		step = 100;
		break;
	case 100:
		if(Motion_Done())
			if (Motion_Done(X_Sensor)&&Motion_Done(Y_Sensor)&&Motion_Done(Z_Sensor))
			{
				step = 200;
			} 
			else
			{
				if (orgCnt < 2)
				{
					MotionCtrl->PRC->org();
					int x = (int) Motion_Done(X_Sensor);
					int y = (int) Motion_Done(Y_Sensor);
					int z = (int) Motion_Done(Z_Sensor);
					logTxt.Format(_T("X Sensor : %d, Y Sensor : %d, Z Sensor : %d"), x,y,z);
					log->WriteLog(CLogManager::Thread, logTxt);
					step = 10;
				} 
				else
				{
					log->WriteLog(CLogManager::Exception,_T("ORG Fails"));
					throw CMtException(CMtException::Thread,"ORG Fails");
				}
				
			}			
		break;

	case 200:
		if( SharedMem::Instance()->isRunningStarted )
		{
			step = 1000;
		}
		else
		{
			step = 1000000; // Sensing Cassette in Load Unload Position
		}
		break;
	case 1000:
		/*if (doTakeOutBufferFill)
		{
			log->WriteLog(CLogManager::Thread,_T("Take In Empty Cassette"));
			step = 80000;
			break;
			//빈카세트가 들어왔으므로 일단 버퍼에 채운다.
		}
		else */
//		if (fillLoader&&isAddCassete)
// 		{
// 			
// 			
// 			isAddCassete = false;
// 			step = 2000;
// 			
// 		}/*
// 		else if (readyTakeInCommand)
// 		{
// 			if (!emptybufIndex)
// 			{
// 				log->WriteLog(CLogManager::Thread,_T("Take Out Empty Cassette To Loader"));
// 				step = 60000;
// 				break;
// 			} 
// 		}*/
		if (CasMgr->no_cassete > 0)
			step = 2000;

		break;
	
	case 2000:

		if(bIsShutdownContinueStart)
		{

			CasMgr->GetCassete(0)->stage = CasMgr->GetCassete(0)->stage - 1;
			CasMgr->GetCassete(0)->Step = CasMgr->rcps->receipes[CasMgr->GetCassete(0)->stage].step;
			CasMgr->GetCassete(0)->bIsShutdownContinueStart = true;

			if(CasMgr->no_cassete > 1)
			{
				CasMgr->GetCassete(1)->stage = CasMgr->GetCassete(1)->stage - 1;
				CasMgr->GetCassete(1)->Step = CasMgr->rcps->receipes[CasMgr->GetCassete(1)->stage].step;
				CasMgr->GetCassete(1)->bIsShutdownContinueStart = true;
			}

			bIsShutdownContinueStart = false;
		}

		runInfo.runningCassete = CasMgr->DoNextCassete();

		if (runInfo.runningCassete == -1)
		{
			step = 2000;
		}		
		else
		{
			CasMgr->updateCasseteInfo();
			step = 10000;
		}
		break;
		
	case 10000:
		if(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage==1)//현재 핸들할 카세트의 스텝이 0인지 체크, 즉 로더에 있는 카세트인지 체크
		{
			SharedMem::Instance()->isRunningStarted = true;
			SharedMem::Instance()->isRunning = true;
			/*
			if (shMemory->smRunInfo.smearConnection)
			{
				ClientSock->TakeOutComplete();
			}
			*/
			//fillLoader = false;
			//CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->DoNextStep();
			logTxt.Format(_T("Cassette No.%d Load"), casIndex+1);
			log->WriteLog(CLogManager::Thread, logTxt);
			if (CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->startpos == 1)
			{
				MotionCtrl->MoveToTank(shMemory->LoaderPos[0][0],shMemory->LoaderPos[0][1],false);

				SharedMem::Instance()->bIsUpdateCasseteLocationState = true; // startpos 2 일 경우, Rack 2 번이 startpos1 위치에 잠깐 Draw 되므로, 2번 Rack Load 시, Draw하지 않도록 함 

				logTxt.Format(_T("Cassette No.%d Get at Stage %d,%d"), casIndex+1,shMemory->LoaderPos[0][0],shMemory->LoaderPos[0][1] );

				log->WriteLog(CLogManager::Thread, logTxt);

				SharedMem::Instance()->bIsContinueFirstRackStart = false;	// LoadDip 에서 이어실행 하는 경우 오동작 방지

				step = 22100;
			} 
			else if(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->startpos == 2)
			{
				MotionCtrl->MoveToTank(shMemory->LoaderPos[1][0],shMemory->LoaderPos[1][1],true);

				SharedMem::Instance()->bIsContinueSecondRackStart = false;	// LoadDip 에서 이어실행 하는 경우 오동작 방지

				step = 10100;
			}

			
//			step = 10100;
		}
		else
		step = 20000;
		break;
	case 10100:
		if(Motion_Done())
		{
			//Sleep(500);
			step = 21000;
		}
		break;
		
	case 20000:
		cassetteStageIndex = (CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-2;
		if(cassetteStageIndex < 0)
		{
			cassetteStageIndex = 0;
			throw CMtException(CMtException::Thread,"Error.(Cassette stage index is Fail)");
		}
// 		if (CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage == 1)
// 		{
// 			if (CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->startpos == 1)
// 			{
// 				MotionCtrl->MoveToTank(shMemory->LoaderPos[0][0],shMemory->LoaderPos[0][1],true);
// 			} 
// 			else if(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->startpos == 2)
// 			{
// 				MotionCtrl->MoveToTank(shMemory->LoaderPos[1][0],shMemory->LoaderPos[1][1],true);
// 			}
// 			
// 		} 
// 		else
// 		{
		logTxt.Format(_T("Stage: %d"),(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage));


		if( SharedMem::Instance()->numCasetteInserted == 2 && SharedMem::Instance()->GetRunningInfo()->NumCassete == 1 ) // 2개 이어실행 하기 중, 2번 Rack 처음 시작하기 전에 1번 Rack이 끝난경우, Start Position에 Grap 하지 않는 현상 수정 
		{
			if( casIndex == 0 && !SharedMem::Instance()->bIsContinueSecondRackStart ) // 이어실행 하기거 아닌경우
			{
				logTxt.Format(_T("Cassette No.%d Get at Stage %d,%d"), casIndex+1,rcp.receipes[cassetteStageIndex].Pos[X_Axis],rcp.receipes[cassetteStageIndex].Pos[Y_Axis] );
				log->WriteLog(CLogManager::Thread, logTxt);
				MotionCtrl->MoveToTank(rcp.receipes[cassetteStageIndex].Pos[X_Axis],rcp.receipes[cassetteStageIndex].Pos[Y_Axis],true);

				step = 20100;
			}
			else if( casIndex == 0 && SharedMem::Instance()->bIsContinueSecondRackStart )
			{
				logTxt.Format(_T("Cassette No.%d Get at Stage %d,%d"), casIndex+1, SharedMem::Instance()->LoaderPos[1][0], SharedMem::Instance()->LoaderPos[1][1]);
				log->WriteLog(CLogManager::Thread, logTxt);
				MotionCtrl->MoveToTank( SharedMem::Instance()->LoaderPos[1][0], SharedMem::Instance()->LoaderPos[1][1], true);

				SharedMem::Instance()->bIsContinueSecondRackStart = false;

				step = 2001100;
			}
			else
			{
				log->WriteLog(CLogManager::Thread,_T("20000 strange"));
				throw CMtException(CMtException::Thread,"20000 strange");
			}
		}
		else // numCasetteInserted == 1  //   numCasetteInserted == 2 이고 NumCassete == 2 인경우 등등
		{
			if( casIndex == 0 && !SharedMem::Instance()->bIsContinueFirstRackStart ) // 이어실행 하기거 아닌경우
			{
				//logTxt.Format(_T("Cassette No.%d Get at Stage %d,%d"), casIndex+1,rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-2].Pos[X_Axis],rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-2].Pos[Y_Axis] );
				logTxt.Format(_T("Cassette No.%d Get at Stage %d,%d"), casIndex+1,rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)].Pos[X_Axis],rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)].Pos[Y_Axis] );
				log->WriteLog(CLogManager::Thread, logTxt);
				MotionCtrl->MoveToTank(rcp.receipes[cassetteStageIndex].Pos[X_Axis],rcp.receipes[cassetteStageIndex].Pos[Y_Axis],true);

				step = 20100;
			}
			else if( casIndex == 1 && !SharedMem::Instance()->bIsContinueSecondRackStart )
			{
				logTxt.Format(_T("Cassette No.%d Get at Stage %d,%d"), casIndex+1,rcp.receipes[cassetteStageIndex].Pos[X_Axis],rcp.receipes[cassetteStageIndex].Pos[Y_Axis] );
				log->WriteLog(CLogManager::Thread, logTxt);
				MotionCtrl->MoveToTank(rcp.receipes[cassetteStageIndex].Pos[X_Axis],rcp.receipes[cassetteStageIndex].Pos[Y_Axis],true);

				step = 20100;
			}
			else
			{
				if(casIndex == 0)	// 2개 이어실행 하기 중, 1번 Rack 처음 시작
				{			
					SharedMem::Instance()->isRunningStarted = true;
					SharedMem::Instance()->isRunning = true;
					SharedMem::Instance()->bIsContinueFirstRackStart = false;

					step = 23100;
				}
				else				// 2개 이어실행 하기 중, 2번 Rack 처음 시작
				{
					logTxt.Format(_T("Cassette No.%d Get at Stage %d,%d"), casIndex+1, SharedMem::Instance()->LoaderPos[1][0], SharedMem::Instance()->LoaderPos[1][1]);
					log->WriteLog(CLogManager::Thread, logTxt);
					MotionCtrl->MoveToTank( SharedMem::Instance()->LoaderPos[1][0], SharedMem::Instance()->LoaderPos[1][1], true);

					SharedMem::Instance()->bIsContinueSecondRackStart = false;

					step = 2001100;
				}
			}
		}

		break;





	case 2001100:
		if(Motion_Done())
			step = 2002000;
		break;
	case 2002000:
		MotionCtrl->DownTransRobot(0);
		step = 2002100;
		break;
	case 2002100:
		if(Motion_Done())
			step = 2003000;
		break;
	case 2003000:
		MotionCtrl->GrabCassete(shMemory->LoaderPos[1][0],shMemory->LoaderPos[1][1]);		
		step = 22100;
		break;






	case 20100:
		if(Motion_Done())
		{
		//Sleep(500);
		step = 21000;
		}
		break;
	case 21000:
		MotionCtrl->DownTransRobot(0);
		step = 21100;
		break;
	case 21100:
		if(Motion_Done())
			{			
			step = 22000;
			}
		break;
	case 22000:
		if (CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage == 1)
		{
			//MotionCtrl->GrabCassete(-1,-1);
			if (CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->startpos == 1)
			{
				MotionCtrl->GrabCassete(shMemory->LoaderPos[0][0],shMemory->LoaderPos[0][1]);
			} 
			else if(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->startpos == 2)
			{
				MotionCtrl->GrabCassete(shMemory->LoaderPos[1][0],shMemory->LoaderPos[1][1]);
			}
		} 
		else
		{
			cassetteStageIndex = (CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-2;
			if(cassetteStageIndex < 0)
			{
				cassetteStageIndex = 0;
				throw CMtException(CMtException::Thread,"Error.(Cassette stage index is Fail)");
			}
			MotionCtrl->GrabCassete(rcp.receipes[cassetteStageIndex].Pos[X_Axis],rcp.receipes[cassetteStageIndex].Pos[Y_Axis]);
		}
		step = 22100;
		break;
	case 22100:
		if(Motion_Done())
		{
			step = 23000;
		}	
		break;
	case 23000:
		MotionCtrl->UpTransRobot(0);
		step = 23100;
		break;
	case 23100:
		if(Motion_Done())
		{
			if (!Motion_Done(Exist_Check)||DemoMode)
			{
				//grabCnt=0;
				isGrab = true;
				step = 24000;
			}else
			{
				log->WriteLog(CLogManager::Thread,_T("Cassette Grab Fail"));
				throw CMtException(CMtException::Thread,"Cassette Grab Fail");
			}
		}
		//step = 24000;
		break;
	case 24000:
		stTime = GetTickCount();
		step = 24200;
		break;
	case 24200:
		curTime = GetTickCount();
		if((BeforeWaitTIme-OffsetTime)<(long)(curTime-stTime))
		{			
			step = 25000;
		}
		break;
	case 25000:
// 	if (rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-2].rType == Wait)
// 	{
// 
// 		dipNo = WaitDipping;
// 		step = 80000;
// 	} 
	//else 
	if ((rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-1].rType ) == Finish)
	{
		CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->EndHandle();
		if(casIndex == 0)
		{
			log->WriteLog(CLogManager::Thread, _T("Current Operation :	Finish"));
			step = 73000;
		}
		else
		{
			log->WriteLog(CLogManager::Exception,_T("Not First Cassete Finish"));
			throw CMtException(CMtException::Thread,"Not First Cassete Finish");
		}
	}
	else if ((rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-1].rType ) == Load_Dip)
	{
		oprTime = (int)rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-1].time;
		step = 100000;
	}
	else
	{	
		logTxt.Format(_T("Cassette No.%d Put at Stage %d,%d"), casIndex+1,CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis],CasMgr->casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis] );
		log->WriteLog(CLogManager::Thread, logTxt);
		MotionCtrl->MoveToTank(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis],CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis],false);
		step = 25100;
	}	
	SharedMem::Instance()->bIsUpdateCasseteLocationState = true;
		break;
	case 25100:
		if(Motion_Done())
		{
			//Sleep(500);
			step = 26000;	
		}
		break;
	case 26000:
		stTime = GetTickCount();
		step = 26200;
		break;
	case 26200:
		curTime = GetTickCount();
		if((AfterWaitTime-OffsetTime)<(long)(curTime-stTime))
		{			
			step = 27000;
		}
		break;
	case 27000:
		switch(rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-1].rType)
		{
		case DipAndOut:
			log->WriteLog(CLogManager::Thread, _T("Current Operation : Dip And Out"));
			oprTime = (int)rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-1].time;
			step = 30000;
			break;
		case DipAndOut_Gauze:
			log->WriteLog(CLogManager::Thread, _T("Current Operation : Dip And Out Gauze"));
			oprTime = (int)rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-1].time;
			step = 35000;
			break;
		case Dip:
			log->WriteLog(CLogManager::Thread, _T("Current Operation : Dips"));
			oprTime = (int)rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-1].time;
			dipNo = WaitDipping;
			//step = 60000;
			step = 40000;
			break;
		case Wait:
			log->WriteLog(CLogManager::Thread, _T("Current Operation : Wait"));
			if (DemoMode)
			{
				if (CasMgr->casseteset.GetAt(CasMgr->casseteset.FindIndex(runInfo.NumCassete-1))->Step > 1)
				{
					
					//loadCassete(2);									
					//nSG = 50;
				}
			}
			CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->EndHandle();
			dipNo = WaitDipping;
			//step =70000;
			step =50000;
			break;
// 		case Finish:
// 			CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->EndHandle();
// 			if (casIndex==0)
// 			{
// 				/*
// 				if (readySeal||DemoMode)
// 				{
// 				step = 74000;
// 				}
// 				else
// 				*/
// 				step = 70000;
// 			}
// 			else
// 			{
// 				log->WriteLog(CLogManager::Exception,_T("Not First Cassete Finish"));
// 				throw CMtException(CMtException::Thread,"Not First Cassete Finish");
// 			}
		}
		break;
	//디핑
	case 30000:
		if (oprTime>0)
		{
			oprTime--;
			step = 31000;
		}
		else
		{
			
				CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->DoNextStage();
				CasMgr->updateCasseteInfo();
				step = 23000;
		
		}
		break;
	case 31000:
		MotionCtrl->DownTransRobot(1);
		step = 31100;
		break;
	case 31100:
		if(Motion_Done())//디피위치까지만 내리기
		{
			//runInfo.IsFilledSol[CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis]][CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]] = MotionCtrl->CheckWaterHeight();
			step = 32000;
		}
		break;
	case 32000:
		MotionCtrl->UpTransRobot(1);
		step = 32100;
		break;
	case 32100:
		if(Motion_Done())//디피위치까지만 올리기
		step = 30000;
		break;

		//디핑 거즈
	case 35000:
		if (oprTime>0)
		{
			oprTime--;
			step = 36000;
		}
		else
		{

			CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->DoNextStage();
			CasMgr->updateCasseteInfo();
			step = 23000;

		}
		break;
	case 36000:
		MotionCtrl->DownTransRobot(2);
		step = 36100;
		break;
	case 36100:
		if(Motion_Done())//디피위치까지만 내리기
		{
			//runInfo.IsFilledSol[CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis]][CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]] = MotionCtrl->CheckWaterHeight();
			step = 37000;
		}
		break;
	case 37000:
		MotionCtrl->UpTransRobot(2);
		step = 37100;
		break;
	case 37100:
		if(Motion_Done())//디피위치까지만 올리기
			step = 35000;
		break;
		
	//담가두기
	case 40000:
		MotionCtrl->DownTransRobot(0);
		isGrab = false;
		step = 40100;
		break;
	case 40100:
		if(Motion_Done())//대기 위한 위치까지
		{
			//runInfo.IsFilledSol[CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis]][CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]] = MotionCtrl->CheckWaterHeight();
			step = 41000;
		}
		break;
	case 41000:
		stTime = GetTickCount();
		step = 41200;
		break;
	case 41200:
		curTime = GetTickCount();
		if(((long)oprTime-OffsetTime)<(long)(curTime-stTime))
		{			
			dipNo = WaitDipping;
			//step = 42000;
			step = 44000;
		}
		break;
	case 42000:
// 		if (dipNo>0)
// 		{
// 			dipNo--;
// 			step = 43000;
// 		}
// 		else
// 		{
// 			CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->DoNextStage();
// 			CasMgr->updateCasseteInfo();
// 			step = 23000;
// 
// 		}
		CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->DoNextStage();
		CasMgr->updateCasseteInfo();
		step = 23000;
		break;

	case 43000:
		MotionCtrl->DownTransRobot(1);
		step = 43100;
		break;
	case 43100:
		if(Motion_Done())//디피위치까지만 내리기
		{
			//runInfo.IsFilledSol[CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis]][CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]] = MotionCtrl->CheckWaterHeight();
			step = 44000;
		}
		break;
	case 44000:
		MotionCtrl->UpTransRobot(1);
		step = 44100;
		break;
	case 44100:
		if(Motion_Done())//디피위치까지만 올리기
		{
			if (!Motion_Done(Exist_Check)||DemoMode)
			{
				//grabCnt=0;
				isGrab = true;
				step = 42000;
			}else
			{
				log->WriteLog(CLogManager::Thread,_T("Cassette Grab Fail"));
				throw CMtException(CMtException::Thread,"Cassette Grab Fail");
			}
		}			
		break;


	case 50000:
		MotionCtrl->DownTransRobot(0);
			isGrab = false;
			step = 50100;
		break;
	case 50100:
		if(Motion_Done())//대기 위한 위치까지
		{
			//runInfo.IsFilledSol[CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis]][CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]] = MotionCtrl->CheckWaterHeight();
			step = 51000;
		}
		break;
	case 51000:
		MotionCtrl->ReleaseCassete(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis],CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]);
		
		step = 51100;
		break;
	case 51100:
		if(Motion_Done())
		{
			if (Motion_Done(Exist_Check)||DemoMode)
			{
				step = 52000;
				
			} 
			else
			{
				log->WriteLog(CLogManager::Thread,_T("Cassette Release Fail"));
				throw CMtException(CMtException::Thread,"Cassette Release Fail");
			}			
		}
		break;
	case 52000:
		MotionCtrl->UpTransRobot(0);
		CasMgr->casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->StartWaitTime();	// wait 시간관련 부분!! 중요!
		step = 52100;
		break;
	case 52100:
		if(Motion_Done())
		{
// 		if(rcp.receipes[(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->stage)-1].rType == Finish)
// 		{
// 
// 			CasMgr->DeleteCassete(casIndex);
// 			//runInfo.pCassete=&(CasMgr->casseteset);
// 			runInfo.NumCassete=CasMgr->no_cassete;
// 			log->WriteLog(CLogManager::Thread,_T("Casseett 1 Dying Work End"));
// 			if (DemoMode)
// 			{
// 				loadCassete();
// 
// 			}
// 		}
			step = 1;
		}
		break;
//Dip의 5회 반복
	case 60000:
		if (dipNo>0)
		{
			dipNo--;
			step = 61000;
		}
		else
		{

			step = 40000;

		}
		break;
	case 61000:
		MotionCtrl->DownTransRobot(1);
		step = 61100;
		break;
	case 61100:
		if(Motion_Done())//디피위치까지만 내리기
		{
			//runInfo.IsFilledSol[CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis]][CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]] = MotionCtrl->CheckWaterHeight();
			step = 62000;
		}
		break;
	case 62000:
		MotionCtrl->UpTransRobot(1);
		step = 62100;
		break;
	case 62100:
		if(Motion_Done())//디피위치까지만 올리기
			step = 60000;
		break;


//Wait 넣는거의 5회 반복
	case 70000:
		if (dipNo>0)
		{
			dipNo--;
			step = 71000;
		}
		else
		{

			step = 50000;

		}
		break;
	case 71000:
		MotionCtrl->DownTransRobot(1);
		step = 71100;
		break;
	case 71100:
		if(Motion_Done())//디피위치까지만 내리기
		{
			//runInfo.IsFilledSol[CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis]][CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]] = MotionCtrl->CheckWaterHeight();
			step = 72000;
		}
		break;
	case 72000:
		MotionCtrl->UpTransRobot(1);
		step = 72100;
		break;
	case 72100:
		if(Motion_Done())//디피위치까지만 올리기
			step = 70000;
		break;

		//Wait 빼는거의 5회 반복
	case 80000:
		if (dipNo>0)
		{
			dipNo--;
			step = 81000;
		}
		else
		{
			step = 83000;
		}
		break;
	case 81000:
		MotionCtrl->DownTransRobot(1);
		step = 81100;
		break;
	case 81100:
		if(Motion_Done())
		{
			//runInfo.IsFilledSol[CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis]][CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]] = MotionCtrl->CheckWaterHeight();
			step = 82000;
		}
		break;
	case 82000:
		MotionCtrl->UpTransRobot(1);
		step = 82100;
		break;
	case 82100:
		if(Motion_Done())//디피위치까지만 올리기
			step = 80000;
		break;
	case 83000:
		MotionCtrl->UpTransRobot(0);
		step = 83100;
		break;
	case 83100:
		if(Motion_Done())
		{
			MotionCtrl->MoveToTank(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis],CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis],false);
			step = 24100;
		}
		break;

	case 100000:	
		if (oprTime>0)
		{
			oprTime--;
			step = 101000;
		}
		else
		{

			CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->DoNextStage();
			CasMgr->updateCasseteInfo();
			step = 23000;

		}
		break;
	case 101000:
		MotionCtrl->DownTransRobot(1);
		step = 101100;
		break;
	case 101100:
		if(Motion_Done())//디피위치까지만 내리기
		{
			//runInfo.IsFilledSol[CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis]][CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]] = MotionCtrl->CheckWaterHeight();
			step = 102000;
		}
		break;
	case 102000:
		MotionCtrl->UpTransRobot(1);
		step = 102100;
		break;
	case 102100:
		if(Motion_Done())//디피위치까지만 올리기
			step = 100000;
		break;
		
//버퍼에서 빈카세트를 로더로 이동
	/*
	case 60000:
		MotionCtrl->MoveToBuff(emptybufIndex,true);
		step = 60100;
		break;
	case 60100:
		if(Motion_Done())
		step = 61000;
		break;
	case 61000:
		MotionCtrl->DownTransRobot(false);
		step = 61100;
		break;
	case 61100:
		if(Motion_Done())
		step = 62000;
		break;
	case 62000:
		MotionCtrl->GrabCassete(emptybufIndex);
		step = 62100;
		break;
	case 62100:
		if(Motion_Done())
		{
			
			step = 63000;
		}
		//step = 63000;
		break;
	case 63000:
		MotionCtrl->UpTransRobot(false);
		step = 63100;
		break;
	case 63100:
		if(Motion_Done())
		{
			if (!Motion_Done(Exist_Check)||DemoMode)
			{
				grabCnt=0;
				step = 64000;
			}
			else if(grabCnt <4)
			{
				grabCnt++;
				step = 140000;
			}
			else
			{
				log->WriteLog(CLogManager::Thread,_T("Cassette Grab Fail"));

				throw CMtException(CMtException::Thread,"Cassette Grab Fail");
			}
		}
		//step = 64000;
		break;
	case 64000:
		MotionCtrl->MoveToTank(-1,-1,false);
		step  = 64100;
		break;
	case 64100:
		if(Motion_Done())
		step = 65000;
		break;
	case 65000:
		MotionCtrl->DownTransRobot(false);
		step = 65100;
		break;
	case 65100:
		if(Motion_Done())
		step = 66000;
		break;
	case 66000:
		MotionCtrl->ReleaseCassete(-1,-1);
		step = 66100;
		break;
	case 66100:
		if(Motion_Done())
			step = 67000;
		break;
	case 67000:
		MotionCtrl->UpTransRobot(false);
		step = 67100;
		break;
	case 67100:
		if(Motion_Done())
		step = 68000;
		break;
	case 68000:
		emptybufIndex--;
		if (shMemory->smRunInfo.smearConnection)
		{
			ClientSock->TakeInComplete();
		}
		readyTakeInCommand = false;
		step = 1;
		break;
		
*/
//Finish 

// 	case 70000:
// 		log->WriteLog(CLogManager::Thread,_T("Take Out Complete Cassette"));
// 		MotionCtrl->MoveToTank(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis],CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis],true);
// 		step = 70100;
// 		break;
// 	case 70100:
// 		if(Motion_Done())
// 		step = 71000;
// 		break;
// 	case 70000:
// 		MotionCtrl->DownTransRobot(false);
// 		step = 71100;
// 		break;
// 	case 71100:
// 		if(Motion_Done())
// 		step = 72000;
// 		break;
// 	case 72000:
// 		MotionCtrl->ReleaseCassete(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis],CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]);
// 		step = 72100;
// 		break;
// 	case 72100:
// 		if(Motion_Done())
// 		{
// 			
// 			step = 73000;
// 		}
// 		//step = 73000;
// 		break;
// 	case 73000:
// 		MotionCtrl->UpTransRobot(0);
// 		step = 73100;
// 		break;
// 	case 73100:
// 		if(Motion_Done())
// 		{
// 			if (!Motion_Done(Exist_Check)||DemoMode)
// 			{
// 				step = 74000;
// 				isGrab = true;
// 			}		
// 			else
// 			{
// 				log->WriteLog(CLogManager::Thread,_T("Cassette Grab Fail"));
// 				throw CMtException(CMtException::Thread,"Cassette Grab Fail");
// 			}
// 		}
// 		//step = 74000;
// 		break;

	case 73000://Finish 동작
		if (CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->startpos == 1)
		{
			MotionCtrl->MoveToTank(shMemory->UnloaderPos[0][0],shMemory->UnloaderPos[0][1],false);
		} 
		else
		{
			MotionCtrl->MoveToTank(shMemory->UnloaderPos[1][0],shMemory->UnloaderPos[1][1],false);
		}		
		SharedMem::Instance()->bIsUpdateCasseteLocationState = true;
		step  = 73100;
		break;
	case 73100:
		if(Motion_Done())
		{
		//Sleep(500);
		step = 74000;
		}
		break;
	case 74000:
		stTime = GetTickCount();
		step = 74200;
		break;
	case 74200:
		curTime = GetTickCount();
		if((AfterWaitTime-OffsetTime)<(long)(curTime-stTime))
		{			
			step = 75000;
		}
		break;
	case 75000:
		MotionCtrl->DownTransRobot(0);
		isGrab = false;
		step = 75100;
		break;
	case 75100:
		if(Motion_Done())
		step = 76000;
		break;
	case 76000:
		if (CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->startpos == 1)
		{
			MotionCtrl->ReleaseCassete(shMemory->UnloaderPos[0][0],shMemory->UnloaderPos[0][1]);
		} 
		else
		{
			MotionCtrl->ReleaseCassete(shMemory->UnloaderPos[1][0],shMemory->UnloaderPos[1][1]);
		}	
		//MotionCtrl->ReleaseCassete(SealPosX,SealPosY);
		
		step = 76100;
		break;
	case 76100:
		if(Motion_Done())
		{
			if (Motion_Done(Exist_Check)||DemoMode)
			{
				step = 77000;
				
			} 
			else
			{
				log->WriteLog(CLogManager::Thread,_T("Cassette Release Fail"));
				throw CMtException(CMtException::Thread,"Cassette Release Fail");
			}
		}
		
		break;
	case 77000:
		MotionCtrl->UpTransRobot(0);
		step = 77100;
		break;
	case 77100:
		if(Motion_Done())
		step = 78000;
		break;
	case 78000:
// 		if (shMemory->smRunInfo.sealConnection)
// 		{
// 			shMemory->psock->Take_OUT(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->numberOfSG);
// 		}
		int tmppos[2];
		
		tmppos[0] = CasMgr->GetCassete(casIndex)->pos[0];
		tmppos[1] = CasMgr->GetCassete(casIndex)->pos[1];
		deleteCassette(casIndex);
		CasMgr->updateCasseteInfo();
		::PostMessage(hwndparent, WM_POS2, tmppos[0],tmppos[1] );
		//runInfo.pCassete=&(CasMgr->casseteset);
		//runInfo.NumCassete=CasMgr->no_cassete;
		readySeal = false;
		if (DemoMode)
		{
			//aging mode
			//loadCassete(1);
			//nSG = 50;
		}
		if (CasMgr->no_cassete == 0)
		{
			
			step = 89000;
		} 
		else
		{
			step = 1;
		}
		
		break;
	case 89000:
		MotionCtrl->ORGTransRobot();
		step = 89100;
		break;
	case 89100:
		if(Motion_Done())
		{
			step = 90000;
		}
		break;
	case 90000:
		changeRunMode(SharedMem::To_Stop,true);
		CMessage = _T("Finish!!");
		// hccha.22.04.30 
		::PostMessage(hwndparent, WM_FINAL, 3, 0);
		//::SendMessage(hwndparent, WM_FINAL, 3, 0);
		step =0;
		break;
		

/*	
	//빈카세트 버퍼 이동

	case 80000:
		MotionCtrl->MoveToTank(SealPosX,SealPosY,true);
		step = 80100;
		break;
	case 80100:
		if(Motion_Done())
		step = 81000;
		break;
	case 81000:
		MotionCtrl->DownTransRobot(false);
		step = 81100;
		break;
	case 81100:
		if(Motion_Done())
		step = 82000;
		break;
	case 82000:
		MotionCtrl->GrabCassete(SealPosX,SealPosY);
		step = 82100;
		break;
	case 82100:
		if(Motion_Done())
		{
			
			step = 83000;
		}
		//step = 83000;
		break;
	case 83000:
		MotionCtrl->UpTransRobot(false);
		step = 83100;
		break;
	case 83100:
		if(Motion_Done())
		{
			if (!Motion_Done(Exist_Check)||DemoMode)
			{
				grabCnt=0;
				step = 84000;
			}
			else if(grabCnt <4)
			{
				grabCnt++;
				step = 120000;
			}
			else
			{
				log->WriteLog(CLogManager::Thread,_T("Cassette Grab Fail"));
				throw CMtException(CMtException::Thread,"Cassette Grab Fail");
			}
		}
		
		break;
	case 84000:
		MotionCtrl->MoveToBuff(emptybufIndex,false);
		step  = 84100;
		break;
	case 84100:
		if(Motion_Done())
		step = 85000;
		break;
	case 85000:
		MotionCtrl->DownTransRobot(false);
		step = 85100;
		break;
	case 85100:
		if(Motion_Done())
		step = 86000;
		break;
	case 86000:
		MotionCtrl->ReleaseCassete(emptybufIndex);
		step = 86100;
		break;
	case 86100:
		if(Motion_Done())
		step = 86000;
		break;
	case 87000:
		MotionCtrl->UpTransRobot(false);
		step = 87100;
		break;
	case 87100:
		if(Motion_Done())
		step = 88000;
		break;
	case 88000:
		log->WriteLog(CLogManager::Thread,_T("Buffer Fill Complete"));
		emptybufIndex++;
		if(shMemory->smRunInfo.sealConnection)
		{
		shMemory->psock->Take_OUT_COMPLETE();
		}
		doTakeOutBufferFill = false;
		step = 1;
		break;
//3번열에서 4번열로 옮기면서 핸드 방향 바꾸기
	case 90000:
		MotionCtrl->DownTransRobot(false);
		step = 90100;
		break;
	case 90100:
		if(Motion_Done())
		step = 91000;
		break;
	case 91000:
		MotionCtrl->ReleaseCassete(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis],CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]);
		step = 91100;
		break;
	case 91100:
		if(Motion_Done())
		step = 92000;
		break;
	case 92000:
		MotionCtrl->UpTransRobot(false);
		step = 92100;
		break;
	case 92100:
		if(Motion_Done())
		step = 93000;
		break;
	case 93000:
		MotionCtrl->ChangeDir(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis],CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]);
		step = 93100;
		break;
	case 93100:
		if(Motion_Done())
		step = 94000;
		break;
	case 94000:
		MotionCtrl->DownTransRobot(false);
		step = 94100;
		break;
	case 94100:
		if(Motion_Done())
		step = 95000;
		break;
	case 95000:
		MotionCtrl->GrabCassete(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis],CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]);
		step = 95100;
		break;
	case 95100:
		if(Motion_Done())
		{
			
			step = 96000;
		}
		//step = 96000;
		break;
	case 96000:
		MotionCtrl->UpTransRobot(false);
		step = 96100;
		break;
	case 96100:
		if(Motion_Done())
		{
			if (!Motion_Done(Exist_Check)||DemoMode)
			{
				grabCnt=0;
				CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->DoNextStage();
				CasMgr->updateCasseteInfo();
				step = 24000;
			}
			else if(grabCnt <4)
			{
				grabCnt++;
				step = 130000;
			}
			else
			{
				log->WriteLog(CLogManager::Thread,_T("Cassette Grab Fail"));
				throw CMtException(CMtException::Thread,"Cassette Grab Fail");
			}
			
		}
		break;
		
//기본 동작 재시도
	case 100000:
		MotionCtrl->ReleaseCassete(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis],CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]);
		step = 100100;
		break;
	case 100100:
		if (Motion_Done())
		{
			
			step = 101000;
		}
		break;
	case 101000:
		MotionCtrl->UpTransRobot(false);
		step = 101100;
		break;
	case 101100:
		if (Motion_Done())
		{
			step = 21000;
		}
		break;
	//피니시 이동 재시도
	case 110000:
		MotionCtrl->ReleaseCassete(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis],CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]);
		step = 110100;
		break;
	case 110100:
		if (Motion_Done())
		{
			
			step = 111000;
		}
		break;
	case 111000:
		MotionCtrl->UpTransRobot(false);
		step = 111100;
		break;
	case 111100:
		if (Motion_Done())
		{
			step = 71000;
		}
		break;
		/*
		//버퍼 이동 재시도
	case 120000:
		MotionCtrl->ReleaseCassete(SealPosX,SealPosY);
		step = 120100;
		break;
	case 120100:
		if (Motion_Done())
		{
			step = 121000;
		}
		break;
	case 121000:
		MotionCtrl->DownTransRobot(false);
		step = 121100;
		break;
	case 121100:
		if (Motion_Done())
		{
			step = 81000;
		}
		break;
	//핸드 방향 변환
	case 130000:
		MotionCtrl->ReleaseCassete(CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[X_Axis],CasMgr-> casseteset.GetAt(CasMgr->casseteset.FindIndex(casIndex))->pos[Y_Axis]);
		step = 130100;
		break;
	case 130100:
		if (Motion_Done())
		{
			step = 131000;
		}
		break;
	case 131000:
		MotionCtrl->DownTransRobot(false);
		step = 131100;
		break;
	case 131100:
		if (Motion_Done())
		{
			step = 94000;
		}
		break;
	//버퍼
	case 140000:
		MotionCtrl->ReleaseCassete(emptybufIndex);
		step = 140100;
		break;
	case 140100:
		if (Motion_Done())
		{
			step = 141000;
		}
		break;
	case 141000:
		MotionCtrl->DownTransRobot(false);
		step = 141100;
		break;
	case 141100:
		if (Motion_Done())
		{
			step = 61000;
		}
		break;
*/
		}
		CasMgr->writeLastRackState();
		CasMgr->writeRunstep(step,oprTime,curTime,OffsetTime,stTime,isGrab);
}


bool CMotionThread::initSharedMem(CString& errmsg)
{
	errmsg = _T("");
	shMemory = SharedMem::Instance();
	runMode = shMemory->GetRunningInfo()->rthread_State;
	if(shMemory!=NULL)
	{
		return true;
	}
	else
	{
		errmsg = _T("Shared Memory Initialization Fails");
		return false;
	}
}

bool CMotionThread::initConfig(CString& errmsg)
{
	errmsg = _T("");
	config = new CSystemManagerConfig();
	config->ReadConfig(Config_path);
	BeforeWaitTIme = (DWORD)_wtoi(config->map[_T("Before_Wait_Time")]);
	AfterWaitTime = (DWORD)_wtoi(config->map[_T("After_Wait_Time")]);
	Exsist_Senosr = (_wtoi(config->map[_T("Exsist_Sensor_Ver")]))? true:false;
	if(config!=NULL)
	{
		return true;
	}
	else
	{
		errmsg = _T("Configuration Initialization Fails");
		return false;
	}
}

bool CMotionThread::initMotionCtrl(CString& errmsg)
{
	errmsg = _T("");
	MotionCtrl = new CMotion_Ctrl();
	MotionCtrl->InitializePRC(Config_path);
	
	if(MotionCtrl!=NULL)
	{
		return true;
	}
	else
	{
		errmsg = _T("Motion Controller Initialization Fails");
		return false;
	}
}
/*
bool CMotionThread::initClientSock(CString& errmsg)
{
	errmsg = _T("");
	ClientSock = new CClientSocket();
	ClientSock->initialize(config->map[_T("Host_IP_Address")],config->map[_T("Host_Port")]);
	if (ClientSock->connect())
	{
		shMemory->smRunInfo.smearConnection = true;
		log->WriteLog(CLogManager::Thread,_T("Run Auto Mode"));
	}
	else	
	{
		shMemory->smRunInfo.smearConnection = false;
		log->WriteLog(CLogManager::Thread,_T("Run Manual Mode"));
	}
	if(ClientSock!=NULL)
	{
		return true;
	}
	else
	{
		errmsg = _T("Client Socket Initialization Fails");
		return false;
	}
}

bool CMotionThread::initServerThread(CString& errmsg)
{
	ServerThread = new CServerThread;
	if(!ServerThread->Create(100, IThread::ThreadType_Continue ))
	{
		errmsg = _T("Server Socket Initialization Fails");
		return false;
	}
	ServerThread->_setConfig(config);

	if(ServerThread->Start())
	{
		return true;
	}
	else
	{
		errmsg = _T("Server Socket Initialization Fails");
		return false;
	}
}
*/
bool CMotionThread::initLogManager(CString& errmsg)
{
	log = CLogManager::Instance();
	log->InitLog();
	if(log!=NULL)
	{
		return true;
	}
	else
	{
		errmsg = _T("Log Manager Initialization Fails");
		return false;
	}
}

bool CMotionThread::servoOn(CString& errmsg)
{
	MotionCtrl->PRC->drt();
	if(MotionCtrl->PRC->enable())
	{
		return true;
	}
	else
	{
		errmsg = _T("Servo ON Fails");
		return false;
	}
}

bool CMotionThread::initCasManager(CString& errmsg)
{
	CasMgr = CCasseteManager::Instance();
	if (CasMgr->no_cassete == 0)
	{
		CasMgr->readCasseteInfo();
	}
	if(CasMgr!=NULL)
	{
		return true;
	}
	else
	{
		errmsg = _T("Cassette Manager Initialization Fails");
		return false;
	}
}

bool CMotionThread::checkORG(CString& errmsg)
{
	bool rst;
	MotionCtrl->PRC->drt();
	updateState();
	rst = Motion_Done(Robot_ORG);
	if (rst)
	{
		return true;
	} 
	else
	{
		MotionCtrl->PRC->drt();
		MotionCtrl->PRC->org();
		
		return false;
	}
}

bool CMotionThread::selectContinue(bool cont)
{
	if (!cont)
	{
// 		for(int i=0;i<CasMgr->no_cassete;i++)
// 		{
// 			deleteCassette(0);
// 		}
		if( runMode != SharedMem::RUNNING_THREAD_STATE::TRun )
		{
			shMemory->UnloaderPosExistError = false;
			shMemory->numSensingCassetteInStartEndBaths = 0;
			shMemory->isRunningStarted = false;
			shMemory->isRunning=false;

			shMemory->bIsContinueFirstRackStart = false;
			shMemory->bIsContinueSecondRackStart = false;

			shMemory->sCount=0;
			shMemory->dCount=0;
			shMemory->mCount=0;
			shMemory->hCount=0;

			shMemory->progressRack1 = 0;
			shMemory->progressRack2 = 0;
		}

		if (CasMgr->no_cassete==1)
		{
			deleteCassette(0);
		} 
		else if(CasMgr->no_cassete==2)
		{
			deleteCassette(0);
			deleteCassette(0);
		}
	}
	return true;
}

void CMotionThread::OpenWaterSol()
{
	MotionCtrl->OperSol(1,6,true);
	//MotionCtrl->OperSol(1,7,true);
}


void CMotionThread::CloseWaterSol()
{
	MotionCtrl->OperSol(1,6,false);
	//MotionCtrl->OperSol(1,7,false);
}

void CMotionThread::throwException(int type, string str)
{
	try
	{
		CString tempCstr(_T(""));

		tempCstr = str.c_str();

		CLogManager::Instance()->WriteLog((CLogManager::Log_Type)type, tempCstr);
		throw CMtException((CMtException::Exception_ID)type, CT2CA(tempCstr));
	}
	catch (CMtException& e)
	{
		errProc(e);
	}
}