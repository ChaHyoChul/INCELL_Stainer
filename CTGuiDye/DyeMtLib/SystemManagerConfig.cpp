#include "StdAfx.h"
#include "SystemManagerConfig.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

CSystemManagerConfig::CSystemManagerConfig(void)
{
	
}

CSystemManagerConfig::~CSystemManagerConfig(void)
{
}

void CSystemManagerConfig::UpdateConfig(char* rpath)
{
	char buffer[512];
	//fstream sfile;
	ifstream sfile;
	ofstream ofile;
	char* wpath;
	char* indexch;
	char* keych; 
	char* valuech;
	CString strBuffer, strKey, strValue, strindex,dstPath,srcPath;
	srcPath = rpath;
	dstPath = rpath;
	dstPath.Delete(dstPath.GetLength()-4,4);
	dstPath += _T("_tmp.txt");
	wpath = new char[dstPath.GetLength()+1];
	WideCharToMultiByte(CP_ACP,0,dstPath,-1,wpath,dstPath.GetLength()+1,NULL,NULL);
	sfile.open(rpath);
	ofile.open(wpath);
	if(sfile.is_open()&&ofile.is_open())
	{ 

		while(sfile.getline(buffer,sizeof(buffer))&& (!sfile.eof()))
		{

			if(buffer[0] == '(')
			{
				strBuffer=buffer;
				::AfxExtractSubString(strindex,strBuffer,0,' ');
				::AfxExtractSubString(strKey,strBuffer,1,' ');
				::AfxExtractSubString(strValue,strBuffer,2,' ');
				indexch = new char[strindex.GetLength()+1];
				WideCharToMultiByte(CP_ACP,0,strindex,-1,indexch,strindex.GetLength()+1,NULL,NULL);
				keych = new char[strKey.GetLength()+1];
				WideCharToMultiByte(CP_ACP,0,strKey,-1,keych,strKey.GetLength()+1,NULL,NULL);
				valuech = new char[map[strKey].GetLength()+1];
				WideCharToMultiByte(CP_ACP,0,map[strKey],-1,valuech,map[strKey].GetLength()+1,NULL,NULL);
				temp_map[strKey]=strValue;

				if(	map[strKey] != temp_map[strKey])
				{
					//sfile.seekg(-(strBuffer.GetLength()+2),ios::cur);
					ofile<<indexch<<" "<<keych<<" "<<valuech<<endl;

				}
				else
				{
					ofile<<buffer<<endl;
				}
			}

			else{
				ofile<<buffer<<endl;
			}
		}
	}
		
	sfile.close();
	ofile.close();

	CFile::Remove((LPCTSTR)srcPath);
	CFile::Rename((LPCTSTR)dstPath,(LPCTSTR)srcPath);
	
}

void CSystemManagerConfig::ReadConfig(char* path)
{
	
	char buffer[512];
	ifstream sfile;
	CString strBuffer, strKey, strValue;

	sfile.open(path);
	if(sfile.is_open())
	{ 

	while(sfile.getline(buffer,sizeof(buffer))&& (!sfile.eof()))
	{
	if(buffer[0] == '(')
	{
	strBuffer=buffer;
	::AfxExtractSubString(strKey,strBuffer,1,' ');
	::AfxExtractSubString(strValue,strBuffer,2,' ');
	map[strKey]=strValue;
	}
	}
	}
	sfile.close();
}

