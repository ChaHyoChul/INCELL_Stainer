#include "StdAfx.h"
#include "CasseteManager.h"
#include <fstream>
#include <vector>

CCasseteManager* CCasseteManager::pinstance = NULL;

static CRITICAL_SECTION LastRackStateFileWorkSync;

CCasseteManager* CCasseteManager::Instance(void)
{
	if(pinstance==NULL)
	{
		pinstance = new CCasseteManager();
	}
	return pinstance;
}

CCasseteManager::CCasseteManager(void)
{
	::InitializeCriticalSection( &LastRackStateFileWorkSync );
	//casseteset = NULL;
	//temp = NULL;
	no_cassete = 0;

	const char* dbFile = "SD Card/Cassette.db";
	int rst = sqlite3_open(dbFile,&pSQLite3);

	if (rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 열기 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		sqlite3_close(pSQLite3);
		//return false;
	} 
	else
	{
		rst = sqlite3_exec(pSQLite3, "CREATE TABLE IF NOT EXISTS Cassette (StartTime int, step int, stage int, xpos int, ypos int, isHandle int, WaitTime int, EndTime int, StartPos int, CasIndex int);", NULL, 0, &szErrMsg );
		rst = sqlite3_exec(pSQLite3, "CREATE TABLE IF NOT EXISTS Runstep (runstep int, oprtime int, curtime int, offsettime int, sttime int, isGrab int);", NULL, 0, &szErrMsg );
	}
	
// 	sprintf_s(sqlStr,sizeof(sqlStr),"select CasIndex from Cassette;");
// 
// 	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
// 	{
// 		while(sqlite3_step(statement) == SQLITE_ROW)
// 		{
// 			no_cassete++;
// 		}
// 	}
	//return true;
}

CCasseteManager::~CCasseteManager(void)
{
	::DeleteCriticalSection( &LastRackStateFileWorkSync );
	sqlite3_close(pSQLite3);
	pSQLite3 = NULL;
	casseteset.RemoveAll();
	
	//delete [] casseteset;
	//delete [] temp;
}
/*
int CCasseteManager::AddCassete(CCassete cassete)
{
	temp = new CCassete[no_cassete];
	for (int i=0;i<no_cassete;i++)
	{
		temp[i] = casseteset[i];
	}
	delete [] casseteset;

	no_cassete++;
	casseteset = new CCassete[no_cassete];
	for (int i=0;i<(no_cassete-1);i++)
	{
		casseteset[i] = temp[i];
	}
	//memcpy_s(casseteset,(no_cassete-1)*sizeof(CCassete),temp,(no_cassete-1)*sizeof(CCassete) );
	casseteset[no_cassete-1] = cassete;
	delete [] temp;
	return no_cassete-1;
}
*/
int CCasseteManager::AddCassete(CCassete* pcassete)
{
	casseteset.AddTail(pcassete);
	no_cassete++;
	SharedMem::Instance()->smRunInfo.NumCassete = no_cassete;
	return no_cassete-1;
}                

void CCasseteManager::DeleteCassete(int index)
{
	POSITION lstpos;
	lstpos = casseteset.FindIndex(index);
	CCassete *p = casseteset.GetAt(lstpos);
	delete p;	
	no_cassete--;
	SharedMem::Instance()->smRunInfo.NumCassete = no_cassete;
	casseteset.RemoveAt(lstpos);	
	
}

CCassete* CCasseteManager::GetCassete(int index)
{
	POSITION lstpos = casseteset.FindIndex(index); 
	return casseteset.GetAt(lstpos);
}
/*
void CCasseteManager::DeleteCassete(int index)
{
	temp = new CCassete[no_cassete];
	for (int i=0;i<no_cassete;i++)
	{
		temp[i] = casseteset[i];
	}
	//memcpy_s(temp,no_cassete*sizeof(CCassete),casseteset,no_cassete*sizeof(CCassete));
	delete [] casseteset;

	no_cassete--;
	casseteset = new CCassete[no_cassete];
	for (int i=0;i < no_cassete; i++)
	{
		
		if (i < index)
		{
			casseteset[i] = temp[i];
		}
		else if (i>index)
		{
			casseteset[i] = temp[i+1];
		}

	}
	
	delete [] temp;
}
*/
int CCasseteManager::DoNextCassete()
{
	
	if(	casseteset.GetAt(casseteset.FindIndex(0))->DoNextStep())
		return 0;
	else 
	{
		for (int i=1; i < no_cassete; i++ )
		{
			int Interval = 0;

			if(SharedMem::Instance()->bIsContinueFirstRackStart)	// 첫번째 렉이 차례이면...(하지만 이미 위쪽 if(	casseteset.GetAt(casseteset.FindIndex(0))->DoNextStep()) 에서 걸러졌기 때문에 의미없지만 혹시 모를 불상사를 막기 위해 넣어둠)
			{
				return 0;
			}
			else if( !SharedMem::Instance()->bIsContinueFirstRackStart && SharedMem::Instance()->bIsContinueSecondRackStart )		// 첫번째 렉이 완료되었고, 두번째 렉 차례이면,
			{
				if( (casseteset.GetAt(casseteset.FindIndex(i-1))->Step > casseteset.GetAt(casseteset.FindIndex(i))->Step) && casseteset.GetAt(casseteset.FindIndex(i))->DoNextStep())
				{
					return i;	// 이어실행하기 중 next Stage부터 실행할 경우가있어서, 첫번째 렉의 Step이 두번째 렉의 Step보다 크기만하면 충돌나지 않으므로 전에 실행하다 멈춘 렉부터 이어실행한다. 
				}		
			}
			else if(SharedMem::Instance()->CassetteStepInterval > 0)
			{
				Interval = SharedMem::Instance()->CassetteStepInterval;
			}
			else
			{
				Interval = 1;
			}

			if ((casseteset.GetAt(casseteset.FindIndex(i-1))->Step > casseteset.GetAt(casseteset.FindIndex(i))->Step + Interval ) && casseteset.GetAt(casseteset.FindIndex(i))->DoNextStep())
			{			
				return i;							
			} 
			
		}
	}	
	
	return -1;
}

void CCasseteManager::updateCasseteInfo()
{
	sprintf_s(sqlStr,sizeof(sqlStr),"delete from Cassette;");

	int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
	//if(rst)
	//{
		//sprintf_s(szTrace,sizeof(szTrace),"DB 삭제 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		//pSQLite3 = NULL;
		//sqlite3_close(pSQLite3);
	//}
// 	sprintf_s(sqlStr,sizeof(sqlStr),"select * from Cassette;");
// 
// 	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
// 	{
// 		if(sqlite3_step(statement) == SQLITE_ROW)
// 		{
// 			for (int i=0;i<no_cassete;i++)
// 			{
// 			sprintf_s(sqlStr,sizeof(sqlStr),"update Cassette set StartTime = '%d', step= '%d', stage= '%d', xpos= '%d', ypos= '%d', isHandle= '%d', WaitTime= '%d', EndTime= '%d', StartPos= '%d' where CasIndex = '%d');",casseteset.GetAt(casseteset.FindIndex(i))->StartTime,casseteset.GetAt(casseteset.FindIndex(i))->Step,casseteset.GetAt(casseteset.FindIndex(i))->stage,casseteset.GetAt(casseteset.FindIndex(i))->pos[0],casseteset.GetAt(casseteset.FindIndex(i))->pos[1], (casseteset.GetAt(casseteset.FindIndex(i))->IsHandle)? 1:0,(int)casseteset.GetAt(casseteset.FindIndex(i))->_waitTIme,(int)casseteset.GetAt(casseteset.FindIndex(i))->_endTime,(int)casseteset.GetAt(casseteset.FindIndex(i))->startpos,i+1);
// 			int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
// 			if(rst)
// 			{
// 				sprintf_s(szTrace,sizeof(szTrace),"DB update fail : %s\n",sqlite3_errmsg(pSQLite3));
// 				pSQLite3 = NULL;
// 				sqlite3_close(pSQLite3);	
// 			}
// 			}
// 		}
// 		else
// 		{
			for (int i=0;i<no_cassete;i++)
			{
				sprintf_s(sqlStr,sizeof(sqlStr),"insert into Cassette (StartTime, step, stage, xpos, ypos, isHandle, WaitTime, EndTime, StartPos, CasIndex) values('%d', '%d', '%d','%d','%d','%d','%d','%d','%d','%d');",casseteset.GetAt(casseteset.FindIndex(i))->StartTime,casseteset.GetAt(casseteset.FindIndex(i))->Step,casseteset.GetAt(casseteset.FindIndex(i))->stage,casseteset.GetAt(casseteset.FindIndex(i))->pos[0],casseteset.GetAt(casseteset.FindIndex(i))->pos[1], (casseteset.GetAt(casseteset.FindIndex(i))->IsHandle)? 1:0,(int)casseteset.GetAt(casseteset.FindIndex(i))->_waitTIme,(int)casseteset.GetAt(casseteset.FindIndex(i))->_endTime,(int)casseteset.GetAt(casseteset.FindIndex(i))->startpos,i+1);
				rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
				if(rst)
				{
					sprintf_s(szTrace,sizeof(szTrace),"DB insert fail : %s\n",sqlite3_errmsg(pSQLite3));
					//pSQLite3 = NULL;
					//sqlite3_close(pSQLite3);	
				}
			}
		//}
	//}

}

void CCasseteManager::readCasseteInfo()
{
	int numCssette = 0;
	no_cassete = 0;
	sprintf_s(sqlStr,sizeof(sqlStr),"select CasIndex from Cassette;");
	
	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{
		while(sqlite3_step(statement) == SQLITE_ROW)
		{
			numCssette++;
			
			sprintf_s(sqlStr,sizeof(sqlStr),"select * from Cassette where CasIndex = %d;",numCssette);
		
			if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
			{
				
				while(sqlite3_step(statement) == SQLITE_ROW)
				{
				CCassete* DBtemp = new CCassete;
				DBtemp->StartTime = (DWORD)atoi((char*)sqlite3_column_text(statement,0));
				DBtemp->Step =  atoi((char*)sqlite3_column_text(statement,1));
				DBtemp->stage =  atoi((char*)sqlite3_column_text(statement,2));
				DBtemp->pos[0] =  atoi((char*)sqlite3_column_text(statement,3));
				DBtemp->pos[1] = atoi((char*)sqlite3_column_text(statement,4));
				DBtemp->IsHandle = (atoi((char*)sqlite3_column_text(statement,5)) == 1)? true:false ;
				DBtemp->_waitTIme = (DWORD)atoi((char*)sqlite3_column_text(statement,6));
				DBtemp->_endTime = (DWORD)atoi((char*)sqlite3_column_text(statement,7));
				DBtemp->startpos = atoi((char*)sqlite3_column_text(statement,8));
				AddCassete(DBtemp);				
				}
			}
			else
			{
				OutputDebugString(L"readCasseteInfo Fail+2");
			}
		}	
	}
	else
	{
		OutputDebugString(L"readCasseteInfo Fail+1");
	}
}

void CCasseteManager::deleteCasseteInfo(int index)
{
	
		DeleteCassete(index);
		updateCasseteInfo();
}

void CCasseteManager::writeRunstep(int step, int oprTime, DWORD curTime, DWORD offsettime, DWORD sttime, bool IsGrab)
{
	
// 	sprintf_s(sqlStr,sizeof(sqlStr),"select runstep from Runstep;");
// 
// 	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
// 	{
// 		if(sqlite3_step(statement) == SQLITE_ROW)
// 		{
// 		sprintf_s(sqlStr,sizeof(sqlStr),"update Runstep set runstep = '%d', oprtime = '%d', curtime = '%d', offsettime = '%d', sttime = '%d', dipno = '%d';",step, oprTime,(int)curTime,(int)offsettime,(int)sttime,dipNo);
// 		int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
// 		if(rst)
// 		{
// 		sprintf_s(szTrace,sizeof(szTrace),"DB update fail : %s\n",sqlite3_errmsg(pSQLite3));
// 		//pSQLite3 = NULL;
// 		//sqlite3_close(pSQLite3);
// 		}
// 	}
// 	else
// 	{
// 		int tmpstep = 0;
// 
// 		sprintf_s(sqlStr,sizeof(sqlStr),"select runstep from Runstep;");
// 
// 		if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
// 		{
// 			while(sqlite3_step(statement) == SQLITE_ROW)
// 			{	
// 				tmpstep =  atoi((char*)sqlite3_column_text(statement,0));
// 
// 			}
// 		}
// 		if(tmpstep == 0 || tmpstep != step)
// 		{
// 			sprintf_s(sqlStr,sizeof(sqlStr),"insert into Runstep  (runstep , oprtime , curtime, offsettime, sttime, dipno ) values ('%d', '%d', '%d', '%d', '%d', '%d');",step, oprTime,(int)curTime,(int)offsettime,(int)sttime,dipNo);
// 			int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
// 			if(rst)
// 			{
// 				sprintf_s(szTrace,sizeof(szTrace),"DB insert fail : %s\n",sqlite3_errmsg(pSQLite3));
// 				//pSQLite3 = NULL;
// 				//sqlite3_close(pSQLite3);
// 			}
// 
// 			sprintf_s(sqlStr,sizeof(sqlStr),"delete from Runstep where runstep != %d;",step);
// 			rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);		
// // 	}	
// 		}
// 	}
	
	// bychul2
// 	static int PREV_STEP = -1;
// 	static int count = 0;
// 
// 	if( PREV_STEP == step ) {
// 		CString str;
// 		str.Format( _T("writeRunstep %d\n"), count++ );
// 		TRACE( str );
// // 		return ;
// 	} else {
// 		count = 0;
// 		PREV_STEP = step;
// 	}

		sprintf_s(sqlStr,sizeof(sqlStr),"delete from Runstep");
		int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);

		sprintf_s(sqlStr,sizeof(sqlStr),"insert into Runstep  (runstep , oprtime , curtime, offsettime, sttime, isGrab ) values ('%d', '%d', '%d', '%d', '%d', '%d');",step, oprTime,(int)curTime,(int)offsettime,(int)sttime,(IsGrab)?1:0);
		rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
		if(rst)
		{
			sprintf_s(szTrace,sizeof(szTrace),"DB insert fail : %s\n",sqlite3_errmsg(pSQLite3));
			//pSQLite3 = NULL;
			//sqlite3_close(pSQLite3);
		}	
}

bool CCasseteManager::readRunstep(int* pstep, int* poprTime, DWORD* pcurTime, long* poffsettime, DWORD* psttime, bool* pIsGrab)
{
	int i =0;
	sprintf_s(sqlStr,sizeof(sqlStr),"select * from Runstep;");

	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{
		while(sqlite3_step(statement) == SQLITE_ROW)
		{
			i++;
			*pstep = atoi((char*)sqlite3_column_text(statement,0));
			*poprTime = atoi((char*)sqlite3_column_text(statement,1));
			*pcurTime = (DWORD)atoi((char*)sqlite3_column_text(statement,2));
			*poffsettime = (DWORD)atoi((char*)sqlite3_column_text(statement,3));
			*psttime = (DWORD)atoi((char*)sqlite3_column_text(statement,4));
			*pIsGrab = (atoi((char*)sqlite3_column_text(statement,5)) == 1)? true:false;

		}
	}
	
	return (i == 0)? false:true;

	//return runstep;
}


void CCasseteManager::writeLastRackState()
{
	writeFile();
}

void CCasseteManager::writeFile()
{
	::EnterCriticalSection( &LastRackStateFileWorkSync );

	string outRecipeName= "LastRackState";

	string outFileName = outRecipeName + ".txt";
	
	string FileDirectory = "\\SD Card\\";

	string FileRoute = FileDirectory+outFileName;

	string s;

	string Seperator = ",";

	CString TypeStr = _T("");

	int Step = 0;

	int Work = 0;

	string columnTitle = "";

	ofstream outFile;

//	ifstream checkFile;;

//	checkFile.open(FileRoute.c_str());

//	bool isFileExist = checkFile.is_open();

	int rtnMessageYN = IDOK;

//	checkFile.close();


	int index = 0;

//	if(isFileExist)
//	{
//		//MessageYNExDlg.m_StrMessageYNEx = _T("The recipe name is already used for the other file name in this memory.\n Do you want to overwrite it?");
//		//rtnMessageYN = MessageYNExDlg.DoModal();	
//	}

	int tempNumCassette = SharedMem::Instance()->GetRunningInfo()->NumCassete;
	
	bool rtn = false;

	if(tempNumCassette > 0)
	{
		for(int i=0; i < tempNumCassette; i++)
		{	
			CCassete* tempCassette = CCasseteManager::Instance()->GetCassete(i);

			if(SharedMem::Instance()->PrevSavedStage[i] != tempCassette->stage)
			{
				rtn = true;
			}
		}
	}
	else	// 끝난 경우
	{
		rtn = true;
	}

	if(rtn)
	{
		outFile.open(FileRoute.c_str(), ios::trunc);

		if(outFile.fail())
		{
			outFile.close();
			
			::LeaveCriticalSection( &LastRackStateFileWorkSync );

			return;
		}

		if(tempNumCassette > 0)
		{
			for(int i=0; i < tempNumCassette; i++)
			{	
				CCassete* tempCassette = CCasseteManager::Instance()->GetCassete(i);

				if( SharedMem::Instance()->numCasetteInserted == 1 )
				{
					outFile << tempCassette->stage << Seperator;
					outFile << "0";
					SharedMem::Instance()->PrevSavedStage[0] = tempCassette->stage;
					SharedMem::Instance()->PrevSavedStage[1] = 0;
				}
				else if( SharedMem::Instance()->numCasetteInserted == 2 )
				{

					if( i == 0 && tempNumCassette == 2 )
					{	
						outFile << tempCassette->stage << Seperator;
						SharedMem::Instance()->PrevSavedStage[0] = tempCassette->stage;
					}
					else if( i == 0 && tempNumCassette == 1 )
					{
						outFile << tempCassette->stage << Seperator;
						outFile << "0";
						SharedMem::Instance()->PrevSavedStage[0] = tempCassette->stage;
						SharedMem::Instance()->PrevSavedStage[1] = 0;
					}
					else
					{
						outFile << tempCassette->stage;
						SharedMem::Instance()->PrevSavedStage[1] = tempCassette->stage;
					}
				}
			}
		}
		else
		{
			outFile << "0,0";
			SharedMem::Instance()->PrevSavedStage[0] = 0;
			SharedMem::Instance()->PrevSavedStage[1] = 0;
		}
		
		outFile << endl;

		outFile.close();
	}

	::LeaveCriticalSection( &LastRackStateFileWorkSync );
}

void CCasseteManager::readLastRackState(CString* LastRackStateData)
{
	readFile(LastRackStateData);

	SharedMem::Instance()->PrevSavedStage[0] = _ttoi(LastRackStateData[0]);
	SharedMem::Instance()->PrevSavedStage[1] = _ttoi(LastRackStateData[1]);
}

void CCasseteManager::readFile(CString* LastRackStateData)
{
	::EnterCriticalSection( &LastRackStateFileWorkSync );

	POSITION lstpos;

	CFileException kEx;

	vector<CString> data[5];

	string InFileName = "LastRackState.txt";
	
	string FileDirectory = "\\SD Card\\";

	string FileRoute = FileDirectory+InFileName;

	// 1. Count number of items
	int nr_data = 0;
	CString strOrgData(_T(""));
	CString strData[6] = {_T(""),};

	ifstream inFile(FileRoute.c_str());

	bool isFileExist = inFile.is_open();

	if(isFileExist)
	{
	}

	char buf[256] = {0,};

	while( !inFile.eof() )
	{
		memset(buf, 0, 256);
		
		inFile.getline(buf, 256);

		strOrgData = (LPSTR)buf;
		strOrgData.Replace(_T("\r"), _T(""));
		strOrgData.Replace(_T("\n"), _T(""));

		if( strOrgData.IsEmpty() )
			continue;

		for(int i = 0; i < 2 ; i++)
		{
			::AfxExtractSubString(strData[i],strOrgData,i,',');
			LastRackStateData[i] = strData[i];
		}
		nr_data++;
	}

	bool dataReadRtn = true;

	inFile.close();
	
	::LeaveCriticalSection( &LastRackStateFileWorkSync );
}