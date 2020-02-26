#pragma once

class CSystemManagerConfig
{
	public:
	CSystemManagerConfig(void);
	~CSystemManagerConfig(void);
	
	CMapStringToString map;
	CMapStringToString	temp_map;
	void ReadConfig(char* path);
	void UpdateConfig(char* rpath);

};
