#pragma once
#define Pos_Axis 2
#define X_Axis 0
#define Y_Axis 1
#define NUMBER_OF_X 10
#define NUMBER_OF_Y 2
#define MAX_Bath NUMBER_OF_X*NUMBER_OF_Y

class CLayout
{
public:
	CString layout_name;//레이아웃이름
	struct Bath 
	{
		CString solution_name;//용액이름
		int pos[Pos_Axis];
		int isPump;//자동 용액 추가용 펌프가 있는지 0/1
		int PumpIO;//2자리로 채널과 비트번호 표시
	};
	Bath Layout[MAX_Bath];
	void SetLayout(Bath* layout, CString name);
	void GetLayout(Bath* layout, CString* name);
	CLayout(void);
	~CLayout(void);
};

