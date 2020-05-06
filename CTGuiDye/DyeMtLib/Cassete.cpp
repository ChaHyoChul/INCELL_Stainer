#include "StdAfx.h"
#include "Cassete.h"
#include "Receipe.h"


CCassete::~CCassete(void)
{

}

CCassete::CCassete(int waittime,int _startpos, int x, int y)
{	rcps = CReceipe::Instance();
	StartTime = GetTickCount();
	Step = 0;
	IsHandle = false;
	_isEndWait = true;
	_waitTIme = (DWORD)waittime;
	_endTime = StartTime;
	stage = 0;
	pos[0] = x;
	pos[1] = y;
	startpos = _startpos;

	bIsShutdownContinueStart = false;
	//numberOfSG=nSG;
}
CCassete::CCassete()
{
	rcps = CReceipe::Instance();
	StartTime = GetTickCount();
	Step = 0;
	IsHandle = false;
	_isEndWait = true;
	_waitTIme = 300000;//5분
	_endTime = StartTime;
	stage = 0;
	startpos = 1;

	bIsShutdownContinueStart = false;
	//numberOfSG = 50;
}

void CCassete::SetCasseteReceipe(CReceipe::Receipe_Item rcp)
{
	Step = rcp.step;
	pos[X_Axis] = rcp.Pos[X_Axis];
	pos[Y_Axis] = rcp.Pos[Y_Axis];
}

DWORD CCassete::GetStartTime()
{
	return StartTime;
}

void CCassete::SetWaitTime(DWORD time)
{
	_waitTIme = time;
	_endTime = StartTime + _waitTIme;
}

void CCassete::SetStartTime(DWORD time)
{
	StartTime = time;
	_endTime = StartTime + _waitTIme;
}

int CCassete::GetStep()
{
	return Step;
}

bool CCassete::IsEndWait()
{
	if (IsHandle)
	{
		return false;
	} 
	else
	{
		DWORD temptime = GetTickCount();
		if (_endTime < temptime)
		{
			_isEndWait = true;
			return true;
		} 
		else
		{
			return false;
		}
	}
}

void CCassete::EndHandle()
{
// 	if (IsHandle)
// 	{
// 		if (_endTime>GetTickCount())
// 		{
// 			IsHandle = false;
// 		} 
// 		else
// 		{
// 			IsHandle = false;
// 			_isEndWait = true;
// 		}
// 	} 	
	IsHandle = false;
}

bool CCassete::DoNextStep()
{

	if (IsEndWait())
	{
		if(stage == 0)
		{
			int waitstage = -1;
			//Step++;
			stage++;
			Step = rcps->receipes[stage-1].step;

			for (int i=0;i<rcps->nReceipe;i++)
			{
				if(rcps->receipes[i].step == Step+1)
				//if(rcps->receipes[i].step == rcps->receipes[stage].step+1)
				{
					waitstage = i-1;
					break;
				}				
			}
			pos[X_Axis] = rcps->receipes[stage-1].Pos[X_Axis];
			pos[Y_Axis] = rcps->receipes[stage-1].Pos[Y_Axis];
			StartTime = GetTickCount();
			if (waitstage == -1)
			{
				_endTime = StartTime;
			} 
			else
			{
				_endTime = StartTime + rcps->receipes[waitstage].time;
			}
			
			IsHandle = true;
			_isEndWait = false;


			return true;
		}
		else
		{
		
			if (rcps->receipes[stage-1].rType == Finish)
			{
				return true;
			} 
			else
			{
				int waitstage = -1;
				//Step++;
				stage++;
				Step = rcps->receipes[stage-1].step;

				for (int i=0;i<rcps->nReceipe;i++)
				{

					if(rcps->receipes[i].step == Step+1)
					//if(rcps->receipes[i].step == rcps->receipes[stage].step+1)
					{
						waitstage = i-1;
						break;
					}
					else if(i == rcps->nReceipe -1)
					{
						waitstage = i-1;
						break;
					}
					
					
				}
				pos[X_Axis] = rcps->receipes[stage-1].Pos[X_Axis];
				pos[Y_Axis] = rcps->receipes[stage-1].Pos[Y_Axis];
				StartTime = GetTickCount();
				_endTime = StartTime + rcps->receipes[waitstage].time;
				IsHandle = true;
				_isEndWait = false;
				return true;
			}

		}
	}
	else
	{

		//아직 대기 시간을 다 기다리지 않았으므로 진행 불가
		return false;
	}
}

void CCassete::DoNextStage()
{
		stage++;
		pos[X_Axis] = rcps->receipes[stage-1].Pos[X_Axis];
		pos[Y_Axis] = rcps->receipes[stage-1].Pos[Y_Axis];
		_isEndWait = false;
	
}

void CCassete::StartWaitTime()
{
	StartTime = GetTickCount();

	int waitstage = -1;
	for (int i=0;i<rcps->nReceipe;i++)
	{
		if(rcps->receipes[rcps->nReceipe-1].step == Step)	// 맨 마지막일경우
		{
			if(rcps->receipes[i].step == Step)
			{
				waitstage = i-1;
				break;
			}
		}

		//else if( bIsShutdownContinueStart )	//  이어실행하기일 경우  200519  이도훈
		//{
		//	if(rcps->receipes[i].step == rcps->receipes[stage].step)
		//	{
		//		waitstage = i-1;
		//		break;
		//	}
		//}

		else
		{
			if(rcps->receipes[i].step == Step+1)
			{
				waitstage = i-1;
				break;
			}
		}
	}
	_endTime = StartTime + rcps->receipes[waitstage].time;
}