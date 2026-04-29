#pragma once
#include "MtException.h"
#include "SystemManagerConfig.h"
#include "CasseteManager.h"
#include "Cassete.h"
#include "Receipe.h"
//#include "IO.h"
#include "TP.h"
#include "ServerSocket.h"
//Config File PaTH
#define Config_path "SD Card/Program Files/CNTDye2Config.txt"

#define INPUT_NO 4
#define OUTPUT_NO 4
#define NUMBER_OF_AXIS 3
#define NUMBER_OF_TEACH 15
#define Loader_NO 2
#define Unloader_NO 2
//Axis Define
#define X_Axis 0
#define Y_Axis 1
#define Z_Axis 2

//Command Define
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

// hccha. 아래 S_TEST를 1로 하면, Motion 동작 없이 화면만 테스트 할 수 있다 
#define S_TEST	0
// #define S_TEST	1


class SharedMem
{
 private:
	SharedMem(void);
	void _set_Offset(int index, int axis, double val);
	void _set_Axis(int index, bool x, bool y, bool z);
	
 public:
	
	 enum CTRL_ID{RunningTHREAD = 0, PRC1 = 1, PRC2 = 2, PRC3 = 3, Barcode = 4};

	 enum CTRL_STATE
	 {
		 CNot_Connect = 0, CNot_Ready = 1, CReady = 2, CRun = 3, CError = 4
	 };

	 enum RUNNING_THREAD_STATE{TInit = 0, TStop = 1, To_Stop = 2, TRun = 3, To_Run = 4, TPause = 5, TError = 6, Demo = 7};
	
	 
	CSystemManagerConfig* systemmanagerconfig;
	static SharedMem *pinstance;
	CServerSocket* psock;
	
	CRITICAL_SECTION SSync;

	struct Step_Info
	{
		CString strStep;
		int step;
	};

	struct Teach_Point{
		CString point_name;
		//int		ctrl_index;
		double	point[NUMBER_OF_AXIS];
		bool	using_axis[NUMBER_OF_AXIS];
	};

	struct Command {
		
		int command_No;
		int param;
	}; 

	struct Ctrl
	{
		CString ver;
		byte input_byte[4];
		byte output_byte[4];
		bool mot_pos_flag;
		double mot_pos_x;
		double mot_pos_y;
		double mot_pos_z;
		int servo_state;
		CString err_code;//에러 없으면 0, 에러 코드가 E012면 12 저장

	}; 

	struct Running_Info
	{
		//CTRL_ID module_ID;
		CTRL_STATE nctrl_State;
		RUNNING_THREAD_STATE rthread_State;
		bool isPRCConnect;
		int runningCassete;//현재 다루고 있는 카세트 인덱스
		int NumCassete;//현재 다루고 있는 카세트 갯수
		//CCasseteManager* pCassete;//카세트매니저에 add나 delete 할때 마다 업데이트 해줘야함
		//int maxCassete;//GUI에서 계산
		//bool smearConnection;//도말 장비와 연결중인지 표시
		//bool sealConnection;//봉입 장비와 연결정인지 표시
		//bool IsFilledSol[NUMBER_OF_X][NUMBER_OF_Y];
		//bool EmptyBuffer[BufferNumber];
		int Operating_Mode;//0은 오토런, 1은 드라이런
		//IO	 BathIndextoFill;
	}; 

	struct Error_Info
	{
		CMtException::Exception_ID module_ID;
		//int error_No;
		CString strError;
	}; 
		

 public:
	
	static SharedMem* Instance(void);


	//operating time variable
	int					hCount;
	int					mCount;
	int					sCount;
	int					dCount;

	bool				isRunning;
	bool				isRunningStarted;

	bool				bIsContinueFirstRackStart;
	bool				bIsContinueSecondRackStart;


	bool				UnloaderPosExistError;
	int					numSensingCassetteInStartEndBaths;

	int					progressRack1;
	int					progressRack2;


	int					numCasetteInserted;

	bool				bIsUpdateCasseteLocationState;

	bool				bIsFirstRackFinishCheck;

	bool				bIsFirstRackFinishCheck_ForProgressBar;

	int					CassetteStepInterval;


	int					PrevSavedStage[2];

	//void _setConfig(int _input, int _output);
	Command	smCmd;
	Ctrl	smCtrl;
	Teach_Point smTP[NUMBER_OF_TEACH];
	Running_Info	smRunInfo;
	Error_Info	smErrInfo;
	::CMapStringToPtr TPMap;
	int LoaderPos[Loader_NO][2];
	int UnloaderPos[Unloader_NO][2];
	int ROW;
	int COLUMN;
	CReceipe* smRcp;
	~SharedMem(void);
	

	bool Command_Write(Command cmd);
	Command Command_Read(void);
	void Ctrl_Write(Ctrl ctrlSt);
	Ctrl Ctrl_Read(void);
	void SetRunningInfo(Running_Info runInfo);
	Running_Info* GetRunningInfo(void);
	void SetErrorInfo(Error_Info errInfo);
	Error_Info* GetErrorInfo(void);
	void SetTeachPoint(Teach_Point* tp);
	Teach_Point* GetTeachPoint(void);
	Teach_Point GetTeachPoint(CString tpName);
	void UpdateTeachPoint(Teach_Point tp, int index);//index 번째의 TP 1개만 수정
	void UpdateTeachPoint(Teach_Point tp, CString tpName);//tp name으로 업데이트
	void UpdateTPConfigFile(void);

};
