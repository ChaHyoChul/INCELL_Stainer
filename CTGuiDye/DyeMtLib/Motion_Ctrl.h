#pragma once
#include "prc_comm.h"
#include "SystemManagerConfig.h"
#include "SharedMem.h"
#include "IO.h"
#include "TP.h"
#define SealPosX 4
#define SealPosY 6
class CMotion_Ctrl
{
private:
	CSystemManagerConfig* config;
	SharedMem* shMem;
	CString comport;
	CString boudrate;
	CString input;
	CString output;
	CString motor;
	int row;
	int column;

	
public:
	CMotion_Ctrl(void);
	~CMotion_Ctrl(void);
	prc_comm* PRC;
	CLogManager* log;
	CString logTxt;
	SharedMem::Teach_Point TP[NUMBER_OF_TEACH];
		
	//Teaching Points
	
	void InitializePRC(char* path); //직접 Config 주소 입력 받아서 init하고 connect, 티칭포인트 읽기
	void InitializePRC(void); //default 주소로 init하고 connect, 티칭포인트 읽기
	void _offsetAdd(SharedMem::Teach_Point* dstTP, int index, SharedMem::Teach_Point offset);

	//Main Thread Motion

	bool ORGTransRobot(void);//로봇의 오리진
	bool MoveToTank(int x, int y, bool grab);//로봇은 수조 위치로 이동, -1,-1은 카세트 언로딩 위치
	bool MoveToBuff(int index,bool grab);//index번째 버퍼로 이동, 버퍼 최대갯수 이상이면 에러
	bool DownTransRobot(int diptype);// 카세트를 잡기 위해 로봇이 내려감, 내려놓는 건지 디핑위해 살짝만 내리는지
	bool GrabCassete(int x, int y);//카세트를 잡는다
	bool GrabCassete(int index);
	bool UpTransRobot(int diptype);//잡은 후 로봇을 올린다.
	bool ReleaseCassete(int x, int y);//집은 카세트를 놓는다.
	bool ReleaseCassete(int index);
	//bool CheckWaterHeight(void);//핸드를 수조에 넣은 후 수위센서 체크하여 isFill에 리턴
	//bool ChangeDir(int x, int y);// 그랩 하는 방향을 바꿔서 다시 그랩할수 있는 위치로 움직임
	//bool FillWater(int x, int y);//수조에 물을 채운다, 이때 펌핑 가능 위치와 펌핑 하는 시간은 config에서 설정
 	//bool isFillBuffer(bool* buf, int nbuf);//버퍼들에 카세트가 있는 IO검사하여 buf에 리턴

	bool MoveManual(CString tpName);//티칭 포인트 이름으로 해당 위치로 이동 명령
	bool MoveManual(CString tpName, CString offset, int index);
	bool MoveManual(CString tpName, CString offset1, int index1, CString offset2, int index2);
	bool MoveManual(CString tpName, CString offset1, int index1, CString offset2, int index2, CString offset3, int index3);


	void OperSol( int Channel,int Bit, bool isOn );
};
