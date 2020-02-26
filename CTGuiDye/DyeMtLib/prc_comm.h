#pragma once
//#include "afxsock.h"
#include "LogManager.h"
#include "MtException.h"
#include "Comm232.h"
struct IOTST {
	int ch;
	int bit;
	char sign;
};

//static CRITICAL_SECTION Sync;
//CRITICAL_SECTION Sync;

class prc_comm
{
	private : 
	CString Response;
	DWORD boudRate;
	int ComPort, No_Input, No_Output, No_Motor;
	CComm232 Prc_sock;
	char buffer[128];
	CRITICAL_SECTION Sync;
	CLogManager* log;
	CString logTxt;

public:
	prc_comm(void);
	~prc_comm(void);
	void initialize(char* addr);
	void initialize(void);
	void initialize(CString comport, CString Boudrate, CString Output_No, CString Input_No, CString Motor_No);
	bool connect(void);
	void disconnect(void);
	bool RECV(char* buffer, int len);
	bool ver(CString* ver_No);
	bool org(void);
	bool jog(char axis, char dir);
	bool ass(void);
	bool aes(void);
	bool mmi(double* val);
	bool mmi(double xVal, double yVal, double zVal);
	bool mma(double* tp, bool* baxis, int naxis);
	bool err(CString* errcode);
	bool drt(void);
	bool erd(CString* errstr);
	bool mps(double* xVal, double* yVal, double* zVal);
	bool enable(void);
	bool disable(void);
	bool rps(int* servoState);
	bool idi(byte* intputs);
	bool chi(int nch, int nbit);
	bool cho(int nch, int nbit);
	bool ido(byte* outputs);
	bool iot(IOTST* iotarr,int num);
	bool lmi(double* val);
	bool lma(double* tp, bool* baxis, int naxis);
	bool aps(double* xVal, double* yVal, double* zVal);
	//Jog 명령
	void Cont_Jog(char axis, char dir);//연속 조그 축과 방향 입력, Cont_Jog('x','+');
	void Jog_Stop(void);//연속 조그 정지 명령
	void Step_Jog(char axis, double dist);//스텝 조그 명령 축과 이동 거리 mm로 입력, Step_Jog('x',5.3);

};
