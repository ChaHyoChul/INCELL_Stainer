#pragma once
#include "StdAfx.h"
#include <fstream>
#include <iostream>
#include <string>
#include "prc_comm.h"
#include "SystemManagerConfig.h"

using namespace std;

prc_comm::prc_comm(void)
{
	::InitializeCriticalSection( &Sync );
	
	prc_comm::ComPort= 0;
	prc_comm::boudRate = 0;
	prc_comm::No_Input = 0;
	prc_comm::No_Output = 0;
	prc_comm::No_Motor = 0;
	log = CLogManager::Instance();
	log->InitLog();
	
	}

prc_comm::~prc_comm(void)
{
	Prc_sock.Purge();
	delete log;
	::DeleteCriticalSection( &Sync );
}

void prc_comm::initialize(CString comport, CString Boudrate, CString Output_No, CString Input_No, CString Motor_No)
{
	
	logTxt="Initialize ";
	logTxt+=comport;
	logTxt+=" ,";
	logTxt+= Boudrate;
	logTxt+=" ,";
	logTxt+=Output_No;
	logTxt+=" ,";
	logTxt+=Input_No;
	logTxt+=" ,";
	logTxt+=Motor_No;
	
	log->WriteLog(CLogManager::PRC,logTxt);
	ComPort = _wtoi(comport);
	boudRate = _wtoi(Boudrate);
	No_Output = (_wtoi(Output_No))/8;
	No_Input = (_wtoi(Input_No))/8;
	No_Motor = _wtoi(Motor_No);
	
	Prc_sock.SetComPort(ComPort,boudRate,8,0,0);
	Prc_sock.CreateCommInfo();
	
	}


bool prc_comm::connect(void)
{
	if( !Prc_sock.OpenComPort())
	{
		log->WriteLog(CLogManager::Exception,_T("Ctrl Open Fail"));
		throw CMtException(CMtException::PRC,"Ctrl Open Fail");
	}
	
	return true;
}

void prc_comm::disconnect(void)
{
	log->WriteLog(CLogManager::PRC,_T("Disconnect"));
	Prc_sock.DestroyComm();
		
}

bool prc_comm::ver(CString* ver_No)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	logTxt.Format(_T("VER"));
	log->WriteLog(CLogManager::PRC,logTxt);
	CString tmp;
//	Prc_sock.WriteCommBlock("VER\r\n", 6);
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock( "VER\r\n", 5);
	ZeroMemory( buffer, 128 );
	
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("VER Return Not Received"));
		throw CMtException(CMtException::PRC,"VER Return Not Received");
	}
		Response=buffer;
		
	
	if(strstr(buffer,"VER")!=NULL)
	{
		::AfxExtractSubString(Response,Response,0,'\n');
		::AfxExtractSubString(Response,Response,0,'\r');
		Response.Delete(0,4);
		*ver_No = Response;
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("VER Return Mismatch"));
		throw CMtException(CMtException::PRC,"VER Return Mismatch");
		rtn = FALSE;
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return  rtn;
}

bool prc_comm::org(void)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	log->WriteLog(CLogManager::PRC,_T("ORG"));
	//Prc_sock.WriteCommBlock("ORG\r\n", 6);
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock("ORG\r\n", 5);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("ORG Return Not Received"));
		throw CMtException(CMtException::PRC,"ORG Return Not Received");
	}
		Response=buffer;
		
	
	if(strstr(buffer,"ORG\r\n")!=NULL)
	{
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("ORG Return Mismatch"));
		throw CMtException(CMtException::PRC,"ORG Return Mismatch");
		rtn = FALSE;
		
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::jog(char axis, char dir)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	toupper(axis);
	logTxt.Format(_T("JOG %c%c"),toupper(axis),dir);
	log->WriteLog(CLogManager::PRC,logTxt);
	char sendstring[20];
	sprintf_s(sendstring,20,"JOG %c%c\r\n",toupper(axis),dir);
	//Prc_sock.WriteCommBlock(sendstring, 10);
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock( sendstring, 8); 
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );

	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("JOG Return Not Received"));
		throw CMtException(CMtException::PRC,"JOG Return Not Received");
	}
	
		Response=buffer;
		
	
	if(strstr(buffer,"JOG\r\n")!=NULL)
	{
	
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("JOG Return Mismatch"));
		throw CMtException(CMtException::PRC,"JOG Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::ass(void)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	log->WriteLog(CLogManager::PRC,_T("ASS"));
	//Prc_sock.WriteCommBlock("ASS\r\n", 6);
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock("ASS\r\n",5);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("ASS Return Not Received"));
		throw CMtException(CMtException::PRC,"ASS Return Not Received");
	}
		Response=buffer;
		
	
	if(strstr(buffer,"ASS\r\n")!=NULL)
	{
	
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("ASS Return Mismatch"));
		throw CMtException(CMtException::PRC,"ASS Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::aes()
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	logTxt.Format(_T("AES"));
	log->WriteLog(CLogManager::PRC,logTxt);
	char sendstring[20];
	sprintf_s(sendstring,20,"AES\r\n");
	//Prc_sock.WriteCommBlock(sendstring, 20);
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock(sendstring, 5);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("AES Return Not Received"));
		throw CMtException(CMtException::PRC,"AES Return Not Received");
	}
	Response=buffer;


	if(strstr(buffer,"AES\r\n")!=NULL)
	{
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("AES Return Mismatch"));
		throw CMtException(CMtException::PRC,"AES Return Mismatch");
		rtn = FALSE;

	}
	ZeroMemory(buffer, 128);
	::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::mmi(double* val)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	double xVal, yVal,zVal;
	xVal = val[0];
	yVal = val[1];
	zVal = val[2];
	
	logTxt.Format(_T("MMI %.3f,%.3f,%.3f"), xVal, yVal, zVal);
	log->WriteLog(CLogManager::PRC, logTxt);
	string sendstring;
	char temp[256];
	sprintf_s(temp,256,"MMI %.3f,%.3f,%.3f\r\n",xVal,yVal,zVal);
	sendstring = temp;
	//Prc_sock.WriteCommBlock(sendstring.data(), sendstring.length());
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock( (LPSTR)sendstring.data(), sendstring.length());
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("MMI Return Not Received"));
		throw CMtException(CMtException::PRC,"MMI Return Not Received");
	}

		Response=buffer;
		
	
	if(strstr(buffer,"MMI\r\n")!=NULL)
	{
	
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("MMI Return Mismatch"));
		throw CMtException(CMtException::PRC,"MMI Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::mmi(double xVal, double yVal, double zVal)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	logTxt.Format(_T("MMI %.3f,%.3f,%.3f"), xVal, yVal, zVal);
	log->WriteLog(CLogManager::PRC, logTxt);
	string sendstring;
	char temp[256];
	sprintf_s(temp,256,"MMI %.3f,%.3f,%.3f\r\n",xVal,yVal,zVal);
	sendstring = temp;
	//Prc_sock.WriteCommBlock(sendstring.data(), sendstring.length());
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock( (LPSTR)sendstring.data(), sendstring.length());
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("MMI Return Not Received"));
		throw CMtException(CMtException::PRC,"MMI Return Not Received");
	}

	Response=buffer;
	

	if(strstr(buffer,"MMI\r\n")!=NULL)
	{

		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("MMI Return Mismatch"));
		throw CMtException(CMtException::PRC,"MMI Return Mismatch");
		rtn = FALSE;
		//에러
	}
	ZeroMemory(buffer, 128);
	::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::mma(double* tp, bool* baxis, int naxis)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	string sendstring;
	char temp[256];
	sendstring = "MMA ";
	for(int i =0; i<naxis; i++)
	{
		if (baxis[i]&&(i==0))
		{
			sprintf_s(temp,256,"%.3f",tp[i]);
			sendstring+=temp;
		} 
		else if(baxis[i]&&(i != 0))
		{
			sprintf_s(temp,256,",%.3f",tp[i]);
			sendstring+=temp;
		}
		else if(!baxis[i]&&( (i==0) || (i == naxis-1)))
		{
			sendstring+="";
		}
		else if(!baxis[i]&&(i != 0))
		{
			sendstring+=",";
		}
	}
	
	logTxt = sendstring.c_str();
	log->WriteLog(CLogManager::PRC,logTxt);
	sendstring+="\r\n";
	//Prc_sock.WriteCommBlock(sendstring.data(), sendstring.length());
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock((LPSTR)sendstring.data(),sendstring.length());
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("MMA Return Not Received"));
		throw CMtException(CMtException::PRC,"MMA Return Not Received");
	}
	
		Response=buffer;
		
	
	if(strstr(buffer,"MMA\r\n")!=NULL)
	{
	
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("MMA Return Mismatch"));
		throw CMtException(CMtException::PRC,"MMA Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::err(CString* err_code)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	//logTxt.Format(_T("ERR"));
	//log->WriteLog(CLogManager::PRC,logTxt);
	CString tmp;
	//Prc_sock.WriteCommBlock("ERR\r\n", 5);
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock("ERR\r\n",5);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("ERR Return Not Received"));
		throw CMtException(CMtException::PRC,"ERR Return Not Received");
	}
	
		Response=buffer;
		
	
	if(strstr(buffer,"ERR")!=NULL)
	{
		::AfxExtractSubString(Response,Response,0,'\n');
		::AfxExtractSubString(Response,Response,0,'\r');
		::AfxExtractSubString(tmp,Response,1,' ');
		*err_code = tmp;
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("ERR Return Mismatch"));
		throw CMtException(CMtException::PRC,"ERR Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::drt(void)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	log->WriteLog(CLogManager::PRC,_T("DRT"));
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock("DRT\r\n", 5);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("DRT Return Not Received"));
		throw CMtException(CMtException::PRC,"DRT Return Not Received");
	}
		Response=buffer;
		
	
	if(strstr(buffer,"DRT\r\n")!=NULL)
	{
	
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("DRT Return Mismatch"));
		throw CMtException(CMtException::PRC,"DRT Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::erd(CString* errstr)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	//logTxt.Format(_T("ERD"));
	//log->WriteLog(CLogManager::PRC,logTxt);
	CString tmp;
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock("ERD\r\n", 5);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("ERD Return Not Received"));
		throw CMtException(CMtException::PRC,"ERD Return Not Received");
	}
		Response=buffer;
		
	
	if(strstr(buffer,"ERD")!=NULL)
	{
		::AfxExtractSubString(Response,Response,0,'\n');
		::AfxExtractSubString(Response,Response,0,'\r');
		::AfxExtractSubString(tmp,Response,1,' ');
	*errstr = tmp;
	rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("ERD Return Mismatch"));
		throw CMtException(CMtException::PRC,"ERD Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::mps(double* xVal, double* yVal, double* zVal)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	//log->WriteLog(CLogManager::PRC,_T("MPS"));
	char sendstring[20];
	CString temp;
	int i=0;
	sprintf_s(sendstring,20,"MPS\r\n");
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock(sendstring, 5);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer,128);
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("MPS Return Not Received"));
		throw CMtException(CMtException::PRC,"MPS Return Not Received");
	}
		Response=buffer;
		
	
	if(strstr(buffer,"MPS")!=NULL)
	{
		::AfxExtractSubString(Response,Response,0,'\n');
		::AfxExtractSubString(Response,Response,0,'\r');
	Response.Delete(0,4);
	::AfxExtractSubString(temp,Response,i++,',');
	*xVal = _wtof(temp);
	::AfxExtractSubString(temp,Response,i++,',');
	*yVal = _wtof(temp);
	::AfxExtractSubString(temp,Response,i++,',');
	*zVal = _wtof(temp);
	
	rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("MPS Return Mismatch"));
		throw CMtException(CMtException::PRC,"MPS Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::enable(void)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	log->WriteLog(CLogManager::PRC,_T("Enable"));
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock("ENABLE\r\n", 8);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("ENABLE Return Not Received"));
		throw CMtException(CMtException::PRC,"ENABLE Return Not Received");
	}
		Response=buffer;
		
	
	if(strstr(buffer,"ENABLE\r\n")!=NULL)
	{
	
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("ENABLE Return Mismatch"));
		throw CMtException(CMtException::PRC,"ENABLE Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::disable(void)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	log->WriteLog(CLogManager::PRC,_T("Disable"));
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock("DISABLE\r\n", 9);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("DISABLE Return Not Received"));
		throw CMtException(CMtException::PRC,"DISABLE Return Not Received");
	}
		Response=buffer;
	
	
	if(strstr(buffer,"DISABLE\r\n")!=NULL)
	{
	
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("DISNABLE Return Mismatch"));
		throw CMtException(CMtException::PRC,"DISNABLE Return Mismatch");
		rtn = FALSE;
			//에러
	}
		ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::rps(int* servoState)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	//log->WriteLog(CLogManager::PRC,_T("RPS"));
	CString tmp;
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock("RPS\r\n", 5);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("RPS Return Not Received"));
		throw CMtException(CMtException::PRC,"RPS Return Not Received");
	}
		Response=buffer;
		
	
	if(strstr(buffer,"RPS")!=NULL)
	{
		::AfxExtractSubString(Response,Response,0,'\n');
		::AfxExtractSubString(Response,Response,0,'\r');
		::AfxExtractSubString(tmp,Response,1,' ');
		*servoState = _wtoi(tmp);
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("RPS Return Mismatch"));
		throw CMtException(CMtException::PRC,"RPS Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::idi(byte* inputs)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	//log->WriteLog(CLogManager::PRC,_T("IDI"));
	string sendstring;
	char sendchar[20];
	CString tmp;
	CString input_ch;
	char* rst;
	int i=0;
	if (No_Input == 1)
	{
		sprintf_s(sendchar,20,"IDI 1\r\n");
	} 
	else
	{
		sprintf_s(sendchar,20,"IDI 1,%d\r\n",No_Input);
	}
	
	sendstring=sendchar;
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock((LPSTR)sendstring.data(), sendstring.length());
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("IDI Return Not Received"));
		throw CMtException(CMtException::PRC,"IDI Return Not Received");
	}
	
		Response=buffer;
		

	if(strstr(buffer,"IDI")!=NULL)
	{
		::AfxExtractSubString(Response,Response,0,'\n');
		::AfxExtractSubString(Response,Response,0,'\r');
		::AfxExtractSubString(tmp,Response,1,' ');
	//*inputs =  tmp;
		while(i<(No_Input)){
		
			::AfxExtractSubString(input_ch,tmp,i++,',');
			rst = new char[input_ch.GetLength()+1];
			WideCharToMultiByte(CP_ACP,0,input_ch,-1,rst,input_ch.GetLength()+1,NULL,NULL);
			//inputs[i]=(byte)strtoul((LPSTR)(LPCTSTR)input_ch,NULL,16);
			byte c =(byte)strtoul(rst,NULL,16);
			delete [] rst;
			inputs[i-1] = c;
			}

		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("IDI Return Mismatch"));
		throw CMtException(CMtException::PRC,"IDI Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::chi(int nch, int nbit)
{

	::EnterCriticalSection( &Sync );
	bool rtn;
	//logTxt.Format(_T("CHI %c, %c"),nch, nbit);
	//log->WriteLog(CLogManager::PRC,_T("CHI"));
	string sendstring;
	char sendchar[20];
	CString tmp;
	CString input_ch;
	byte input;
	int i=0;
	
	sprintf_s(sendchar,20,"IDI %d\r\n",nch);
	sendstring=sendchar;
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock((LPSTR)sendstring.data(), 7);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("IDI Return Not Received"));
		throw CMtException(CMtException::PRC,"IDI Return Not Received");
	}
		Response=buffer;
		

	if(strstr(buffer,"IDI")!=NULL)
	{
		::AfxExtractSubString(Response,Response,0,'\n');
		::AfxExtractSubString(Response,Response,0,'\r');
		::AfxExtractSubString(tmp,Response,1,' ');
		char* rst = new char[tmp.GetLength()+1];
		WideCharToMultiByte(CP_ACP,0,tmp,-1,rst,tmp.GetLength()+1,NULL,NULL);
		input=(byte)strtoul(rst,NULL,16);
		delete [] rst;
			input = input>>nbit;
			
		if(input&0x01)	rtn = TRUE;
		else rtn = FALSE;
	}
	
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("IDI Return Mismatch"));
		throw CMtException(CMtException::PRC,"IDI Return Mismatch");
		
			//에러
	}
	ZeroMemory(buffer, 128);
	::LeaveCriticalSection( &Sync );
	return rtn;

}
bool prc_comm::cho(int nch, int nbit)
{

	::EnterCriticalSection( &Sync );
	bool rtn;
	//logTxt.Format(_T("CHO %c, %c"),nch, nbit);
	//log->WriteLog(CLogManager::PRC,_T("CHO"));
	string sendstring;
	char sendchar[20];
	CString tmp;
	CString input_ch;
	byte input;
	int i=0;

	sprintf_s(sendchar,20,"IDO %d\r\n",nch);
	sendstring=sendchar;
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock((LPSTR)sendstring.data(), 7);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("IDO Return Not Received"));
		throw CMtException(CMtException::PRC,"IDO Return Not Received");
	}
	Response=buffer;
	

	if(strstr(buffer,"IDO")!=NULL)
	{
		::AfxExtractSubString(Response,Response,0,'\n');
		::AfxExtractSubString(Response,Response,0,'\r');
		::AfxExtractSubString(tmp,Response,1,' ');
		char* rst = new char[tmp.GetLength()+1];
		WideCharToMultiByte(CP_ACP,0,tmp,-1,rst,tmp.GetLength()+1,NULL,NULL);
		input=(byte)strtoul(rst,NULL,16);
		delete [] rst;
		input = input>>nbit;
		if(input&0x01)	rtn = TRUE;
		else	 rtn = FALSE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("IDI Return Mismatch"));
		throw CMtException(CMtException::PRC,"IDI Return Mismatch");
		
		//에러
	}
	ZeroMemory(buffer, 128);
	::LeaveCriticalSection( &Sync );
	return rtn;

}

bool prc_comm::ido(byte* outputs)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	//log->WriteLog(CLogManager::PRC,_T("IDO"));
	string sendstring;
	char sendchar[20];
	CString tmp;
	CString output_ch;
	int i=0;
	if (No_Output == 1)
	{
		sprintf_s(sendchar,20,"IDO 1\r\n");
	} 
	else
	{
		sprintf_s(sendchar,20,"IDO 1,%d\r\n",No_Output);
	}
	
	sendstring = sendchar;
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock((LPSTR)sendstring.data(), sendstring.length());
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("IDO Return Not Received"));
		throw CMtException(CMtException::PRC,"IDO Return Not Received");
	}
		Response=buffer;
		
	
	if(strstr(buffer,"IDO")!=NULL)
	{
		::AfxExtractSubString(Response,Response,0,'\n');
		::AfxExtractSubString(Response,Response,0,'\r');
		::AfxExtractSubString(tmp,Response,1,' ');
	//*outputs =  Response;
	
	while(i<(No_Input)){

		::AfxExtractSubString(output_ch,tmp,i++,',');
		char* rst = new char[output_ch.GetLength()+1];
		WideCharToMultiByte(CP_ACP,0,output_ch,-1,rst,output_ch.GetLength()+1,NULL,NULL);
		outputs[i-1]=(byte)strtoul(rst,NULL,16);
		delete [] rst;
	}

	rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("IDO Return Mismatch"));
		throw CMtException(CMtException::PRC,"IDO Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::iot(IOTST* iotarr,int num)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	log->WriteLog(CLogManager::PRC,_T("IOT"));
	string sendstring="";
	char tmp[3];
	sendstring += "IOT ";
	/*
	for(int i = 0;i<num;i++)
	{

	if(i!=0){
	sendstring += ",";
	}
	*/
	_itoa_s(iotarr[0].ch,tmp,3,10);
	sendstring += tmp;
	sendstring += "-";
	_itoa_s(iotarr[0].bit,tmp,3,10);
	sendstring += tmp;
	sendstring += ":";
	sendstring += iotarr[0].sign;
	//}
	sendstring+="\r\n";
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock((LPSTR)sendstring.data(), sendstring.length());
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("IOT Return Not Received"));
		throw CMtException(CMtException::PRC,"IOT Return Not Received");
	}
		Response=buffer;
		
	
	if(strstr(buffer,"IOT\r\n")!=NULL)
	{
	
		rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("IOT Return Mismatch"));
		throw CMtException(CMtException::PRC,"IOT Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

bool prc_comm::aps(double* xVal, double* yVal, double* zVal)
{
	::EnterCriticalSection( &Sync );
	bool rtn;
	log->WriteLog(CLogManager::PRC,_T("APS"));
	char sendstring[20];
	CString temp;
	int i=0;
	sprintf_s(sendstring,20,"APS\r\n");
	Prc_sock.ReadCommBlock((LPSTR)buffer,128);
	Prc_sock.WriteCommBlock(sendstring, 5);
	ZeroMemory( buffer, 128 );
	bool ret = RECV(buffer, 128 );
	if(!ret)
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("APS Return Not Received"));
		throw CMtException(CMtException::PRC,"APS Return Not Received");
	}
		Response=buffer;
		
	
	if(strstr(buffer,"APS")!=NULL)
	{
		::AfxExtractSubString(Response,Response,0,'\n');
		::AfxExtractSubString(Response,Response,0,'\r');
	Response.Delete(0,4);
	::AfxExtractSubString(temp,Response,i++,',');
	*xVal = _wtof(temp);
	::AfxExtractSubString(temp,Response,i++,',');
	*yVal = _wtof(temp);
	::AfxExtractSubString(temp,Response,i++,',');
	*zVal = _wtof(temp);
	
	rtn = TRUE;
	}
	else
	{
		::LeaveCriticalSection( &Sync );
		log->WriteLog(CLogManager::Exception,_T("APS Return Mismatch"));
		throw CMtException(CMtException::PRC,"APS Return Mismatch");
		rtn = FALSE;
			//에러
	}
	ZeroMemory(buffer, 128);
	 ::LeaveCriticalSection( &Sync );
	return rtn;
}

void prc_comm::Cont_Jog(char axis, char dir)
{
	
	jog(axis,dir);
}

void prc_comm::Jog_Stop()
{
	ass();
}

void prc_comm::Step_Jog(char axis, double dist)
{
	axis = toupper(axis);
	switch(axis)
	{
	case 'X':
		mmi(dist,0,0);
		break;
	case 'Y':
		mmi(0,dist,0);
		break;
	case 'Z':
		mmi(0,0,dist);
		break;
	}
}

bool prc_comm::RECV(char* buffer, int len)
{
	static char	sztemp[128];
	int		index = 0;
	DWORD	dwTime = GetTickCount();
	bool	bRet = true;

	ZeroMemory(buffer, len);
	Sleep(10);
	while( true ) {
		ZeroMemory(sztemp, 128);
		int len = Prc_sock.ReadCommBlock((LPSTR) sztemp, 128);	//(Prc_sock.m_hSocket, sztemp, 128);
		if( len > 0 ) {
			memcpy((void*)(buffer+index), (const void*)sztemp, len);
			index += len;
			if( buffer[index-2]=='\r' && buffer[index-1]=='\n') {
				break;
			}
		}
		if( (GetTickCount()-dwTime) > 3000 ) {
			bRet = false;
			break;
		}
		Sleep(0);
	}

	return bRet;
}
