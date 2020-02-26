#pragma once

class CMtException
{
public:
	enum Exception_ID {Thread = 0, Motion , PRC, Socket};
	Exception_ID EX_ID;
	CString EX_Str;

public:
	CMtException(Exception_ID _ex_ID, char* _ex_Str);
	~CMtException(void);
};
