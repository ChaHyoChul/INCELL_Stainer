// OperSetupDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "OperSetupDlg.h"


// COperSetupDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(COperSetupDlg, CDialog)

COperSetupDlg::COperSetupDlg(CWnd* pParent /*=NULL*/)
	: CDialog(COperSetupDlg::IDD, pParent)
{
	m_pRecipeMgrE = theApp.m_pRecipeMgr;
	
	m_shmem_e = SharedMem::Instance();	
	theApp.m_ini = new XIni;
}

COperSetupDlg::~COperSetupDlg()
{
	//delete m_pRecipeMgrE;
	font.DeleteObject();	
	sFont.DeleteObject();


	delete theApp.m_ini;
	theApp.m_ini = NULL;
}

void COperSetupDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_EDIT, m_List_Edit);
	DDX_Control(pDX, IDC_STATIC_DISPLAY, m_Static_Display);
	DDX_Control(pDX, IDC_SPIN1, m_Spin_con);
}


BEGIN_MESSAGE_MAP(COperSetupDlg, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_EXITE, &COperSetupDlg::OnBnClickedButtonExite)
	ON_BN_CLICKED(IDC_BUTTON_OK, &COperSetupDlg::OnBnClickedButtonOk)
	ON_BN_CLICKED(IDC_BUTTON_CANCEL, &COperSetupDlg::OnBnClickedButtonCancel)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_EDIT, &COperSetupDlg::OnNMDblclkListEdit)
	ON_NOTIFY(NM_CLICK, IDC_LIST_EDIT, &COperSetupDlg::OnNMClickListEdit)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN1, &COperSetupDlg::OnDeltaposSpin1)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// COperSetupDlg 메시지 처리기입니다.

BOOL COperSetupDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	InsertHeaderItemData();
	RecipeLoad(theApp.strRcp);
	m_Spin_con.MoveWindow(CRect(280, 93, 375, 210), TRUE);
	m_Spin_con.SetRange(0, 10000);

	GetDlgItem(IDC_BUTTON_OK)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_CANCEL)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BUTTON_EXITE)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_DISPLAY)->GetFont()->GetLogFont(&sLogFont);

	LogFont.lfWeight = 700;
	LogFont.lfHeight = 17;
	sLogFont.lfWeight = 800;
	sLogFont.lfHeight = 65;

	font.CreateFontIndirect(&LogFont);
	sFont.CreateFontIndirect(&sLogFont);

	GetDlgItem(IDC_BUTTON_OK)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_CANCEL)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_EXITE)->SetFont(&font);
	GetDlgItem(IDC_STATIC_DISPLAY)->SetFont(&sFont);

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void COperSetupDlg::InsertHeaderItemData()
{
	CRect rect;
	CImageList m_image;

	m_List_Edit.DeleteAllItems();

	m_image.Create(1,30,ILC_COLORDDB,1,0);    
	m_List_Edit.SetImageList(&m_image,LVSIL_SMALL);  // Row size
	m_List_Edit.SetExtendedStyle (LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_List_Edit.GetClientRect(&rect);

	HFONT hNewFont;     
	hNewFont=CreateFont( 17,0,0,0,FW_BOLD,0,0,0,HANGEUL_CHARSET,3,2,1, VARIABLE_PITCH | FF_MODERN,_T("Arial"));
	//hNewFont=CreateFont( 17,0,0,0,0,0,0,0,HANGEUL_CHARSET,3,2,1, VARIABLE_PITCH | FF_MODERN,_T("Arial"));
	m_List_Edit.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);

	m_List_Edit.InsertColumn(0,_T(""),LVCFMT_CENTER,0,-1);
	m_List_Edit.InsertColumn(1,_T("Step"),LVCFMT_CENTER,52,-1);
	m_List_Edit.InsertColumn(2,_T("Stage"),LVCFMT_CENTER,58,-1);
	m_List_Edit.InsertColumn(3,_T("Work Type"),LVCFMT_CENTER,130,-1);
	m_List_Edit.InsertColumn(4,_T("Work"),LVCFMT_CENTER,52,-1);
	m_List_Edit.InsertColumn(5,_T("Unit"),LVCFMT_CENTER,52,-1);

	MultiLangText();
}

void COperSetupDlg::MultiLangText()
{
	if(theApp.LanguageSelect == ENG){
		theApp.m_ini->Open(INI_ENGLISH_PATH);
	}
	else if(theApp.LanguageSelect == CHN){
		theApp.m_ini->Open(INI_CHINESE_PATH);
	}
// 	CStatic* pStatic;
// 	CButton* pButton;

	// 	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_NUMCST"), _T("IDD_DIALOG_NUMCST"), _T(""));
	// 	pDlg = (CDialog*)GetDlgItem(IDD_DIALOG_NUMCST);
	// 	pDlg->SetWindowText(chn);

	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_RCPEDIT"), _T("IDD_DIALOG_RCPEDIT"), _T(""));
	this->SetWindowText(chn);

	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_RCPEDIT"), _T("RCPIDOK"), _T(""));
	GetDlgItem(IDC_BUTTON_OK)->SetWindowText(chn);
// 	pButton =(CButton*)GetDlgItem(IDC_BUTTON_OK);
// 	pButton->SetWindowText(chn);

	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_RCPEDIT"), _T("RCPIDCANCEL"), _T(""));
	GetDlgItem(IDC_BUTTON_CANCEL)->SetWindowText(chn);
// 	pButton =(CButton*)GetDlgItem(IDC_BUTTON_CANCEL);
// 	pButton->SetWindowText(chn);

	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_RCPEDIT"), _T("IDC_BUTTON_EXIT"), _T(""));
	GetDlgItem(IDC_BUTTON_EXITE)->SetWindowText(chn);
// 	pButton =(CButton*)GetDlgItem(IDC_BUTTON_EXITE);
// 	pButton->SetWindowText(chn);


	// 	chn = theApp.m_ini->GetStr(_T("IDD_DIALOG_RCPEDIT"), _T("IDD_DIALOG_NUMCST"), _T(""));
	// 	pStatic = (CStatic*)GetDlgItem(IDC_STATIC_DISPLAY);
	// 	pStatic->SetWindowText(chn);

}


void COperSetupDlg::OnBnClickedButtonExite()
{
	OnOK();
}

void COperSetupDlg::OnBnClickedButtonOk()
{
	CString RecipeStr, valueStr, displayStr;
	int workCount;

	RecipeStr = theApp.strRcp;

	m_Static_Display.GetWindowText(valueStr);
	workCount = _wtoi(valueStr);

	if(m_shmem_e->smRcp->receipes[RecipleIndex].rType == DipAndOut || m_shmem_e->smRcp->receipes[RecipleIndex].rType == DipAndOut_Gauze || 
		m_shmem_e->smRcp->receipes[RecipleIndex].rType == Load_Dip )
	{
		m_shmem_e->smRcp->receipes[RecipleIndex].time = workCount; 
	}
	else if(m_shmem_e->smRcp->receipes[RecipleIndex].rType == Dip || m_shmem_e->smRcp->receipes[RecipleIndex].rType == Wait)
	{
		m_shmem_e->smRcp->receipes[RecipleIndex].time = workCount*1000; 
	}

	m_shmem_e->smRcp->SetReceipe(m_shmem_e->smRcp->receipes[RecipleIndex], RecipleIndex);
//	m_pRecipeMgrE->WriteReceipe(*m_shmem_e->smRcp, RecipeStr);

	CString LayoutName = _T("");

	theApp.m_pLayoutMgr->ReadLayoutNameFromLayoutMgr(&LayoutName, 0);

	m_pRecipeMgrE->WriteReceipe(*m_shmem_e->smRcp, RecipeStr,LayoutName);
	
	RecipeLoad(RecipeStr);
	Invalidate();
	::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);
	theApp.LayNameIndex_ = 0;
	::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 3, 0);
}

void COperSetupDlg::OnBnClickedButtonCancel()
{
	m_Static_Display.SetWindowText(_T(""));
}

void COperSetupDlg::OnNMDblclkListEdit(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;

	ESaveditem = pNMView->iItem;
	ESavedSubitem = pNMView->iSubItem;
	CRect rect;

	if(ESavedSubitem == 4){
		m_List_Edit.GetSubItemRect(ESaveditem, ESavedSubitem, LVIR_BOUNDS, rect);
		m_List_Edit.ClientToScreen(rect);
		this->ScreenToClient(rect);
		GetDlgItem(IDC_EDIT_EDIT)->SetWindowText(m_List_Edit.GetItemText(ESaveditem, ESavedSubitem));
		GetDlgItem(IDC_EDIT_EDIT)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
		GetDlgItem(IDC_EDIT_EDIT)->SetFocus();
		if(m_List_Edit.GetItemText(ESaveditem, 5) != _T("")){
			//keypad();
		}
	}
	*pResult = 0;
}

void COperSetupDlg::OnNMClickListEdit(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;

	ESaveditem = ESavedSubitem = -1;
	CString Work;

	if(pNMView->iItem != -1)
	{
		ESaveditem = pNMView->iItem;
		ESavedSubitem = pNMView->iSubItem;
		Work = m_List_Edit.GetItemText(ESaveditem, 4);
		m_Static_Display.SetWindowText(Work);
	}	
	*pResult = 0;
}


void COperSetupDlg::RecipeLoad(CString RcpName)
{
	m_List_Edit.DeleteAllItems();

	CString strStep, strStg, Workstr;
	int Step, Work;
	int count = 0;

	int test1 = theApp.ClickPosition[0];
	int test2 = theApp.ClickPosition[1];
	m_pRecipeMgrE->ReadReceipe(m_shmem_e->smRcp, theApp.strRcp);

	for(int index=0; index<m_shmem_e->smRcp->nReceipe; index++){

	if(m_shmem_e->smRcp->GetReceipe(index).display == true && 
		theApp.ClickPosition[X_Axis] == m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] &&
		theApp.ClickPosition[Y_Axis] == m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
		
			RecipleIndex = index;

			Step = m_shmem_e->smRcp->GetReceipe(index).step;
			strStep.Format(_T("%d"), Step);
			m_List_Edit.InsertItem(count, _T(""));
			m_List_Edit.SetItemText(count, 1, strStep);
		if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 0){
			switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
				case 0:
					m_List_Edit.SetItemText(count, 2, _T("20"));
					break;
				case 1:
					m_List_Edit.SetItemText(count, 2, _T("1"));
					break;
			}
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 1){
			switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
				case 0:
					m_List_Edit.SetItemText(count, 2, _T("19"));
					break;
				case 1:
					m_List_Edit.SetItemText(count, 2, _T("2"));
					break;
			}
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 2){
			switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
				case 0:
					m_List_Edit.SetItemText(count, 2, _T("18"));
					break;
				case 1:
					m_List_Edit.SetItemText(count, 2, _T("3"));
					break;
			}
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 3){
			switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
				case 0:
					m_List_Edit.SetItemText(count, 2, _T("17"));
					break;
				case 1:
					m_List_Edit.SetItemText(count, 2, _T("4"));
					break;
			}
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 4){
			switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
				case 0:
					m_List_Edit.SetItemText(count, 2, _T("16"));
					break;
				case 1:
					m_List_Edit.SetItemText(count, 2, _T("5"));
					break;
			}
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 5){
			switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
				case 0:
					m_List_Edit.SetItemText(count, 2, _T("15"));
					break;
				case 1:
					m_List_Edit.SetItemText(count, 2, _T("6"));
					break;
			}
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 6){
			switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
				case 0:
					m_List_Edit.SetItemText(count, 2, _T("14"));
					break;
				case 1:
					m_List_Edit.SetItemText(count, 2, _T("7"));
					break;
			}
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 7){
			switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
				case 0:
					m_List_Edit.SetItemText(count, 2, _T("13"));
					break;
				case 1:
					m_List_Edit.SetItemText(count, 2, _T("8"));
					break;
			}
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 8){
			switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
				case 0:
					m_List_Edit.SetItemText(count, 2, _T("12"));
					break;
				case 1:
					m_List_Edit.SetItemText(count, 2, _T("9"));
					break;
			}
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 9){
			switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
				case 0:
					m_List_Edit.SetItemText(count, 2, _T("11"));
					break;
				case 1:
					m_List_Edit.SetItemText(count, 2, _T("10"));
					break;
			}
		}

		//if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 0){
		//	switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
		//		case 0:
		//			m_List_Edit.SetItemText(count, 2, _T("1"));
		//			break;
		//		case 1:
		//			m_List_Edit.SetItemText(count, 2, _T("2"));
		//			break;
		//		case 2:
		//			m_List_Edit.SetItemText(count, 2, _T("3"));
		//			break;
		//		case 3:
		//			m_List_Edit.SetItemText(count, 2, _T("4"));
		//			break;
		//	}
		//}
		//else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 1){
		//	switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
		//		case 0:
		//			m_List_Edit.SetItemText(count, 2, _T("5"));
		//			break;
		//		case 1:
		//			m_List_Edit.SetItemText(count, 2, _T("6"));
		//			break;
		//		case 2:
		//			m_List_Edit.SetItemText(count, 2, _T("7"));
		//			break;
		//		case 3:
		//			m_List_Edit.SetItemText(count, 2, _T("8"));
		//			break;
		//	}
		//}
		//else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 2){
		//	switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
		//		case 0:
		//			m_List_Edit.SetItemText(count, 2, _T("9"));
		//			break;
		//		case 1:
		//			m_List_Edit.SetItemText(count, 2, _T("10"));
		//			break;
		//		case 2:
		//			m_List_Edit.SetItemText(count, 2, _T("11"));
		//			break;
		//		case 3:
		//			m_List_Edit.SetItemText(count, 2, _T("12"));
		//			break;
		//	}
		//}
		//else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 3){
		//	switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
		//		case 0:
		//			m_List_Edit.SetItemText(count, 2, _T("13"));
		//			break;
		//		case 1:
		//			m_List_Edit.SetItemText(count, 2, _T("14"));
		//			break;
		//		case 2:
		//			m_List_Edit.SetItemText(count, 2, _T("15"));
		//			break;
		//		case 3:
		//			m_List_Edit.SetItemText(count, 2, _T("16"));
		//			break;
		//	}
		//}
		//else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 4){
		//	switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
		//		case 0:
		//			m_List_Edit.SetItemText(count, 2, _T("17"));
		//			break;
		//		case 1:
		//			m_List_Edit.SetItemText(count, 2, _T("18"));
		//			break;
		//		case 2:
		//			m_List_Edit.SetItemText(count, 2, _T("19"));
		//			break;
		//		case 3:
		//			m_List_Edit.SetItemText(count, 2, _T("20"));
		//			break;
		//	}
		//}
		//else if(m_shmem_e->smRcp->GetReceipe(index).Pos[X_Axis] == 5){
		//	switch(m_shmem_e->smRcp->GetReceipe(index).Pos[Y_Axis]){
		//		case 0:
		//			m_List_Edit.SetItemText(count, 2, _T("21"));
		//			break;
		//		case 1:
		//			m_List_Edit.SetItemText(count, 2, _T("22"));
		//			break;
		//		case 2:
		//			m_List_Edit.SetItemText(count, 2, _T("23"));
		//			break;
		//		case 3:
		//			m_List_Edit.SetItemText(count, 2, _T("24"));
		//			break;
		//	}
		//}

		if(m_shmem_e->smRcp->GetReceipe(index).rType == DipAndOut){			
			m_List_Edit.SetItemText(count, 3, _T("DipAndOut"));
			m_List_Edit.SetItemText(count, 5, _T("times"));
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).rType == DipAndOut_Gauze){			
			m_List_Edit.SetItemText(count, 3, _T("Gauze"));
			m_List_Edit.SetItemText(count, 5, _T("times"));
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).rType == Dip){
			m_List_Edit.SetItemText(count, 3, _T("Dips"));
			m_List_Edit.SetItemText(count, 5, _T("sec"));
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).rType == Wait){
			m_List_Edit.SetItemText(count, 3, _T("Wait"));
			m_List_Edit.SetItemText(count, 5, _T("sec"));
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).rType == Finish){
			m_List_Edit.SetItemText(count, 3, _T("Finish"));
			m_List_Edit.SetItemText(count, 5, _T(""));
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).rType == Load_Dip){
			m_List_Edit.SetItemText(count, 3, _T("LoadDip"));
			m_List_Edit.SetItemText(count, 5, _T(""));
		}

		if(m_shmem_e->smRcp->GetReceipe(index).rType == Dip ||
		   m_shmem_e->smRcp->GetReceipe(index).rType == Wait){
			Work = m_shmem_e->smRcp->GetReceipe(index).time/1000;
			Workstr.Format(_T("%d"), Work);
			m_List_Edit.SetItemText(count, 4, Workstr);
		}
		else if(m_shmem_e->smRcp->GetReceipe(index).rType == DipAndOut || 
			    m_shmem_e->smRcp->GetReceipe(index).rType == DipAndOut_Gauze ||
				m_shmem_e->smRcp->GetReceipe(index).rType == Load_Dip){
			Work = m_shmem_e->smRcp->GetReceipe(index).time;
			Workstr.Format(_T("%d"), Work);
			m_List_Edit.SetItemText(count, 4, Workstr);
		}
		else{
			m_List_Edit.SetItemText(count, 4, _T(""));
		}	
		count++;
	}
	}
}

void COperSetupDlg::OnDeltaposSpin1(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	CString WorkTimeStr;
	int WorkTime;

	m_Static_Display.GetWindowText(WorkTimeStr);
	WorkTime = _wtoi(WorkTimeStr);

	if( WorkTimeStr != _T("") ){
		if(pNMUpDown->iDelta > 0){
			WorkTime++;
			WorkTimeStr.Format(_T("%d"), WorkTime);
		}
		else{
			if(WorkTime <= 0){
				return;
			}
			WorkTime--;
			WorkTimeStr.Format(_T("%d"), WorkTime);		
		}
		m_Static_Display.SetWindowText(WorkTimeStr);
	}


	*pResult = 0;
}
void COperSetupDlg::OnDestroy()
{
	CDialog::OnDestroy();
}

