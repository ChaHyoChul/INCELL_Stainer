#include "StdAfx.h"
#include "LayoutMgr.h"

#define NUMBER_OF_X 10
#define NUMBER_OF_Y 2
#define MAX_Bath NUMBER_OF_X*NUMBER_OF_Y

static CRITICAL_SECTION LayoutMgrSync;

static bool ReadLayoutLock;

CLayoutMgr::CLayoutMgr(void)
{
	::InitializeCriticalSection( &LayoutMgrSync );

	ReadLayoutLock = false;

	pSQLite3 = NULL;
	szErrMsg = new char[256];
}

CLayoutMgr::~CLayoutMgr(void)
{
	delete [] szErrMsg;
	delete [] name;
}

bool CLayoutMgr::InitLayoutMgr()
{
	::EnterCriticalSection( &LayoutMgrSync );
	const char* dbFile = "SD Card/Layout.db";
	int rst = sqlite3_open(dbFile,&pSQLite3);

	if (rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 열기 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		sqlite3_close(pSQLite3);
	
		::LeaveCriticalSection( &LayoutMgrSync );

		return false;
	} 
	else
	{
		rst = sqlite3_exec(pSQLite3, "CREATE TABLE IF NOT EXISTS Layout (solName TEXT(30), xpos int, ypos int, isPump int, pumpIO int, ID int);", NULL, 0, &szErrMsg );
		rst = sqlite3_exec(pSQLite3, "CREATE TABLE IF NOT EXISTS LayoutMgr (ID int, Name TEXT(20));", NULL, 0, &szErrMsg );
	}

	::LeaveCriticalSection( &LayoutMgrSync );

	return true;
}

bool CLayoutMgr::ReadLayoutNameFromLayoutMgr(CString* LayoutName, int ID)
{
	::EnterCriticalSection( &LayoutMgrSync );

	sprintf_s(sqlStr,sizeof(sqlStr),"select Name from LayoutMgr where ID = '%d' order by ID asc;", ID);

	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{
		int i=0;

		while(sqlite3_step(statement) == SQLITE_ROW)
		{
			*LayoutName = (char*)sqlite3_column_text(statement,0);

			i++;
		}

		sqlite3_finalize(statement);

		statement = NULL;

		::LeaveCriticalSection( &LayoutMgrSync );
		return true;
	}
	else
	{
		sqlite3_finalize(statement);

		statement = NULL;
		::LeaveCriticalSection( &LayoutMgrSync );
		return false;
	}
}

bool CLayoutMgr::ReadIDFromLayoutMgr(CString* strID, CString LayoutName)
{
	::EnterCriticalSection( &LayoutMgrSync );

	name = new char[LayoutName.GetLength()+1];
	WideCharToMultiByte(CP_ACP,0,LayoutName,-1,name,LayoutName.GetLength()+1,NULL,NULL);

	sprintf_s(sqlStr,sizeof(sqlStr),"select ID from LayoutMgr where Name = '%s';", name);

//	sprintf_s(sqlStr,sizeof(sqlStr),"select ID from LayoutMgr;");

	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{
		int i=0;

		while(sqlite3_step(statement) == SQLITE_ROW)
		{
			*strID = (char*)sqlite3_column_text(statement,0);

			i++;
		}

		sqlite3_finalize(statement);

		statement = NULL;

		::LeaveCriticalSection( &LayoutMgrSync );
		return true;
	}
	else
	{
		sqlite3_finalize(statement);
		statement = NULL;

		::LeaveCriticalSection( &LayoutMgrSync );
		return false;
	}
}

bool CLayoutMgr::ReadLayout(CLayout* lay, CString Name)
{
TRACE(L">1");
	int nameLength = Name.GetLength();
TRACE(L">2");
	long startTick = GetTickCount();
TRACE(L">3");
	while(ReadLayoutLock)
	{
		if(GetTickCount() - startTick > 5000)
		{
			break;
		}
	}
TRACE(L">4");
	ReadLayoutLock = true;
TRACE(L">5");
	::EnterCriticalSection( &LayoutMgrSync );
TRACE(L">6");
	char name[128];
TRACE(L">7");
	WideCharToMultiByte(CP_ACP,0,Name,-1,name,nameLength+1,NULL,NULL);
TRACE(L">8");
	sprintf_s(sqlStr,sizeof(sqlStr),"select Layout.solName, Layout.xpos, Layout.ypos, Layout.isPump, Layout.pumpIO from Layout, LayoutMgr where LayoutMgr.Name = '%s' and Layout.ID = LayoutMgr.ID order by Layout.xpos, Layout.ypos asc;",name);
TRACE(L">9");
//	delete [] name;
TRACE(L">10");
	if( Name == _T("") )
	{
TRACE(L">11");
			for( int k = 0 ; k < MAX_Bath ; k++ )
			{
				lay->Layout[k].solution_name = _T("");
			}
TRACE(L">12");
			::LeaveCriticalSection( &LayoutMgrSync );
TRACE(L">13");
			ReadLayoutLock = false;
TRACE(L">14");
			return true;
	}
	else
	{
		if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
		{
TRACE(L">15");
			int i=0;
			while(sqlite3_step(statement) == SQLITE_ROW)
			{
TRACE(L">16");
				lay->Layout[i].solution_name = (char*)sqlite3_column_text(statement,0);
TRACE(L">17");
				lay->Layout[i].pos[X_Axis] =  atoi((char*)sqlite3_column_text(statement,1));
TRACE(L">18");
				lay->Layout[i].pos[Y_Axis] =  atoi((char*)sqlite3_column_text(statement,2));
TRACE(L">19");
				lay->Layout[i].isPump =  atoi((char*)sqlite3_column_text(statement,3));
TRACE(L">20");
				lay->Layout[i].PumpIO =  atoi((char*)sqlite3_column_text(statement,4));
TRACE(L">21");
				i++;

				//Sleep(1);
			}
			Sleep(1);

			sqlite3_finalize(statement);

			statement = NULL;

			lay->layout_name = Name;
TRACE(L">22");
			::LeaveCriticalSection( &LayoutMgrSync );
TRACE(L">23");
			ReadLayoutLock = false;
TRACE(L">24");
			return true;
		}
		else
		{
TRACE(L">25");
			sqlite3_finalize(statement);
			statement = NULL;
			::LeaveCriticalSection( &LayoutMgrSync );
TRACE(L">26");
			ReadLayoutLock = false;
TRACE(L">27");
			return false;
		}
	}

}

bool CLayoutMgr::WriteLayout(CLayout lay, CString Name)
{
	if(Name == _T(""))
	{
		return false;
	}

	::EnterCriticalSection( &LayoutMgrSync );

	char* solname;
	int i=0;
	name = new char[Name.GetLength()+1];
	WideCharToMultiByte(CP_ACP,0,Name,-1,name,Name.GetLength()+1,NULL,NULL);
	sprintf_s(sqlStr,sizeof(sqlStr),"delete from Layout where ID in ( select ID from LayoutMgr where Name = '%s' );",name);
	int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
	if(rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 삭제 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		//sqlite3_close(pSQLite3);
	}

	sprintf_s(sqlStr,sizeof(sqlStr),"select ID from LayoutMgr where Name = '%s';",name);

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
	if(i==0)
	{
		bool isSQLITE_ROW = false;

		sprintf_s(sqlStr,sizeof(sqlStr),"select ID from LayoutMgr;");

		if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
		{

			if(sqlite3_step(statement) == SQLITE_ROW)
			{
				isSQLITE_ROW = true;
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
			sprintf_s(sqlStr,sizeof(sqlStr),"select MAX(ID) from LayoutMgr;");

			if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
			{
				if(sqlite3_step(statement) == SQLITE_ROW)
					ID = atoi((char*)sqlite3_column_text(statement,0));

				sqlite3_finalize(statement);
				statement = NULL;
			}
			ID=ID+1;
		}
		


		sprintf_s(sqlStr,sizeof(sqlStr),"insert into LayoutMgr (ID,Name) values('%d', '%s');",ID,name);
		int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
		if(rst)
		{
			sprintf_s(szTrace,sizeof(szTrace),"DB 삽입 실패 : %s\n",sqlite3_errmsg(pSQLite3));
			pSQLite3 = NULL;
			sqlite3_close(pSQLite3);
		}
		/*
		sprintf_s(sqlStr,sizeof(sqlStr),"select ID from LayoutMgr where Name = '%s';",name);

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

	for (int i=0;i<MAX_Bath ;i++)
	{
		solname = new char[lay.Layout[i].solution_name.GetLength()+1];
		WideCharToMultiByte(CP_ACP,0,lay.Layout[i].solution_name,-1,solname,lay.Layout[i].solution_name.GetLength()+1,NULL,NULL);
		sprintf_s(sqlStr,sizeof(sqlStr),"insert into Layout (solName, xpos, ypos, isPump, pumpIO, ID) values('%s','%d','%d','%d','%d','%d');",solname,lay.Layout[i].pos[0],lay.Layout[i].pos[1],lay.Layout[i].isPump,lay.Layout[i].PumpIO,ID);
		int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
		if(rst)
		{
			sprintf_s(szTrace,sizeof(szTrace),"DB 삽입 실패 : %s\n",sqlite3_errmsg(pSQLite3));
			pSQLite3 = NULL;
			sqlite3_close(pSQLite3);
		}
		delete [] solname;
	}
	delete [] name;

	::LeaveCriticalSection( &LayoutMgrSync );
	return true;
}

void CLayoutMgr::GetNameList(CString* pList, int maxNumber)
{
	::EnterCriticalSection( &LayoutMgrSync );

	int i=0;
	int rtn = -1;
	//pList = new CString[maxNumber];
	sprintf_s(sqlStr,sizeof(sqlStr),"select Name from LayoutMgr;");
	
	if((rtn = sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL)) == SQLITE_OK)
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

	::LeaveCriticalSection( &LayoutMgrSync );
}

void CLayoutMgr::DeleteLayout(CString Name)
{
	::EnterCriticalSection( &LayoutMgrSync );

	name = new char[Name.GetLength()+1];
	WideCharToMultiByte(CP_ACP,0,Name,-1,name,Name.GetLength()+1,NULL,NULL);
	sprintf_s(sqlStr,sizeof(sqlStr),"delete from Layout where ID in ( select ID from LayoutMgr where Name = '%s' );",name);

	int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
	if(rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 삭제 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		//sqlite3_close(pSQLite3);
	}

	sprintf_s(sqlStr,sizeof(sqlStr),"delete from LayoutMgr where Name = '%s';",name);

	rst = sqlite3_exec(pSQLite3,sqlStr,NULL,NULL,&szErrMsg);
	if(rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 삭제 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		//sqlite3_close(pSQLite3);
	}
	delete [] name;

	::LeaveCriticalSection( &LayoutMgrSync );
}

int CLayoutMgr::GetMaxCount()
{
	::EnterCriticalSection( &LayoutMgrSync );

	int iCount = 0;
	//pList = new CString[maxNumber];
	sprintf_s(sqlStr,sizeof(sqlStr),"select Name from LayoutMgr;");
	
	if(sqlite3_prepare_v2(pSQLite3, sqlStr, -1, &statement, NULL) == SQLITE_OK)
	{
		
		while(sqlite3_step(statement) == SQLITE_ROW && iCount<MAX_LAYOUT_NUM )
		{
			iCount++;
		}

		sqlite3_finalize(statement);

		statement = NULL;

	}

	::LeaveCriticalSection( &LayoutMgrSync );

	return iCount;
}