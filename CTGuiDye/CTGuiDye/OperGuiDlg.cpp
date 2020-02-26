// OperGuiDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "OperGuiDlg.h"
#include "CTGuiDyeDlg.h"


// COperGuiDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(COperGuiDlg, CDialogListPage)

COperGuiDlg::COperGuiDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(COperGuiDlg::IDD, pParent)
{
	pOperGuiWnd_ = NULL;
}

COperGuiDlg::~COperGuiDlg()
{
}

void COperGuiDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
}

void COperGuiDlg::StartPageWork()
{
	SetTimer(1, 250, NULL);
}

void COperGuiDlg::StopPageWork()
{
	KillTimer(1);
}

BEGIN_MESSAGE_MAP(COperGuiDlg, CDialogListPage)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_WM_TIMER()
END_MESSAGE_MAP()


// COperGuiDlg 메시지 처리기입니다.

BOOL COperGuiDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	initOperWnd();
	initBathDraw();
	initGuideLineDraw();
	//initCassetteDraw();
	pOperGuiWnd_->StageNumber();
		
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void COperGuiDlg::OnDestroy()
{
	CDialogListPage::OnDestroy();

	deleteOperWnd();
}


HBRUSH COperGuiDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogListPage::OnCtlColor(pDC, pWnd, nCtlColor);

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

void COperGuiDlg::initOperWnd()
{
	CRect rect;

	rect = CMfcHelper::GetControlRect(this, IDC_STATIC_OPERDISPLAY , TRUE);

	pOperGuiWnd_ = new COperGuiWnd;
	pOperGuiWnd_->Create(this, rect);
}

void COperGuiDlg::deleteOperWnd()
{
	if(pOperGuiWnd_)
	{
		pOperGuiWnd_->DestroyWindow();
		delete pOperGuiWnd_;
		pOperGuiWnd_ = NULL;
	}

}

void COperGuiDlg::initBathDraw()
{
	for(int x=0; x<NUMBER_OF_X; x++){
		for(int y=0; y<NUMBER_OF_Y; y++){
			pOperGuiWnd_->BathDraw(x, y);
		}
	}
}

void COperGuiDlg::initGuideLineDraw()
{
	for(int x=0; x<NUMBER_OF_X; x++){
		for(int y=0; y<NUMBER_OF_Y; y++){
			pOperGuiWnd_->GuideLineDraw(x, y);
		}
	}
}

void COperGuiDlg::initSolNameDispaly()
{
	for(int x=0; x<NUMBER_OF_X; x++){
		for(int y=0; y<NUMBER_OF_Y; y++){
			pOperGuiWnd_->SolNameDisplay(x, y);
		}
	}
}

void COperGuiDlg::initCassetteDraw()
{
	int numcst = SharedMem::Instance()->GetRunningInfo()->NumCassete;
	for(int i=0; i<numcst; i++)
	{	
		int pos1 = CCasseteManager::Instance()->GetCassete(i)->pos[0];
		int pos2 = CCasseteManager::Instance()->GetCassete(i)->pos[1];
		pOperGuiWnd_->CassetteDraw(pos1, pos2);//, FALSE);	
	}
}

void COperGuiDlg::EraseOperWnd()
{
	initBathDraw();
	initGuideLineDraw();
	initSolNameDispaly();
	pOperGuiWnd_->StageNumber();
}

void COperGuiDlg::EraseCassette(int pos1, int pos2)
{
	pOperGuiWnd_->BathDraw(pos1, pos2);//, FALSE);
	pOperGuiWnd_->GuideLineDraw(pos1, pos2);//, FALSE);
	initSolNameDispaly();
	pOperGuiWnd_->StageNumber();
}

void COperGuiDlg::OnTimer(UINT_PTR nIDEvent)
{
	LayoutStr = theApp.strLay;

	static int CassettePos[20][2] =  {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
									  -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
	static int PreState[6][4] = { -1, -1, -1, -1,
									-1, -1, -1, -1,
									-1, -1, -1, -1,
									-1, -1, -1, -1,
									-1, -1, -1, -1,
									-1, -1, -1, -1 }; 

	if(nIDEvent == 1){
		KillTimer(1);

		if(preSolName != LayoutStr){
			EraseOperWnd();
			preSolName = LayoutStr;
			initSolNameDispaly();
		}

		for(int i=0; i<SharedMem::Instance()->GetRunningInfo()->NumCassete; i++)
		{	
			int numcst = SharedMem::Instance()->GetRunningInfo()->NumCassete;
			if(CassettePos[i][0] != CCasseteManager::Instance()->GetCassete(i)->pos[0] || CassettePos[i][1] != CCasseteManager::Instance()->GetCassete(i)->pos[1]) 
			{
 				EraseCassette(CassettePos[i][0], CassettePos[i][1]);
				CassettePos[i][0] = CCasseteManager::Instance()->GetCassete(i)->pos[0];
				CassettePos[i][1] = CCasseteManager::Instance()->GetCassete(i)->pos[1];
				pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1]);//, TRUE);	
			}
			else{
				pOperGuiWnd_->CassetteDraw(CassettePos[i][0], CassettePos[i][1]);
			}
		}

		if( IsWindowVisible() ){
			SetTimer(1, 250, NULL);
		}
	}

	CDialogListPage::OnTimer(nIDEvent);
}
