/*
#define Pump1_CH 1
#define Pump2_CH 1
#define Pump3_CH 1
#define Pump4_CH 1

#define Pump1_BIT 1
#define Pump2_BIT 2
#define Pump3_BIT 3
#define Pump4_BIT 4
*/
//IO맵 정해지면 수정
#define ERR_BIT 2
#define ERR_CH 2
#define ORG_CH 2
#define ORG_BIT 0
#define RUN_CH 2
#define RUN_BIT 1
#define Exist_Check_CH 2
#define Exist_Check_Bit 0
#define SOL_CH 1
#define SOL_BIT 6

enum IOID {X_Sensor = 115, Y_Sensor = 116, Z_Sensor = 117, Robot_Stop = 211, Robot_ORG = 212, Robot_Run = 210, Robot_Err = 214, Exist_Check = 127, ExternEMO = 110, DoorSensor_L = 113, DoorSensor_R = 114};	// 113 = DI1-3(Digital Input, Ch1, Pin3), 212 = DO1-2(Digital Output, Ch1, Pin2)