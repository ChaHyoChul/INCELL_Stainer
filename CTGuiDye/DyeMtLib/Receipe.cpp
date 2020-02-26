#include "StdAfx.h"
#include "Receipe.h"

CReceipe* CReceipe::pinstance = NULL;

CReceipe* CReceipe::Instance(void)
{
	if(pinstance==NULL)
	{
		pinstance = new CReceipe();
	}
	return pinstance;
}

CReceipe::CReceipe(void)
{
	for (int i=0; i<MAX_RECEIPE; i++)
	{
		receipes[i].Pos[X_Axis] = (int)(i/NUMBER_OF_Y);
		receipes[i].Pos[Y_Axis] = i%NUMBER_OF_Y;
		receipes[i].rType = Dip;
		receipes[i].time = 0;
		receipes[i].step = 0;
		receipes[i].stage = i;
	}
		nReceipe = 0;
}

CReceipe::~CReceipe(void)
{
}

void CReceipe::InitializeReceipe()
{
	for (int i=0; i<MAX_RECEIPE; i++)
	{
		receipes[i].Pos[X_Axis] = (int)(i/NUMBER_OF_Y);
		receipes[i].Pos[Y_Axis] = i%NUMBER_OF_Y;
		receipes[i].rType = Dip;
		receipes[i].time = 0;
		receipes[i].step = 0;
		receipes[i].stage = i;
	}
	nReceipe = 0;
}

CReceipe::Receipe_Item CReceipe::GetReceipe(int index)
{
	return receipes[index];
}

void CReceipe::SetReceipe(Receipe_Item rcp, int index)
{
	
		receipes[index] = rcp;
		
}

CReceipe::Receipe_Item* CReceipe::GetReceipes()
{
	return receipes;
}

void CReceipe::SetReceipes(Receipe_Item* prcp, int nrcp)
{
	InitializeReceipe();
	nReceipe = nrcp;
	for (int i=0; i < nReceipe; i++)
	{

		SetReceipe(prcp[i],i);
		if(prcp[i].rType==Wait)
		{
			stepTime = prcp[i].time;
		}
		
	}
	
}
/*
bool CReceipe::_samePos(int x, int y)
{
	for (int i=0;i<MAX_RECEIPE;i++)
	{
		if((receipes[i].Pos[X_Axis] == x )&&(receipes[i].Pos[Y_Axis] == y))
		{
			if (receipes[i].rType == Wait)
			{
				return false;
			}
		}
	
	}
	return true;
}
*/