// CTGuiDye.cpp : 응용 프로그램에 대한 클래스 동작을 정의합니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "CTGuiDyeDlg.h"
#include "SplashDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CCTGuiDyeApp

BEGIN_MESSAGE_MAP(CCTGuiDyeApp, CWinApp)
END_MESSAGE_MAP()


// CCTGuiDyeApp 생성
CCTGuiDyeApp::CCTGuiDyeApp()
	: CWinApp()
{
	// TODO: 여기에 생성 코드를 추가합니다.
	m_pLayout = new CLayout;
	m_pLayoutMgr = new CLayoutMgr;
	m_pLayoutMgr->InitLayoutMgr();

	m_pRecipeMgr = new CReceipeMgr;
	m_pRecipeMgr->InitReceipeMgr();

	strVersion.Format(_T("[ver 2.5.1]"));
	// InitInstance에 모든 중요한 초기화 작업을 배치합니다.
}
CCTGuiDyeApp::~CCTGuiDyeApp()
{
	delete m_pLayout;
	delete m_pLayoutMgr;
	delete m_pRecipeMgr;
}

// 유일한 CCTGuiDyeApp 개체입니다.
CCTGuiDyeApp theApp;

// CCTGuiDyeApp 초기화

BOOL CCTGuiDyeApp::InitInstance()
{
	if(!AfxSocketInit())
	{
		//AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
		return FALSE;
	}

	// 표준 초기화
	// 이들 기능을 사용하지 않고 최종 실행 파일의 크기를 줄이려면
	// 아래에서 필요 없는 특정 초기화 
	// 루틴을 제거해야 합니다.
	// 해당 설정이 저장된 레지스트리 키를 변경하십시오.
	// TODO: 이 문자열을 회사 또는 조직의 이름과 같은
	// 적절한 내용으로 수정해야 합니다.
	SetRegistryKey(_T("로컬 응용 프로그램 마법사에서 생성된 응용 프로그램"));

	LanguageSelect = ENG;
 	CSplashDlg::START_SPLASH();
	LastRcpLayNameLoad();
	isPassword_ = false;
	isLimit_ = false;
	

	CCTGuiDyeDlg dlg;
	m_pMainWnd = &dlg;
	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: 여기에 [확인]을 클릭하여 대화 상자가 없어질 때 처리할
		//  코드를 배치합니다.
		delete m_pLayoutMgr;
		delete m_pLayout;
	}


	SharedMem::Instance()->hCount = 0;
	SharedMem::Instance()->mCount = 0;
	SharedMem::Instance()->sCount = 0;
	SharedMem::Instance()->dCount = 0;

	SharedMem::Instance()->isRunning = false;


	// 대화 상자가 닫혔으므로 응용 프로그램의 메시지 펌프를 시작하지 않고  응용 프로그램을 끝낼 수 있도록 FALSE를
	// 반환합니다.
	return FALSE;
}

void CCTGuiDyeApp::LastRcpLayNameSave()
{
	int state;
	FILE *pf;
	errno_t err;
	err = fopen_s(&pf,"\\SD Card\\LastRcpLay.txt","wt");

	if(err){
		printf("File open Error!");
	}

	fwprintf_s(pf,_T("Recipe Name : %s, Layout Name : %s"), theApp.strRcp, theApp.strLay);				

	state = fclose(pf);
	if(state != 0){
		printf("File close Error!");
	}
}

void CCTGuiDyeApp::LastRcpLayNameLoad()
{
	int state;
	FILE *pf;
	errno_t err;
	char buf[128];
	CString RcpLayStr;
	CString RcpStr, LayStr; //, RcpName, LayName;

	err = fopen_s(&pf,"\\SD Card\\LastRcpLay.txt","rt");

	fseek(pf, 0, 0);

	if(err){
		printf("File open Error!");
	}

	fgets(buf, sizeof(buf), pf);
	RcpLayStr = buf;

	AfxExtractSubString( RcpStr, RcpLayStr, 0, ',' );
	AfxExtractSubString( LayStr, RcpLayStr, 1, ',' );

	AfxExtractSubString( LastRcp, RcpStr, 3, ' ');
	AfxExtractSubString( LastLay, LayStr, 4, ' ');

	strRcp = LastRcp;
//	strLay = LastLay;
//	m_pLayoutMgr->ReadLayout(m_pLayout, strLay);

	state = fclose(pf);
	if(state != 0){
		printf("File close Error!");
	}	
}

void CCTGuiDyeApp::ConvertLayout()
{
	for(int i = 0; i < 20; i++)
	{
		LayoutSol[i] = m_pLayout->Layout[i].solution_name;
	}
}