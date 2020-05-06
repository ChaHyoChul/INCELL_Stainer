#include "stdafx.h"
#include "CTGuiDye.h"
#include "SetupRecipeDlg.h"
#include "CTGuiDyeDlg.h"
#include "VirtualKeyBoardDlg.h"
#include "MessageDlg.h"
#include "MessageYNEx.h"
#include "RecipeSelectDlg.h"
#include "SaveRecipeDlg.h"
#include "RecipeData.h"
#include "../DyeMtLib/Receipe.h"
#include <dbt.h>
#include <fstream>
#include <vector>
#include<cctype>

// CSetupRecipeDlg 대화 상자입니다.

#define MAX_RECIPE_NUM 20

IMPLEMENT_DYNCREATE(CSetupRecipeDlg, CDialogListPage)

static bool RecipeSelectLock;
static long RecipeSelectEndTick = GetTickCount();

CSetupRecipeDlg::CSetupRecipeDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupRecipeDlg::IDD, pParent)
{
	::InitializeCriticalSection( &FileWorkSync );
	::InitializeCriticalSection( &RecipeDlgSync );
	::InitializeCriticalSection( &RecipeLoadSync );
	::InitializeCriticalSection( &RecipeSelectSync );	
	
	RecipeSelectLock = false;

	pSetupRecipeWnd_ = NULL;
	m_pRNumKey_ = NULL;
	m_pRecipeMgr = theApp.m_pRecipeMgr;	
	m_shmem = SharedMem::Instance();
}

CSetupRecipeDlg::~CSetupRecipeDlg()
{
	RecipeDataList.RemoveAll();
	::DeleteCriticalSection( &FileWorkSync );
	::DeleteCriticalSection( &RecipeDlgSync );
	::DeleteCriticalSection( &RecipeLoadSync );
	::DeleteCriticalSection( &RecipeSelectSync );
	//delete m_pRecipeMgr;
}

void CSetupRecipeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_RECIPE, m_List_Recipe);
	DDX_Control(pDX, IDC_COMBO_WORK, m_Combo_work);
	DDX_Control(pDX, IDC_COMBO_RECIPE, m_Combo_SRecipe);
	DDX_Control(pDX, IDC_COMBO_DISPLAY, m_Combo_Display);
}

void CSetupRecipeDlg::StartPageWork()
{
	SetTimer(1, 250, NULL);

	initRecipe(theApp.strRcp);
}

void CSetupRecipeDlg::StopPageWork()
{
	KillTimer(1);
}


BEGIN_MESSAGE_MAP(CSetupRecipeDlg, CDialogListPage)
	ON_WM_DEVICECHANGE()
	ON_WM_CTLCOLOR()
	ON_NOTIFY(NM_CLICK, IDC_LIST_RECIPE, &CSetupRecipeDlg::OnNMClickListRecipe)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_RECIPE, &CSetupRecipeDlg::OnNMDblclkListRecipe)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LIST_RECIPE, &CSetupRecipeDlg::OnLvnKeydownListRecipe)
	ON_BN_CLICKED(IDC_BUTTON_NEW, &CSetupRecipeDlg::OnBnClickedButtonNew)
	ON_BN_CLICKED(IDC_BUTTON_STADD, &CSetupRecipeDlg::OnBnClickedButtonStadd)
	ON_BN_CLICKED(IDC_BUTTON_STGADD, &CSetupRecipeDlg::OnBnClickedButtonStgadd)
	ON_BN_CLICKED(IDC_BUTTON_DELETE, &CSetupRecipeDlg::OnBnClickedButtonDelete)
	ON_BN_CLICKED(IDC_BUTTON_SAVE, &CSetupRecipeDlg::OnBnClickedButtonSave)

	ON_MESSAGE(WM_RNUMPAD, (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CSetupRecipeDlg::OnRNumpad)
	ON_MESSAGE(WM_RPADCANCEL, (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CSetupRecipeDlg::OnRPadCancel)
	ON_CBN_SELCHANGE(IDC_COMBO_RECIPE, &CSetupRecipeDlg::OnCbnSelchangeComboRecipe)
	ON_CBN_SELCHANGE(IDC_COMBO_WORK, &CSetupRecipeDlg::OnCbnSelchangeComboWork)
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BUTTON_RCPDEL, &CSetupRecipeDlg::OnBnClickedButtonRcpdel)
	ON_WM_TIMER()
	ON_CBN_SELCHANGE(IDC_COMBO_DISPLAY, &CSetupRecipeDlg::OnCbnSelchangeComboDisplay)
	ON_BN_CLICKED(IDC_BUTTON_RKEYBOARD, &CSetupRecipeDlg::OnBnClickedButtonRkeyboard)
	ON_BN_CLICKED(IDC_BUTTON_SETUPRECIPEDLG_RECIPELISTUP, &CSetupRecipeDlg::OnBnClickedButtonSetuprecipedlgRecipelistup)
	ON_BN_CLICKED(IDC_BUTTON_SETUPRECIPEDLG_RECIPELISTDOWN, &CSetupRecipeDlg::OnBnClickedButtonSetuprecipedlgRecipelistdown)
	ON_BN_CLICKED(IDC_BUTTON_RECIPESELECT, &CSetupRecipeDlg::OnBnClickedButtonRecipeselect)
	ON_BN_CLICKED(IDC_BUTTON_EXPORT, &CSetupRecipeDlg::OnBnClickedButtonExport)
	ON_BN_CLICKED(IDC_BUTTON_IMPORT, &CSetupRecipeDlg::OnBnClickedButtonImport)
END_MESSAGE_MAP()


// CSetupRecipeDlg 메시지 처리기입니다.
BOOL CSetupRecipeDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	m_pRNumKey_ = NULL;
	InitFont();
	InsertHeaderItemData();
	initRcpWnd();	

	RecipeComboUpdate();
	theApp.ConvertLayout();
	::SendMessage(GetParent()->GetSafeHwnd(), WM_SPLASH, 0, 0);
	//initStageDraw();
	//LayoutNameUpdate();
	//pSetupRecipeWnd_->StageNumber();



//	initRecipe(theApp.strRcp);

	RecipeListIndex = -1;

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CSetupRecipeDlg::OnDestroy()
{
	CDialogListPage::OnDestroy();

	deleteRcpWnd();
}

void CSetupRecipeDlg::initRcpWnd()
{
	CRect rect;

	rect = CMfcHelper::GetControlRect(this, IDC_STATIC_SRECIPE, TRUE);

	pSetupRecipeWnd_ = new CSetupRecipeWnd;
	pSetupRecipeWnd_->Create(this, rect);
}

void CSetupRecipeDlg::deleteRcpWnd()
{
	if(pSetupRecipeWnd_)
	{
		pSetupRecipeWnd_->DestroyWindow();
		delete pSetupRecipeWnd_;
		pSetupRecipeWnd_ = NULL;
	}
}


HBRUSH CSetupRecipeDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

void CSetupRecipeDlg::InitFont()
{
	static CFont     font, bfont;
	LOGFONT          LogFont, LogBtn;

	GetDlgItem(IDC_COMBO_WORK)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_COMBO_RECIPE)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_COMBO_DISPLAY)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_STATIC_RECIPESELECTTITLE)->GetFont()->GetLogFont(&LogFont);
	
	GetDlgItem(IDC_STATIC_MATCHEDLAYOUT)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_STATIC_MATCHEDLAYOUTTITLE)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_BUTTON_NEW)->GetFont()->GetLogFont(&LogBtn);
	GetDlgItem(IDC_BUTTON_STADD)->GetFont()->GetLogFont(&LogBtn);
	GetDlgItem(IDC_BUTTON_STGADD)->GetFont()->GetLogFont(&LogBtn);
	GetDlgItem(IDC_BUTTON_DELETE)->GetFont()->GetLogFont(&LogBtn);
	GetDlgItem(IDC_BUTTON_SAVE)->GetFont()->GetLogFont(&LogBtn);
	GetDlgItem(IDC_BUTTON_RCPDEL)->GetFont()->GetLogFont(&LogBtn);
	GetDlgItem(IDC_BUTTON_RKEYBOARD)->GetFont()->GetLogFont(&LogBtn);

	GetDlgItem(IDC_BUTTON_RECIPESELECT)->GetFont()->GetLogFont(&LogBtn);

	GetDlgItem(IDC_BUTTON_EXPORT)->GetFont()->GetLogFont(&LogBtn);
	GetDlgItem(IDC_BUTTON_IMPORT)->GetFont()->GetLogFont(&LogBtn);


	
	LogFont.lfWeight = 600;
	LogFont.lfHeight = 17;

	LogBtn.lfWeight = 600;
	LogBtn.lfHeight = 13;


	font.CreateFontIndirect(&LogFont);
	bfont.CreateFontIndirect(&LogBtn);

	GetDlgItem(IDC_COMBO_WORK)->SetFont(&font);
	GetDlgItem(IDC_COMBO_RECIPE)->SetFont(&font);
	GetDlgItem(IDC_COMBO_DISPLAY)->SetFont(&font);

	GetDlgItem(IDC_STATIC_RECIPESELECTTITLE)->SetFont(&font);

	GetDlgItem(IDC_STATIC_MATCHEDLAYOUT)->SetFont(&font);

	GetDlgItem(IDC_STATIC_MATCHEDLAYOUTTITLE)->SetFont(&font);


	GetDlgItem(IDC_BUTTON_NEW)->SetFont(&bfont);
	GetDlgItem(IDC_BUTTON_STADD)->SetFont(&bfont);
	GetDlgItem(IDC_BUTTON_STGADD)->SetFont(&bfont);
	GetDlgItem(IDC_BUTTON_DELETE)->SetFont(&bfont);
	GetDlgItem(IDC_BUTTON_SAVE)->SetFont(&bfont);
	GetDlgItem(IDC_BUTTON_RCPDEL)->SetFont(&bfont);
	GetDlgItem(IDC_BUTTON_RKEYBOARD)->SetFont(&bfont);

	GetDlgItem(IDC_BUTTON_RECIPESELECT)->SetFont(&bfont);

	GetDlgItem(IDC_BUTTON_EXPORT)->SetFont(&bfont);
	GetDlgItem(IDC_BUTTON_IMPORT)->SetFont(&bfont);
}

void CSetupRecipeDlg::InsertHeaderItemData()
{
	::EnterCriticalSection(&RecipeDlgSync);

	CRect rect;
	CImageList m_image;

	m_List_Recipe.DeleteAllItems();

	m_image.Create(1,30,ILC_COLORDDB,1,0);    
	m_List_Recipe.SetImageList(&m_image,LVSIL_SMALL);  // Row size
	m_List_Recipe.SetExtendedStyle (LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_List_Recipe.GetClientRect(&rect);

	HFONT hNewFont;     
	hNewFont=CreateFont( 17,0,0,0,FW_BOLD,0,0,0,HANGEUL_CHARSET,3,2,1, VARIABLE_PITCH | FF_MODERN,_T("Arial")); 
	m_List_Recipe.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);

	/*
	m_List_Recipe.InsertColumn(0,_T("Step"),LVCFMT_CENTER,55,-1);
	m_List_Recipe.InsertColumn(1,_T("Stage"),LVCFMT_CENTER,58,-1);
	m_List_Recipe.InsertColumn(2,_T("Work Type"),LVCFMT_CENTER,140,-1);
	m_List_Recipe.InsertColumn(3,_T("Work"),LVCFMT_CENTER,80,-1);
	m_List_Recipe.InsertColumn(4,_T("Unit"),LVCFMT_CENTER,80,-1);
	m_List_Recipe.InsertColumn(5, _T("Display"),LVCFMT_CENTER,80,-1);
	*/

	m_List_Recipe.InsertColumn(0,_T("Step"),LVCFMT_CENTER,55,-1);
	m_List_Recipe.InsertColumn(1,_T("Stage"),LVCFMT_CENTER,65,-1);
	m_List_Recipe.InsertColumn(2,_T("Solution"),LVCFMT_CENTER,110,-1);
	m_List_Recipe.InsertColumn(3,_T("Work Type"),LVCFMT_CENTER,125,-1);
	m_List_Recipe.InsertColumn(4,_T("Work"),LVCFMT_CENTER,60,-1);
	m_List_Recipe.InsertColumn(5,_T("Unit"),LVCFMT_CENTER,60,-1);
	m_List_Recipe.InsertColumn(6, _T("Display"),LVCFMT_CENTER,60,-1);

	m_Combo_work.AddString(_T("DipAndOut"));
	m_Combo_work.AddString(_T("Gauze"));
	m_Combo_work.AddString(_T("Dips"));
	m_Combo_work.AddString(_T("Wait"));
	m_Combo_work.AddString(_T("Finish"));
	m_Combo_work.AddString(_T("LoadDip"));

	m_Combo_Display.AddString(_T("No"));
	m_Combo_Display.AddString(_T("Yes"));

	::LeaveCriticalSection(&RecipeDlgSync);

}


void CSetupRecipeDlg::OnNMClickListRecipe(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;

	RSavedItem = RSavedSubItem = -1;

	if(pNMView->iItem != -1)
	{
		RSavedItem = pNMView->iItem;
		RSavedSubItem = pNMView->iSubItem;	
	}	

	
	if(RSavedSubItem){
		//m_List_Recipe.SetItemText( RSavedItem, 3, m_pRNumKey_->RStr);
		GetDlgItem(IDC_EDIT_EDIT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
	}		
	
	*pResult = 0;
}

void CSetupRecipeDlg::OnNMDblclkListRecipe(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;

	RSavedItem = pNMView->iItem;
	RSavedSubItem = pNMView->iSubItem;

	if(RSavedItem != -1)
	{
		CRect rect;

		if(RSavedSubItem == 0){
			m_List_Recipe.GetSubItemRect(RSavedItem, RSavedSubItem, LVIR_BOUNDS, rect);
			m_List_Recipe.ClientToScreen(rect);
			this->ScreenToClient(rect);
			GetDlgItem(IDC_EDIT_EDIT)->SetWindowText(m_List_Recipe.GetItemText(RSavedItem, RSavedSubItem));
			GetDlgItem(IDC_EDIT_EDIT)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
			GetDlgItem(IDC_EDIT_EDIT)->SetFocus();
			RecipeNumKeyPad();
		}
		if(RSavedSubItem == 1){
			m_List_Recipe.GetSubItemRect(RSavedItem, RSavedSubItem, LVIR_BOUNDS, rect);
			m_List_Recipe.ClientToScreen(rect);
			this->ScreenToClient(rect);
			GetDlgItem(IDC_EDIT_EDIT)->SetWindowText(m_List_Recipe.GetItemText(RSavedItem, RSavedSubItem));
			GetDlgItem(IDC_EDIT_EDIT)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
			GetDlgItem(IDC_EDIT_EDIT)->SetFocus();
			RecipeNumKeyPad();
		}
		if(RSavedSubItem == 3){
			m_List_Recipe.GetSubItemRect(RSavedItem, RSavedSubItem, LVIR_BOUNDS, rect);
			m_List_Recipe.ClientToScreen(rect);
			this->ScreenToClient(rect);			
			GetDlgItem(IDC_COMBO_WORK)->SetWindowText(m_List_Recipe.GetItemText(RSavedItem, RSavedSubItem)); //rect.bottom-rect.top
			GetDlgItem(IDC_COMBO_WORK)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, 200, SWP_SHOWWINDOW);
			GetDlgItem(IDC_COMBO_WORK)->SetFocus();			
		}
		if(RSavedSubItem == 4){
			m_List_Recipe.GetSubItemRect(RSavedItem, RSavedSubItem, LVIR_BOUNDS, rect);
			m_List_Recipe.ClientToScreen(rect);
			this->ScreenToClient(rect);
			GetDlgItem(IDC_EDIT_EDIT)->SetWindowText(m_List_Recipe.GetItemText(RSavedItem, RSavedSubItem));
			GetDlgItem(IDC_EDIT_EDIT)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
			GetDlgItem(IDC_EDIT_EDIT)->SetFocus();
			if(m_List_Recipe.GetItemText(RSavedItem, 5) != _T("")){
			RecipeNumKeyPad();
			}
		}
		if(RSavedSubItem == 6){
			m_List_Recipe.GetSubItemRect(RSavedItem, RSavedSubItem, LVIR_BOUNDS, rect);
			m_List_Recipe.ClientToScreen(rect);
			this->ScreenToClient(rect);			
			GetDlgItem(IDC_COMBO_DISPLAY)->SetWindowText(m_List_Recipe.GetItemText(RSavedItem, RSavedSubItem)); //rect.bottom-rect.top
			GetDlgItem(IDC_COMBO_DISPLAY)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, 100 , SWP_SHOWWINDOW);
			GetDlgItem(IDC_COMBO_DISPLAY)->SetFocus();	
		}
	}
	*pResult = 0;
}


BOOL CSetupRecipeDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN)
		{
			if(pMsg->hwnd == GetDlgItem(IDC_EDIT_EDIT)->GetSafeHwnd())
			{
				CString str;
				GetDlgItemText(IDC_EDIT_EDIT, str);
				m_List_Recipe.SetItemText(RSavedItem, 1, str);
				GetDlgItem(IDC_EDIT_EDIT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
			}
			return TRUE;
		}
		if(pMsg->wParam == VK_ESCAPE)
		{
			return TRUE;
		}
	}
	return CDialogListPage::PreTranslateMessage(pMsg);
}


void CSetupRecipeDlg::OnLvnKeydownListRecipe(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);

	if(pLVKeyDow->wVKey == VK_F2)
	{
		if(RSavedItem != -1)
		{
			CRect rect;

			if(RSavedSubItem == 1){
				m_List_Recipe.GetSubItemRect(RSavedItem, RSavedSubItem, LVIR_BOUNDS, rect);
				m_List_Recipe.ClientToScreen(rect);
				this->ScreenToClient(rect);
				GetDlgItem(IDC_EDIT_EDIT)->SetWindowText(m_List_Recipe.GetItemText(RSavedItem, RSavedSubItem));
				GetDlgItem(IDC_EDIT_EDIT)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
				GetDlgItem(IDC_EDIT_EDIT)->SetFocus();
			}
		}
	}	*pResult = 0;
}

void CSetupRecipeDlg::OnBnClickedButtonNew()
{
	if(int count = m_List_Recipe.GetItemCount() == 0 || RSavedItem < 0)
	{
		m_List_Recipe.InsertItem(0, _T("1"));
//		m_Combo_SRecipe.SetWindowText(_T(""));
	}
	else if(m_List_Recipe.GetItemCount() != 0){
		m_List_Recipe.DeleteAllItems();
		m_List_Recipe.InsertItem(0, _T("1"));
//		m_Combo_SRecipe.SetWindowText(_T(""));
	}

	GetDlgItem(IDC_BUTTON_RECIPESELECT)->SetWindowTextW(_T(""));

	GetDlgItem(IDC_STATIC_MATCHEDLAYOUT)->SetWindowTextW(theApp.strLay);

	//CVirtualKeyBoardDlg dlg;

	//theApp.KeyboardIndex_ = 1;

	//int ret = dlg.DoModal();

	//if( ret == IDOK)
	//{
	//	GetDlgItem(IDC_BUTTON_RECIPESELECT)->SetWindowTextW(dlg.m_ResultText);
	//}
	//else
	//{
	//	initLayout(theApp.strLay);
	//}

}

void CSetupRecipeDlg::OnBnClickedButtonStadd()
{
	CString str;
	CString StepStr;
	int Step;
	int nItem;
	int nCount = m_List_Recipe.GetItemCount();
	bool isInsertStep = false;

	// 1. if List_Recrope has no items, insert Default item( = InsertItem(0, _T("1")) )
	if(nCount == 0)
	{
		m_List_Recipe.InsertItem(0, _T("1"));
	}
	// 2. if item is selected, insert item to next the selected item.
	else
	{
		for(nItem=0; nItem<nCount; nItem++)
		{
			str = m_List_Recipe.GetItemText(nItem, 0);
			Step = _wtoi(str);
			StepStr.Format(_T("%d"), Step+1);

			
			if(isInsertStep)
			{
				m_List_Recipe.SetItemText(nItem,0,StepStr);
			}
			
			if(LVIS_SELECTED == m_List_Recipe.GetItemState(nItem, LVIS_SELECTED))
			{
				m_List_Recipe.InsertItem(nItem+1, StepStr);
				nItem += 1;
				nCount += 1;
				isInsertStep = true;
			}
		}

		if( !isInsertStep )
			m_List_Recipe.InsertItem(nItem+1, StepStr);
	}
}

void CSetupRecipeDlg::OnBnClickedButtonStgadd()
{
	int nCount = m_List_Recipe.GetItemCount();

	// 1. if List_Recrope has no items, insert Default item( = InsertItem(0, _T("1")) )
	if(nCount == 0)
	{
		m_List_Recipe.InsertItem(0, _T("1"));
		return;
	}
	
	// 2. if item is selected, insert item to next the selected item.
	for(int nItem=0; nItem<nCount; nItem++)
	{
		if(LVIS_SELECTED == m_List_Recipe.GetItemState(nItem, LVIS_SELECTED))
		{
			CString str;

			str = m_List_Recipe.GetItemText(nItem, 0);

			m_List_Recipe.InsertItem(nItem+1, str);

			return;
		}
	}

	// 3. if item is not selected, insert item last of List. 
	CString str;

	str = m_List_Recipe.GetItemText(nCount - 1, 0);

	m_List_Recipe.InsertItem(nCount, str);
}

void CSetupRecipeDlg::OnBnClickedButtonDelete()
{
	::EnterCriticalSection(&RecipeDlgSync);

	int Message;
	int selectedItem = m_List_Recipe.GetNextItem(-1, LVNI_SELECTED);
	int selectedStep = 0;
	int stepStartItem = -1;
	int selectStepTotalCount = 0;
	CString str, mStr, stgStr;

	int nCount = m_List_Recipe.GetItemCount();

	str = m_List_Recipe.GetItemText(selectedItem, 0);
	stgStr = m_List_Recipe.GetItemText(selectedItem, 1);
	selectedStep = _wtoi(str);
	mStr.Format(_T("(Y) : Step Delete\n(N) : Stage Delete\nCancel : Delete Cancel\nSelected STEP : %s"), str);
	Message = AfxMessageBox(mStr, MB_YESNOCANCEL | MB_ICONQUESTION | MB_DEFBUTTON3 );

	if(Message == IDYES)
	{
		// 1. Select된 Step과 같은 Step번호를 가진 itemIndex를 찾아낸다.
		for(int nItem = 0; nItem < nCount; nItem++)
		{
			CString strItemStep = m_List_Recipe.GetItemText(nItem, 0);
			int itemStep = _wtoi(strItemStep);

			if(selectedStep == itemStep )
			{
				if(stepStartItem == -1)
				{
					stepStartItem = nItem;
				}
				selectStepTotalCount++;
			}
		}
		// 2. Select된 Step의 Item을 지운다.
		for(int count = 0; count < selectStepTotalCount; count++)
		{
			// 2-2. stepStartItem번의 Item만 지우면 다음 Item이 올라오기때문에 stepStartItem번의 Item만 지운다.
			m_List_Recipe.DeleteItem(stepStartItem);
		}

		// 3. Step을 재정렬한다.
		nCount = m_List_Recipe.GetItemCount();
		for(int nItem = stepStartItem; nItem < nCount ; nItem++)
		{
			CString strItemStep = m_List_Recipe.GetItemText(nItem, 0);
			int itemStep = _wtoi(strItemStep) - 1;
			if(itemStep < 0)
			{
				break;
			}
			strItemStep.Format(_T("%d"), itemStep);
			m_List_Recipe.SetItemText(nItem, 0, strItemStep);

		}

		/*
		for(int nItem=0; nItem<nCount; nItem++)
		{
			DeleteItemListCtrl(str);
			DeleteItemListCtrl(stgStr);
		}
		int Ccount = m_List_Recipe.GetItemCount();
		ItemCount = Ccount;
		CString Step[20];
		CString Stage[20];
		int aStep[20];
		int vStep = _wtoi(str);

		for(int x=0; x<Ccount; x++){
			Stage[x] = m_List_Recipe.GetItemText(x, 1);
			cStage[x] = Stage[x];
			Step[x] = m_List_Recipe.GetItemText(x, 0);
			aStep[x] = _wtoi(Step[x]);

			if(Step[x] != str && aStep[x] > vStep){

				if(Step[x] == _T("2")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("1"));
				}
				else if(Step[x] == _T("3")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("2"));	
				}
				else if(Step[x] == _T("4")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("3"));	
				}
				else if(Step[x] == _T("5")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("4"));	
				}
				else if(Step[x] == _T("6")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("5"));	
				}
				else if(Step[x] == _T("7")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("6"));
				}
				else if(Step[x] == _T("8")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("7"));	
				}
				else if(Step[x] == _T("9")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("8"));
				}
				else if(Step[x] == _T("10")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("9"));	
				}
				else if(Step[x] == _T("11")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("10"));	
				}
				else if(Step[x] == _T("12")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("11"));	
				}
				else if(Step[x] == _T("13")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("12"));	
				}
				else if(Step[x] == _T("14")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("13"));	
				}
				else if(Step[x] == _T("15")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("14"));	
				}
				else if(Step[x] == _T("16")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("15"));	
				}
				else if(Step[x] == _T("17")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("16"));	
				}
				else if(Step[x] == _T("18")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("17"));	
				}
				else if(Step[x] == _T("19")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("18"));	
				}
				else if(Step[x] == _T("20")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("19"));	
				}
				else if(Step[x] == _T("21")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("20"));	
				}
				else if(Step[x] == _T("22")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("21"));	
				}
				else if(Step[x] == _T("23")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("22"));	
				}
				else if(Step[x] == _T("24")){
					m_List_Recipe.DeleteItem(x);
					m_List_Recipe.InsertItem(x, _T("23"));	
				}
			}		
		}
		StageItemUpdate();
		*/
	}
	else if(Message == IDNO){
		m_List_Recipe.DeleteItem(RSavedItem);
	}

	::LeaveCriticalSection(&RecipeDlgSync);

}

void CSetupRecipeDlg::DeleteItemListCtrl(CString s)
{
	LVFINDINFO find_item;
	find_item.flags = LVFI_STRING;
	find_item.psz = s;

	int index = m_List_Recipe.FindItem(&find_item);
	if( -1 != index ){
		m_List_Recipe.DeleteItem(index);
	}
}

void CSetupRecipeDlg::StageItemUpdate()
{
	LV_ITEM add_item;
	CString str;
	for(int x=0; x<ItemCount; x++){
		add_item.mask = LVIF_TEXT;
		add_item.iItem = x;
		add_item.iSubItem = 1;
		add_item.pszText = (LPWSTR)(LPCWSTR)cStage[x]; 
		m_List_Recipe.InsertItem(&add_item);
		m_List_Recipe.SetItem(&add_item);
	}
}
void CSetupRecipeDlg::OnBnClickedButtonSave()
{
	::EnterCriticalSection(&RecipeDlgSync);
	
	//------------------------------------------------------------------------
	// 예외처리 부분.
	// Check Recipe Steps to One by One.
	int iCount = m_List_Recipe.GetItemCount();
	int iStep, preStep = 1;
	int wrongItem, wrongStep;
	CString strStep = _T("");
	CString strStage = _T("");
	CString strWork = _T("");
	bool isStepRight = true, isStageRight = true, isWorkRight = true;

	for(int iItem = 0; iItem < iCount; iItem++)
	{
		// 1. Check Step
		strStep = m_List_Recipe.GetItemText(iItem, 0);
		if(strStep == _T(""))
		{
			isStepRight = false;
			wrongItem = iItem +1;
			break;
		}


		iStep = _wtoi(strStep);
		if( (preStep == iStep) || 
			(preStep + 1 == iStep))
		{
			preStep = iStep;
		}
		else
		{
			isStepRight = false;
			wrongItem = iItem + 1;
			wrongStep = iStep;
			break;
		}
		
		// 2. Check Stage
		strStage = m_List_Recipe.GetItemText(iItem, 1);
		if(strStage == _T(""))
		{
			isStageRight = false;
			wrongItem = iItem +1;
			break;
		}


		// 3. Check WorkType
		strWork = m_List_Recipe.GetItemText(iItem, 4);
		if(strWork == _T(""))
		{
			if( m_List_Recipe.GetItemText(iItem, 3) == _T("Finish"))
				break;

			isWorkRight = false;
			wrongItem = iItem +1;
			break;
		}
	}

	if(!isStepRight || !isStageRight || !isWorkRight)
	{
		CMessageDlg dlg;
		CString steMessage;
		if(!isStepRight)
			steMessage.Format(_T("Step is Wrong. Check %d line to %s Step."), wrongItem, strStep);
		else if(!isStageRight)
			steMessage.Format(_T("Stage is Wrong. Check %d line."), wrongItem);
		else if(!isWorkRight)
			steMessage.Format(_T("Work is Wrong. Check %d line."), wrongItem);

		theApp.Message = steMessage;
		dlg.DoModal();

		::LeaveCriticalSection(&RecipeDlgSync);
		return;
	}
	//---------------------------------------------------------------------------


	CSaveRecipeDlg SaveRecipeDlg;

	CString tempSelectedRecipeName = _T("");

	GetDlgItem(IDC_BUTTON_RECIPESELECT)->GetWindowTextW(tempSelectedRecipeName);

	SaveRecipeDlg.m_SelectedRecipeName = tempSelectedRecipeName;

	int ret = SaveRecipeDlg.DoModal();

	if ( ret == IDOK)
	{
		CMessageDlg dlg;
		CMessageYNEx MessageYNExDlg;

		int count = m_List_Recipe.GetItemCount();
		int Rstep, Rstage, Rnumber;
		CString Ststr, Sgstr, tstr, RecipeStr, numStr, displayStr ;

		CReceipe::Receipe_Item Recipes[MAX_RECEIPE];
//		GetDlgItemText(IDC_COMBO_RECIPE, RecipeStr);    // Recipe Name

		RecipeStr = SaveRecipeDlg.m_SelectedRecipeName;

		CString tempStr = _T("");

		m_pRecipeMgr->GetMatchedLayoutName(&tempStr, RecipeStr);


		// 1. 해당 Recipe이름에 Match되는 Layout이 있을 때(Recipe이름이 이미 DB에 저장되어 있는 경우)
		if(tempStr != _T("") )
		{
			MessageYNExDlg.m_StrMessageYNEx = _T("Recipe name is already used.\nDo you want to overwrite the recipe?");
			//theApp.Message = _T("Recipe name is already used.\nDo you want to overwrite the recipe?");
			int retMessageYNExDlg = MessageYNExDlg.DoModal();
			

			// 1-1. 덮어쓰기를 하겠다.
			if(retMessageYNExDlg == IDOK)
			{
				// 1-1-1. Recipe이름을 입력 안했을 경우.
				if(RecipeStr.Trim() == _T("")){
					theApp.Message = _T("You Should to input for Recipe Name.");
					dlg.DoModal();
				}
				// 1-1-2. Recipe이름이 입력된 경우.
				else{
					theApp.strRcp = RecipeStr;

					for(int x=0; x<count; x++){
						Ststr = m_List_Recipe.GetItemText(x, 0);   // Listctrl Step str
						Rstep = _wtoi(Ststr);
						Sgstr = m_List_Recipe.GetItemText(x, 1);   // Listctrl Stage str 
						Rstage = _wtoi(Sgstr);
						tstr = m_List_Recipe.GetItemText(x, 3);    // Listctrl unit str
						numStr = m_List_Recipe.GetItemText(x, 4);  // Listctrl Time of Number str
						Rnumber = _wtoi(numStr);
						displayStr = m_List_Recipe.GetItemText(x, 6);

						Recipes[x].step = Rstep;
						Recipes[x].stage = x+1;

						if(displayStr == _T("Yes")){
							Recipes[x].display = true;
						}
						else if(displayStr == _T("No")){
							Recipes[x].display = false;
						}

						//if(Rstage > 0 && Rstage < 5){
						//	Recipes[x].Pos[X_Axis] = 0;
						//	Recipes[x].Pos[Y_Axis] = Rstage-1;
						//}
						//else if(Rstage > 4 && Rstage < 9){
						//	Recipes[x].Pos[X_Axis] = 1;
						//	Recipes[x].Pos[Y_Axis] = Rstage-5;
						//}
						//else if(Rstage > 8 && Rstage < 13){
						//	Recipes[x].Pos[X_Axis] = 2;
						//	Recipes[x].Pos[Y_Axis] = Rstage-9;
						//}
						//else if(Rstage > 12 && Rstage < 17){
						//	Recipes[x].Pos[X_Axis] = 3;
						//	Recipes[x].Pos[Y_Axis] = Rstage-13;
						//}
						//else if(Rstage > 16 && Rstage < 21){
						//	Recipes[x].Pos[X_Axis] = 4;
						//	Recipes[x].Pos[Y_Axis] = Rstage-17;
						//}
						//else if(Rstage > 20 && Rstage < 25){
						//	Recipes[x].Pos[X_Axis] = 5;
						//	Recipes[x].Pos[Y_Axis] = Rstage-21;
						//}

						if( Rstage < 11)
						{
							Recipes[x].Pos[X_Axis] = Rstage-1;
							Recipes[x].Pos[Y_Axis] = 1;
						}
						else if(Rstage > 10)
						{
							Recipes[x].Pos[X_Axis] = 20-Rstage;
							Recipes[x].Pos[Y_Axis] = 0;
						}
						else
						{
							//strange
						}

						//if(Rstage > 0 && Rstage < 3){
						//	Recipes[x].Pos[X_Axis] = 0;
						//	Recipes[x].Pos[Y_Axis] = Rstage-1;
						//}
						//else if(Rstage > 2 && Rstage < 5){
						//	Recipes[x].Pos[X_Axis] = 1;
						//	Recipes[x].Pos[Y_Axis] = Rstage-3;
						//}
						//else if(Rstage > 4 && Rstage < 7){
						//	Recipes[x].Pos[X_Axis] = 2;
						//	Recipes[x].Pos[Y_Axis] = Rstage-5;
						//}
						//else if(Rstage > 6 && Rstage < 9){
						//	Recipes[x].Pos[X_Axis] = 3;
						//	Recipes[x].Pos[Y_Axis] = Rstage-7;
						//}
						//else if(Rstage > 8 && Rstage < 11){
						//	Recipes[x].Pos[X_Axis] = 4;
						//	Recipes[x].Pos[Y_Axis] = Rstage-9;
						//}
						//else if(Rstage > 10 && Rstage < 13){
						//	Recipes[x].Pos[X_Axis] = 5;
						//	Recipes[x].Pos[Y_Axis] = Rstage-11;
						//}
						//else if(Rstage > 12 && Rstage < 15){
						//	Recipes[x].Pos[X_Axis] = 6;
						//	Recipes[x].Pos[Y_Axis] = Rstage-13;
						//}
						//else if(Rstage > 14 && Rstage < 17){
						//	Recipes[x].Pos[X_Axis] = 7;
						//	Recipes[x].Pos[Y_Axis] = Rstage-15;
						//}
						//else if(Rstage > 16 && Rstage < 19){
						//	Recipes[x].Pos[X_Axis] = 8;
						//	Recipes[x].Pos[Y_Axis] = Rstage-17;
						//}
						//else if(Rstage > 18 && Rstage < 21){
						//	Recipes[x].Pos[X_Axis] = 9;
						//	Recipes[x].Pos[Y_Axis] = Rstage-19;
						//}


						if(tstr == _T("DipAndOut")){
							Recipes[x].rType = DipAndOut;
							Recipes[x].time = Rnumber;
						}
						else if(tstr == _T("Gauze")){
							Recipes[x].rType = DipAndOut_Gauze;
							Recipes[x].time = Rnumber;
						}
						else if(tstr == _T("Dips")){
							Recipes[x].rType = Dip;
							Recipes[x].time = Rnumber*1000;
						}
						else if(tstr == _T("Wait")){
							Recipes[x].rType = Wait;
							Recipes[x].time = Rnumber*1000;
						}	
						else if(tstr == _T("LoadDip")){
							Recipes[x].rType = Load_Dip;
							Recipes[x].time = Rnumber;
						}
						else{
							Recipes[x].rType = Finish;
						}
					}
					m_shmem->smRcp->SetReceipes(Recipes, count);
					//m_pRecipeMgr->WriteReceipe(*m_shmem->smRcp, RecipeStr);
					


					CString tempLayoutName1 = _T("");
					CString tempLayoutName2 = _T("");

					m_pRecipeMgr->GetMatchedLayoutName(&tempLayoutName1, RecipeStr);

					tempLayoutName2 = tempLayoutName1;

					if(tempLayoutName1 == _T("") ) 	//새로운 Recipe 추가인경우 (레시피 레이아웃 이름이 없는경우) // Layout 이름이 Null인경우가 가능한지 확인 필요
					{
						//CString tempLayoutName2 = _T("");
					
						//theApp.m_pLayoutMgr->ReadLayoutNameFromLayoutMgr(&tempLayoutName2, 0);

						if(theApp.strLay != _T(""))		// 현재 염색기에서 쓰이는 Layout이 있는 경우.
						{
							tempLayoutName2 = theApp.strLay;
						}
						else	// 현재 염색기에서 쓰이는 Layout이 없는 경우.(Layout 삭제로 인하여)
						{
							CString  pLayouts[20];
							theApp.m_pLayoutMgr->GetNameList(pLayouts, 20);

							if(pLayouts[0] != _T(""))
							{
								tempLayoutName2 = pLayouts[0];
							}
							else
							{
								tempLayoutName2 =_T("");
							}
						}
						
						m_pRecipeMgr->WriteReceipe(*m_shmem->smRcp, RecipeStr, tempLayoutName2);
						//m_pRecipeMgr->WriteReceipe(*m_shmem->smRcp, RecipeStr);
						//m_pRecipeMgr->ChangeMatchedLayout(RecipeStr, tempLayoutName2);
					}
					else	//기존 Recipe 수정인경우 (레시피 레이아웃 이름이 있는경우)
					{
						m_pRecipeMgr->WriteReceipe(*m_shmem->smRcp, RecipeStr);
					}
					
					//RecipeComboUpdate();
					//theApp.RcpNameIndex_ = 1;
					//::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPUPDATE, 0, 0);

					theApp.strRcp = RecipeStr;
					theApp.strLay = tempLayoutName2;

					theApp.Message = _T("Save recipe is successfully finished.");
					dlg.DoModal();
				}
			}
			else
			{

			}
		}
		// 2. 해당 Recipe이름에 Match되는 Layout이 없을 때(신규 Recipe 저장)
		else
		{
			// 2-1. Recipe이름을 입력 안했을 경우.
			if(RecipeStr.Trim() == _T("")){
				theApp.Message = _T("You Should to input for Recipe Name.");
				dlg.DoModal();
			}
			// 2-2. Recipe이름이 입력된 경우
			else{
				theApp.strRcp = RecipeStr;

				for(int x=0; x<count; x++){
					Ststr = m_List_Recipe.GetItemText(x, 0);   // Listctrl Step str
					Rstep = _wtoi(Ststr);
					Sgstr = m_List_Recipe.GetItemText(x, 1);   // Listctrl Stage str 
					Rstage = _wtoi(Sgstr);
					tstr = m_List_Recipe.GetItemText(x, 3);    // Listctrl unit str
					numStr = m_List_Recipe.GetItemText(x, 4);  // Listctrl Time of Number str
					Rnumber = _wtoi(numStr);
					displayStr = m_List_Recipe.GetItemText(x, 6);

					Recipes[x].step = Rstep;
					Recipes[x].stage = x+1;

					if(displayStr == _T("Yes")){
						Recipes[x].display = true;
					}
					else if(displayStr == _T("No")){
						Recipes[x].display = false;
					}

					//if(Rstage > 0 && Rstage < 5){
					//	Recipes[x].Pos[X_Axis] = 0;
					//	Recipes[x].Pos[Y_Axis] = Rstage-1;
					//}
					//else if(Rstage > 4 && Rstage < 9){
					//	Recipes[x].Pos[X_Axis] = 1;
					//	Recipes[x].Pos[Y_Axis] = Rstage-5;
					//}
					//else if(Rstage > 8 && Rstage < 13){
					//	Recipes[x].Pos[X_Axis] = 2;
					//	Recipes[x].Pos[Y_Axis] = Rstage-9;
					//}
					//else if(Rstage > 12 && Rstage < 17){
					//	Recipes[x].Pos[X_Axis] = 3;
					//	Recipes[x].Pos[Y_Axis] = Rstage-13;
					//}
					//else if(Rstage > 16 && Rstage < 21){
					//	Recipes[x].Pos[X_Axis] = 4;
					//	Recipes[x].Pos[Y_Axis] = Rstage-17;
					//}
					//else if(Rstage > 20 && Rstage < 25){
					//	Recipes[x].Pos[X_Axis] = 5;
					//	Recipes[x].Pos[Y_Axis] = Rstage-21;
					//}

					if( Rstage < 11)
					{
						Recipes[x].Pos[X_Axis] = Rstage-1;
						Recipes[x].Pos[Y_Axis] = 1;
					}
					else if(Rstage > 10)
					{
						Recipes[x].Pos[X_Axis] = 20-Rstage;
						Recipes[x].Pos[Y_Axis] = 0;
					}
					else
					{
						//strange
					}
					//if(Rstage > 0 && Rstage < 3){
					//	Recipes[x].Pos[X_Axis] = 0;
					//	Recipes[x].Pos[Y_Axis] = Rstage-1;
					//}
					//else if(Rstage > 2 && Rstage < 5){
					//	Recipes[x].Pos[X_Axis] = 1;
					//	Recipes[x].Pos[Y_Axis] = Rstage-3;
					//}
					//else if(Rstage > 4 && Rstage < 7){
					//	Recipes[x].Pos[X_Axis] = 2;
					//	Recipes[x].Pos[Y_Axis] = Rstage-5;
					//}
					//else if(Rstage > 6 && Rstage < 9){
					//	Recipes[x].Pos[X_Axis] = 3;
					//	Recipes[x].Pos[Y_Axis] = Rstage-7;
					//}
					//else if(Rstage > 8 && Rstage < 11){
					//	Recipes[x].Pos[X_Axis] = 4;
					//	Recipes[x].Pos[Y_Axis] = Rstage-9;
					//}
					//else if(Rstage > 10 && Rstage < 13){
					//	Recipes[x].Pos[X_Axis] = 5;
					//	Recipes[x].Pos[Y_Axis] = Rstage-11;
					//}
					//else if(Rstage > 12 && Rstage < 15){
					//	Recipes[x].Pos[X_Axis] = 6;
					//	Recipes[x].Pos[Y_Axis] = Rstage-13;
					//}
					//else if(Rstage > 14 && Rstage < 17){
					//	Recipes[x].Pos[X_Axis] = 7;
					//	Recipes[x].Pos[Y_Axis] = Rstage-15;
					//}
					//else if(Rstage > 16 && Rstage < 19){
					//	Recipes[x].Pos[X_Axis] = 8;
					//	Recipes[x].Pos[Y_Axis] = Rstage-17;
					//}
					//else if(Rstage > 18 && Rstage < 21){
					//	Recipes[x].Pos[X_Axis] = 9;
					//	Recipes[x].Pos[Y_Axis] = Rstage-19;
					//}


					if(tstr == _T("DipAndOut")){
						Recipes[x].rType = DipAndOut;
						Recipes[x].time = Rnumber;
					}
					else if(tstr == _T("Gauze")){
						Recipes[x].rType = DipAndOut_Gauze;
						Recipes[x].time = Rnumber;
					}
					else if(tstr == _T("Dips")){
						Recipes[x].rType = Dip;
						Recipes[x].time = Rnumber*1000;
					}
					else if(tstr == _T("Wait")){
						Recipes[x].rType = Wait;
						Recipes[x].time = Rnumber*1000;
					}	
					else if(tstr == _T("LoadDip")){
						Recipes[x].rType = Load_Dip;
						Recipes[x].time = Rnumber;
					}
					else{
						Recipes[x].rType = Finish;
					}
				}
				m_shmem->smRcp->SetReceipes(Recipes, count);
				//m_pRecipeMgr->WriteReceipe(*m_shmem->smRcp, RecipeStr);

				CString tempLayoutName1 = _T("");

				CString tempLayoutName2 = _T("");

				m_pRecipeMgr->GetMatchedLayoutName(&tempLayoutName1, RecipeStr);
				
				tempLayoutName2 = tempLayoutName1;

				if(tempLayoutName1 == _T("") ) 	//새로운 Recipe 추가인경우 (레시피 레이아웃 이름이 없는경우) // Layout 이름이 Null인경우가 가능한지 확인 필요
				{
					if(theApp.strLay != _T(""))		// 현재 염색기에서 쓰이는 Layout이 있는 경우.
					{
						tempLayoutName2 = theApp.strLay;
					}
					else	// 현재 염색기에서 쓰이는 Layout이 없는 경우.(Layout 삭제로 인하여)
					{
						CString  pLayouts[20];
						theApp.m_pLayoutMgr->GetNameList(pLayouts, 20);

						if(pLayouts[0] != _T(""))
						{
							tempLayoutName2 = pLayouts[0];
						}
						else
						{
							tempLayoutName2 =_T("");
						}
					}

					m_pRecipeMgr->WriteReceipe(*m_shmem->smRcp, RecipeStr,tempLayoutName2);
					//m_pRecipeMgr->WriteReceipe(*m_shmem->smRcp, RecipeStr);
					//m_pRecipeMgr->ChangeMatchedLayout(RecipeStr, tempLayoutName2);
				}
				else	//기존 Recipe 수정인경우 (레시피 레이아웃 이름이 있는경우)
				{
					m_pRecipeMgr->WriteReceipe(*m_shmem->smRcp, RecipeStr);
				}
				
				theApp.strRcp = RecipeStr;
				theApp.strLay = tempLayoutName2;

				theApp.Message = _T("Save recipe is successfully finished.");
				dlg.DoModal();
			}
		}

	}
	else
	{
	}

	::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);
	theApp.LayNameIndex_ = 0;
	::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 3, 0);

	::LeaveCriticalSection(&RecipeDlgSync);

}

bool CSetupRecipeDlg::ValidDataCheck( CList<CRecipeData*,CRecipeData*>& List )
{
	bool rtn = true;

	POSITION lstpos;

	int Step;
	int Stage; 
	CString WorkType;
	int Work;
	CString Display;

	CString strStep;
	CString strStage;
	CString strWork;

	for( int i = 0 ; i < List.GetSize() ; i++ )
	{
		lstpos = List.FindIndex(i);

		Step = List.GetAt(lstpos)->GetStep();
		Stage = List.GetAt(lstpos)->GetStage();
		WorkType = List.GetAt(lstpos)->GetWorkType();
		Work = List.GetAt(lstpos)->GetWork();
		Display = List.GetAt(lstpos)->GetDisplay();


		strStep.Format(_T("%d"),Step);		
		strStage.Format(_T("%d"),Stage);
		strWork.Format(_T("%d"),Work);

		if(i < List.GetSize()-1)
		{
			if( ( 0 < Step && Step < 1000 ) &&
				( 0 < Stage && Stage < 21 ) &&
				( 0 < Work && Work <= 10000 ) &&
				( WorkType == _T("DipAndOut") || WorkType == _T("Gauze") || WorkType == _T("Dips") || WorkType == _T("Wait") || WorkType == _T("LoadDip") ) &&
				( Display == _T("Yes") || Display == _T("No") ) )
			{

			}
			else
			{
				rtn = false;
			}
		}
		else
		{
			if( ( 0 < Step && Step < 1000 ) &&
				( 0 < Stage && Stage < 21 ) &&
				( 0 <= Work && Work <= 10000 ) &&
				( WorkType == _T("DipAndOut") || WorkType == _T("Gauze") || WorkType == _T("Dips") || WorkType == _T("Wait") || WorkType == _T("LoadDip") || WorkType == _T("Finish") ) &&
				( Display == _T("Yes") || Display == _T("No") ) )
			{

			}
			else
			{
				rtn = false;
			}
		}
	}

	return rtn;
}


void CSetupRecipeDlg::RecipeNumKeyPad()
{
	m_pRNumKey_ = new CNumPad;
	m_pRNumKey_->SetParentWnd(this);
	m_pRNumKey_->Create(IDD_DIALOG_NUMPAD, this);
	m_pRNumKey_->ShowWindow(SW_SHOW);
} 

LRESULT CSetupRecipeDlg::OnRNumpad(WPARAM wparam, LPARAM lparam)
{
	UpdateData(TRUE);

	if(RSavedSubItem == 0){
		m_List_Recipe.SetItemText( RSavedItem, 0, m_pRNumKey_->RStr);
		GetDlgItem(IDC_EDIT_EDIT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
	}
	else if(RSavedSubItem == 1){
		m_List_Recipe.SetItemText( RSavedItem, 1, m_pRNumKey_->RStr);
		ConvertStagetoSolution(RSavedItem);
		GetDlgItem(IDC_EDIT_EDIT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
	}
	else if(RSavedSubItem == 4){
		m_List_Recipe.SetItemText( RSavedItem, 4, m_pRNumKey_->RStr);
		GetDlgItem(IDC_EDIT_EDIT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
	}
	UpdateData(FALSE);

	return 0;
}

LRESULT CSetupRecipeDlg::OnRPadCancel(WPARAM wparam, LPARAM lparam)
{
	GetDlgItem(IDC_EDIT_EDIT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);

	return 0;
}

void CSetupRecipeDlg::OnCbnSelchangeComboWork()
{
	CString str;

	m_Combo_work.GetLBText(m_Combo_work.GetCurSel(), str);
	m_List_Recipe.SetItemText(RSavedItem, 3, str);
	GetDlgItem(IDC_COMBO_WORK)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);	
	if(m_List_Recipe.GetItemText(RSavedItem, RSavedSubItem) == _T("DipAndOut"))
	{
		m_List_Recipe.SetItemText(RSavedItem, 5, _T("times"));
	}
	else if(m_List_Recipe.GetItemText(RSavedItem, RSavedSubItem) == _T("Gauze"))
	{
		m_List_Recipe.SetItemText(RSavedItem, 5, _T("times"));
	}
	else if(m_List_Recipe.GetItemText(RSavedItem, RSavedSubItem) == _T("Dips")){
		m_List_Recipe.SetItemText(RSavedItem, 5, _T("sec"));
	}
	else if(m_List_Recipe.GetItemText(RSavedItem, RSavedSubItem) == _T("Wait")){
		m_List_Recipe.SetItemText(RSavedItem, 5, _T("sec"));
	}
	else if(m_List_Recipe.GetItemText(RSavedItem, RSavedSubItem) == _T("LoadDip")){
		m_List_Recipe.SetItemText(RSavedItem, 5, _T("times"));
	}
	else{
		m_List_Recipe.SetItemText(RSavedItem, 5, _T(""));
	}
}

void CSetupRecipeDlg::OnCbnSelchangeComboDisplay()
{
	CString str;

	m_Combo_Display.GetLBText(m_Combo_Display.GetCurSel(), str);
	m_List_Recipe.SetItemText(RSavedItem, 6, str);
	GetDlgItem(IDC_COMBO_DISPLAY)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
}

void CSetupRecipeDlg::OnCbnSelchangeComboRecipe()
{
	::EnterCriticalSection(&RecipeDlgSync);

	CString RcpName;
	m_Combo_SRecipe.GetLBText(m_Combo_SRecipe.GetCurSel(), theApp.strRcp);
	RcpName = theApp.strRcp;
	theApp.LastRcpLayNameSave();									//**없음

//	RecipeLoad(RcpName);											

	::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);	//**없음 
	theApp.LayNameIndex_ = 0;										//있음	
	::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 3, 0);	//있음

	::LeaveCriticalSection(&RecipeDlgSync);							//있음

}

void CSetupRecipeDlg::RecipeComboUpdate()       // Setup Recipe combobox update
{	
	m_Combo_SRecipe.ResetContent();

	int buff = 20;
	//CString* pSRcpName = new CString[buff];
	CString pSRcpName[20];
	m_pRecipeMgr->GetNameList(pSRcpName, buff);
	for(int x=0; x<buff; x++){
		if(pSRcpName[x] != _T(""))
			m_Combo_SRecipe.AddString(pSRcpName[x]);
	}
	//delete [] pSRcpName;

	if(theApp.RcpNameIndex_ == 1){
		m_Combo_SRecipe.SetWindowText(theApp.strRcp);
	}
	else{
		m_Combo_SRecipe.SetWindowText(theApp.strRcp);
	}
}

void CSetupRecipeDlg::RecipeNameUpdate()
{
	m_Combo_SRecipe.SetWindowText(theApp.strRcp);
	GetDlgItem(IDC_BUTTON_RECIPESELECT)->SetWindowTextW(theApp.strRcp);
	GetDlgItem(IDC_STATIC_MATCHEDLAYOUT)->SetWindowTextW(theApp.strLay);
	initStageDraw();
	LayoutNameUpdate();
}

void CSetupRecipeDlg::OnBnClickedButtonRcpdel()
{
	::EnterCriticalSection(&RecipeDlgSync);
	
	CString selectedRecipeName = _T("");
	GetDlgItem(IDC_BUTTON_RECIPESELECT)->GetWindowTextW(selectedRecipeName);

	// 1. Recipe가 DB에 저장되어 있는 Recipe라면,
	if(selectedRecipeName != _T(""))
	{
		CMessageYNEx MessageYNExDlg;
		MessageYNExDlg.m_StrMessageYNEx = _T("Do you want to delete the recipe?");
			
		int retMessageYNExDlg = MessageYNExDlg.DoModal();
		
		if(retMessageYNExDlg == IDOK)
		{
			CString RcpName = theApp.strRcp;
			m_pRecipeMgr->DeleteReceipe(RcpName);
			m_List_Recipe.DeleteAllItems();
			RecipeComboUpdate();

			int buff = 20;
			CString pSRcpName[20];
			m_pRecipeMgr->GetNameList(pSRcpName, buff);
			RcpName = ((buff <= 0) ? _T("") : pSRcpName[0]);
			//theApp.RcpNameIndex_ = 0;
			
			CString LayoutName = _T("");
			m_pRecipeMgr->GetMatchedLayoutName(&LayoutName, RcpName);
			theApp.strRcp = RcpName;
			theApp.strLay = LayoutName;

			GetDlgItem(IDC_BUTTON_RECIPESELECT)->SetWindowTextW(RcpName);
			theApp.LayNameIndex_ = 0;
			::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 3, 0);
			::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);
			theApp.LastRcpLayNameSave();
			
		}
		else
		{
			::LeaveCriticalSection(&RecipeDlgSync);
			return;
		}
	}
	// 2. Recipe가 임시 작성중이 Recipe라면,(아직 DB에 저장X)
	else
	{
		RecipeComboUpdate();
		m_Combo_SRecipe.SetWindowText(_T(""));
		//theApp.RcpNameIndex_ = 0;
		//theApp.strRcp = _T("");

		GetDlgItem(IDC_BUTTON_RECIPESELECT)->SetWindowTextW(_T(""));
		GetDlgItem(IDC_STATIC_MATCHEDLAYOUT)->SetWindowTextW(theApp.strLay);
		//::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPUPDATE, 0, 0);
	}

	::LeaveCriticalSection(&RecipeDlgSync);
}


void CSetupRecipeDlg::SolutionNameUpdate()     // Recipe Wnd Liquid Solution Update
{
	for(int i=0; i<24; i++){
		SolutionName[i] = theApp.LayoutSol[i];
	}
}

void CSetupRecipeDlg::RecipeLoad(CString RcpName)
{
	try
	{
		int RtnInsertItem = -1;
		bool RtnSetItemText = false;

		long startTick = GetTickCount();

		CString tempDebugStr(_T(""));

		while(RecipeLoadLock)
		{
			if(GetTickCount() - startTick > 5000)
			{
				break;
			}
		}

		RecipeLoadLock = true;

		tempDebugStr.Format(_T("LockCount(RecipeLoad-S) %d\n"), RecipeLoadSync.LockCount);
		TRACE(tempDebugStr);

		::EnterCriticalSection(&RecipeLoadSync);
		TRACE(L"---1");


		TRACE(L"---2");

		CString strStep, strStg, strSolution, Workstr, TypeStr;
		int Step, Work;

		m_pRecipeMgr->ReadReceipe(m_shmem->smRcp, RcpName);

		m_List_Recipe.DeleteAllItems();
		
		TRACE(L"---3");
		int tempNumReceipe = m_shmem->smRcp->nReceipe;

		CString tempLayoutName = _T("");

		m_pRecipeMgr->GetMatchedLayoutName(&tempLayoutName, RcpName);
		TRACE(L"---4");

		theApp.strRcp = RcpName;
		theApp.strLay = tempLayoutName;


		if(tempNumReceipe < 5)
		{
			int a = 0;
		}
		if(tempNumReceipe > 30)
		{
			int a = 0;
		}

		CReceipe TempRcp = *m_shmem->smRcp;
		int index = 0;
		int numRecipe = TempRcp.nReceipe;
		tempDebugStr.Format(_T("%d"), TempRcp.nReceipe);
		TRACE(L"nRecipe ");
		TRACE(tempDebugStr);
		TRACE(L"\n");
		tempDebugStr.Format(_T("%d"), numRecipe);
		TRACE(L"numRecipe ");
		TRACE(tempDebugStr);
		TRACE(L"\n");

		for(int i = 0 ; i < numRecipe; i++)
		{
			Step = TempRcp.GetReceipe(i).step;
			TRACE(L"Step ");
			tempDebugStr.Format(_T("%d"), Step);
			TRACE(tempDebugStr);
			TRACE(L"\n");

			CString strStep_(_T(""));
			strStep_.Format(_T("%d"), Step);
			RtnInsertItem = m_List_Recipe.InsertItem(i, (LPCTSTR)strStep_);
			if(RtnInsertItem == -1)
			{
				DWORD gle = GetLastError();
				TRACE(L"");
			}
			TRACE(L"RtnInsertItem ");
			tempDebugStr.Format(_T("%d\n"), RtnInsertItem);
			TRACE(tempDebugStr);
		}

		for(index = 0; index < numRecipe; index++){
			TRACE(L"index ");
			tempDebugStr.Format(_T("%d"), index);
			TRACE(tempDebugStr);
			TRACE(L"\n");

			//TypeStr = m_List_Recipe.GetItemText(index, 2);
			//TRACE(L"TypeStr ");
			//tempDebugStr.Format(_T("%s"), TypeStr);
			//TRACE(tempDebugStr);
			//TRACE(L"\n");

			Step = TempRcp.GetReceipe(index).step;
			TRACE(L"Step ");
			tempDebugStr.Format(_T("%d"), Step);
			TRACE(tempDebugStr);
			TRACE(L"\n");

			TRACE(L"strStep ");
			tempDebugStr.Format(_T("%s"), strStep);
			TRACE(tempDebugStr);
			TRACE(L"\n");

			TRACE(L"Pos[X_Axis] ");
			tempDebugStr.Format(_T("%d"), TempRcp.GetReceipe(index).Pos[X_Axis]);
			TRACE(tempDebugStr);
			TRACE(L"\n");

			TRACE(L"Pos[Y_Axis] ");
			tempDebugStr.Format(_T("%d"), TempRcp.GetReceipe(index).Pos[Y_Axis]);
			TRACE(tempDebugStr);
			TRACE(L"\n");

			if(TempRcp.GetReceipe(index).Pos[X_Axis] == 0){
				switch(TempRcp.GetReceipe(index).Pos[Y_Axis]){
					case 0:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("20"));
						tempDebugStr.Format(_T("RtnSetItemText 1 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;
					case 1:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("1"));
						tempDebugStr.Format(_T("RtnSetItemText 2 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;

				}
			}
			else if(TempRcp.GetReceipe(index).Pos[X_Axis] == 1){
				switch(TempRcp.GetReceipe(index).Pos[Y_Axis]){
					case 0:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("19"));
						tempDebugStr.Format(_T("RtnSetItemText 3 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;
					case 1:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("2"));
						tempDebugStr.Format(_T("RtnSetItemText 4 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;

				}
			}
			else if(TempRcp.GetReceipe(index).Pos[X_Axis] == 2){
				switch(TempRcp.GetReceipe(index).Pos[Y_Axis]){
					case 0:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("18"));
						tempDebugStr.Format(_T("RtnSetItemText 5 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;
					case 1:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("3"));
						tempDebugStr.Format(_T("RtnSetItemText 6 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;

				}
			}
			else if(TempRcp.GetReceipe(index).Pos[X_Axis] == 3){
				switch(TempRcp.GetReceipe(index).Pos[Y_Axis]){
					case 0:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("17"));
						tempDebugStr.Format(_T("RtnSetItemText 7 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;
					case 1:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("4"));
						tempDebugStr.Format(_T("RtnSetItemText 8 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;

				}
			}
			else if(TempRcp.GetReceipe(index).Pos[X_Axis] == 4){
				switch(TempRcp.GetReceipe(index).Pos[Y_Axis]){
					case 0:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("16"));
						tempDebugStr.Format(_T("RtnSetItemText 9 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;
					case 1:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("5"));
						tempDebugStr.Format(_T("RtnSetItemText 10 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;

				}
			}
			else if(TempRcp.GetReceipe(index).Pos[X_Axis] == 5){
				switch(TempRcp.GetReceipe(index).Pos[Y_Axis]){
					case 0:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("15"));
						tempDebugStr.Format(_T("RtnSetItemText 11 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;
					case 1:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("6"));
						tempDebugStr.Format(_T("RtnSetItemText 12 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;

				}
			}
			else if(TempRcp.GetReceipe(index).Pos[X_Axis] == 6){
				switch(TempRcp.GetReceipe(index).Pos[Y_Axis]){
					case 0:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("14"));
						tempDebugStr.Format(_T("RtnSetItemText 13 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;
					case 1:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("7"));
						tempDebugStr.Format(_T("RtnSetItemText 14 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;

				}
			}
			else if(TempRcp.GetReceipe(index).Pos[X_Axis] == 7){
				switch(TempRcp.GetReceipe(index).Pos[Y_Axis]){
					case 0:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("13"));
						tempDebugStr.Format(_T("RtnSetItemText 15 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;
					case 1:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("8"));
						tempDebugStr.Format(_T("RtnSetItemText 16 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;

				}
			}
			else if(TempRcp.GetReceipe(index).Pos[X_Axis] == 8){
				switch(TempRcp.GetReceipe(index).Pos[Y_Axis]){
					case 0:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("12"));
						tempDebugStr.Format(_T("RtnSetItemText 17 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;
					case 1:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("9"));
						tempDebugStr.Format(_T("RtnSetItemText 18 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;

				}
			}
			else if(TempRcp.GetReceipe(index).Pos[X_Axis] == 9){
				switch(TempRcp.GetReceipe(index).Pos[Y_Axis]){
					case 0:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("11"));
						tempDebugStr.Format(_T("RtnSetItemText 19 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;
					case 1:
						RtnSetItemText = m_List_Recipe.SetItemText(index, 1, _T("10"));
						tempDebugStr.Format(_T("RtnSetItemText 20 %d\n"), RtnSetItemText);
						TRACE(tempDebugStr);
						break;

				}
			}

			

			TRACE(L"rType ");
			tempDebugStr.Format(_T("%d"), (int)TempRcp.GetReceipe(index).rType);
			TRACE(tempDebugStr);
			TRACE(L"\n");

			if(TempRcp.GetReceipe(index).rType == DipAndOut){			
				RtnSetItemText = m_List_Recipe.SetItemText(index, 3, _T("DipAndOut"));
				tempDebugStr.Format(_T("RtnSetItemText 21 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
				RtnSetItemText = m_List_Recipe.SetItemText(index, 5, _T("times"));
				tempDebugStr.Format(_T("RtnSetItemText 22 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}
			else if(TempRcp.GetReceipe(index).rType == DipAndOut_Gauze){			
				RtnSetItemText = m_List_Recipe.SetItemText(index, 3, _T("Gauze"));
				tempDebugStr.Format(_T("RtnSetItemText 23 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
				RtnSetItemText = m_List_Recipe.SetItemText(index, 5, _T("times"));
				tempDebugStr.Format(_T("RtnSetItemText 24 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}
			else if(TempRcp.GetReceipe(index).rType == Dip){
				RtnSetItemText = m_List_Recipe.SetItemText(index, 3, _T("Dips"));
				tempDebugStr.Format(_T("RtnSetItemText 25 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
				RtnSetItemText = m_List_Recipe.SetItemText(index, 5, _T("sec"));
				tempDebugStr.Format(_T("RtnSetItemText 26 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}
			else if(TempRcp.GetReceipe(index).rType == Wait){
				RtnSetItemText = m_List_Recipe.SetItemText(index, 3, _T("Wait"));
				tempDebugStr.Format(_T("RtnSetItemText 27 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
				RtnSetItemText = m_List_Recipe.SetItemText(index, 5, _T("sec"));
				tempDebugStr.Format(_T("RtnSetItemText 28 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}
			else if(TempRcp.GetReceipe(index).rType == Load_Dip){
				RtnSetItemText = m_List_Recipe.SetItemText(index, 3, _T("LoadDip"));
				tempDebugStr.Format(_T("RtnSetItemText 29 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
				RtnSetItemText = m_List_Recipe.SetItemText(index, 5, _T("times"));
				tempDebugStr.Format(_T("RtnSetItemText 30 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}
			else if(TempRcp.GetReceipe(index).rType == Finish){
				RtnSetItemText = m_List_Recipe.SetItemText(index, 3, _T("Finish"));
				tempDebugStr.Format(_T("RtnSetItemText 31 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
				RtnSetItemText = m_List_Recipe.SetItemText(index, 5, _T(""));
				tempDebugStr.Format(_T("RtnSetItemText 32 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}
		
			TRACE(L"rType ");
			tempDebugStr.Format(_T("%d"), (int)TempRcp.GetReceipe(index).rType);
			TRACE(tempDebugStr);
			TRACE(L"\n");

			if(TempRcp.GetReceipe(index).rType == Dip){
				Work = TempRcp.GetReceipe(index).time/1000;
				Workstr.Format(_T("%d"), Work);
				RtnSetItemText = m_List_Recipe.SetItemText(index, 4, Workstr);
				tempDebugStr.Format(_T("RtnSetItemText 33 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}
			else if(TempRcp.GetReceipe(index).rType == Wait){
				Work = TempRcp.GetReceipe(index).time/1000;
				Workstr.Format(_T("%d"), Work);
				RtnSetItemText = m_List_Recipe.SetItemText(index, 4, Workstr);
				tempDebugStr.Format(_T("RtnSetItemText 34 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}
			else if(TempRcp.GetReceipe(index).rType == DipAndOut || TempRcp.GetReceipe(index).rType == DipAndOut_Gauze){
				Work = TempRcp.GetReceipe(index).time;
				Workstr.Format(_T("%d"), Work);
				RtnSetItemText = m_List_Recipe.SetItemText(index, 4, Workstr);
				tempDebugStr.Format(_T("RtnSetItemText 35 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}
			else if(TempRcp.GetReceipe(index).rType == Load_Dip){
				Work = TempRcp.GetReceipe(index).time;
				Workstr.Format(_T("%d"), Work);
				RtnSetItemText = m_List_Recipe.SetItemText(index, 4, Workstr);
				tempDebugStr.Format(_T("RtnSetItemText 36 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}
			else{
				RtnSetItemText = m_List_Recipe.SetItemText(index, 4, _T(""));
				tempDebugStr.Format(_T("RtnSetItemText 37 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}		

			TRACE(L"display ");
			tempDebugStr.Format(_T("%d"), (int)TempRcp.GetReceipe(index).display);
			TRACE(tempDebugStr);
			TRACE(L"\n");

			if(TempRcp.GetReceipe(index).display == true){
				RtnSetItemText = m_List_Recipe.SetItemText(index, 6, _T("Yes"));
				tempDebugStr.Format(_T("RtnSetItemText 38 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}
			else if(TempRcp.GetReceipe(index).display == false){
				RtnSetItemText = m_List_Recipe.SetItemText(index, 6, _T("No"));
				tempDebugStr.Format(_T("RtnSetItemText 39 %d\n"), RtnSetItemText);
				TRACE(tempDebugStr);
			}

			TRACE(L"display ");
			tempDebugStr.Format(_T("%d"), (int)TempRcp.GetReceipe(index).display);
			TRACE(tempDebugStr);
			TRACE(L"\n");
		
			//m_List_Recipe.Update(index);
			
		}

		m_List_Recipe.Invalidate();

		TRACE(L"LoopDonenReceipe ");
		tempDebugStr.Format(_T("%d"), TempRcp.nReceipe);
		TRACE(tempDebugStr);
		TRACE(L"\n");

		TRACE(L"LoopDoneIndex ");
		tempDebugStr.Format(_T("%d"), index);
		TRACE(tempDebugStr);
		TRACE(L"\n");

		::LeaveCriticalSection(&RecipeLoadSync);
		tempDebugStr.Format(_T("LockCount(RecipeLoad-E) %d\n"), RecipeLoadSync.LockCount);
		TRACE(tempDebugStr);
		RecipeLoadLock = false;
	}
	catch (CException& e)
	{
		::LeaveCriticalSection(&RecipeLoadSync);
		TRACE(L"Exception Error");
	}
}

void CSetupRecipeDlg::initStageDraw()
{
	for(int x=0; x<NUMBER_OF_X; x++){
		for(int y=0; y<NUMBER_OF_Y; y++){
			pSetupRecipeWnd_->StageDraw(x, y);
		}
	}
}

void CSetupRecipeDlg::OnTimer(UINT_PTR nIDEvent)
{
	if(nIDEvent == 1){
		if( SharedMem::Instance()->GetRunningInfo()->NumCassete == 0) 
		{
			GetDlgItem(IDC_COMBO_RECIPE)->EnableWindow(TRUE);
		}
		else{
			GetDlgItem(IDC_COMBO_RECIPE)->EnableWindow(FALSE);
		}
	}
	CDialogListPage::OnTimer(nIDEvent);
}

void CSetupRecipeDlg::inputName()
{
	m_Combo_SRecipe.SetWindowText(theApp.inputRcp);
}

void CSetupRecipeDlg::OnBnClickedButtonRkeyboard()
{
	CVirtualKeyBoardDlg dlg;
	theApp.KeyboardIndex_ = 2;
	dlg.DoModal();
}

void CSetupRecipeDlg::OnBnClickedButtonSetuprecipedlgRecipelistup()
{
	RecipeListIndex--;

	if(RecipeListIndex < 0)
		RecipeListIndex = 0;

	m_List_Recipe.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
	m_List_Recipe.SetItemState(RecipeListIndex, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	m_List_Recipe.EnsureVisible(RecipeListIndex, FALSE);
	m_List_Recipe.SetFocus();

	RSavedItem = RecipeListIndex;
}

void CSetupRecipeDlg::OnBnClickedButtonSetuprecipedlgRecipelistdown()
{
	if(RecipeListIndex <= m_shmem->smRcp->nReceipe && RecipeListIndex < 10000)
		RecipeListIndex++;

	if(RecipeListIndex < 0)
		RecipeListIndex = 0;

	m_List_Recipe.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
	m_List_Recipe.SetItemState(RecipeListIndex, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	m_List_Recipe.EnsureVisible(RecipeListIndex, FALSE);
	m_List_Recipe.SetFocus();

	RSavedItem = RecipeListIndex;
}


void CSetupRecipeDlg::OnBnClickedButtonRecipeselect()
{

	try
	{
TRACE(L"----------------Start \n");
//		this->EnableWindow(FALSE);
		//if(RecipeSelectEndTick == 0)
		//{
		//	RecipeSelectEndTick = GetTickCount();
		//}
		//else if(GetTickCount() - RecipeSelectEndTick < 100)
		//{
		//	return;
		//}

		long startTick = GetTickCount();

		while(RecipeSelectLock)
		{
			if(GetTickCount() - startTick > 5000)
			{
				break;
			}
		}

		RecipeSelectLock = true;
		CString tempStr(_T(""));
		::EnterCriticalSection(&RecipeSelectSync);
		tempStr.Format(_T("LockCount(Button-S) %d\n"), RecipeSelectSync.LockCount);
		TRACE(tempStr);
TRACE(L"-1\n");
		CString strrun;
		int Message;
		CString chn;
	//	CNumCstDlg dlg;
	//	CMessageDlg M_dlg;
	//	CMessageYesNoDlg n_dlg;


		CRecipeSelectDlg RecipeSelectDlg;
	//	CMotionThread::Instance()->DemoMode = true;

		int buff = MAX_RECIPE_NUM;

//		CString* pSRcpName = new CString[buff];
		CString pSRcpName[MAX_RECIPE_NUM];
		int numRecipe = 0;
TRACE(L"-2\n");
		m_pRecipeMgr->GetNameList(pSRcpName, &numRecipe, buff);
		

		// 0. if Recipe DB is Empty, Show Message and Leave this Method.
		CString tempMsgStr(_T(""));
		CMessageDlg dlg;
		if( numRecipe <= 0 )
		{
			tempMsgStr.Format(_T("Recipe DB is empty.\n Please save at least one recipe."));
			theApp.Message = tempMsgStr;

			dlg.DoModal();
			dlg.DestroyWindow();

			::LeaveCriticalSection(&RecipeSelectSync);
			RecipeSelectLock = false;
			RecipeSelectEndTick = GetTickCount();

			return;
		}
TRACE(L"-3\n");
	//	::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 0, 0);
TRACE(L"-4\n");
		Message = RecipeSelectDlg.DoModal();
TRACE(L"-5\n");
TRACE(L"-6\n");

TRACE(L"-7\n");
			if( Message == IDOK ){
		
				if( 0 > numRecipe || numRecipe <= RecipeSelectDlg.LSavedItem || RecipeSelectDlg.LSavedItem < 0 )
				{
					tempMsgStr.Format(_T("selected recipe index is not normal."));
					
					theApp.Message = tempMsgStr;

					dlg.DoModal();

					dlg.DestroyWindow();
				}
				else
				{
TRACE(L"-8\n");
					CString RcpName;
TRACE(L"-9\n");
					//m_Combo_SRecipe.GetLBText(m_Combo_SRecipe.GetCurSel(), theApp.strRcp);
					theApp.strRcp = pSRcpName[RecipeSelectDlg.LSavedItem];
TRACE(L"-10\n");
					RcpName = theApp.strRcp;
TRACE(L"-11\n");

					theApp.LastRcpLayNameSave();									

				//	RecipeLoad(RcpName);											
TRACE(L"-12\n");
					::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);	
TRACE(L"-13\n");
					theApp.LayNameIndex_ = 0;
TRACE(L"-14\n");
					::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 3, 0);	
TRACE(L"-15\n");
					RecipeSelectDlg.DestroyWindow();


//TRACE(L"-8\n");
//					initRecipe(pSRcpName[RecipeSelectDlg.LSavedItem]);
//TRACE(L"-9\n");
//	//				::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);
//
//					theApp.LayNameIndex_ = 0;
//TRACE(L"-10\n");
//					::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 3, 0);
//
//					RecipeSelectDlg.DestroyWindow();
//TRACE(L"-11\n");
				}
			}
			else if( Message == IDCANCEL ){
						
			}
TRACE(L"-16\n");
//		delete [] pSRcpName;
TRACE(L"-17\n");
		::LeaveCriticalSection(&RecipeSelectSync);
TRACE(L"-18\n");
		RecipeSelectLock = false;
TRACE(L"-19\n");

		tempStr.Format(_T("LockCount(Button-E) %d\n"), RecipeSelectSync.LockCount);
		TRACE(tempStr);
	}
	catch (CException& e)
	{
		TRACE(L"Exception Error");
	}
	
	RecipeSelectEndTick = GetTickCount();
//	this->EnableWindow(TRUE);
}



void CSetupRecipeDlg::initRecipe()
{
TRACE(L"--1\n");
	::EnterCriticalSection(&RecipeDlgSync);
TRACE(L"--2\n");
	m_Combo_SRecipe.SetWindowText(theApp.strRcp);
TRACE(L"--3\n");
	GetDlgItem(IDC_BUTTON_RECIPESELECT)->SetWindowTextW(theApp.strRcp);
TRACE(L"--4\n");
	RecipeLoad(theApp.strRcp);
TRACE(L"--5\n");
	GetDlgItem(IDC_STATIC_MATCHEDLAYOUT)->SetWindowTextW(theApp.strLay);
TRACE(L"--6\n");
	::LeaveCriticalSection(&RecipeDlgSync);
TRACE(L"--7\n");
}

void CSetupRecipeDlg::initRecipe(CString selectedRecipeName_ )
{
TRACE(L"--1\n");
	::EnterCriticalSection(&RecipeDlgSync);
TRACE(L"--2\n");
	m_Combo_SRecipe.SetWindowText(selectedRecipeName_);
TRACE(L"--3\n");
	GetDlgItem(IDC_BUTTON_RECIPESELECT)->SetWindowTextW(selectedRecipeName_);
TRACE(L"--4\n");
	RecipeLoad(selectedRecipeName_);
TRACE(L"--5\n");
	GetDlgItem(IDC_STATIC_MATCHEDLAYOUT)->SetWindowTextW(theApp.strLay);
TRACE(L"--6\n");

	::LeaveCriticalSection(&RecipeDlgSync);
TRACE(L"--7\n");
}

void CSetupRecipeDlg::OnBnClickedButtonExport()
{
	ExportRecipe();
}

void CSetupRecipeDlg::ExportRecipe()
{
	::EnterCriticalSection( &FileWorkSync );

	CMessageDlg dlg;

	CMessageYNEx MessageYNExDlg;

	string outRecipeName= CT2CA(theApp.strRcp);

	string outFileName = outRecipeName + ".csv";
	
	string FileDirectory = "\\하드 디스크\\";

	string FileRoute = FileDirectory+outFileName;

	string s;

	string Seperator = ",";

	CString TypeStr = _T("");

	int Step = 0;

	int Work = 0;

	string columnTitle = "";

	ofstream outFile;

	ifstream checkFile;;

	checkFile.open(FileRoute.c_str());

	bool isFileExist = checkFile.is_open();

	int rtnMessageYN = IDOK;

	checkFile.close();


	int index = 0;

	if(isFileExist)
	{
		MessageYNExDlg.m_StrMessageYNEx = _T("The recipe name is already used for the other file name in this memory.\n Do you want to overwrite it?");
		rtnMessageYN = MessageYNExDlg.DoModal();	
	}

	if(rtnMessageYN == IDCANCEL)
	{

	}
	else
	{
		outFile.open(FileRoute.c_str(), ios::trunc);

		if(outFile.fail())
		{
			theApp.Message = _T("Please check USB Drive is connected properly.");
			dlg.DoModal();

			outFile.close();
			
			::LeaveCriticalSection( &FileWorkSync );

			return;
		}

		outFile << "Step" << Seperator << "Stage" << Seperator << "WorkType" << Seperator << "Work" << Seperator << "Display" << endl;

		for(index = 0; index<m_shmem->smRcp->nReceipe; index++)
		{
			Work = 0;

			TypeStr = m_List_Recipe.GetItemText(index, 3);

			Step = m_shmem->smRcp->GetReceipe(index).step;

			outFile << Step << Seperator ;

			if(m_shmem->smRcp->GetReceipe(index).Pos[X_Axis] == 0){
				switch(m_shmem->smRcp->GetReceipe(index).Pos[Y_Axis]){
					case 0:
						outFile << "20" << Seperator;
						break;
					case 1:
						outFile << "1" << Seperator;
						break;
				}
			}
			else if(m_shmem->smRcp->GetReceipe(index).Pos[X_Axis] == 1){
				switch(m_shmem->smRcp->GetReceipe(index).Pos[Y_Axis]){
					case 0:
						outFile << "19" << Seperator;
						break;
					case 1:
						outFile << "2" << Seperator;
						break;
				}
			}
			else if(m_shmem->smRcp->GetReceipe(index).Pos[X_Axis] == 2){
				switch(m_shmem->smRcp->GetReceipe(index).Pos[Y_Axis]){
					case 0:
						outFile << "18" << Seperator;
						break;
					case 1:
						outFile << "3" << Seperator;
						break;
				}
			}
			else if(m_shmem->smRcp->GetReceipe(index).Pos[X_Axis] == 3){
				switch(m_shmem->smRcp->GetReceipe(index).Pos[Y_Axis]){
					case 0:
						outFile << "17" << Seperator;
						break;
					case 1:
						outFile << "4" << Seperator;
						break;
				}
			}
			else if(m_shmem->smRcp->GetReceipe(index).Pos[X_Axis] == 4){
				switch(m_shmem->smRcp->GetReceipe(index).Pos[Y_Axis]){
					case 0:
						outFile << "16" << Seperator;
						break;
					case 1:
						outFile << "5" << Seperator;
						break;
				}
			}
			else if(m_shmem->smRcp->GetReceipe(index).Pos[X_Axis] == 5){
				switch(m_shmem->smRcp->GetReceipe(index).Pos[Y_Axis]){
					case 0:
						outFile << "15" << Seperator;
						break;
					case 1:
						outFile << "6" << Seperator;
						break;
				}
			}
			else if(m_shmem->smRcp->GetReceipe(index).Pos[X_Axis] == 6){
				switch(m_shmem->smRcp->GetReceipe(index).Pos[Y_Axis]){
					case 0:
						outFile << "14" << Seperator;
						break;
					case 1:
						outFile << "7" << Seperator;
						break;
				}
			}
			else if(m_shmem->smRcp->GetReceipe(index).Pos[X_Axis] == 7){
				switch(m_shmem->smRcp->GetReceipe(index).Pos[Y_Axis]){
					case 0:
						outFile << "13" << Seperator;
						break;
					case 1:
						outFile << "8" << Seperator;
						break;
				}
			}
			else if(m_shmem->smRcp->GetReceipe(index).Pos[X_Axis] == 8){
				switch(m_shmem->smRcp->GetReceipe(index).Pos[Y_Axis]){
					case 0:
						outFile << "12" << Seperator;
						break;
					case 1:
						outFile << "9" << Seperator;
						break;
				}
			}
			else if(m_shmem->smRcp->GetReceipe(index).Pos[X_Axis] == 9){
				switch(m_shmem->smRcp->GetReceipe(index).Pos[Y_Axis]){
					case 0:
						outFile << "11" << Seperator;
						break;
					case 1:
						outFile << "10" << Seperator;
						break;
				}
			}

			if(m_shmem->smRcp->GetReceipe(index).rType == DipAndOut){			
				outFile << "DipAndOut" << Seperator;
			}
			else if(m_shmem->smRcp->GetReceipe(index).rType == DipAndOut_Gauze){
				outFile << "Gauze" << Seperator;
			}
			else if(m_shmem->smRcp->GetReceipe(index).rType == Dip){
				outFile << "Dips" << Seperator;
			}
			else if(m_shmem->smRcp->GetReceipe(index).rType == Wait){
				outFile << "Wait" << Seperator;
			}
			else if(m_shmem->smRcp->GetReceipe(index).rType == Load_Dip){
				outFile << "LoadDip" << Seperator;
			}
			else if(m_shmem->smRcp->GetReceipe(index).rType == Finish){
				outFile << "Finish" << Seperator;
			}
		

			if(m_shmem->smRcp->GetReceipe(index).rType == Dip){
				Work = m_shmem->smRcp->GetReceipe(index).time/1000;
				outFile << Work << Seperator;
			}
			else if(m_shmem->smRcp->GetReceipe(index).rType == Wait){
				Work = m_shmem->smRcp->GetReceipe(index).time/1000;
				outFile << Work << Seperator;
			}
			else if(m_shmem->smRcp->GetReceipe(index).rType == DipAndOut || m_shmem->smRcp->GetReceipe(index).rType == DipAndOut_Gauze){
				Work = m_shmem->smRcp->GetReceipe(index).time;
				outFile << Work << Seperator;
			}
			else if(m_shmem->smRcp->GetReceipe(index).rType == Load_Dip){
				Work = m_shmem->smRcp->GetReceipe(index).time;
				outFile << Work << Seperator;
			}
			else{
				outFile << Work << Seperator;
			}		

			if(m_shmem->smRcp->GetReceipe(index).display == true){
				outFile << "Yes" << endl;
			}
			else if(m_shmem->smRcp->GetReceipe(index).display == false){
				outFile << "No" << endl;
			}
		}

		if(index == m_shmem->smRcp->nReceipe)
		{
			theApp.Message = _T("Export Recipe has been finished successfully.");
			dlg.DoModal();
		}
		else
		{
			theApp.Message = _T("Export Recipe has not been finished.\nPlease try again.");
			dlg.DoModal();
		}

	}


	outFile.close();

	::LeaveCriticalSection( &FileWorkSync );
}


void CSetupRecipeDlg::ImportRecipe()
{
	::EnterCriticalSection( &FileWorkSync );

	CTime cTime = CTime::GetCurrentTime();

	CString strFileName;

//	//CList<CC2_InventoryData*, CC2_InventoryData*> * tempInventoryList;

	POSITION lstpos;

	CString m_strPath;
	CString m_strFolderPath;
	CStdioFile ftxt;

	CFileException kEx;

	CFileDialog dlg(TRUE, _T("*.csv"), NULL, OFN_FILEMUSTEXIST, _T("CSV Files(*.csv)|*.csv|"), NULL);

	vector<CString> data[5];

	int Step;
	int Stage; 
	CString WorkType;
	int Work;
	CString Display;

	CString strStep;
	CString strStage;
	CString strWork;

	CMessageDlg MsgDlg;

	if (dlg.DoModal() == IDOK)
	{
		m_strPath = dlg.GetPathName();
		char charPtr[500];

		CString file_name = dlg.GetFileName();
		CString m_strStatus_temp;
		strFileName += "File name: ";
		strFileName += file_name;
		strFileName += "\r\n";

		// Set path to load 
		strFileName += "File path: ";
		strFileName += m_strPath;
		strFileName += "\r\n";

		// Save folder path for further saving 
		m_strFolderPath = m_strPath.Left(m_strPath.GetLength() - file_name.GetLength());
		strFileName += "Folder path: ";
		strFileName += m_strFolderPath;
		strFileName += "\r\n";

		// 1. Count number of items
		int nr_data = 0;
		CString strOrgData(_T(""));
		CString strData[6] = {_T(""),};

		ifstream inFile(m_strPath);

		char buf[256] = {0};

		while( !inFile.eof() )
		{
			memset(buf, 0, 256);
			
			inFile.getline(buf, 256);

			strOrgData = (LPSTR)buf;
			strOrgData.Replace(_T("\r"), _T(""));
			strOrgData.Replace(_T("\n"), _T(""));

			if( strOrgData.IsEmpty() )
				continue;

			for(int i = 0; i < 5 ; i++)
			{
				::AfxExtractSubString(strData[i],strOrgData,i,',');
				data[i].push_back( strData[i] );
			}
			nr_data++;
		}

		bool dataReadRtn = true;

		RecipeDataList.RemoveAll();

		// 2. Allocate memory & Load
		for (int i = 1 ; i < nr_data ; i++) 
		{
			CRecipeData* TempRecipeData = new CRecipeData();
			TempRecipeData->SetStep( _ttoi( (CString) data[0][i] ) );
			TempRecipeData->SetStage( _ttoi( (CString) data[1][i] ) );
			TempRecipeData->SetWorkType( (CString) data[2][i] );
			TempRecipeData->SetWork( _ttoi( (CString) data[3][i] ) );
			TempRecipeData->SetDisplay( (CString) data[4][i] );

			int a = _ttoi( (CString) data[2][i] );

			if(i == nr_data-1)
			{
				if( 0 == TempRecipeData->GetStep() ||
					0 == TempRecipeData->GetStage() ||
					0 != atoi( (CStringA)TempRecipeData->GetWorkType()  ) ||
					0 > TempRecipeData->GetWork()  ||
					0 != atoi( (CStringA)TempRecipeData->GetDisplay() ) )	//파일 마지막에 개행문자 있을 경우
				{
					dataReadRtn = false;

					delete TempRecipeData;
					break;
				}

				if( 0 == TempRecipeData->GetStep() ||
					0 == TempRecipeData->GetStage() ||
					_T("") == TempRecipeData->GetWorkType() ||
					0 > TempRecipeData->GetWork() ||
					_T("") == TempRecipeData->GetDisplay() )	//파일 마지막에 개행문자 있을 경우
				{
					dataReadRtn = false;

					delete TempRecipeData;
					break;
				}

			}
			else
			{
				if( 0 == TempRecipeData->GetStep() ||
					0 == TempRecipeData->GetStage()  ||
					0 != atoi( (CStringA)TempRecipeData->GetWorkType()  ) ||
					0 == TempRecipeData->GetWork() ||
					0 != atoi( (CStringA)TempRecipeData->GetDisplay() ) )	//파일 마지막에 개행문자 있을 경우
				{
					dataReadRtn = false;

					delete TempRecipeData;
					break;
				}

				if( 0 == TempRecipeData->GetStep() ||
					0 == TempRecipeData->GetStage() ||
					_T("") == TempRecipeData->GetWorkType() ||
					0 == TempRecipeData->GetWork() ||
					_T("") == TempRecipeData->GetDisplay() )	//파일 마지막에 개행문자 있을 경우
				{
					dataReadRtn = false;

					delete TempRecipeData;
					break;
				}
			}
				
			RecipeDataList.AddTail(TempRecipeData);
		}

		bool ValidCheckRtn = false;

		if(dataReadRtn)
		{
			ValidCheckRtn = ValidDataCheck(RecipeDataList);

			if( ValidCheckRtn )
			{
				m_List_Recipe.DeleteAllItems();

			// 3. Show data loaded 
				for( int i=0 ; i < /*nr_data-1*/RecipeDataList.GetSize() ; i++ )
				{
					lstpos = RecipeDataList.FindIndex(i);

					Step = RecipeDataList.GetAt(lstpos)->GetStep();
					Stage = RecipeDataList.GetAt(lstpos)->GetStage();
					WorkType = RecipeDataList.GetAt(lstpos)->GetWorkType();
					Work = RecipeDataList.GetAt(lstpos)->GetWork();
					Display = RecipeDataList.GetAt(lstpos)->GetDisplay();


					strStep.Format(_T("%d"),Step);		
					strStage.Format(_T("%d"),Stage);
					strWork.Format(_T("%d"),Work);


					m_List_Recipe.InsertItem( i, _T("") );
					m_List_Recipe.SetItemText( i, 0, strStep );
					m_List_Recipe.SetItemText( i, 1, strStage );
					m_List_Recipe.SetItemText( i, 2, WorkType );
					m_List_Recipe.SetItemText( i, 3, strWork );

					m_List_Recipe.SetItemText( i, 5, Display );


					if(WorkType == _T("DipAndOut"))
					{
						m_List_Recipe.SetItemText(i, 4, _T("times"));
					}
					else if(WorkType == _T("Gauze"))
					{
						m_List_Recipe.SetItemText(i, 4, _T("times"));
					}
					else if(WorkType == _T("Dips"))
					{
						m_List_Recipe.SetItemText(i, 4, _T("sec"));
					}
					else if(WorkType == _T("Wait"))
					{
						m_List_Recipe.SetItemText(i, 4, _T("sec"));
					}
					else if(WorkType == _T("LoadDip"))
					{
						m_List_Recipe.SetItemText(i, 4, _T("times"));
					}
					else
					{
						m_List_Recipe.SetItemText(i, 4, _T(""));
					}
				}

				UpdateData(FALSE);

				GetDlgItem(IDC_BUTTON_RECIPESELECT)->SetWindowTextW(_T(""));

				OnBnClickedButtonSave();
			}
			else
			{
				theApp.Message = _T("There is wrong data in the imported recipe file.");
				MsgDlg.DoModal();
			}
		}
		else
		{
			theApp.Message = _T("There is Null Data in the imported recipe file.");
			MsgDlg.DoModal();
		}
		
		inFile.close();
	}

	for(int i = 0; i < 5 ; i++)
	{
		data[i].clear();
	}




	::LeaveCriticalSection( &FileWorkSync );

}


void CSetupRecipeDlg::LayoutNameUpdate()
{
	//1. List 아래의 Bath 그림.
	pSetupRecipeWnd_->StageNumber(theApp.LayoutSol);
	
	//2. List 3번째 열 Solution Name을 표시.
	CReceipe TempRcp = *m_shmem->smRcp;
	int numRecipe = TempRcp.nReceipe;

	for(int index = 0; index < numRecipe;index++)
	{
		ConvertStagetoSolution(index);
	}
}

void CSetupRecipeDlg::ConvertStagetoSolution(int listIndex)
{
	CString strStage = m_List_Recipe.GetItemText(listIndex, 1);
	int stageNum = _wtoi(strStage);
	int posX = 0;
	int posY = 0;

	if( stageNum < 11)
	{
		posX = stageNum-1;
		posY = 1;
	}
	else if(stageNum > 10)
	{
		posX = 20-stageNum;
		posY = 0;
	}

	int layoutIndex = posY + (2 * posX);
	CString strSolutionName = theApp.LayoutSol[layoutIndex];

	m_List_Recipe.SetItemText(listIndex, 2, strSolutionName);
}


void CSetupRecipeDlg::OnBnClickedButtonImport()
{
	ImportRecipe();
}


BOOL CSetupRecipeDlg::OnDeiceChange(UINT nEventType, DWORD_PTR dwData)
{

	DEV_BROADCAST_HDR *pDevBroadcastHdr = (DEV_BROADCAST_HDR*)dwData;
	DEV_BROADCAST_PORT *pDevBroadcastPort = NULL;
	CString sStorage = _T("");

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
		break;
		case DBT_DEVICEREMOVECOMPLETE:
		break;
	}
	return TRUE;
}

LRESULT CSetupRecipeDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
 //   CString str;

	//if(message == WM_DEVICECHANGE)
	//{

 //       UINT eventa = (UINT)wParam;
 //       switch(eventa)
	//	{
 //           case DBT_DEVICEARRIVAL :
 //               // USB에 새로운 장치가 연결되어 사용가능한 상태가 된 경우...
 //               str = "A device has been inserted and is now available.";
 //               break;
 //           case DBT_DEVICEQUERYREMOVEFAILED :
 //               // USB에서 어떤 장치가 제거된 경우...
 //               str = "A request to remove a device has been canceled.";
 //               break;
	//	}
 //   }
 //
 //   if(!str.IsEmpty()) 
	//	MessageBox(str, _T("디바이스가 변경되었습니다."), MB_OK);

    return CDialog::DefWindowProc(message, wParam, lParam);
}