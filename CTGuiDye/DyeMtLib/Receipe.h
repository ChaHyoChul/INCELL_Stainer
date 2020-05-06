#pragma once
#define Pos_Axis 2
#define X_Axis 0
#define Y_Axis 1
#define NUMBER_OF_X 10
#define NUMBER_OF_Y 2
#define MAX_RECEIPE 128

enum Receipe_Type {DipAndOut = 0, DipAndOut_Gauze = 1, Dip = 2, Wait =3, Finish = 4, Load_Dip = 5};

class CReceipe
{
private:
	//bool _samePos(int x, int y);
	CReceipe(void);

public:
	static CReceipe *pinstance;

	struct Receipe_Item {
		int Pos[Pos_Axis];
		Receipe_Type rType;
		DWORD time;//담그는 시간 or 담갔다 빼는 횟수
		int step;//스텝 번호
		int stage;//전체 레시피 중 몇번째인지
		bool display;//화면 디스플레이 유무
	}; 
	int stepTime;
	int nReceipe;
	Receipe_Item receipes[MAX_RECEIPE];
	
public:
	static CReceipe* Instance(void);
	
	~CReceipe(void);
	void InitializeReceipe(void);// 레시피안의 값을 모두 비운다.
	Receipe_Item GetReceipe(int index);//전체 레시피 중에서 index로 선택한 레시피를 반환
	void SetReceipe(Receipe_Item rcp, int index);//전체 레시피중 index 번째에 rcp를 저장
	Receipe_Item* GetReceipes(void);//전체 레시피의 첫번째 주소 반환
	void SetReceipes(Receipe_Item* prcp, int nrcp);//레시피 배열을 받아서 전체 레시피 세팅, 레시피네 스텝 갯수도 포함

};
