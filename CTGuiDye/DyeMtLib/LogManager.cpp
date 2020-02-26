#include "stdafx.h"
#include "LogManager.h"

CLogManager* CLogManager::pinstance = NULL;

CLogManager* CLogManager::Instance(void)
{
	if(pinstance == NULL)
	{
		pinstance = new CLogManager();
		
	}
	return pinstance;
}

CLogManager::CLogManager(void)
{
	pSQLite3 = NULL;
	szErrMsg = new char[256];
	::InitializeCriticalSection( &logSync );
}

CLogManager::~CLogManager(void)
{
	delete [] szErrMsg;
	
	::DeleteCriticalSection( &logSync );
}

bool CLogManager::InitLog(void)
{
	deleteDBFile();
	//const char* dbFile = "SD Card/CNTLog.db";
	//int rst = sqlite3_open(dbFile,&pSQLite3);

	SYSTEMTIME time;
	GetLocalTime(&time);

	int year = (int)time.wYear;
	int month = (int)time.wMonth;
	int day = (int)time.wDay;

	char dbFile[128];

	sprintf_s(dbFile, sizeof(dbFile), "SD Card/LOG/CNTLog_%d-%02d-%02d.db", year, month, day);
	int rst = sqlite3_open(dbFile, &pSQLite3);

	string sqlStr;


	if (rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 열기 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		sqlite3_close(pSQLite3);
		return false;
	} 
	else
	{
		rst = sqlite3_exec(pSQLite3, "CREATE TABLE IF NOT EXISTS log (time DATETIME, mtime int ,module_id TEXT(20), command TEXT(20)) ", NULL, 0, &szErrMsg );
	}

	sqlStr = "delete from log where time < date('now', '-1 month')";

	rst = sqlite3_exec(pSQLite3,sqlStr.c_str(),NULL,NULL,&szErrMsg);
	if(rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 삭제 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		pSQLite3 = NULL;
		sqlite3_close(pSQLite3);
		return false;

	}

	return true;
}

bool CLogManager::WriteLog(Log_Type logId, CString log_str)
{
	//return true;
	string log_id;

	//CTime time = CTime::GetCurrentTime();
	SYSTEMTIME time;
	WORD millis;
	//::GetSystemTime(&time);
	
	GetLocalTime(&time);
	millis = (time.wSecond * 1000) + time.wMilliseconds;

	switch (logId)
	{
	case Thread:
		log_id = "Thread";
		break;
	case Motion:
		log_id = "Motion";
		break;
	case PRC:
		log_id = "PRC";
		break;
	case Socket:
		log_id = "Socket";
		break;
	case Exception:
		log_id = "Exception";
		break;

	}
	::EnterCriticalSection( &logSync );
	chLog = new char[log_str.GetLength()+1];
	WideCharToMultiByte(CP_ACP,0,log_str,-1,chLog,log_str.GetLength()+1,NULL,NULL);
	sprintf_s(sqlStr,sizeof(sqlStr),"insert into log (time, mtime, module_id, command) values(DATETIME('%4d-%02d-%02d %02d:%02d:%02d'), '%d', '%s', '%s')", time.wYear,time.wMonth,time.wDay,time.wHour,time.wMinute,time.wSecond, millis, log_id.c_str(),chLog);
	delete [] chLog;
	int rst = sqlite3_exec(pSQLite3,sqlStr,NULL,0,&szErrMsg);

	if(rst)
	{
		sprintf_s(szTrace,sizeof(szTrace),"DB 삽입 실패 : %s\n",sqlite3_errmsg(pSQLite3));
		sqlite3_close(pSQLite3);
		pSQLite3 = NULL;
		::LeaveCriticalSection( &logSync );
		return false;

	}
	else
	{
		::LeaveCriticalSection( &logSync );
		return true;
	}
	
	
	return true;
}

bool CLogManager::deleteDBFile()
{
	HANDLE hSrch;
	CString strPath = _T("SD Card\\LOG\\*.db");
	CString PRE_dbpath;
	CString NextdbPath;
	CString FirstFileName;
	CString NextFileName;
	BOOL bResult = TRUE;
	SYSTEMTIME SYS_time;
	SYSTEMTIME SYS_filefirst;
	SYSTEMTIME SYS_fileNext;
	WIN32_FIND_DATA FirstFileFindData;
	WIN32_FIND_DATA NextFileFindData;
	/////////////// FILETIME은 32비트의 DWORD 두 개가 이뤄진 구조체이다.
	/////////////// 따라서 FILETIME 전체의 계산을 위해서 64비트 정수를 사용한다.
	FILETIME fTime; 
	FILETIME cTime;
	FILETIME nTime;
	LARGE_INTEGER FirstFileTime;
	LARGE_INTEGER CurrentTime;
	LARGE_INTEGER NextFileTime;
	__int64 IN_MONTH = (__int64)10000000*60*60*24*30;
	__int64 IN_WEEK = (__int64)10000000*60*60*24*7;
	__int64 IN_DAY = (__int64)10000000*60*60*24;
	__int64 IN_HOUR = (__int64)10000000*60*60;
	__int64 IN_SECOND = (__int64)10000000;

	hSrch = FindFirstFile(strPath, &FirstFileFindData);	

	fTime = FirstFileFindData.ftCreationTime;           // First File Creation Time (FILETIME)

	GetLocalTime(&SYS_time);							// CURRENT SYSTEM TIME
	SystemTimeToFileTime(&SYS_time, &cTime);			// SYSTEM TIME -> FILETIME (현재 시간)
	memcpy(&CurrentTime, &cTime, sizeof(FILETIME));     // FILETIME -> LARGE INTEGAR (현재 시간)
	memcpy(&FirstFileTime, &fTime, sizeof(FILETIME));   // FILETIME -> LARGE INTEGAR (첫번째 파일)

	FileTimeToSystemTime(&fTime, &SYS_filefirst);       // FILETIME -> SYSTEM TIME (첫번째 파일)

	FirstFileName = FirstFileFindData.cFileName;
	PRE_dbpath.Format(_T("SD Card\\LOG\\%s"), FirstFileName);

	// 현재시간과 첫번째 파일 시간 비교
	if( CurrentTime.QuadPart - FirstFileTime.QuadPart >= IN_MONTH )
	{
		::DeleteFile( PRE_dbpath );
		return true;
	}
	else
	{
		return false;
	}

	while(bResult)
	{
		bResult = FindNextFile(hSrch, &NextFileFindData);
		nTime = NextFileFindData.ftCreationTime;
		NextFileName = NextFileFindData.cFileName;
		memcpy(&NextFileTime, &nTime, sizeof(FILETIME)); // FILETIME -> LARGE INTEGAR
		FileTimeToSystemTime(&nTime, &SYS_fileNext);     // FILETIME -> SYSTEM TIME

		// 현재시간과 다음 파일 시간 비교
		if(CurrentTime.QuadPart - NextFileTime.QuadPart >= IN_MONTH)
		{
			NextdbPath.Format(_T("SD Card\\LOG\\%s"), NextFileName);
			::DeleteFile(NextdbPath);
		}
	}		
}