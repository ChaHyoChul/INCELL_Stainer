#pragma once
#include "cassete.h"
#include "sqlite3.h"
#include "SharedMem.h"

class CCasseteManager :
	public CCassete
{
private:
	CCassete* temp;
	CCasseteManager(void);
	
	sqlite3* pSQLite3;	
	char* szErrMsg;
	char sqlStr[512];
	char szTrace[512];
	sqlite3_stmt* statement;

public:
	static CCasseteManager* pinstance;
	int no_cassete;
	//CCassete* casseteset;
	CList <CCassete*, CCassete*> casseteset;
	
	int runstep;
public:
	
	~CCasseteManager(void);
	
	static CCasseteManager* Instance(void);
	int AddCassete(CCassete* pcassete);		// 추가된 카세트의 index를 반환
	CCassete* GetCassete(int index);		// index 번째 즉, cassete[index-1]인 카세트의 주소를 반환
	void DeleteCassete(int index);			// index 번째 카세트 제거 후 시작 index가 0이 되도록 index 조정
	int DoNextCassete(void);				// 다음 진행할 카세트가 있는지 체크, 카세트가 있으면 해당 카세트 번호가 리턴되고 없으면 -1 리턴
	void updateCasseteInfo(void);			// 카세트 정보 실시간 업데이트
	void readCasseteInfo(void);				// 카세트 정보 DB에서 읽어와서 쓰기
	void deleteCasseteInfo(int index);		// 카세트셋에서 카세트 지우고 카세트 DB에서도 지운다
	bool readRunstep(int* pstep, int* poprTime, DWORD* pcurTime, long* poffsettime, DWORD* psttime,bool* IsGrab);
	void writeRunstep(int step, int oprTime, DWORD curTime, DWORD offsettime, DWORD sttime, bool IsGrab);

	void writeLastRackState();
	void writeFile();

	void readLastRackState(CString* LastRackStateData);
	void readFile(CString* LastRackStateData);
};
