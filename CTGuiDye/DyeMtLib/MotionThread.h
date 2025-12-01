#pragma once
#include "threadmgr.h"
#include "SharedMem.h"
//#include "SystemManagerLib.h"
#include "LogManager.h"
#include "MtException.h"
#include "Motion_Ctrl.h"
#include "ClientSocket.h"
#include "SystemManagerConfig.h"
#include "ServerThread.h"

#define BUFFERSIZE 512

#define Command_None 0
#define Command_Reset 1
#define Command_Emergency 2
#define Command_Stop 3
#define Command_Pause 4
#define Command_Run 5
#define Command_Initialize 6
#define Command_StartMotorPositionUpload 7
#define Command_StopMotorPositionUpload 8
#define Command_Load 9
#define Command_DemoMode 10

#define WM_POS2	(WM_USER+28)
#define WM_FINAL (WM_USER+29)

#define WM_SOL (WM_USER+30)





//#define SealPosX 4
//#define SealPosY 6

//#define PumpNo 4

//버퍼 4개 위치, 탱크 0,0 위치 x,y Pitch, -1,-1 위치 

#define Config_path "SD Card/Program Files/CNTDye2Config.txt"

class CMotionThread :
	public CGeneralThread
{
public:
	struct Pump
	{
		int X_Pos;
		int Y_Pos;
		bool isFill;
	};
	int				nStep_[8] ;
	int				mStep_[5] ;
	CString strConfigFilePath_;
	//SharedMem SharedMem::pinstance = NULL;
	HWND hwndparent;
	
	SharedMem* shMemory;
	SharedMem::Command cmd;
	bool	fillLoader;//카세트 로더에 카세트가 채워졌는지 여부, 클라이언트 소켓으로 부터 획득
	bool	isAddCassete;//추가할 카세트 있는지
	int oprCassete;//핸들할 카세트의 인덱스
	CSystemManagerConfig* config;
	CLogManager* log;
	CString logTxt;
	//bool isAuto;
	//Pump autoFillPump[PumpNo];
	//CSystemMangerLib* SystemManger;
	CMotion_Ctrl* MotionCtrl;
	CClientSocket* ClientSock;
	CCasseteManager* CasMgr;
	SharedMem::RUNNING_THREAD_STATE runMode;
	enum Motion_ID{X_Motion=101};
	int oprTime;//디핑하고 있는 횟수 또는 디핑기다리고 있는 시간
	DWORD curTime;//현재 시간
//	DWORD BeforeWaitTIme;//기다리는 시간
	long BeforeWaitTIme;//기다리는 시간
//	DWORD AfterWaitTime;//움직이고 나서 기다리는 시간
	long AfterWaitTime;//움직이고 나서 기다리는 시간
	DWORD stopTime;
	DWORD restartTime;
	int nSG;//도말에서 받은 카세트의 SG갯수
	//CServerThread* ServerThread;
	int emptybufIndex;//빈 버퍼 인덱스
	bool readyTakeInCommand;//도말 장비로 버퍼에서 빈 카세트를 줘야할 명령을 받은 상태
	bool readySeal;//봉입 장비로 완료 카세트를 줄수 있는 상태인지
	bool doTakeOutBufferFill;//봉입에서 온 빈카세트를 버퍼로 채우는 명령 수행
	int grabCnt;//그랩 실패시 재시도 횟수
	int orgCnt;//오리진 재시도 횟수
	bool DemoMode;
	bool DemoContinueMode;	// hccha.22.04.30 
	CString strerd;
	char* cherr;
	int dipNo;
	CString CMessage;
	bool isGrab;
	bool Exsist_Senosr;

	bool bIsShutdownContinueStart;

	// hccha. 22.04.29
	bool is_running_start_button; 

	// Implement 
private:
	static CMotionThread *pinstance;
//	DWORD OffsetTime;
	long OffsetTime;
	DWORD stTime;

	CMotionThread(void);
	void Execute(void);
	void doCommand(SharedMem::Command cmd);
	bool reStart(CString& strErrMsg);//에러리셋후 현재 스텝부터 재시작
	void executeStop(void);
	void executeToStop(void);
	void executeInit(void);
	void executeRun(void);
	void executeToRun(void);
	void executePause(void);
	void executeError(void);
	void executeDemo(void);
	void changeRunMode(SharedMem::RUNNING_THREAD_STATE _runMode, bool resetStep);
	void SetConfigFilePath( CString& strFilePath ) { strConfigFilePath_ = strFilePath; }
	
	
	void checkCtrl(void);//1번 또는 2번 prc의 상태들을 체크해서 sheredMem에 저장
	void initRunInfo(void);//sharedMem의 running info의 각 멤버를 thread 멤버 변수들과 연결
	
	//void loadCassete(void);//로더에 카세트가 있을때 가져오는 함수
	void clientSockCommand(void);//도말 서버로부터 커맨드 받아서 실행하는 함수
	void serverSockCommand(void);
	void checkWaterHeight(void);
	SharedMem::RUNNING_THREAD_STATE GetRunMode( void ) { return runMode; }
	int GetMainStep( SharedMem::RUNNING_THREAD_STATE runMode_) { return nStep_[runMode_]; }//메인 쓰레드 스텝 얻는 함수
	
	//Do 함수 <- GUI용
public:
	bool loadCassete(int num);
	bool doInit(CString& strErrMsg);
	bool doStop(CString& strErrMsg);
	bool doPause(CString& strErrMsg);
	bool doRun(CString& strErrMsg);
	bool doEmergency(CString& strErrMsg);
	bool doErrorReset(CString& strErrMsg);
	bool doDemo(CString& strErrMsg);
	void deleteCassette(int index);
	void resetStep(void);
	bool selectContinue(bool cont);
	void setparenthwnd(HWND hwnd){hwndparent = hwnd;}
	//Init 함수
	//init 순서 : config->sharedMem->motion->ClientSock->ServerThread->LogManager->servo on->Casmanager
	bool initSharedMem(CString& errmsg);
	bool initConfig(CString& errmsg);
	bool initMotionCtrl(CString& errmsg);
	bool initClientSock(CString& errmsg);
	bool initServerThread(CString& errmsg);
	bool initLogManager(CString& errmsg);
	bool servoOn(CString& errmsg);
	bool initCasManager(CString& errmsg);	
	bool checkORG(CString& errmsg);//오리진 완료면 트루 리턴, 오리진 안되있으면 오리진 명령 보내고 false 리턴
	bool Motion_Done(void);//To_Stop에서 사용할 전체 모터와 전체 실린더의 모션 완료 체크
	bool Motion_Done(IOID MID);//각 모션을 수행하는 모터와 실린더에 ID를 부여하여 해당 ID의 완료 체크
	void updateState(void);//제어기 및 쓰레드 상태 체크 후 업데이트하는 함수
	void errProc(CMtException e);

	void OpenWaterSol();
	void CloseWaterSol();

	void throwException(int type, string str);

public:
	static CMotionThread* Instance(void);
	
	~CMotionThread(void);
};




	

	
	