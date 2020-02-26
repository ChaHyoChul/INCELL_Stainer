//#pragma once
//
//class CRecipeData
//{
//public:
//	CRecipeData(void);
//	~CRecipeData(void);
//};
//

#pragma once

class CRecipeData
{
public:
	CRecipeData(void);
	~CRecipeData(void);

private:

	unsigned int		Step;
	unsigned int		Stage;
	CString				WorkType;
	unsigned int		Work;
	CString				Display;


public:
	unsigned int GetStep(){return Step;}
	unsigned int GetStage(){return Stage;}
	CString GetWorkType(){return WorkType;}
	unsigned int GetWork(){return Work;}
	CString GetDisplay(){return Display;}

	void SetStep(int _Step){Step = _Step;}
	void SetStage(int _Stage){Stage = _Stage;}
	void SetWorkType(CString _WorkType){WorkType = _WorkType;}
	void SetWork(int _Work){Work = _Work;}
	void SetDisplay(CString _Display){Display = _Display;}

};