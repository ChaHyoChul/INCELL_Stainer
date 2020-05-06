#pragma once
#include "Receipe.h"
#include "sqlite3.h"
#include <string>

using namespace std;

static bool ReadReceipeLock;

class CReceipeMgr
{
private:
	int ID;
	sqlite3* pSQLite3;
	char* name;
	char* szErrMsg;
	char sqlStr[256];
	char szTrace[256];
	sqlite3_stmt* statement;
public:
	CReceipeMgr(void);
	~CReceipeMgr(void);
	static int OnBusy(void *pVoid, int nTry);			// sqlite3의 "database is locked" 을 해결하기 위해서
	bool InitReceipeMgr(void);
	bool WriteReceipe(CReceipe rcp, CString Name);
	bool WriteReceipe(CReceipe rcp, CString Name, CString LayoutName);

	bool ChangeMatchedLayout(CString Name, CString LayoutName);

	bool ReadReceipe(CReceipe* rcp, CString Name);
	void GetNameList(CString* pList, int maxNumber);
	void GetNameList(CString* pList, int* NumItem, int maxNumber);
	void GetMatchedLayoutName(CString* LayoutName, CString RcpName);
	void DeleteReceipe(CString Name);

	int GetMaxCount();

};
