// CTGuiDyeDlg.cpp : 구현 파일
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "CTGuiDyeDlg.h"

#include "TitleBarDlg.h"

#include "WorkMainDlg.h"
#include "ManualDlg.h"
#include "OperGui2Dlg.h"
#include "SetupIODlg.h"
#include "SetupTeachDlg.h"
#include "SetupRecipeDlg.h"
#include "SetupLayoutDlg.h"
#include "SetupSWDlg.h"

#include "MenuMainDlg.h"
#include "MenuManualDlg.h"
#include "MenuSetupDlg.h"

#include "MessageDlg.h"
#include "mmsystem.h"
#include <dbt.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CCTGuiDyeDlg 대화 상자

CCTGuiDyeDlg::CCTGuiDyeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCTGuiDyeDlg::IDD, pParent)
{
	theApp.m_ini = new XIni;
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CCTGuiDyeDlg::DoDataExchange(CDataExchange* pDX)
{
	delete theApp.m_ini;
	theApp.m_ini = NULL;
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CCTGuiDyeDlg, CDialog)
#if defined(_DEVICE_RESOLUTION_AWARE) && !defined(WIN32_PLATFORM_WFSP)
	ON_WM_SIZE()
#endif
	//}}AFX_MSG_MAP
	ON_WM_DEVICECHANGE()
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_TIMER()
	ON_MESSAGE(WM_MBACK,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnMBack)
	ON_MESSAGE(WM_OPER,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnOper)
	ON_MESSAGE(WM_MANUAL,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnManual)
	ON_MESSAGE(WM_SETUP,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnSetup)
	ON_MESSAGE(WM_OBACK,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnOBack)
	ON_MESSAGE(WM_SBACK,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnSBack)

	ON_MESSAGE(WM_TEACH,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnTeach)
	ON_MESSAGE(WM_IO,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnIO)
	ON_MESSAGE(WM_RECIPE,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnRecipe)
	ON_MESSAGE(WM_LAYOUT,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnLayout)
	ON_MESSAGE(WM_SW,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnSWConfig)
	ON_MESSAGE(WM_RCPLOAD,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnRcpload)
	ON_MESSAGE(WM_RCPUPDATE,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnRcpUpdate)
	ON_MESSAGE(WM_SPLASH,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::Onsplash)
	ON_MESSAGE(WM_LAYLOAD,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnLayload)
	ON_MESSAGE(WM_POS,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnPos)
	ON_MESSAGE(WM_POS2,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnPos2)
    ON_MESSAGE(WM_FINAL,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnFinal)
	ON_MESSAGE(WM_SOL,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnSol)
	ON_MESSAGE(WM_INPUTNAME,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnInputName)

	ON_MESSAGE(WM_EXIT,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnExit)

	ON_MESSAGE(WM_SETTINGSBTN,  (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CCTGuiDyeDlg::OnSettings)

END_MESSAGE_MAP()


// CCTGuiDyeDlg 메시지 처리기

BOOL CCTGuiDyeDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	
	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	initDlgMap();
	GetDlgItem(IDC_STATIC_OPER)->ShowWindow(SW_HIDE);

	SetTimer(1, 1000, NULL);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

#if defined(_DEVICE_RESOLUTION_AWARE) && !defined(WIN32_PLATFORM_WFSP)
void CCTGuiDyeDlg::OnSize(UINT /*nType*/, int /*cx*/, int /*cy*/)
{
	if (AfxIsDRAEnabled())
	{
		DRA::RelayoutDialog(
			AfxGetResourceHandle(), 
			this->m_hWnd, 
			DRA::GetDisplayMode() != DRA::Portrait ? 
			MAKEINTRESOURCE(IDD_CTGUIDYE_DIALOG_WIDE) : 
			MAKEINTRESOURCE(IDD_CTGUIDYE_DIALOG));
	}
}
#endif


void CCTGuiDyeDlg::OnDestroy()
{
	KillTimer(1);
	deleteDlgMap();
	CDialog::OnDestroy();
}

BOOL CCTGuiDyeDlg::OnDeviceChange(UINT nEventType, DWORD_PTR dwData)
{

	DEV_BROADCAST_HDR *pDevBroadcastHdr = (DEV_BROADCAST_HDR*)dwData;
	DEV_BROADCAST_PORT *pDevBroadcastPort = NULL;
	CString sStorage = _T("");

	CString str = _T("");

	switch(pDevBroadcastHdr->dbch_devicetype)
	{
		case DBT_DEVTYP_DEVNODE:
		break;
		case DBT_DEVTYP_OEM:
		break;
		case DBT_DEVTYP_PORT:
			pDevBroadcastPort = (DEV_BROADCAST_PORT*)dwData;
			sStorage = pDevBroadcastPort->dbcp_name;
		break;
		case DBT_DEVTYP_VOLUME:
			break;
	}

	switch(nEventType)
	{
		case DBT_DEVICEARRIVAL:
			str = _T("A device has been inserted and is now available.");
		break;
		case DBT_DEVICEREMOVECOMPLETE:
			str = _T("A request to remove a device has been canceled.");
		break;
	}

//	if(!str.IsEmpty()) MessageBox(str, _T("디바이스가 변경되었습니다."), MB_OK);

	return TRUE;
}

HBRUSH CCTGuiDyeDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialog::OnCtlColor(pDC, pWnd, nCtlColor);

		// Dialog 배경 흰색으로
	if (nCtlColor == CTLCOLOR_DLG) {
		return (HBRUSH)::GetStockObject(WHITE_BRUSH);
	}

	// Static Control 배경 흰색으로
	if(nCtlColor == CTLCOLOR_STATIC)
	{
		pDC->SetBkMode(TRANSPARENT);
		hbr = (HBRUSH)::GetStockObject(WHITE_BRUSH);
	}
	return hbr;
}

void CCTGuiDyeDlg::initDlgMap()
{
	CRect rect2, rect3, rect4;

	pDlgMap_ = new CDialogMap();

	if(pDlgMap_ == NULL)
	{
		return;
	}

	rect2 = CMfcHelper::GetControlRect(this, IDC_STATIC_WORK, TRUE);
	rect3 = CMfcHelper::GetControlRect(this, IDC_STATIC_MENU, TRUE);
	rect4 = CMfcHelper::GetControlRect(this, IDC_STATIC_OPER, TRUE);

	pDlgMap_->Initialize(this);

	pDlgMap_->AddDialog(_T("MainDlg"), RUNTIME_CLASS(CWorkMainDlg), IDD_WORK_MAIN, rect2);
	pDlgMap_->AddDialog(_T("OperGui"), RUNTIME_CLASS(COperGui2Dlg), IDD_OPER2_DLG, rect4);
	pDlgMap_->AddDialog(_T("Manual"), RUNTIME_CLASS(CManualDlg), IDD_MANUAL_DLG, rect2);
	pDlgMap_->AddDialog(_T("SetupTeach"), RUNTIME_CLASS(CSetupTeachDlg), IDD_SETUP_TEACHDLG, rect2);
	pDlgMap_->AddDialog(_T("SetupIO"), RUNTIME_CLASS(CSetupIODlg), IDD_SETUP_IODLG, rect2);
	pDlgMap_->AddDialog(_T("SetupRecipe"), RUNTIME_CLASS(CSetupRecipeDlg), IDD_SETUP_RECIPEDLG, rect2);
	pDlgMap_->AddDialog(_T("SetupLayout"), RUNTIME_CLASS(CSetupLayoutDlg), IDD_SETUP_LAYOUTDLG, rect2);
	pDlgMap_->AddDialog(_T("SetupSW"), RUNTIME_CLASS(CSetupSWDlg), IDD_SETUP_SWDLG, rect2);

	pDlgMap_->AddDialog(_T("MenuMain"), RUNTIME_CLASS(CMenuMainDlg), IDD_MENUMAIN_DLG, rect3);
//	pDlgMap_->AddDialog(_T("MenuOper"), RUNTIME_CLASS(CMenuOperDlg), IDD_MENUOPER_DLG, rect3);
	pDlgMap_->AddDialog(_T("MenuSetup"), RUNTIME_CLASS(CMenuSetupDlg), IDD_MENUSETUP_DLG, rect3);
	pDlgMap_->AddDialog(_T("MenuManual"), RUNTIME_CLASS(CMenuManualDlg), IDD_MENUMANUAL_DLG, rect3);

	pDlgMap_->Show(_T("OperGui"));
	pDlgMap_->Show(_T("MenuOper"));
}

void CCTGuiDyeDlg::deleteDlgMap()
{
	if(pDlgMap_)
	{
		pDlgMap_->Destroy();
		delete pDlgMap_;
		pDlgMap_ = NULL;
	}
}
LRESULT CCTGuiDyeDlg::OnExit(WPARAM wparam, LPARAM lparam)
{
	CDialog::OnOK();
	return 0;
}
LRESULT CCTGuiDyeDlg::OnMBack(WPARAM wparam, LPARAM lparam)
{
	if(pDlgMap_)
	{
		pDlgMap_->HideAll();
		//pDlgMap_->Show(_T("MainDlg"));
		//pDlgMap_->Show(_T("MenuMain"));
		pDlgMap_->Show(_T("OperGui"));
	}
	return 0;
}

LRESULT CCTGuiDyeDlg::OnManual(WPARAM wparam, LPARAM lparam)
{
	if(pDlgMap_)
	{
		pDlgMap_->HideAll();
		pDlgMap_->Show(_T("Manual"));
		pDlgMap_->Show(_T("MenuManual"));
	}
	return 0;
}

LRESULT CCTGuiDyeDlg::OnOper(WPARAM wparam, LPARAM lparam)
{
	if(pDlgMap_)
	{
		pDlgMap_->HideAll();
		pDlgMap_->Show(_T("OperGui"));
		//pDlgMap_->Show(_T("MenuOper"));
	}

	GetDlgItem(IDC_STATIC_OPER)->ShowWindow(SW_SHOW);
	return 0;
}

LRESULT CCTGuiDyeDlg::OnSetup(WPARAM wparam, LPARAM lparam)
{
	if(pDlgMap_)
	{
		pDlgMap_->HideAll();
		pDlgMap_->Show(_T("SetupTeach"));
		pDlgMap_->Show(_T("MenuSetup"));
	}
	return 0;
}

LRESULT CCTGuiDyeDlg::OnOBack(WPARAM wparam, LPARAM lparam)
{
	if(pDlgMap_)
	{
		pDlgMap_->HideAll();
//		pDlgMap_->Show(_T("MainDlg"));
//		pDlgMap_->Show(_T("MenuMain"));
		pDlgMap_->Show(_T("OperGui"));
	}
	return 0;
}

LRESULT CCTGuiDyeDlg::OnSBack(WPARAM wparam, LPARAM lparam)
{
	if(pDlgMap_)
	{
		pDlgMap_->HideAll();
		//pDlgMap_->Show(_T("TitleBar"));
		//pDlgMap_->Show(_T("MainDlg"));
		//pDlgMap_->Show(_T("MenuMain"));
		pDlgMap_->Show(_T("OperGui"));
	}
	return 0;
}

LRESULT CCTGuiDyeDlg::OnTeach(WPARAM wparam, LPARAM lparam)
{
	if(pDlgMap_)
	{
		pDlgMap_->HideAll();
		pDlgMap_->Show(_T("TitleBar"));
		pDlgMap_->Show(_T("SetupTeach"));
		pDlgMap_->Show(_T("MenuSetup"));
	}
	return 0;
}

LRESULT CCTGuiDyeDlg::OnIO(WPARAM wparam, LPARAM lparam)
{
	if(pDlgMap_)
	{
		pDlgMap_->HideAll();
		pDlgMap_->Show(_T("TitleBar"));
		pDlgMap_->Show(_T("SetupIO"));
		pDlgMap_->Show(_T("MenuSetup"));
	}
	return 0;
}

LRESULT CCTGuiDyeDlg::OnRecipe(WPARAM wparam, LPARAM lparam)
{
	if(pDlgMap_)
	{
		pDlgMap_->HideAll();
		pDlgMap_->Show(_T("TitleBar"));
		pDlgMap_->Show(_T("SetupRecipe"));
		pDlgMap_->Show(_T("MenuSetup"));

		((CSetupRecipeDlg*)pDlgMap_->GetDialog(_T("SetupRecipe")))->initStageDraw();
		((CSetupRecipeDlg*)pDlgMap_->GetDialog(_T("SetupRecipe")))->LayoutNameUpdate();
	}
	return 0;
}

LRESULT CCTGuiDyeDlg::OnLayout(WPARAM wparam, LPARAM lparam)
{
	if(pDlgMap_)
	{
		pDlgMap_->HideAll();
		pDlgMap_->Show(_T("TitleBar"));
		pDlgMap_->Show(_T("SetupLayout"));
		pDlgMap_->Show(_T("MenuSetup"));
	}
	return 0;
}

LRESULT CCTGuiDyeDlg::OnSWConfig(WPARAM wparam, LPARAM lparam)
{
	if(pDlgMap_)
	{
		pDlgMap_->HideAll();
		pDlgMap_->Show(_T("TitleBar"));
		pDlgMap_->Show(_T("SetupSW"));
		pDlgMap_->Show(_T("MenuSetup"));
	}
	return 0;
}

LRESULT CCTGuiDyeDlg::OnRcpload(WPARAM wparam, LPARAM lparam)
{
	((CSetupRecipeDlg*)pDlgMap_->GetDialog(_T("SetupRecipe")))->RecipeLoad(theApp.strRcp);
	((CSetupRecipeDlg*)pDlgMap_->GetDialog(_T("SetupRecipe")))->RecipeNameUpdate();
	( (COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->RecipeNameUpdate();

	theApp.LastRcpLayNameSave();
	return 0;
}

LRESULT CCTGuiDyeDlg::OnLayload(WPARAM wparam, LPARAM lparam)
{
	try
	{
	// Save
		if(theApp.LayNameIndex_ == 1){
			((CSetupLayoutDlg*)pDlgMap_->GetDialog(_T("SetupLayout")))->initLayout(theApp.SaveLayName_);
			
			((COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->LayoutNameUpdate();
		}
		// delete
		else if(theApp.LayNameIndex_ == 2){
			((CSetupLayoutDlg*)pDlgMap_->GetDialog(_T("SetupLayout")))->OnBnClickedBtnLaydel();
			((CSetupLayoutDlg*)pDlgMap_->GetDialog(_T("SetupLayout")))->deleteLayName();
		}
		else if((int)wparam == 3 || theApp.LayNameIndex_ == 3){

			((COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->GetMatchedLayoutName();

			theApp.m_pLayoutMgr->ReadLayout(theApp.m_pLayout, theApp.strLay);

			((CSetupLayoutDlg*)pDlgMap_->GetDialog(_T("SetupLayout")))->initLayout(theApp.strLay);

			((COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->UpdateSolName();

			((COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->LayoutNameUpdate();

			((COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->RecipeComboUpdate();
		}
		// init
		else{
			((CSetupLayoutDlg*)pDlgMap_->GetDialog(_T("SetupLayout")))->initLayout(theApp.strLay);
			((COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->UpdateSolName();

		}
	}
	catch(CException& e)
	{
		OutputDebugString(L"Exception Error");
	}



	return 0;
}
LRESULT CCTGuiDyeDlg::OnRcpUpdate(WPARAM wparam, LPARAM lparam)
{
	( (COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->RecipeComboUpdate();
	if(theApp.RcpNameIndex_ == 1){
		( (CSetupRecipeDlg*)pDlgMap_->GetDialog(_T("SetupRecipe")) )->RecipeLoad(theApp.strRcp);
	}
	else{
		( (CSetupRecipeDlg*)pDlgMap_->GetDialog(_T("SetupRecipe")) )->RecipeLoad(_T(""));
		( (COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->deleteRcpName();

	}

	( (COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->RecipeNameUpdate();

	return 0;
}


LRESULT CCTGuiDyeDlg::Onsplash(WPARAM wparam, LPARAM lparam)
{

	((COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->RecipeComboUpdate();
	((COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->GetMatchedLayoutName();

	theApp.m_pLayoutMgr->ReadLayout(theApp.m_pLayout, theApp.strLay);
	theApp.ConvertLayout();

//	((CSetupLayoutDlg*)pDlgMap_->GetDialog(_T("SetupLayout")))->initLayout(theApp.strLay);
	((COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->UpdateSolName();
	((COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->LayoutNameUpdate();

	CMotionThread::Instance()->setparenthwnd(GetSafeHwnd());
	( (CSetupTeachDlg*)pDlgMap_->GetDialog(_T("SetupTeach")) )->setparenthwnd(GetSafeHwnd());


	( (CSetupRecipeDlg*)pDlgMap_->GetDialog(_T("SetupRecipe")) )->RecipeComboUpdate();
	( (CSetupRecipeDlg*)pDlgMap_->GetDialog(_T("SetupRecipe")) )->RecipeLoad(theApp.strRcp);
	( (CSetupRecipeDlg*)pDlgMap_->GetDialog(_T("SetupRecipe")) )->initStageDraw();
	( (CSetupRecipeDlg*)pDlgMap_->GetDialog(_T("SetupRecipe")) )->LayoutNameUpdate();

	( (CSetupLayoutDlg*)pDlgMap_->GetDialog(_T("SetupLayout")) )->LayoutComboUpdate();
	( (CSetupLayoutDlg*)pDlgMap_->GetDialog(_T("SetupLayout")) )->initLayout();
	return 0;
}

LRESULT CCTGuiDyeDlg::OnPos(WPARAM wparam, LPARAM lparam)
{
	int pos1, pos2;
	pos1 = _wtoi( theApp.Pos1 );
	pos2 = _wtoi( theApp.Pos2 );

	( (COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->EraseCassette( pos1, pos2 );

	return 0;
}

LRESULT CCTGuiDyeDlg::OnPos2(WPARAM wparam, LPARAM lparam)
{
	int pos1, pos2;
	pos1 = (int)wparam;
	pos2 = (int)lparam;

	( (COperGui2Dlg*)pDlgMap_->GetDialog(_T("OperGui")) )->EraseCassette( pos1, pos2 );

	return 0;
}

LRESULT CCTGuiDyeDlg::OnInputName(WPARAM wparam, LPARAM lparam)
{
	if(theApp.KeyboardIndex_ == 1){
		( (CSetupLayoutDlg*)pDlgMap_->GetDialog(_T("SetupLayout")) )->inputName();
	}
	else if(theApp.KeyboardIndex_ == 2){
		( (CSetupRecipeDlg*)pDlgMap_->GetDialog(_T("SetupRecipe")) )->inputName();
	}
	else if(theApp.KeyboardIndex_ == 3){
		( (CSetupLayoutDlg*)pDlgMap_->GetDialog(_T("SetupLayout")) )->inputLayout();
	}

	return 0;
}


LRESULT CCTGuiDyeDlg::OnFinal(WPARAM wparam, LPARAM lparam)
{
	
	CMessageDlg dlg;
	
	if(wparam == 1){
		theApp.Message = theApp.m_ini->GetStr(_T("IDD_OPER2_DLG"), _T("IDC_STATIC_MESSAGE"), _T(""));
		sndPlaySound(_T("\\SD Card\\wav\\beep-09.wav"), SND_LOOP);
		int ret = dlg.DoModal();
		sndPlaySound(NULL, SND_ASYNC);
	}
	else if(wparam == 2){
		theApp.Message = _T("008 : Limit sensor error");
		if(theApp.isLimit_ == true){
			int ret = dlg.DoModal();
			theApp.isLimit_ = false;
		}
	}
	else if(wparam == 3){
		// hccha.22.04.30 
		// 아래 코드를 수정해서, 계속 실행하도록 해 본다 
		theApp.Message = CMotionThread::Instance()->CMessage;
		sndPlaySound(_T("\\SD Card\\wav\\beep-09.wav"), SND_LOOP);
		int ret = dlg.DoModal();
		sndPlaySound(NULL, SND_ASYNC);

// 		if (CMotionThread::Instance()->DemoMode == true && 
// 			CMotionThread::Instance()->DemoContinueMode == true && 
// 			CMotionThread::Instance()->is_running_start_button == true) 
// 		{
// 			CCasseteManager* tempCasMgr = CMotionThread::Instance()->CasMgr;
// 			int tempNumCassette = tempCasMgr->no_cassete;
// 			if(tempNumCassette > 0)
// 			{
// 				for( int i = 0; i < tempNumCassette ; i++)
// 				{
// 					CMotionThread::Instance()->deleteCassette(0);
// 				}
// 			}
// 			CMotionThread::Instance()->selectContinue(false);
// 			CMotionThread::Instance()->loadCassete(1);
// 
// 			CString strrun;
// 			if(!CMotionThread::Instance()->doRun(strrun)) {
// 				// AfxMessageBox(strrun, MB_OK);
// 			}
// 		}
// 		else {
// 			theApp.Message = CMotionThread::Instance()->CMessage;
// 			sndPlaySound(_T("\\SD Card\\wav\\beep-09.wav"), SND_LOOP);
// 			int ret = dlg.DoModal();
// 			sndPlaySound(NULL, SND_ASYNC);
// 		}
	}
	else{
		theApp.Message = CMotionThread::Instance()->CMessage;
		int ret = dlg.DoModal();
	}
	return 0;
}

LRESULT CCTGuiDyeDlg::OnSol(WPARAM wparam, LPARAM lparam)
{
	if(wparam == 1)
	{
		CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("WaterSupply Open"));
		theApp.pBitmapWnd[WATERSUPPLYBTN]->ShowWindow(false);
		theApp.pBitmapWnd[WATERCLOSEBTN]->ShowWindow(true);
	}
	else if(wparam == 2)
	{
		CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("WaterSupply Close"));
		theApp.pBitmapWnd[WATERSUPPLYBTN]->ShowWindow(true);
		theApp.pBitmapWnd[WATERCLOSEBTN]->ShowWindow(false);
	}

	return 0;
}


LRESULT CCTGuiDyeDlg::OnSettings(WPARAM wparam, LPARAM lparam)
{
	if(pDlgMap_)
	{
		pDlgMap_->HideAll();
		pDlgMap_->Show(_T("TitleBar"));
		pDlgMap_->Show(_T("SetupRecipe"));
		pDlgMap_->Show(_T("MenuSetup"));
	}
	return 0;
}



void CCTGuiDyeDlg::TimerCount()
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


	// 	if( sCount == 10 ){
	// 		theApp.shmem->smRunInfo.trayState[1] = TRAY_COMPLETE;
	// 	} else if( sCount == 15 ){
	// 		theApp.shmem->smRunInfo.trayState[2] = TRAY_RUN;
	// 	} else if( sCount == 20 ){
	// 		theApp.shmem->smRunInfo.trayState[2] = TRAY_COMPLETE;
	// 	} else if( sCount == 25 ){
	// 		theApp.shmem->smRunInfo.trayState[3] = TRAY_RUN;
	// 	}

}
void CCTGuiDyeDlg::OnTimer(UINT_PTR nIDEvent)
{
	if(nIDEvent ==1){
		if(SharedMem::Instance()->isRunning)
		{
			TimerCount();
		}
	}
	
	CDialog::OnTimer(nIDEvent);
}

