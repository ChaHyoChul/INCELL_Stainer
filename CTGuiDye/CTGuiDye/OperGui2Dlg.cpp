// OperGui2Dlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "OperGui2Dlg.h"
#include "NumCstDlg.h"
#include "MessageDlg.h"
#include "MessageYesNoDlg.h"
#include "ContinueDlg.h"

#include "RecipeLayoutChangeDlg.h"


#define ROW 2
#define COLUMN 10
// COperGui2Dlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(COperGui2Dlg, CDialogListPage)

COperGui2Dlg::COperGui2Dlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(COperGui2Dlg::IDD, pParent)
{
	theApp.m_ini = new XIni;
	m_pRecipeMgr = theApp.m_pRecipeMgr;

	m_shmem = SharedMem::Instance();
	pOperGuiWnd_ = NULL;
	pPrcCtrWnd_ = NULL;
	pModeGuiWnd_ = NULL;
	pLogoWnd_ = NULL;
}

COperGui2Dlg::~COperGui2Dlg()
{
	//delete m_pRecipeMgr;
	delete theApp.m_ini;
	theApp.m_ini = NULL;
}

void COperGui2Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_SELRCP, m_Combo_SelRcp);
	
}


BEGIN_MESSAGE_MAP(COperGui2Dlg, CDialogListPage)
	ON_WM_CTLCOLOR()
	
	ON_CBN_SELCHANGE(IDC_COMBO_SELRCP, &COperGui2Dlg::OnCbnSelchangeComboSelrcp)
	ON_WM_TIMER()
	
	ON_WM_CREATE()
	ON_WM_PAINT()

	ON_MESSAGE(WM_STARTBTN,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&COperGui2Dlg::OnStartBtn)
	ON_MESSAGE(WM_STOPBTN,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&COperGui2Dlg::OnStopBtn)
	ON_MESSAGE(WM_STOPBLINKBTN,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&COperGui2Dlg::OnStopBlinkBtn)
	ON_MESSAGE(WM_RESETBTN,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&COperGui2Dlg::OnResetBtn)
	ON_MESSAGE(WM_PAUSEBTN,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&COperGui2Dlg::OnPauseBtn)
	ON_MESSAGE(WM_OBACKBTN,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&COperGui2Dlg::OnObackBtn)
	ON_MESSAGE(WM_WATERSUPPLYBTN,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&COperGui2Dlg::OnWaterSupplyBtn)
	ON_MESSAGE(WM_WATERCLOSEBTN,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&COperGui2Dlg::OnWaterCloseBtn)
	ON_MESSAGE(WM_RECIPELAYOUTCHANGEBTN,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&COperGui2Dlg::OnRecipeLayoutChangeBtn)

	ON_MESSAGE(WM_SETTINGSBTN,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&COperGui2Dlg::OnSettingsBtn)

/*	ON_WM_DRAWITEM()*/
	ON_WM_DESTROY()
	
END_MESSAGE_MAP()


// COperGui2Dlg 메시지 처리기입니다.
void COperGui2Dlg::StartPageWork()
{
	SetTimer(1, 250, NULL);
	SetTimer(2, 1000, NULL );

	CassetteIndex = -1;
}

void COperGui2Dlg::StopPageWork()
{
	KillTimer( 1 );
	KillTimer( 2 );
}

void COperGui2Dlg::TimerCount()
{
	SharedMem::Instance()->sCount++;
	if( SharedMem::Instance()->sCount > 59 ){
		SharedMem::Instance()->mCount++;
		SharedMem::Instance()->sCount = SharedMem::Instance()->sCount - 60;
		if( SharedMem::Instance()->mCount > 59 ){
			SharedMem::Instance()->hCount++;
			SharedMem::Instance()->mCount = SharedMem::Instance()->mCount - 60;
			if( SharedMem::Instance()->hCount == 24 ){
				SharedMem::Instance()->dCount++;
				SharedMem::Instance()->hCount = 0;
				SharedMem::Instance()->mCount = 0;
				SharedMem::Instance()->sCount = 0;
			}
		}
	}

}

void COperGui2Dlg::OnTimer(UINT_PTR nIDEvent)
{
	static int BtnState = -1;
	int state = (int)(SharedMem::Instance()->GetRunningInfo()->nctrl_State);
	static int CassettePos[20][2] =  {{-1,},};

	static unsigned int StopBlink = 0;

	if(StopBlink > 10000)
	{
		StopBlink = 0;
	}

	if( nIDEvent == 1){
		//	KillTimer(1);

		if(SharedMem::Instance()->GetRunningInfo()->nctrl_State != SharedMem::CNot_Ready ){

			if( BtnState != (int)( SharedMem::Instance()->GetRunningInfo()->rthread_State ) ){
				if(SharedMem::Instance()->GetRunningInfo()->rthread_State == SharedMem::TStop){
					theApp.pBitmapWnd[START]->ShowWindow(SW_SHOW);
					theApp.pBitmapWnd[STOP]->ShowWindow(SW_HIDE);
					theApp.pBitmapWnd[RESET]->ShowWindow(SW_HIDE);
					theApp.pBitmapWnd[OBACK]->EnableWindow(TRUE);

//					theApp.pBitmapWnd[WATERSUPPLYBTN]->EnableWindow(TRUE);
					theApp.pBitmapWnd[RECIPELAYOUTCHANGEBTN]->EnableWindow(TRUE);

					theApp.pBitmapWnd[SETTINGSBTN]->EnableWindow(TRUE);
				}
				else if(SharedMem::Instance()->GetRunningInfo()->rthread_State == SharedMem::TPause){
					theApp.pBitmapWnd[START]->ShowWindow(SW_SHOW);
					theApp.pBitmapWnd[STOP]->ShowWindow(SW_HIDE);
					theApp.pBitmapWnd[RESET]->ShowWindow(SW_HIDE);
					theApp.pBitmapWnd[OBACK]->EnableWindow(TRUE);

//					theApp.pBitmapWnd[WATERSUPPLYBTN]->EnableWindow(TRUE);
					theApp.pBitmapWnd[RECIPELAYOUTCHANGEBTN]->EnableWindow(TRUE);

					theApp.pBitmapWnd[SETTINGSBTN]->EnableWindow(TRUE);
				}
				else if(SharedMem::Instance()->GetRunningInfo()->rthread_State == SharedMem::TRun){
					theApp.pBitmapWnd[START]->ShowWindow(SW_HIDE);

					StopBlink++;

					if(StopBlink%4 >= 2)
					{
						theApp.pBitmapWnd[STOPBLINK]->ShowWindow(SW_HIDE);
						theApp.pBitmapWnd[STOP]->ShowWindow(SW_SHOW);
					}
					else
					{
						theApp.pBitmapWnd[STOPBLINK]->ShowWindow(SW_SHOW);
						theApp.pBitmapWnd[STOP]->ShowWindow(SW_HIDE);
					}

					theApp.pBitmapWnd[RESET]->ShowWindow(SW_HIDE);
					theApp.pBitmapWnd[OBACK]->EnableWindow(FALSE);

//					theApp.pBitmapWnd[WATERSUPPLYBTN]->EnableWindow(TRUE);
					theApp.pBitmapWnd[RECIPELAYOUTCHANGEBTN]->EnableWindow(TRUE);

					theApp.pBitmapWnd[SETTINGSBTN]->EnableWindow(TRUE);
				}
				else if(SharedMem::Instance()->GetRunningInfo()->rthread_State == SharedMem::TError){
					theApp.pBitmapWnd[START]->ShowWindow(SW_HIDE);
					theApp.pBitmapWnd[STOP]->ShowWindow(SW_HIDE);
					theApp.pBitmapWnd[STOPBLINK]->ShowWindow(SW_HIDE);

					theApp.pBitmapWnd[RESET]->ShowWindow(SW_SHOW);
					theApp.pBitmapWnd[OBACK]->EnableWindow(TRUE);

//					theApp.pBitmapWnd[WATERSUPPLYBTN]->EnableWindow(FALSE);
					theApp.pBitmapWnd[RECIPELAYOUTCHANGEBTN]->EnableWindow(FALSE);

					theApp.pBitmapWnd[SETTINGSBTN]->EnableWindow(FALSE);
				}
			}
		}

		if(LayoutName != theApp.strLay){
			LayoutName = theApp.strLay;

			UpdateSolName();
		}


		if(SharedMem::Instance()->bIsUpdateCasseteLocationState)
		{
			UpdateCassetteLocationState();

			SharedMem::Instance()->bIsUpdateCasseteLocationState = false;
		}
		
		pModeGuiWnd_->UpdateUIState();
		pPrcCtrWnd_->UpdateCtrState();

		// 		if( IsWindowVisible() ){
		// 			SetTimer(1, 250, NULL);
		// 		}
	}

	else if( nIDEvent == 2)
	{
		if(SharedMem::Instance()->isRunning)
		{
			TimerCount();
			UpdateProgressBar();
		}
	}
	CDialogListPage::OnTimer(nIDEvent);
}


BOOL COperGui2Dlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	InitFont();
	initWnd();
	UpdateState();
	UpdateBath();
	UpdateSolName();
	UpdateCassette();
	BtnShapeInit();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

HBRUSH COperGui2Dlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

	// Dialog 배경 흰색으로
	if (nCtlColor == CTLCOLOR_DLG) {
		return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	}
	
	return hbr;
}

void COperGui2Dlg::BtnShapeInit()
{
	for(int i =0; i< 3; i++){
		theApp.pBitmapWnd[i] = new CBitmapWnd();
	}
	theApp.btnRT[0] = CMfcHelper::GetControlRect(this, IDC_STATIC_BTNFIRST, TRUE);
	theApp.btnRT[1] = CMfcHelper::GetControlRect(this, IDC_STATIC_BTNSECOND, TRUE);
	theApp.btnRT[2] = CMfcHelper::GetControlRect(this, IDC_STATIC_BTNTHIRD, TRUE);


	theApp.btnRT[8] = CMfcHelper::GetControlRect(this, IDC_STATIC_BTNSETTINGS, TRUE);
	theApp.btnRT[9] = CMfcHelper::GetControlRect(this, IDC_STATIC_BTNWATERSUPPLY, TRUE);
	theApp.btnRT[10] = CMfcHelper::GetControlRect(this, IDC_STATIC_BTNRECIPELAYOUTCHANGE, TRUE);



	CreateBmpWnd(START, BTN_FIRST, START, 0);
	CreateBmpWnd(STOP, BTN_FIRST, STOP, 0);
	CreateBmpWnd(STOPBLINK, BTN_FIRST, STOPBLINK, 0);

	theApp.pBitmapWnd[STOP]->ShowWindow(SW_HIDE);
	theApp.pBitmapWnd[STOPBLINK]->ShowWindow(SW_HIDE);


	CreateBmpWnd(RESET, BTN_FIRST, RESET, 0);
	theApp.pBitmapWnd[RESET]->ShowWindow(SW_HIDE);

	CreateBmpWnd(PAUSE, BTN_SECOND, PAUSE, 1);
	theApp.pBitmapWnd[PAUSE]->ShowWindow(SW_HIDE);
	CreateBmpWnd(OBACK, BTN_THIRD, OBACK, 2);
	theApp.pBitmapWnd[OBACK]->ShowWindow(SW_HIDE);

	
	CreateBmpWnd(SETTINGSBTN, BTN_SETTINGS, SETTINGSBTN, 8);


	CreateBmpWnd(WATERSUPPLYBTN, BTN_WATERSUPPLY, WATERSUPPLYBTN, 9);

	CreateBmpWnd(WATERCLOSEBTN, BTN_WATERCLOSE, WATERCLOSEBTN, 9);

	theApp.pBitmapWnd[WATERCLOSEBTN]->ShowWindow(false);

	CreateBmpWnd(RECIPELAYOUTCHANGEBTN, BTN_RECIPELAYOUTCHANGE, RECIPELAYOUTCHANGEBTN, 10);

	theApp.pBitmapWnd[SETTINGSBTN]->ShowWindow(false);
	pTopBarWnd_->SetWindowPos(theApp.pBitmapWnd[SETTINGSBTN], 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
	theApp.pBitmapWnd[SETTINGSBTN]->ShowWindow(true);
	
//	pTopBarWnd_->ShowWindow(true);

	Invalidate(false);

}

void COperGui2Dlg::CreateBmpWnd(int num, int staticBtn, int btnSelected, int rectnum)
{
	theApp.pBitmapWnd[num] = new CBitmapWnd();
	theApp.pBitmapWnd[num]->staticBtn_ = staticBtn;
	theApp.pBitmapWnd[num]->btnSelected_ = btnSelected;
	theApp.pBitmapWnd[num]->Create(this,  theApp.btnRT[rectnum]);

}

void COperGui2Dlg::DestroyBmpWnd(int num)
{
	if(theApp.pBitmapWnd[num]){
		theApp.pBitmapWnd[num]->DestroyWindow();
		delete theApp.pBitmapWnd[num];
		theApp.pBitmapWnd[num]= NULL;
	}
}

void COperGui2Dlg::InitFont()
{
	static CFont     font, bfont, staticfont;
	LOGFONT          LogFont, LogBtn, LogStatic;

	GetDlgItem(IDC_COMBO_SELRCP)->GetFont()->GetLogFont(&LogFont);



	LogFont.lfWeight = 800;
	LogFont.lfHeight = 17;

	LogBtn.lfWeight = 800;
	LogBtn.lfHeight = 24;

	LogStatic.lfWeight = 500;
	LogStatic.lfHeight = 15;

	font.CreateFontIndirect(&LogFont);
	bfont.CreateFontIndirect(&LogBtn);
	staticfont.CreateFontIndirect(&LogStatic);

	GetDlgItem(IDC_COMBO_SELRCP)->SetFont(&font);


}

void COperGui2Dlg::initWnd()
{
	CRect rect1, rect2, rect3, rect4, rect5, rect6, rect7;

	rect1 = CMfcHelper::GetControlRect(this, IDC_STATIC_MODE, TRUE);
	rect2 = CMfcHelper::GetControlRect(this, IDC_STATIC_CTRL, TRUE);
	rect3 = CMfcHelper::GetControlRect(this, IDC_STATIC_OPER2, TRUE);
	rect4 = CMfcHelper::GetControlRect(this, IDC_STATIC_LOGO, TRUE);

	rect5 = CMfcHelper::GetControlRect(this, IDC_STATIC_PROGRESSBAR, TRUE);

	rect6 = CMfcHelper::GetControlRect(this, IDC_STATIC_TOPBAR, TRUE);

	rect7 = CMfcHelper::GetControlRect(this, IDC_STATIC_INFO, TRUE);


	pModeGuiWnd_ = new CModeGuiWnd();
	pModeGuiWnd_->Create(this, rect1);

	pPrcCtrWnd_ = new CPrcCtrWnd();
	pPrcCtrWnd_->Create(this, rect2);

	pOperGuiWnd_ = new COperGuiWnd();
	pOperGuiWnd_->Create(this, rect3);
	
	pLogoWnd_ = new CLogoWnd();
	pLogoWnd_->Create(this, rect4);

	CPoint ProgressBarStartPoint;
	
	ProgressBarStartPoint = rect5.TopLeft();

	pCustomProgressBar_ = new CCustomProgressBar();
	pCustomProgressBar_->Create(this->GetSafeHwnd(), 0, true, ProgressBarStartPoint.x,ProgressBarStartPoint.y,rect5.Width(),rect5.Height());


	pTopBarWnd_ = new CTopBarWnd();
	pTopBarWnd_->Create(this, rect6);


	pInfoWnd_ = new CInfoWnd();
	pInfoWnd_->Create(this, rect7);


	pCustomProgressBar_->SetPercent(0,0);
	pCustomProgressBar_->Show(1);

	pModeGuiWnd_->ShowWindow(false);
	pPrcCtrWnd_->ShowWindow(false);

}

void COperGui2Dlg::deleteWnd()
{
	if(pModeGuiWnd_)
	{
		pModeGuiWnd_->DestroyWindow();
		delete pModeGuiWnd_;
		pModeGuiWnd_ = NULL;
	}

	if(pPrcCtrWnd_)
	{
		pPrcCtrWnd_->DestroyWindow();
		delete pPrcCtrWnd_;
		pPrcCtrWnd_ = NULL;
	}

	if(pOperGuiWnd_)
	{
		pOperGuiWnd_->DestroyWindow();
		delete pOperGuiWnd_;
		pOperGuiWnd_ = NULL;
	}

	if(pLogoWnd_)
	{
		pLogoWnd_->DestroyWindow();
		delete pLogoWnd_;
		pLogoWnd_ = NULL;
	}
	for(int i=0; i< 5; i++){
		DestroyBmpWnd(i);
	}
}

void COperGui2Dlg::UpdateState()
{
	pLogoWnd_->LogoBmpDraw();
	pModeGuiWnd_->UpdateUIState();
	pPrcCtrWnd_->UpdateCtrState();
}

void COperGui2Dlg::UpdateBath()
{
	for(int x=0; x<COLUMN; x++){
		for(int y=0; y<ROW; y++){
			pOperGuiWnd_->BathDraw(x,y);
		}
	}
}


///////// Liquid Name
void COperGui2Dlg::UpdateSolName()
{
	for(int x=0; x<COLUMN; x++){
		for(int y=0; y<ROW; y++){
			pOperGuiWnd_->SolNameBKDraw(x, y);
			pOperGuiWnd_->SolNameDisplay(x, y);
		}
	}
}

void COperGui2Dlg::UpdateCassette()
{
	int numcst = SharedMem::Instance()->GetRunningInfo()->NumCassete;
	for(int i=0; i<numcst; i++)
	{	
		int pos1 = CCasseteManager::Instance()->GetCassete(i)->pos[0];
		int pos2 = CCasseteManager::Instance()->GetCassete(i)->pos[1];
		pOperGuiWnd_->CassetteDraw(pos1, pos2);
	}
}

void COperGui2Dlg::EraseCassette(int pos1, int pos2)
{
	pOperGuiWnd_->BathDraw(pos1, pos2);
	pOperGuiWnd_->SolNameBKDraw(pos1, pos2);
	pOperGuiWnd_->SolNameDisplay(pos1, pos2);
}

void COperGui2Dlg::RecipeComboUpdate()
{
	m_Combo_SelRcp.ResetContent();

	int buff = 20;
	//CString* pSRcpName = new CString[buff];
	CString pSRcpName[20];
	m_pRecipeMgr->GetNameList(pSRcpName, buff);
	for(int x=0; x<buff; x++){
		if(pSRcpName[x] != _T(""))
			m_Combo_SelRcp.AddString(pSRcpName[x]);
	}
	//delete [] pSRcpName;

	m_Combo_SelRcp.SetWindowText(theApp.strRcp);
}

void COperGui2Dlg::GetMatchedLayoutName()
{
	CString tempLayoutName = _T("");

	m_pRecipeMgr->GetMatchedLayoutName(&tempLayoutName, theApp.strRcp);

	theApp.strLay = tempLayoutName;
}

void COperGui2Dlg::OnCbnSelchangeComboSelrcp()
{
	CString RcpName;
	m_Combo_SelRcp.GetLBText(m_Combo_SelRcp.GetCurSel(), theApp.strRcp);
	RcpName = theApp.strRcp;
	theApp.LastRcpLayNameSave();
	::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);
	theApp.LayNameIndex_ = 0;
	::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 3, 0);
}

void COperGui2Dlg::RecipeNameUpdate()
{
	m_Combo_SelRcp.SetWindowText(theApp.strRcp);

	pInfoWnd_->DrawRecipeLayoutName();
}

void COperGui2Dlg::LayoutNameUpdate()
{
	pInfoWnd_->DrawRecipeLayoutName();
}

void COperGui2Dlg::deleteRcpName()
{
	m_Combo_SelRcp.SetWindowText(_T(""));
}


void COperGui2Dlg::OnDestroy()
{
	CDialogListPage::OnDestroy();
	deleteWnd();
}
void COperGui2Dlg::UpdateProgressBar()
{
	SharedMem* tempSharedMem = SharedMem::Instance();

	CReceipe* tempRcps = CCasseteManager::Instance()->rcps;

	for(int i=0; i<SharedMem::Instance()->GetRunningInfo()->NumCassete; i++)
	{	
		CCassete* tempCassette = CCasseteManager::Instance()->GetCassete(i);

		if( SharedMem::Instance()->numCasetteInserted == 1 )
		{
			tempSharedMem->progressRack1 =  (tempCassette->stage / (tempRcps->nReceipe * 1.0) ) * 100;
		}
		else if( SharedMem::Instance()->numCasetteInserted == 2 )
		{

			if( i == 0 && SharedMem::Instance()->GetRunningInfo()->NumCassete == 2)
			{
				tempSharedMem->progressRack1 = (tempCassette->stage / (tempRcps->nReceipe * 1.0) ) * 100;		
			}
			else
			{
				tempSharedMem->progressRack2 = (tempCassette->stage / (tempRcps->nReceipe * 1.0) ) * 100;
			}
		}
	}

	pCustomProgressBar_->SetTimeAndPercent(tempSharedMem->hCount, tempSharedMem->mCount, tempSharedMem->sCount, tempSharedMem->progressRack1, tempSharedMem->progressRack2);
}
void COperGui2Dlg::UpdateCassetteLocationState()
{
	static int CassettePos[20][2] =  {	{SharedMem::Instance()->LoaderPos[0][0], SharedMem::Instance()->LoaderPos[0][1]},
										{SharedMem::Instance()->LoaderPos[1][0], SharedMem::Instance()->LoaderPos[1][1]},
										{-1,}, };

	for(int i=0; i<SharedMem::Instance()->GetRunningInfo()->NumCassete; i++)
	{	
		int numcst = SharedMem::Instance()->GetRunningInfo()->NumCassete;

		if( !SharedMem::Instance()->bIsFirstRackFinishCheck && SharedMem::Instance()->numCasetteInserted == 2 && SharedMem::Instance()->GetRunningInfo()->NumCassete == 1)
		{
			CassettePos[i][0] = CassettePos[i+1][0];
			CassettePos[i][1] = CassettePos[i+1][1];

			SharedMem::Instance()->bIsFirstRackFinishCheck = true;
		}

		if(CassettePos[i][0] != CCasseteManager::Instance()->GetCassete(i)->pos[0] || CassettePos[i][1] != CCasseteManager::Instance()->GetCassete(i)->pos[1]) 
		{
			EraseCassette(CassettePos[i][0],  CassettePos[i][1]);
			CassettePos[i][0] = CCasseteManager::Instance()->GetCassete(i)->pos[0];
			CassettePos[i][1] = CCasseteManager::Instance()->GetCassete(i)->pos[1];
//				pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1]);

			if( SharedMem::Instance()->numCasetteInserted == 1 )
			{
				if( SharedMem::Instance()->LoaderPos[1][0] == CassettePos[0][0] && SharedMem::Instance()->LoaderPos[1][1] == CassettePos[0][1])
				{
					CassettePos[i][0]= SharedMem::Instance()->LoaderPos[0][0];
					CassettePos[i][1]= SharedMem::Instance()->LoaderPos[0][1];

					pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(181,193,27));	
				}
				else
				{
					pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(181,193,27));
				}
			}
			else if( SharedMem::Instance()->numCasetteInserted == 2 )
			{
				if( i == 0 && SharedMem::Instance()->GetRunningInfo()->NumCassete == 2)
				{
					if( SharedMem::Instance()->LoaderPos[1][0] == CassettePos[0][0] && SharedMem::Instance()->LoaderPos[1][1] == CassettePos[0][1])
					{
						CassettePos[i][0]= SharedMem::Instance()->LoaderPos[0][0];
						CassettePos[i][1]= SharedMem::Instance()->LoaderPos[0][1];

						pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(181,193,27));	
					}
					else
					{
						pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(181,193,27));
					}						
				}
				else
				{
					if(i == 1 && SharedMem::Instance()->LoaderPos[0][0] == CassettePos[1][0] && SharedMem::Instance()->LoaderPos[0][1] == CassettePos[1][1])
					{
						CassettePos[i][0]= SharedMem::Instance()->LoaderPos[1][0];
						CassettePos[i][1]= SharedMem::Instance()->LoaderPos[1][1];

						pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(34,176,76));	
					}
					else
					{
						pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(34,176,76));	
					}
				}
			}
		}
		else{
			//pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1]);
			
			if( SharedMem::Instance()->numCasetteInserted == 1 )
			{
				pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(181,193,27));	
			}
			else if( SharedMem::Instance()->numCasetteInserted == 2 )
			{
				if( i == 0 && SharedMem::Instance()->GetRunningInfo()->NumCassete == 2)
				{
					pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(181,193,27));	
				}
				else
				{
					pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(34,176,76));
				}
			}

		}
	}

}


void COperGui2Dlg::InitCassetteLocationStateAndSolutionName()
{
	int CassettePos[20][2] =  {{0,}, };

	int numcst = SharedMem::Instance()->GetRunningInfo()->NumCassete;


	for( int i = 0 ; i < 20 ; i++)
	{
		EraseCassette(CassettePos[i][0],  CassettePos[i][1]);
	}
//	pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(255,255,255));

	UpdateSolName();

}

void COperGui2Dlg::InitCassetteLocationState()
{
	int CassettePos[20][2] =  {{-1,}, };

	int numcst = SharedMem::Instance()->GetRunningInfo()->NumCassete;

	for(int i=0; i < numcst; i++)
	{	
		EraseCassette(CassettePos[i][0],  CassettePos[i][1]);
		pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(255,255,255));
	}

	for(int i=0; i<SharedMem::Instance()->GetRunningInfo()->NumCassete; i++)
	{	
		CassettePos[i][0] = CCasseteManager::Instance()->GetCassete(i)->pos[0];
		CassettePos[i][1] = CCasseteManager::Instance()->GetCassete(i)->pos[1];

		if( i == 0 )
		pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(181,193,27));
		else
		pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1], RGB(34,176,76));
	}

	UpdateSolName();

}

LRESULT COperGui2Dlg::OnStartBtn(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Run Button Click"));

	//-----------------------------------------------------------------------------------
	// 0. if Recipe DB or Layout DB is Empty, Show Message and Leave this Method.
	CString tempMsgStr(_T(""));
	CMessageDlg messageDlg;

	int numRecipe = theApp.m_pRecipeMgr->GetMaxCount();
	if( numRecipe <= 0 )
	{
		tempMsgStr.Format(_T("Recipe DB is empty.\n Please save at least one recipe."));
		theApp.Message = tempMsgStr;

		messageDlg.DoModal();
		messageDlg.DestroyWindow();

		return 0;
	}
	int numLayout = theApp.m_pLayoutMgr->GetMaxCount();
	if( numLayout <= 0 )
	{
		tempMsgStr.Format(_T("Layout DB is empty.\n Please save at least one layout."));
		theApp.Message = tempMsgStr;

		messageDlg.DoModal();
		messageDlg.DestroyWindow();

		return 0;
	}
	//------------------------------------------------------------------------------------


	CString strrun;
	int Message;
	CString chn;
	CNumCstDlg dlg;
	CMessageDlg M_dlg;
	CMessageYesNoDlg n_dlg;
	CContinueDlg continueDlg;

	CCasseteManager* tempCasMgr = CMotionThread::Instance()->CasMgr;

	int tempNumCassette = tempCasMgr->no_cassete;

	if(theApp.LanguageSelect == ENG){
		theApp.m_ini->Open(INI_ENGLISH_PATH);
	}
	else if(theApp.LanguageSelect == CHN){
		theApp.m_ini->Open(INI_CHINESE_PATH);
	}
	
	CString LastRackState[2] = {_T(""),};
	CCasseteManager::Instance()->readLastRackState(LastRackState);

	if(CCasseteManager::Instance()->no_cassete != 0){

		CMotionThread::Instance()->bIsShutdownContinueStart = false;

		chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("STR_START"), _T(""));
		Message = n_dlg.DoModal();

		if( Message == IDOK ){
			CMotionThread::Instance()->selectContinue(true);
			InitCassetteLocationState();
			UpdateProgressBar();
			if(!CMotionThread::Instance()->doRun(strrun)){
				theApp.Message = strrun;
				M_dlg.DoModal();
			}
			// hccha. 04.29 : Demo Continue Run 플래그 
			else {
				CMotionThread::Instance()->is_running_start_button = true;
			}

		}
		else if( Message == IDCANCEL ){
			CMotionThread::Instance()->selectContinue(false);

			int ret = dlg.DoModal();

			if(ret == IDOK){
				int numCst = dlg.m_Radio+1;
				CMotionThread::Instance()->loadCassete(numCst);
				InitCassetteLocationState();
				UpdateProgressBar();
				if(!CMotionThread::Instance()->doRun(strrun)){
					theApp.Message = strrun;
					M_dlg.DoModal();
				}
				// hccha. 04.29 : Demo Continue Run 플래그 
				else {
					CMotionThread::Instance()->is_running_start_button = true;
				}						
			}
		}
	}
	else if( ( LastRackState[0] != _T("") && _ttoi(LastRackState[0]) > 0 && LastRackState[0] != _T("0") ) || ( LastRackState[1] != _T("") && _ttoi(LastRackState[1]) > 0 && LastRackState[1] != _T("0") ) ){

		if(tempNumCassette > 0)
		{
			for( int i = 0; i < tempNumCassette ; i++)
			{
				CMotionThread::Instance()->deleteCassette(0);
			}
		}

		chn = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("STR_START"), _T(""));

		int tempStageRack1 = _ttoi(LastRackState[0]);
		int tempStageRack2 = _ttoi(LastRackState[1]);

		if( tempStageRack1 - 1 < 0)
		{
			tempStageRack1 = tempStageRack1;
		}
		else
		{
			if( tempStageRack1 + 1 < SharedMem::Instance()->smRcp->nReceipe)
			{
				tempStageRack1 = tempStageRack1 - 1;
			}
			else
			{
				tempStageRack1 = tempStageRack1 - 1;
			}
		}

		if( tempStageRack2 - 1 < 0)
		{
			tempStageRack2 = tempStageRack2;
		}
		else
		{
			if( tempStageRack2 + 1 < SharedMem::Instance()->smRcp->nReceipe)
			{
				tempStageRack2 = tempStageRack2 - 1;
			}
			else
			{
				tempStageRack2 = tempStageRack2 - 1;
			}
		}

		continueDlg.DoModal();

		int result = continueDlg.dlgResult;

		if(result == IDOK)
		{	
			CMotionThread::Instance()->MotionCtrl->UpTransRobot(0);
			Sleep(1500);

			int startTime = GetTickCount();
			do{
				if(GetTickCount() - startTime > 10000)
				{
					CMotionThread::Instance()->throwException(CMtException::PRC, "MotionDone flag is not detected.");
					
					return false;
				}
			}while(!CMotionThread::Instance()->Motion_Done());

			CString tempMsgStr(_T(""));
			
			tempMsgStr.Format(_T("Please Move Cassettes to Start Positions now\nand then Press OK"));
		
			CMessageDlg dlg;

			theApp.Message = tempMsgStr;

			dlg.DoModal();
		}

		int optionRack1 = -1;
		int optionRack2 = -1;

		optionRack1 = continueDlg.m_nSelRack1;
		optionRack2 = continueDlg.m_nSelRack2;

		if( result == IDOK ){


			CMotionThread::Instance()->selectContinue(true);
			UpdateProgressBar();

			int insertCassetteIndex = 0;

			if(optionRack1 < 2)
			{
				insertCassetteIndex++;
			}

			if(optionRack2 < 2)
			{
				insertCassetteIndex++;
			}

			CMotionThread::Instance()->loadCassete(insertCassetteIndex);
			
			insertCassetteIndex = 0;

			int countinueStageRack1 = tempStageRack1 + optionRack1;
			int countinueStageRack2 = tempStageRack2 + optionRack2;


			CMotionThread::Instance()->bIsShutdownContinueStart = true;			// 정전시 이어실행하기에서 START/END Buffer Rack 유무확인 중 강제종료하면, 한 단계 전 Step에서 이어실행하도록 변경되는 현상 보완

			if(optionRack1 < 2)
			{				
				tempCasMgr->GetCassete(insertCassetteIndex)->stage = countinueStageRack1 + 1;	// 정전시 이어실행하기에서 START/END Buffer Rack 유무확인 중 강제종료하면, 한 단계 전 Step에서 이어실행하도록 변경되는 현상 보완
				tempCasMgr->GetCassete(insertCassetteIndex)->Step = tempCasMgr->rcps->receipes[tempCasMgr->GetCassete(insertCassetteIndex)->stage].step;
				tempCasMgr->GetCassete(insertCassetteIndex)->_endTime = 0;
				tempCasMgr->GetCassete(insertCassetteIndex)->bIsShutdownContinueStart = true;
				insertCassetteIndex++;
			}
			if(optionRack2 < 2)
			{
				tempCasMgr->GetCassete(insertCassetteIndex)->stage = countinueStageRack2 + 1;	// 정전시 이어실행하기에서 START/END Buffer Rack 유무확인 중 강제종료하면, 한 단계 전 Step에서 이어실행하도록 변경되는 현상 보완
				tempCasMgr->GetCassete(insertCassetteIndex)->Step = tempCasMgr->rcps->receipes[tempCasMgr->GetCassete(insertCassetteIndex)->stage].step;
				tempCasMgr->GetCassete(insertCassetteIndex)->_endTime = 0;
				tempCasMgr->GetCassete(insertCassetteIndex)->bIsShutdownContinueStart = true;
				insertCassetteIndex++;
			}

			for(int i = 0 ; i < insertCassetteIndex ; i++)
			{
				if(i == 0)
					SharedMem::Instance()->bIsContinueFirstRackStart = true;

				if(i == 1)
					SharedMem::Instance()->bIsContinueSecondRackStart = true;
			}

//			SharedMem::Instance()->isRunningStarted = true;

			InitCassetteLocationState();

			if(!CMotionThread::Instance()->doRun(strrun)){
				theApp.Message = strrun;
				M_dlg.DoModal();
			}
			// hccha. 04.29 : Demo Continue Run 플래그 
			else {
				CMotionThread::Instance()->is_running_start_button = true;
			}
		}
		else if( result == IDNO ){

			if(tempNumCassette > 0)
			{
				for( int i = 0; i < tempNumCassette ; i++)
				{
					CMotionThread::Instance()->deleteCassette(0);
				}
			}

			CMotionThread::Instance()->selectContinue(false);

			int ret = dlg.DoModal();

			if(ret == IDOK){
				int numCst = dlg.m_Radio+1;

				CMotionThread::Instance()->loadCassete(numCst);

				InitCassetteLocationState();

				UpdateProgressBar();

				if(!CMotionThread::Instance()->doRun(strrun)){
					theApp.Message = strrun;
					M_dlg.DoModal();
				}
				// hccha. 04.29 : Demo Continue Run 플래그 
				else {
					CMotionThread::Instance()->is_running_start_button = true;
				}

			}						
		}
		else if( result == IDCANCEL ){


		}
	}
	else{

		if(tempNumCassette > 0)
		{
			for( int i = 0; i < tempNumCassette ; i++)
			{
				CMotionThread::Instance()->deleteCassette(0);
			}
		}

		CMotionThread::Instance()->selectContinue(false);
		
		int ret = dlg.DoModal();
		if(ret == IDOK){
			int numCst = dlg.m_Radio+1;

			CMotionThread::Instance()->loadCassete(numCst);

			InitCassetteLocationState();

			UpdateProgressBar();

			if(!CMotionThread::Instance()->doRun(strrun)){
				theApp.Message = strrun;
				M_dlg.DoModal();
			}
			// hccha. 04.29: Demo Continue Run 플래그  
			else {
				CMotionThread::Instance()->is_running_start_button = true;
			}

		}		
	}

	return 0;
}

LRESULT COperGui2Dlg::OnStopBtn(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Stop Button Click"));
	CString strstop;
	CMessageDlg dlg;

	if(!CMotionThread::Instance()->doStop(strstop)){
		theApp.Message = strstop;
		dlg.DoModal();
	}
	// hccha. 04.29: Demo Continue Run 플래그  
	CMotionThread::Instance()->is_running_start_button = false;

	return 0;
}

LRESULT COperGui2Dlg::OnStopBlinkBtn(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("StopBlink Button Click"));
	CString strstop;
	CMessageDlg dlg;

	if(!CMotionThread::Instance()->doStop(strstop)){
		theApp.Message = strstop;
		dlg.DoModal();
	}
	return 0;
}

LRESULT COperGui2Dlg::OnResetBtn(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Reset Button Click"));
	CString errReset;
	CMessageDlg dlg;

	if(!CMotionThread::Instance()->doErrorReset(errReset))
	{
		theApp.Message = errReset;
		dlg.DoModal();
	}
	return 0;
}

LRESULT COperGui2Dlg::OnPauseBtn(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Pause Button Click"));
	CString strpause;
	CMessageDlg dlg;

	if(!CMotionThread::Instance()->doPause(strpause)){
		theApp.Message = strpause;
		dlg.DoModal();
	}
	return 0;
}

LRESULT COperGui2Dlg::OnObackBtn(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Back Button Click"));
	::SendMessage(GetParent()->GetSafeHwnd(), WM_OBACK, 0, 0);
	return 0;
}

LRESULT COperGui2Dlg::OnWaterSupplyBtn(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("WaterSupply Button Click"));
//	::SendMessage(GetParent()->GetSafeHwnd(), WM_WATERSUPPLYBTN, 0, 0);
	
//	theApp.pMotionCtrl->OperSol( e2(WaterOneSupply), 1, true );
//	theApp.pMotionCtrl->OperSol( e2(WaterTwoSupply), 1, true );

	CMotionThread::Instance()->OpenWaterSol();


	theApp.pBitmapWnd[WATERSUPPLYBTN]->ShowWindow(false);
	theApp.pBitmapWnd[WATERCLOSEBTN]->ShowWindow(true);
	return 0;
}

LRESULT COperGui2Dlg::OnWaterCloseBtn(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("WaterClose Button Click"));
//	theApp.pMotionCtrl->OperSol( e2(WaterSolValve), 1, true );

//	theApp.pMotionCtrl->OperSol( e2(WaterOneSupply), 1, false );
//	theApp.pMotionCtrl->OperSol( e2(WaterTwoSupply), 1, false );

	CMotionThread::Instance()->CloseWaterSol();

	theApp.pBitmapWnd[WATERSUPPLYBTN]->ShowWindow(true);
	theApp.pBitmapWnd[WATERCLOSEBTN]->ShowWindow(false);
	return 0;
}


LRESULT COperGui2Dlg::OnRecipeLayoutChangeBtn(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("RecipeLayoutChange Button Click"));

	// 0. if Recipe DB or Layout DB is Empty, Show Message and Leave this Method.
	CString tempMsgStr(_T(""));
	CMessageDlg dlg;

	int numRecipe = theApp.m_pRecipeMgr->GetMaxCount();
	if( numRecipe <= 0 )
	{
		tempMsgStr.Format(_T("Recipe DB is empty.\n Please save at least one recipe."));
		theApp.Message = tempMsgStr;

		dlg.DoModal();
		dlg.DestroyWindow();

		return 0;
	}
	int numLayout = theApp.m_pLayoutMgr->GetMaxCount();
	if( numLayout <= 0 )
	{
		tempMsgStr.Format(_T("Layout DB is empty.\n Please save at least one layout."));
		theApp.Message = tempMsgStr;

		dlg.DoModal();
		dlg.DestroyWindow();

		return 0;
	}

	CRecipeLayoutChangeDlg RecipeLayoutChangeDlg;

	int ret = RecipeLayoutChangeDlg.DoModal();

	if(ret == IDOK)
	{
		// CRecipeLayoutChangeDlg::OnBnClickedOk()에서
		// theApp.strRcp = pRcpName[RecipeListIndex];
		// theApp.strLay = pLayName[LayoutListIndex]; 했음. DB내용만 바꾸기만 함.

		m_pRecipeMgr->ChangeMatchedLayout(theApp.strRcp, theApp.strLay);

//		InitCassetteLocationState();
		UpdateSolName();
		::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);
		theApp.LayNameIndex_ = 0;
		::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 3, 0);

		
	}
	else
	{
	}

//	::SendMessage(GetParent()->GetSafeHwnd(), WM_RECIPELAYOUTCHANGEBTN, 0, 0);
	return 0;
}

LRESULT COperGui2Dlg::OnSettingsBtn(WPARAM wparam, LPARAM lparam)
{
	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Settings Button Click"));
	::SendMessage(GetParent()->GetSafeHwnd(), WM_SETTINGSBTN, 0, 0);

	theApp.m_pLayoutMgr->ReadLayout(theApp.m_pLayout, theApp.strLay);
	theApp.ConvertLayout();
	::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);
	return 0;
}

