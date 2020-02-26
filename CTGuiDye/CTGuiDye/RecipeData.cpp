#include "StdAfx.h"
#include "RecipeData.h"

CRecipeData::CRecipeData(void)
{
	Step = 0;
	Stage = 0;
	WorkType.Empty();
	Work = 0;
	Display.Empty();
}

CRecipeData::~CRecipeData(void)
{
}