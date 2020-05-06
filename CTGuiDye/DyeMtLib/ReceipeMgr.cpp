#include "StdAfx.h"
#include "ReceipeMgr.h"

#define UPDATE_TIMEOUT   100

static CRITICAL_SECTION RecipeMgrSync;

CReceipeMgr::CReceipeMgr(void)
{	
	ReadReceipeLock = false;
	::InitializeCriticalSection( &RecipeMgrSync );
	pSQLite3 = NULL;
}

CReceipeMgr::~CReceipeMgr(void)
{
	delete [] name;
}


int CReceipeMgr::OnBusy(void *pVoid, int nTry)
{
	SYSTEMTIME time;
    time_t *tDeadline =(time_t *)pVoid;

    // check timeout
    if( time.wMilliseconds < *tDeadline )
    {
        Sleep(100);
        return 1;    // try again now !!
    }

    return 0;    // throw 'SQLITE_BUSY' error

	//Slee(10);

    //return 10 - nTry;



//출처: https://aroundck.tistory.com/5202 [돼지왕 왕돼지 놀이터]
}

bool CReceipeMgr::InitReceipeMgr()
{
	::EnterCriticalSection( &RecipeMgrSync );

	const char* dbFile = "SD Card/Receipe.db";
	int rst = sqlite3_open(dbFile,&pSQLite3);

	if (rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 열기 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		sqlite3_close(pSQLite3);
		::LeaveCriticalSection( &RecipeMgrSync );
		return false;
	} 
	else
	{
		rst = sqlite3_exec(pSQLite3, "CREATE TABLE IF NOT EXISTS Receipes (stage int, step int, xpos int, ypos int, type int, time int, ID int, display int);", NULL, 0, &szErrMsg );
		rst = sqlite3_exec(pSQLite3, "CREATE TABLE IF NOT EXISTS ReceipeMgr (ID int, Name TEXT(20));", NULL, 0, &szErrMsg );
		
		SYSTEMTIME time;
		time_t tBegin = time.wMilliseconds;
		time_t tDeadline = tBegin + UPDATE_TIMEOUT;

		//sqlite3_busy_handler(pSQLite3, OnBusy,(void *)&tDeadline);
	}

	::LeaveCriticalSection( &RecipeMgrSync );
	return true;
}

bool CReceipeMgr::ReadReceipe(CReceipe* rcp, CString Name)
{
	try
	{
		sqlite3_stmt* statement;

		long startTick = GetTickCount();

		while(ReadReceipeLock)
		{
			if(GetTickCount() - startTick > 5000)
			{
				break;
			}
		}

		ReadReceipeLock = true;

		::EnterCriticalSection( &RecipeMgrSync );
		OutputDebugString(L"+1");
		name = new char[Name.GetLength()+1];
		OutputDebugString(L"+2");
		WideCharToMultiByte(CP_ACP,0,Name,-1,name,Name.GetLength()+1,NULL,NULL);
		OutputDebugString(L"+3");
		sprintf_s(sqlStr,sizeof(sqlStr),"select Receipes.stage,Receipes.step,Receipes.xpos,Receipes.ypos,Receipes.type,Receipes.time, Receipes.display from Receipes, ReceipeMgr where ReceipeMgr.Name = '%s' and Receipes.ID = ReceipeMgr.ID order by Receipes.stage asc;",name);
		//sprintf_s(sqlStr,sizeof(sqlStr),"select Receipes.stage,Receipes.step,Receipes.xpos,Receipes.ypos,Receipes.type,Receipes.time, Receipes.display from Receipes, ReceipeMgr where ReceipeMgr.Name == '%s' order by Receipes.stage asc;",name);
		OutputDebugString(L"+4");
		delete [] name;
		OutputDebugString(L"+5");

		rcp->InitializeReceipe();

		CReceipe::Receipe_Item tempRcpItemArray[128];
		CReceipe::Receipe_Item tempRcpItem;

		if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
		{
			OutputDebugString(L"+6");
			int i=0;

			while(1)
			{
				if( i == 2)
				{
					TRACE(L"");
				}

				int rtnStep = sqlite3_step(statement);

				CString tempStr(_T(""));
				
				tempStr.Format(_T("rtnStep %d"), rtnStep);

				OutputDebugString(tempStr);

				if(rtnStep == SQLITE_ROW)
				{
					tempRcpItem.stage = atoi((char*)sqlite3_column_text(statement,0));
					tempRcpItem.step =  atoi((char*)sqlite3_column_text(statement,1));
					tempRcpItem.Pos[0] =  atoi((char*)sqlite3_column_text(statement,2));
					tempRcpItem.Pos[1] =  atoi((char*)sqlite3_column_text(statement,3));

					switch (atoi((char*)sqlite3_column_text(statement,4)))
					{
					case 0:
						tempRcpItem.rType = DipAndOut;
						break;
					case 1:
						tempRcpItem.rType = DipAndOut_Gauze;
						break;
					case 2:
						tempRcpItem.rType = Dip;
						break;
					case 3:
						tempRcpItem.rType = Wait;
						break;
					case 4:
						tempRcpItem.rType = Finish;
						break;
					case 5:
						tempRcpItem.rType = Load_Dip;
						break;
					default:
						tempRcpItem.rType = Wait;
						break;
					}

					OutputDebugString(L"+9");
					tempRcpItem.time =  atoi((char*)sqlite3_column_text(statement,5));
					OutputDebugString(L"+10");
					if(tempRcpItem.rType==Wait)
					{
						rcp->stepTime = tempRcpItem.time;
					}
					OutputDebugString(L"+11");
					tempRcpItem.display = (atoi((char*)sqlite3_column_text(statement,6)))? true:false;
					OutputDebugString(L"+12");

					tempRcpItemArray[i] = tempRcpItem;

					i++;
				}
				else
				{
					break;
				}
			}

			sqlite3_finalize(statement);

			statement = NULL;

			for(int i = 0 ; i < 128 ; i++)
				rcp->receipes[i] = tempRcpItemArray[i];

			rcp->nReceipe = i;
			OutputDebugString(L"+13");
			::LeaveCriticalSection( &RecipeMgrSync );
			OutputDebugString(L"+14\n");
			ReadReceipeLock = false;
			return true;

//			while(1)
/*
			{
				int rtnStep = sqlite3_step(statement);
				
				CString tempStr(_T(""));
				
				tempStr.Format(_T("rtnStep %d"), rtnStep);

				OutputDebugString(tempStr);

				if(rtnStep == SQLITE_ROW)
				{
					OutputDebugString(L"+7");
					rcp->receipes[i].stage = atoi((char*)sqlite3_column_text(statement,0));
					rcp->receipes[i].step =  atoi((char*)sqlite3_column_text(statement,1));
					rcp->receipes[i].Pos[0] =  atoi((char*)sqlite3_column_text(statement,2));
					rcp->receipes[i].Pos[1] =  atoi((char*)sqlite3_column_text(statement,3));

					switch (atoi((char*)sqlite3_column_text(statement,4)))
					{
					case 0:
						rcp->receipes[i].rType = DipAndOut;
						break;
					case 1:
						rcp->receipes[i].rType = DipAndOut_Gauze;
						break;
					case 2:
						rcp->receipes[i].rType = Dip;
						break;
					case 3:
						rcp->receipes[i].rType = Wait;
						break;
					case 4:
						rcp->receipes[i].rType = Finish;
						break;
					case 5:
						rcp->receipes[i].rType = Load_Dip;
						break;
					default:
						rcp->receipes[i].rType = Wait;
						break;
					}
					OutputDebugString(L"+9");
					rcp->receipes[i].time =  atoi((char*)sqlite3_column_text(statement,5));
					OutputDebugString(L"+10");
					if(rcp->receipes[i].rType==Wait)
					{
						rcp->stepTime = rcp->receipes[i].time;
					}
					OutputDebugString(L"+11");
					rcp->receipes[i].display = (atoi((char*)sqlite3_column_text(statement,6)))? true:false;
					OutputDebugString(L"+12");
					i++;

				}
				else
				{
					break;
				}
			}
*/
			//rcp->nReceipe = i;
			//OutputDebugString(L"+13");
			//::LeaveCriticalSection( &RecipeMgrSync );
			//OutputDebugString(L"+14\n");
			//ReadReceipeLock = false;
			//return true;
		}
		else
		{
			OutputDebugString(L"+!!!!!!!!!!!!!!!!!!!!!!!!13");
			::LeaveCriticalSection( &RecipeMgrSync );
			OutputDebugString(L"+!!!!!!!!!!!!!!!!!!!!!!!!14\n");
			return false;
		}

	}
	catch(...)
	{
		OutputDebugString(L"ReadReceipe Exception Error");
		return false;
	}
}





bool CReceipeMgr::WriteReceipe(CReceipe rcp, CString Name)
{
	if(Name == _T(""))
	{
		return false;
	}

	::EnterCriticalSection( &RecipeMgrSync );

	int i=0;
	//Name 레시피를 모두 지움
	// 1. 해당 레시피 내용을 지운다. (Receipes DB에서)
	name = new char[Name.GetLength()+1];
	WideCharToMultiByte(CP_ACP,0,Name,-1,name,Name.GetLength()+1,NULL,NULL);
	sprintf_s(sqlStr,sizeof(sqlStr),"delete from Receipes where ID in ( select ID from ReceipeMgr where Name = '%s' );",name);
	
	int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
	if(rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 삭제 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		//sqlite3_close(pSQLite3);
	}



	// 2. 해당 레시피가 ReceipeMgr DB에 있는지 확인한다.
	sprintf_s(sqlStr,sizeof(sqlStr),"select ID from ReceipeMgr where Name = '%s';",name);

	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{
		
		while(sqlite3_step(statement) == SQLITE_ROW)
		{
			ID = atoi((char*)sqlite3_column_text(statement,0));
			i++;
		}

		sqlite3_finalize(statement);

		statement = NULL;
	}
	else
	{
		OutputDebugString(L"1- Error");
	}


	// 3. 해당 레시피가 ReceipeMgr DB에 없으면 ID를 정하고 새로 넣는다.
	if(i==0)
	{
		bool isSQLITE_ROW = false;

		sprintf_s(sqlStr,sizeof(sqlStr),"select ID from ReceipeMgr;");

		if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
		{

			if(sqlite3_step(statement) == SQLITE_ROW)
			{
				isSQLITE_ROW = true;
				/*
				sprintf_s(sqlStr,sizeof(sqlStr),"select MAX(ID) from ReceipeMgr;");
				if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
				{
					if(sqlite3_step(statement) == SQLITE_ROW)
					ID = atoi((char*)sqlite3_column_text(statement,0));
				}
				ID=ID+1;
				*/
			}			
			else
			{
				ID = 0;
			}
	
			sqlite3_finalize(statement);
			statement = NULL;
		}
		else
		{
			OutputDebugString(L"2- Error");
		}



		if(isSQLITE_ROW)
		{
			sprintf_s(sqlStr,sizeof(sqlStr),"select MAX(ID) from ReceipeMgr;");
			if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
			{
				if(sqlite3_step(statement) == SQLITE_ROW)
					ID = atoi((char*)sqlite3_column_text(statement,0));

				sqlite3_finalize(statement);
				statement = NULL;
			}
			else
			{
				OutputDebugString(L"3- Error");
			}
			ID=ID+1;			
		}


	/*
	sprintf_s(sqlStr,sizeof(sqlStr),"select Name from ReceipeMgr order by ID asc;");

	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{

		while(sqlite3_step(statement) == SQLITE_ROW )
		{
			i++;
		}

		sqlite3_finalize(statement);

		statement = NULL;

	}
	if(i==0)
	{
		ID = 0;
		*/

		sprintf_s(sqlStr,sizeof(sqlStr),"insert into ReceipeMgr (ID,Name) values('%d', '%s');",ID,name);
		int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
		if(rst)
		{
			sprintf_s(szTrace,sizeof(szTrace),"DB 삽입 실패 : %s\n",sqlite3_errmsg(pSQLite3));
			pSQLite3 = NULL;
			sqlite3_close(pSQLite3);
		}
		/*
		sprintf_s(sqlStr,sizeof(sqlStr),"select ID from ReceipeMgr where Name = '%s';",name);

		if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
		{
			int i=0;
			while(sqlite3_step(statement) == SQLITE_ROW)
			{
				ID = atoi((char*)sqlite3_column_text(statement,0));
			}
		}
		*/
	}
	


	// 4. 해당 레시피 내용을 Receipes DB에 쓴다. (1에서 지웠으니 당연히 다시 써야함.)
	
	for (int i=0;i<rcp.nReceipe ;i++)
	{
		sprintf_s(sqlStr,sizeof(sqlStr),"insert into Receipes (stage,step,xpos,ypos,type,time,ID,display) values('%d','%d','%d','%d','%d','%d','%d','%d');",rcp.receipes[i].stage,rcp.receipes[i].step,rcp.receipes[i].Pos[0],rcp.receipes[i].Pos[1],rcp.receipes[i].rType,rcp.receipes[i].time,ID,(rcp.receipes[i].display)?1:0);
		int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
		if(rst)
		{
			sprintf_s(szTrace,sizeof(szTrace),"DB 삽입 실패 : %s\n",sqlite3_errmsg(pSQLite3));
			pSQLite3 = NULL;
			sqlite3_close(pSQLite3);
		}
	}
	


	delete [] name;
	
	::LeaveCriticalSection( &RecipeMgrSync );

	return true;
}






bool CReceipeMgr::WriteReceipe(CReceipe rcp, CString Name, CString LayoutName)
{
	if(Name == _T("") || LayoutName == _T("") )
	{
		return false;
	}

	::EnterCriticalSection( &RecipeMgrSync );

	int i=0;
	//Name 레시피를 모두 지움
	// 1. 해당 레시피 내용을 지운다. (Receipes DB에서)
	name = new char[Name.GetLength()+1];
	WideCharToMultiByte(CP_ACP,0,Name,-1,name,Name.GetLength()+1,NULL,NULL);

	
	sprintf_s(sqlStr,sizeof(sqlStr),"delete from Receipes where ID in ( select ID from ReceipeMgr where Name = '%s' );",name);
	
	int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
	if(rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 삭제 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		//sqlite3_close(pSQLite3);
	}
	


	
	// 2. 해당 레시피가 ReceipeMgr DB에 있는지 확인한다.
	sprintf_s(sqlStr,sizeof(sqlStr),"select ID from ReceipeMgr where Name = '%s';",name);

	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{
		
		while(sqlite3_step(statement) == SQLITE_ROW)
		{
			ID = atoi((char*)sqlite3_column_text(statement,0));
			i++;
		}

		sqlite3_finalize(statement);

		statement = NULL;

	}
	else
	{
		OutputDebugString(L"4- Error");
	}

	// 3. 해당 레시피가 ReceipeMgr DB에 없으면 ID를 정하고 새로 넣는다.
	if(i==0)
	{
		bool isSQLITE_ROW = false;

		sprintf_s(sqlStr,sizeof(sqlStr),"select ID from ReceipeMgr;");

		if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
		{

			if(sqlite3_step(statement) == SQLITE_ROW)
			{
				isSQLITE_ROW = true;
				/*
				sprintf_s(sqlStr,sizeof(sqlStr),"select MAX(ID) from ReceipeMgr;");
				if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
				{
					if(sqlite3_step(statement) == SQLITE_ROW)
					ID = atoi((char*)sqlite3_column_text(statement,0));
				}
				ID=ID+1;
				*/
			}			
			else
			{
				ID = 0;
			}
	
			sqlite3_finalize(statement);
			statement = NULL;
		}
		else
		{
			OutputDebugString(L"5- Error");
		}



		if(isSQLITE_ROW)
		{
			sprintf_s(sqlStr,sizeof(sqlStr),"select MAX(ID) from ReceipeMgr;");
			if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
			{
				if(sqlite3_step(statement) == SQLITE_ROW)
					ID = atoi((char*)sqlite3_column_text(statement,0));

				sqlite3_finalize(statement);
				statement = NULL;
			}
			else
			{
				OutputDebugString(L"6- Error");
			}
			ID=ID+1;			
		}

		


	/*
	sprintf_s(sqlStr,sizeof(sqlStr),"select Name from ReceipeMgr order by ID asc;");

	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{

		while(sqlite3_step(statement) == SQLITE_ROW )
		{
			i++;
		}

		sqlite3_finalize(statement);

		statement = NULL;

	}
	if(i==0)
	{
		ID = 0;

	*/
		
		char* layoutname = new char[LayoutName.GetLength()+1];

		WideCharToMultiByte(CP_ACP,0,LayoutName,-1,layoutname,LayoutName.GetLength()+1,NULL,NULL);

		sprintf_s(sqlStr,sizeof(sqlStr),"insert into ReceipeMgr (ID,Name,LayoutName) values('%d', '%s', '%s');",ID,name,layoutname);

		delete [] layoutname;

		int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
		if(rst)
		{
			sprintf_s(szTrace,sizeof(szTrace),"DB 삽입 실패 : %s\n",sqlite3_errmsg(pSQLite3));
			pSQLite3 = NULL;
			sqlite3_close(pSQLite3);
		}
		/*
		sprintf_s(sqlStr,sizeof(sqlStr),"select ID from ReceipeMgr where Name = '%s';",name);

		if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
		{
			int i=0;
			while(sqlite3_step(statement) == SQLITE_ROW)
			{
				ID = atoi((char*)sqlite3_column_text(statement,0));
			}
		}*/
		
	}
	
	// 4. 해당 레시피 내용을 Receipes DB에 쓴다. (1에서 지웠으니 당연히 다시 써야함.)
	/*
	for (int i=0;i<rcp.nReceipe ;i++)
	{
		sqlite3_busy_timeout(pSQLite3, UPDATE_TIMEOUT);

		sprintf_s(sqlStr,sizeof(sqlStr),"insert into Receipes (stage,step,xpos,ypos,type,time,ID,display) values('%d','%d','%d','%d','%d','%d','%d','%d');",rcp.receipes[i].stage,rcp.receipes[i].step,rcp.receipes[i].Pos[0],rcp.receipes[i].Pos[1],rcp.receipes[i].rType,rcp.receipes[i].time,ID,(rcp.receipes[i].display)?1:0);
		
		if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) != SQLITE_OK)
		{
			sprintf_s(szTrace,sizeof(szTrace),"DB 삽입 실패 : %s\n",sqlite3_errmsg(pSQLite3));
			pSQLite3 = NULL;
			sqlite3_close(pSQLite3);
		}
		sqlite3_bind_int(statement, 1, i);

		for (int m = 0; m < 5; m++) 
		{
			sqlite3_bind_int(statement, 2, m);
			sqlite3_step(statement);
			
			sqlite3_reset(statement);
			// Sleep for a short time to allow another process to run.
			// Otherwise this loop runs fast enough that it might as well
			// be done in serial, not parallel.
			unsigned int p;
			sqlite3_randomness(sizeof p, &p);
			sqlite3_sleep((p % 50) + 1);
		 }
		sqlite3_finalize(statement);
		sqlite3_close(pSQLite3);
	}
	*/

	
	for (int i=0;i<rcp.nReceipe ;i++)
	{
		sqlite3_exec(pSQLite3, "BEGIN;", NULL, NULL, NULL);

		sprintf_s(sqlStr,sizeof(sqlStr),"insert into Receipes (stage,step,xpos,ypos,type,time,ID,display) values('%d','%d','%d','%d','%d','%d','%d','%d');",rcp.receipes[i].stage,rcp.receipes[i].step,rcp.receipes[i].Pos[0],rcp.receipes[i].Pos[1],rcp.receipes[i].rType,rcp.receipes[i].time,ID,((rcp.receipes[i].display)?1:0));
		int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
		if(rst)
		{
			sprintf_s(szTrace,sizeof(szTrace),"DB 삽입 실패 : %s\n",sqlite3_errmsg(pSQLite3));
			pSQLite3 = NULL;
			sqlite3_close(pSQLite3);
		}

		sqlite3_exec(pSQLite3, "COMMIT;", NULL, NULL, NULL);

	}	


	delete [] name;
	
	::LeaveCriticalSection( &RecipeMgrSync );

	return true;
}

bool CReceipeMgr::ChangeMatchedLayout(CString Name, CString LayoutName)
{
	if(Name == _T("") || LayoutName == _T("") )
	{
		return false;
	}

	::EnterCriticalSection( &RecipeMgrSync );

	int i=0;
	int rst = 0;

	name = new char[Name.GetLength()+1];

	WideCharToMultiByte(CP_ACP,0,Name,-1,name,Name.GetLength()+1,NULL,NULL);

	// 1. 해당 레시피가 ReceipeMgr DB에 있는지 확인한다.
	sprintf_s(sqlStr,sizeof(sqlStr),"select ID from ReceipeMgr where Name = '%s';",name);
	

	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{
		
		while(sqlite3_step(statement) == SQLITE_ROW)
		{
			ID = atoi((char*)sqlite3_column_text(statement,0));
			i++;
		}

		//sqlite3_reset(statement);

		//unsigned int p;
        //sqlite3_randomness(sizeof p, &p);
        //sqlite3_sleep((p % 50) + 1);

		sqlite3_finalize(statement);

		statement = NULL;

	}


	// 2-1. 해당 레시피가 ReceipeMgr DB에 없으면 ID를 정한다.
	if(i==0)
	{
		bool isSQLITE_ROW = false;

		sprintf_s(sqlStr,sizeof(sqlStr),"select ID from ReceipeMgr;");

		if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
		{

			if(sqlite3_step(statement) == SQLITE_ROW)
			{
				isSQLITE_ROW = true;
				/*
				sprintf_s(sqlStr,sizeof(sqlStr),"select MAX(ID) from ReceipeMgr;");
				if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
				{
					if(sqlite3_step(statement) == SQLITE_ROW)
					ID = atoi((char*)sqlite3_column_text(statement,0));
				}
				ID=ID+1;
				*/
			}			
			else
			{
				ID = 0;
			}
	
			sqlite3_finalize(statement);
			statement = NULL;
		}



		if(isSQLITE_ROW)
		{
			sprintf_s(sqlStr,sizeof(sqlStr),"select MAX(ID) from ReceipeMgr;");
			if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
			{
				if(sqlite3_step(statement) == SQLITE_ROW)
					ID = atoi((char*)sqlite3_column_text(statement,0));

				sqlite3_finalize(statement);
				statement = NULL;
			}
			ID=ID+1;			
		}
	}
	// 2-2. 해당 레시피가 ReceipeMgr DB에 있으면 지운다.
	else
	{
		
		sprintf_s(sqlStr,sizeof(sqlStr),"delete from ReceipeMgr where Name = '%s';",name);
		//sprintf_s(sqlStr,sizeof(sqlStr),"delete from ReceipeMgr where ID = '%d';",ID);
		
		rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);

		if(rst)
		{
			sprintf_s(szTrace,sizeof(szTrace),"DB 삭제 실패 : %s\n",sqlite3_errmsg(pSQLite3));
			pSQLite3 = NULL;
			//sqlite3_close(pSQLite3);
		}
		
		
		/*
		if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
		{
			sqlite3_bind_int(statement, 1, 100);
			sqlite3_bind_int(statement, 2, 100);
			sqlite3_step(statement);
			//if(sqlite3_step(statement) != SQLITE_DONE)
			//{
			//	sprintf_s(szTrace,sizeof(szTrace),"DB 삭제 실패 : %s\n",sqlite3_errmsg(pSQLite3));
				//pSQLite3 = NULL;
			//}

			sqlite3_finalize(statement);

			statement = NULL;
		}
		*/
	}
	
	//ID = 0;
	

	// 3. 해당 레시피와 Layout을 ReceipeMgr DB에 쓴다.
	char* layoutname = new char[LayoutName.GetLength()+1];

	WideCharToMultiByte(CP_ACP,0,LayoutName,-1,layoutname,LayoutName.GetLength()+1,NULL,NULL);

	sprintf_s(sqlStr,sizeof(sqlStr),"insert into ReceipeMgr (ID,Name,LayoutName) values('%d', '%s', '%s');",ID,name,layoutname);

	delete [] layoutname;

	
	rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
	if(rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 삽입 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		sqlite3_close(pSQLite3);
	}
	/*
	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{
		sqlite3_bind_int(statement, 1, 100);
		sqlite3_bind_int(statement, 2, 100);
		sqlite3_step(statement);
		//if(sqlite3_step(statement) != SQLITE_DONE)
		//{
		//	sprintf_s(szTrace,sizeof(szTrace),"DB 삭제 실패 : %s\n",sqlite3_errmsg(pSQLite3));
			//pSQLite3 = NULL;
		//}

		sqlite3_finalize(statement);

		statement = NULL;
	}*/

	delete [] name;
		
	::LeaveCriticalSection( &RecipeMgrSync );

	return true;
}


void CReceipeMgr::GetNameList(CString* pList, int maxNumber)
{
	::EnterCriticalSection( &RecipeMgrSync );

	int i=0;
	//pList = new CString[maxNumber];
	// 1. ID의 오름차순(asc) 정렬(order by)로 레시피 이름을 가져온다.
	sprintf_s(sqlStr,sizeof(sqlStr),"select Name from ReceipeMgr order by ID asc;");

	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{

		while(sqlite3_step(statement) == SQLITE_ROW && i<maxNumber )
		{
			pList[i] = (char*)sqlite3_column_text(statement,0);
			i++;
		}
		while (i<maxNumber)
		{
			pList[i] = "";
			i++;
		}

		sqlite3_finalize(statement);

		statement = NULL;

	}

	::LeaveCriticalSection( &RecipeMgrSync );
}

void CReceipeMgr::GetNameList(CString* pList, int* NumItem, int maxNumber)
{
	::EnterCriticalSection( &RecipeMgrSync );

	int i=0;
	//pList = new CString[maxNumber];
	// 1. ID의 오름차순(asc) 정렬(order by)로 레시피 이름을 가져온다.
	sprintf_s(sqlStr,sizeof(sqlStr),"select Name from ReceipeMgr order by ID asc;");

	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{

		while(sqlite3_step(statement) == SQLITE_ROW && i<maxNumber )
		{
			pList[i] = (char*)sqlite3_column_text(statement,0);
			i++;
		}

		sqlite3_finalize(statement);

		statement = NULL;

	}

	*NumItem = i;

	::LeaveCriticalSection( &RecipeMgrSync );
}


void CReceipeMgr::GetMatchedLayoutName(CString* LayoutName, CString RcpName)
{		
	::EnterCriticalSection( &RecipeMgrSync );

		int k=0;

//		char* name = new char[RcpName.GetLength()+1];
		char name[128];

		WideCharToMultiByte(CP_ACP,0,RcpName,-1,name,RcpName.GetLength()+1,NULL,NULL);


		// 1. 해당 레시피가 ReceipeMgr DB에 있는지 확인한다.
		sprintf_s(sqlStr,sizeof(sqlStr),"select LayoutName from ReceipeMgr where Name = '%s' ;", name);

		if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
		{

			while(sqlite3_step(statement) == SQLITE_ROW)
			{
				*LayoutName = (char*)sqlite3_column_text(statement,0);
				k++;
			}

			sqlite3_finalize(statement);

			statement = NULL;
		}

//		delete [] name;

	::LeaveCriticalSection( &RecipeMgrSync );

}

void CReceipeMgr::DeleteReceipe(CString Name)
{
	::EnterCriticalSection( &RecipeMgrSync );

	// 1. 해당 레시피 내용을 지운다. (Receipes DB에서)
	name = new char[Name.GetLength()+1];
	WideCharToMultiByte(CP_ACP,0,Name,-1,name,Name.GetLength()+1,NULL,NULL);
	sprintf_s(sqlStr,sizeof(sqlStr),"delete from Receipes where ID in ( select ID from ReceipeMgr where Name = '%s' );",name);

	int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
	if(rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 삭제 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		//sqlite3_close(pSQLite3);
	}


	// 2. 해당 레시피를 지운다. (ReceipeMgr DB에서)
	sprintf_s(sqlStr,sizeof(sqlStr),"delete from ReceipeMgr where Name = '%s';",name);

	rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
	if(rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 삭제 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		//sqlite3_close(pSQLite3);
	}
	delete [] name;

	::LeaveCriticalSection( &RecipeMgrSync );

}

int CReceipeMgr::GetMaxCount()
{
	::EnterCriticalSection( &RecipeMgrSync );

	int iCount = 0;
	
	sprintf_s(sqlStr,sizeof(sqlStr),"select Name from ReceipeMgr order by ID asc;");

	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{

		while(sqlite3_step(statement) == SQLITE_ROW )
		{
			iCount++;
		}

		sqlite3_finalize(statement);

		statement = NULL;

	}

	::LeaveCriticalSection( &RecipeMgrSync );

	return iCount;
}