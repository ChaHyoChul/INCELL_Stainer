// ContinueDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "ContinueDlg.h"
#include "MessageDlg.h"

// CContinueDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CContinueDlg, CDialog)

CContinueDlg::CContinueDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CContinueDlg::IDD, pParent)
{
	m_nSelRack1 = 0;
	m_nSelRack2 = 0;

	dlgResult = 0;
}

CContinueDlg::~CContinueDlg()
{
}

void CContinueDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_CONTINUE_RACK1, m_Combo_Rack1);
	DDX_Control(pDX, IDC_COMBO_CONTINUE_RACK2, m_Combo_Rack2);
}


BEGIN_MESSAGE_MAP(CContinueDlg, CDialog)
		ON_WM_CTLCOLOR()
		ON_CBN_SELCHANGE(IDC_COMBO_CONTINUE_RACK2, &CContinueDlg::OnCbnSelchangeComboContinueRack2)
		ON_CBN_SELCHANGE(IDC_COMBO_CONTINUE_RACK1, &CContinueDlg::OnCbnSelchangeComboContinueRack1)
		ON_BN_CLICKED(IDNO, &CContinueDlg::OnBnClickedNo)
		ON_BN_CLICKED(IDOK, &CContinueDlg::OnBnClickedOk)
		ON_BN_CLICKED(IDCANCEL, &CContinueDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


HBRUSH CContinueDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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


BOOL CContinueDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	GetDlgItem(IDC_STATIC_CONTINUE_MESSAGE)->GetFont()->GetLogFont(&LogFont2);
	GetDlgItem(IDC_STATIC_CONTINUE_RACK1_TITLE)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_CONTINUE_RACK2_TITLE)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_COMBO_CONTINUE_RACK1)->GetFont()->GetLogFont(&LogComboFont);
	GetDlgItem(IDC_COMBO_CONTINUE_RACK2)->GetFont()->GetLogFont(&LogComboFont);
	GetDlgItem(IDOK)->GetFont()->GetLogFont(&LogFont2);
	GetDlgItem(IDNO)->GetFont()->GetLogFont(&LogFont2);
	GetDlgItem(IDCANCEL)->GetFont()->GetLogFont(&LogFont2);

	GetDlgItem(IDC_STATIC_CONTINUE_MESSAGE2)->GetFont()->GetLogFont(&LogMessage2Font);

	LogMessage2Font.lfWeight = 700;
	LogMessage2Font.lfHeight = 15;

	LogFont.lfWeight = 700;
	LogFont.lfHeight = 20;

	LogFont2.lfWeight = 700;
	LogFont2.lfHeight = 20;

	LogComboFont.lfWeight = 700;
	LogComboFont.lfHeight = 25;

	message2Font.CreateFontIndirect(&LogMessage2Font);
	font.CreateFontIndirect(&LogFont);
	font2.CreateFontIndirect(&LogFont2);
	comboFont.CreateFontIndirect(&LogComboFont);

	GetDlgItem(IDC_STATIC_CONTINUE_MESSAGE2)->SetFont(&message2Font);

	GetDlgItem(IDC_STATIC_CONTINUE_MESSAGE)->SetFont(&font2);
	GetDlgItem(IDC_STATIC_CONTINUE_RACK1_TITLE)->SetFont(&font);
	GetDlgItem(IDC_STATIC_CONTINUE_RACK2_TITLE)->SetFont(&font);
	GetDlgItem(IDC_COMBO_CONTINUE_RACK1)->SetFont(&comboFont);
	GetDlgItem(IDC_COMBO_CONTINUE_RACK2)->SetFont(&comboFont);
	GetDlgItem(IDOK)->SetFont(&font2);
	GetDlgItem(IDNO)->SetFont(&font2);
	GetDlgItem(IDCANCEL)->SetFont(&font2);

	m_nSelRack1 = 0;
	m_nSelRack2 = 0;

	dlgResult = 0;

	RecipeComboUpdate();

	CString Message = _T("There is previous work information.\nIf you want to continue,\nPlease choose step, stage and work.");

	CString Message2 = _T("Continue - Resume work with choosed information\nNew Start - Start work from the first\nCancel - Close this popup window");

	GetDlgItem(IDC_STATIC_CONTINUE_MESSAGE)->SetWindowTextW(Message);
	
	GetDlgItem(IDC_STATIC_CONTINUE_MESSAGE2)->SetWindowTextW(Message2);
	return TRUE;
}

void CContinueDlg::SetDropDownHeight(CComboBox* pMyComboBox, int itemsToShow)
{
  //Get rectangles
  CRect rctComboBox, rctDropDown;
  //Combo rect
  pMyComboBox->GetClientRect(&rctComboBox); 
  //DropDownList rect
  pMyComboBox->GetDroppedControlRect(&rctDropDown); 

  //Get Item height
  int itemHeight = pMyComboBox->GetItemHeight(-1); 
  //Converts coordinates
  pMyComboBox->GetParent()->ScreenToClient(&rctDropDown); 
  //Set height
  rctDropDown.bottom = rctDropDown.top + rctComboBox.Height() + itemHeight*itemsToShow; 
  //apply changes
  pMyComboBox->MoveWindow(&rctDropDown); 
}

void CContinueDlg::RecipeComboUpdate()       // Setup Recipe combobox update
{	
	CCasseteManager* tempCasMgr = CMotionThread::Instance()->CasMgr;

	m_Combo_Rack1.ResetContent();
	m_Combo_Rack2.ResetContent();

	CString LastRackState[2] = {_T(""),};

	CString tempContentsRack1_1(_T(""));
	CString tempContentsRack2_1(_T(""));

	CString tempContentsRack1_2(_T(""));
	CString tempContentsRack2_2(_T(""));


	tempCasMgr->readLastRackState(LastRackState);

	int tempRack1 = _ttoi(LastRackState[0]);
	int tempRack2 = _ttoi(LastRackState[1]);

	int stringInsertCount = 0;

	if( tempRack1 - 1 < 0)
	{
		tempContentsRack1_1.Format(_T("Step:%s Stage:%s Work:%s"), GetStepNumber(tempRack1), GetStageNumber(tempRack1), GetWorkName(tempRack1) );	
		tempContentsRack1_2.Format(_T("Step:%s Stage:%s Work:%s"), GetStepNumber(tempRack1+1), GetStageNumber(tempRack1+1), GetWorkName(tempRack1+1));
	}
	else
	{
		if( tempRack1 + 1 < SharedMem::Instance()->smRcp->nReceipe)
		{
			tempContentsRack1_1.Format(_T("Step:%s Stage:%s Work:%s"), GetStepNumber(tempRack1-1), GetStageNumber(tempRack1-1), GetWorkName(tempRack1-1) );	
			tempContentsRack1_2.Format(_T("Step:%s Stage:%s Work:%s"), GetStepNumber(tempRack1), GetStageNumber(tempRack1), GetWorkName(tempRack1));
		}
		else
		{
			tempContentsRack1_1.Format(_T("Step:%s Stage:%s Work:%s"), GetStepNumber(tempRack1-1), GetStageNumber(tempRack1-1), GetWorkName(tempRack1-1) );	
			tempContentsRack1_2.Format(_T("Step:%s Stage:%s Work:%s"), GetStepNumber(tempRack1), GetStageNumber(tempRack1), GetWorkName(tempRack1));
		}

	}

	if( tempRack2 - 1 < 0)
	{
		tempContentsRack2_1.Format(_T("Step:%s Stage:%s Work:%s"), GetStepNumber(tempRack2), GetStageNumber(tempRack2), GetWorkName(tempRack2));
		tempContentsRack2_2.Format(_T("Step:%s Stage:%s Work:%s"), GetStepNumber(tempRack2+1), GetStageNumber(tempRack2+1), GetWorkName(tempRack2+1));
	}
	else
	{
		if( tempRack2 + 1 < SharedMem::Instance()->smRcp->nReceipe)
		{
			tempContentsRack2_1.Format(_T("Step:%s Stage:%s Work:%s"), GetStepNumber(tempRack2-1), GetStageNumber(tempRack2-1), GetWorkName(tempRack2-1));
			tempContentsRack2_2.Format(_T("Step:%s Stage:%s Work:%s"), GetStepNumber(tempRack2), GetStageNumber(tempRack2), GetWorkName(tempRack2));
		}
		else
		{
			tempContentsRack2_1.Format(_T("Step:%s Stage:%s Work:%s"), GetStepNumber(tempRack2-1), GetStageNumber(tempRack2-1), GetWorkName(tempRack2-1));
			tempContentsRack2_2.Format(_T("Step:%s Stage:%s Work:%s"), GetStepNumber(tempRack2), GetStageNumber(tempRack2), GetWorkName(tempRack2));
		}
	}

	if(tempRack1 == 0)
	{
		m_Combo_Rack1.InsertString(0,_T("Delete(Not Started or Finished)"));
	}
	else
	{
		m_Combo_Rack1.InsertString(0,tempContentsRack1_1);
		m_Combo_Rack1.InsertString(1,tempContentsRack1_2);
		m_Combo_Rack1.InsertString(2,_T("Delete"));
	}


	if(tempRack2 == 0)
	{
		m_Combo_Rack2.InsertString(0,_T("Delete(Not Started or Finished)"));
	}
	else
	{
		m_Combo_Rack2.InsertString(0,tempContentsRack2_1);
		m_Combo_Rack2.InsertString(1,tempContentsRack2_2);
		m_Combo_Rack2.InsertString(2,_T("Delete"));
	}

	m_Combo_Rack1.SetCurSel(0);
	m_Combo_Rack2.SetCurSel(0);
}

CString CContinueDlg::GetWorkName(int order)
{
	CCasseteManager* tempCasMgr = CMotionThread::Instance()->CasMgr;

	CString WorkName(_T(""));

	if(tempCasMgr->rcps->receipes[order].rType == DipAndOut){			
		WorkName = _T("DipAndOut");
	}
	else if(tempCasMgr->rcps->receipes[order].rType == DipAndOut_Gauze){			
		WorkName = _T("Gauze");
	}
	else if(tempCasMgr->rcps->receipes[order].rType == Dip){
		WorkName = _T("Dips");
	}
	else if(tempCasMgr->rcps->receipes[order].rType == Wait){
		WorkName = _T("Wait");
	}
	else if(tempCasMgr->rcps->receipes[order].rType == Finish){
		WorkName = _T("Finish");
	}
	else if(tempCasMgr->rcps->receipes[order].rType == Load_Dip){
		WorkName = _T("LoadDip");
	}

	return WorkName;
}

CString CContinueDlg::GetStepNumber(int order)
{
	CCasseteManager* tempCasMgr = CMotionThread::Instance()->CasMgr;

	CString stepNum(_T(""));

	stepNum.Format(_T("%d"), tempCasMgr->rcps->receipes[order].step);

	return stepNum;
}

CString CContinueDlg::GetStageNumber(int order)
{
	CCasseteManager* tempCasMgr = CMotionThread::Instance()->CasMgr;

	CString stageNum(_T(""));

	int Xpos = tempCasMgr->rcps->receipes[order].Pos[X_Axis];
	int Ypos = tempCasMgr->rcps->receipes[order].Pos[Y_Axis];

	if( Ypos == 1)
	{
		stageNum.Format(_T("%d"), (Xpos+1));
	}
	else if(Ypos == 0)
	{
		stageNum.Format(_T("%d"), (20-Xpos));
	}

	return stageNum;
}

void CContinueDlg::OnCbnSelchangeComboContinueRack1()
{
	m_nSelRack1 = m_Combo_Rack1.GetCurSel();
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void CContinueDlg::OnCbnSelchangeComboContinueRack2()
{
	m_nSelRack2 = m_Combo_Rack2.GetCurSel();
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CContinueDlg::OnBnClickedNo()
{
	dlgResult = IDNO;
	OnOK();
}

void CContinueDlg::OnBnClickedOk()
{
	CCasseteManager* tempCasMgr = CMotionThread::Instance()->CasMgr;
	
	CMessageDlg dlg;

	CString LastRackState[2] = {_T(""),};

	tempCasMgr->readLastRackState(LastRackState);

	int tempRack1 = _ttoi(LastRackState[0]);
	int tempRack2 = _ttoi(LastRackState[1]);

	if(tempRack1 == 0)
	{
		m_nSelRack1 = 2;
	}

	if(tempRack2 == 0)
	{
		m_nSelRack2 = 2;
	}

	CString tempMsgStr(_T(""));
	
	if(m_nSelRack1 == 2 && m_nSelRack2 == 2 )
	{
		tempMsgStr.Format(_T("All cassettes are deleted. Can not start."));
		
		theApp.Message = tempMsgStr;

		dlg.DoModal();
	}
	else
	{
		dlgResult = IDOK;
		OnOK();
	}
}

void CContinueDlg::OnBnClickedCancel()
{
	dlgResult = IDCANCEL;
	OnCancel();
}

