#pragma once
#include "sqlite3.h"
#include <string>

using namespace std;
static CRITICAL_SECTION logSync;
class CLogManager
{
private:
	static CLogManager *pinstance;
	CLogManager(void);
public:

	
	~CLogManager(void);
	static CLogManager* Instance(void);
	enum Log_Type
	{
		Thread = 0, Motion, PRC, Socket, Exception
	};

	sqlite3* pSQLite3;
	char* szErrMsg;
	char sqlStr[256];
	char szTrace[256];
	char* chLog;
	bool InitLog(void);//DB있는지 확인 후 없으면 새로 만들고 있으면 30일 이전꺼 지우기
	bool WriteLog(Log_Type logId, CString log_str);
	bool deleteDBFile();
};
