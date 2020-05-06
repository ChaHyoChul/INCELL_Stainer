#pragma once
#include "Receipe.h"

#define Pos_Axis 2
#define X_Axis 0
#define Y_Axis 1

class CCassete
{
public:
	DWORD _endTime;//끝나는 시간
	bool _isEndWait;//대기 시간 다 기다렸는지
	DWORD _waitTIme;//대기 해야할 시간
	CReceipe* rcps;
public:
	
	DWORD StartTime;//스텝 시작 시간
	int Step;//염색중이면 염색중인 step, 대기중일 땐 다음에 진행할 step번호
	bool IsHandle;//현재 염색중인지 대기중인지
	int stage;//전체 레시피 중 몇번째
	int pos[Pos_Axis];//현재 카세트가 있는 위치
	//int numberOfSG;//카세트에 들어있는 슬라이드글라스 갯수
	int startpos;

	bool bIsShutdownContinueStart;	//이어실행하기 상태인지 확인하는 작업. MotionThread.cpp에서 바뀐다. DoNextStep()함수에서 쓰인다. //200519 이도훈

public:
	//CCassete(void);
	CCassete(int waitTime, int _startPos, int x, int y);//생성할 때 대기 시간 정하기
	CCassete(void);
	~CCassete(void);
	
	int GetStep(void);
	DWORD GetStartTime(void);
	void SetWaitTime(DWORD time);
	void SetStartTime(DWORD time);
	void SetCasseteReceipe(CReceipe::Receipe_Item rcp);//
	bool IsEndWait(void);

	void EndHandle(void);//카세트의 디핑 또는 담그기가 끝나고 대기시간으로 들어감
	//로봇 핸들 끝나고 대기 스텝으로 넘어갈때 사용
	bool DoNextStep(void);//대기 시간 다 지났으면 스텝 번호 넘기고 현재 시간으로 start time 정하기
	//대기 스텝에서 사용하여 대기 시간끝났는지 체크하고 대기 시간 지나면 자동으로 스텝과 스테이지 증가시킴
	void DoNextStage(void);//한 스텝내 레시피 중 다음 스테이지 진행
	//스텝 내 각 레시피가 끝날때 사용하여 스테이지 1개씩 증가하고 카세트 위치 업데이트
	void StartWaitTime(void);
};
