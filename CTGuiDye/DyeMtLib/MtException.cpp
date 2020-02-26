#include "StdAfx.h"
#include "MtException.h"

CMtException::CMtException(Exception_ID _ex_ID, char* _ex_Str)
{
	EX_ID = _ex_ID;
	EX_Str=_ex_Str;
	
}

CMtException::~CMtException(void)
{
}
