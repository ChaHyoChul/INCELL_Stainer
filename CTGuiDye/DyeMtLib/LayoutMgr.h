#pragma once
#include "Layout.h"
#include "sqlite3.h"
#include <string>

using namespace std;

#define MAX_LAYOUT_NUM 20

class CLayoutMgr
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
	CLayoutMgr(void);
	~CLayoutMgr(void);
	bool InitLayoutMgr(void);
	bool WriteLayout(CLayout lay, CString Name);
	bool ReadLayout(CLayout* lay, CString Name);
	bool ReadLayoutNameFromLayoutMgr(CString* LayoutName, int ID);

	bool ReadIDFromLayoutMgr(CString* ID, CString LayoutName);
	
	void GetNameList(CString* pList, int maxNumber);
	void DeleteLayout(CString Name);

	int GetMaxCount();
};

