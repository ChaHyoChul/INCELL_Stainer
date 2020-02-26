
//TP name define->Motion_Ctrl에도 있으므로 변경시 같이 변경필요
#define ORG 0		//오리진 위치x,y,z
#define LOADER 1	//로더에 핸드 끝이 정중앙에 있는 xy
#define TANK1ST 2	//1번째 수조와 Z축 로봇이 일직선이 되는 정중앙 위치 xy
#define UPZ 4		//핸드가 위로 올라가있는 z축 값
#define DOWNZ 5		//핸드가 카세트를 내려놓을 때 z축 값
#define DIPUP 6		//디핑할 때 위쪽 z축 값
#define DIPDOWN 7	//디핑할 때 아래쪽 z축 값
#define BUFFER1ST 8	//첫번째 버퍼에 핸드 끝이 정중앙에 있는  xy위치
#define UNLOADER 3	//봉입 장비로 가는 위치

//OFFSET
#define OFFSET_X 9	//수조간 X축 간격 offset
#define OFFSET_Y 10	//수조간 y축 간격 offset
#define OFFSET_BUFFER 11 //버커의 Y축 피치
#define OFFSET_SHIFT 12 //핸드 좌우 움직임 플러스 티칭 포인트에서 쉬프트
#define OFFSET_CLAMP 13 //수조에 핸들르 걸기위해 움직이는 오프셋
#define OFFSET_GAUZE 14 //거즈 딥을 위해서 일반 딥보다 쉬프트 되는 값