// RecipeSelectDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "RecipeSelectDlg.h"
#include "MessageDlg.h"

// CRecipeSelectDlg 대화 상자입니다.
#define MAX_RECIPE_NUM 20

IMPLEMENT_DYNAMIC(CRecipeSelectDlg, CDialog)


CRecipeSelectDlg::CRecipeSelectDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRecipeSelectDlg::IDD, pParent)
{
	LSavedItem = -1;
	LSavedSubitem = 0;
	RecipeListIndex = -1;

	iMaxCount = 0;

	m_pRecipe= CReceipe::Instance();
	m_pRecipeMgr = theApp.m_pRecipeMgr;	
}


CRecipeSelectDlg::~CRecipeSelectDlg()
{
//	delete m_pRecipe;		//modify_final_200207 //수정 마지막_200207 
//	delete m_pRecipeMgr;
}

void CRecipeSelectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
//	DDX_Control(pDX, IDC_COMBO_LAYOUT, m_Combo_Layout);
	DDX_Control(pDX, IDC_LIST_RECIPESELECT, m_List_RecipeSelect);
}



void CRecipeSelectDlg::StartPageWork()
{

}

void CRecipeSelectDlg::StopPageWork()
{

}

BEGIN_MESSAGE_MAP(CRecipeSelectDlg, CDialog)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()

	ON_NOTIFY(LVN_KEYDOWN, IDC_LIST_RECIPESELECT, &CRecipeSelectDlg::OnLvnKeydownListRecipeselect)
	ON_NOTIFY(NM_CLICK, IDC_LIST_RECIPESELECT, &CRecipeSelectDlg::OnNMClickListRecipeselect)
	ON_BN_CLICKED(IDC_BUTTON_RECIPESELECTUP, &CRecipeSelectDlg::OnBnClickedButtonRecipeselectup)
	ON_BN_CLICKED(IDC_BUTTON_RECIPESELECTDOWN, &CRecipeSelectDlg::OnBnClickedButtonRecipeselectdown)
	ON_BN_CLICKED(IDOK, &CRecipeSelectDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CRecipeSelectDlg::OnBnClickedCancel)
END_MESSAGE_MAP()

void CRecipeSelectDlg::OnDestroy()
{
	CDialog::OnDestroy();
}
// CSetupLayoutDlg 메시지 처리기입니다.
BOOL CRecipeSelectDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	InsertHeadItemInit();
	theApp.LayNameIndex_ = 0;

	RecipeListIndex = -1;

	InitFont();
	

	int buff = MAX_RECIPE_NUM;

	CString pSRcpName[MAX_RECIPE_NUM];
	m_pRecipeMgr->GetNameList(pSRcpName, buff);
	iMaxCount = m_pRecipeMgr->GetMaxCount();

	if(iMaxCount <= 0 )
		return TRUE;

	LSavedItem = 0;

	for(int x=0; x<buff; x++)
	{
		if(pSRcpName[x].Trim() != _T(""))
			m_List_RecipeSelect.SetItemText( x, 1, pSRcpName[x] );
		else
			iMaxCount--;

		if(pSRcpName[x] == theApp.strRcp)
		{
			LSavedItem = x;
		}
	}
	
	m_List_RecipeSelect.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
	m_List_RecipeSelect.SetItemState(LSavedItem, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	m_List_RecipeSelect.EnsureVisible(LSavedItem, FALSE);
	m_List_RecipeSelect.SetFocus();
	

//	OnBnClickedButtonRecipeselectdown();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
HBRUSH CRecipeSelectDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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


void CRecipeSelectDlg::InsertHeadItemInit()
{
	CRect rect;
	CImageList m_image;

	m_List_RecipeSelect.DeleteAllItems();

	m_image.Create(1,35,ILC_COLORDDB,1,0);    
	m_List_RecipeSelect.SetImageList(&m_image,LVSIL_SMALL);  // Row size
	m_List_RecipeSelect.SetExtendedStyle (LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_List_RecipeSelect.GetClientRect(&rect);

	HFONT hNewFont;     
	hNewFont=CreateFont( 20,0,0,0,FW_BOLD,0,0,0,HANGEUL_CHARSET,3,2,1, VARIABLE_PITCH | FF_MODERN,_T("Arial")); 
	m_List_RecipeSelect.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);


	m_List_RecipeSelect.InsertColumn(-1,_T("Recipe List"),LVCFMT_CENTER,300,-1);


	m_List_RecipeSelect.InsertColumn(0,_T(""),LVCFMT_CENTER,0,-1);
	m_List_RecipeSelect.InsertColumn(1,_T(""),LVCFMT_CENTER,300,-1);


	for(int i=0; i<MAX_RECIPE_NUM; i++){
		m_List_RecipeSelect.InsertItem(i, _T(""));
	}
}

void CRecipeSelectDlg::InitFont()
{

	//GetDlgItem(IDC_EDIT_RECIPESELECT)->GetFont()->GetLogFont(&LogFont);


	//LogFont.lfWeight = 800;
	//LogFont.lfHeight = 16;

	//LogBtn.lfWeight = 600;
	//LogBtn.lfHeight = 13;
	//
	//font.CreateFontIndirect(&LogFont);	
	//bfont.CreateFontIndirect(&LogBtn);

	//GetDlgItem(IDC_EDIT_RECIPESELECT)->SetFont(&font);

}

void CRecipeSelectDlg::RecipeListUpdate()       // Setup Recipe combobox update
{	

	int buff = MAX_RECIPE_NUM;
	//CString* pSRcpName = new CString[buff];
	CString pSRcpName[MAX_RECIPE_NUM];
	m_pRecipeMgr->GetNameList(pSRcpName, buff);
	iMaxCount = m_pRecipeMgr->GetMaxCount();

	for(int x=0; x<buff; x++){
		if(pSRcpName[x].Trim() != _T(""))
			m_List_RecipeSelect.SetItemText( x, 1, pSRcpName[x] );
		else
			iMaxCount--;
	}

	
	//delete [] pSRcpName;

	//if(theApp.RcpNameIndex_ == 1){
	//	m_Combo_SRecipe.SetWindowText(theApp.strRcp);
	//}
	//else{
	//	m_Combo_SRecipe.SetWindowText(theApp.strRcp);
	//}
}

BOOL CRecipeSelectDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN)
		{
			//if(pMsg->hwnd == GetDlgItem(IDC_EDIT_RECIPESELECT)->GetSafeHwnd())
			//{
			//	CString str;
			//	GetDlgItemText(IDC_EDIT_RECIPESELECT, str);
			//	m_List_RecipeSelect.SetItemText(LSavedItem, LSavedSubitem, str);
			//	GetDlgItem(IDC_EDIT_RECIPESELECT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
			//}
			return TRUE;
		}
		if(pMsg->wParam == VK_ESCAPE)
		{
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}

void CRecipeSelectDlg::OnLvnKeydownListRecipeselect(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey == VK_F2)
	{
		if(LSavedItem != -1)
		{
			CRect rect;

			if(LSavedSubitem == 1){
				RecipeListIndex = 0;
				m_List_RecipeSelect.GetSubItemRect(LSavedItem, LSavedSubitem, LVIR_BOUNDS, rect);
				m_List_RecipeSelect.ClientToScreen(rect);
				this->ScreenToClient(rect);
				GetDlgItem(IDC_EDIT_RECIPESELECT)->SetWindowText(m_List_RecipeSelect.GetItemText(LSavedItem, LSavedSubitem));
				GetDlgItem(IDC_EDIT_RECIPESELECT)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
				GetDlgItem(IDC_EDIT_RECIPESELECT)->SetFocus();
			}
		}
	}
		*pResult = 0;
}

void CRecipeSelectDlg::OnNMClickListRecipeselect(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;

	LSavedItem = LSavedSubitem = -1;
//	GetDlgItem(IDC_EDIT_RECIPESELECT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
	
	iMaxCount = m_pRecipeMgr->GetMaxCount();

	if(pNMView->iItem != -1)
	{
		CString tempStr = m_List_RecipeSelect.GetItemText(pNMView->iItem, 1);

		if(tempStr != _T(""))
		{
			LSavedItem = pNMView->iItem;
			LSavedSubitem = pNMView->iSubItem;
		}
		else
		{
			LSavedItem = iMaxCount -1;
			m_List_RecipeSelect.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
			m_List_RecipeSelect.SetItemState(LSavedItem, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
			m_List_RecipeSelect.EnsureVisible(LSavedItem, FALSE);
			m_List_RecipeSelect.SetFocus();
		}
	}

	*pResult = 0;
}

void CRecipeSelectDlg::OnBnClickedButtonRecipeselectup()
{
	if(RecipeListIndex > 0)
		RecipeListIndex--;
	else
		RecipeListIndex = 0;

	m_List_RecipeSelect.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
	m_List_RecipeSelect.SetItemState(RecipeListIndex, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	m_List_RecipeSelect.EnsureVisible(RecipeListIndex, FALSE);
	m_List_RecipeSelect.SetFocus();

	LSavedItem = RecipeListIndex;
}

void CRecipeSelectDlg::OnBnClickedButtonRecipeselectdown()
{
	CString tempStr = m_List_RecipeSelect.GetItemText(RecipeListIndex+1, 1);

	if( RecipeListIndex < MAX_RECIPE_NUM && tempStr != _T("") )
		RecipeListIndex++;
	else
		RecipeListIndex = 0;
	
	m_List_RecipeSelect.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
	m_List_RecipeSelect.SetItemState(RecipeListIndex, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	m_List_RecipeSelect.EnsureVisible(RecipeListIndex, FALSE);
	m_List_RecipeSelect.SetFocus();


	LSavedItem = RecipeListIndex;
}


void CRecipeSelectDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//m_pRecipeMgr->ChangeMatchedLayout(pRcpName[RecipeListIndex], pLayName[LayoutListIndex]);
	CString strRecipe = _T("");
	CString strLayout = _T("");

	strRecipe = m_List_RecipeSelect.GetItemText(LSavedItem, 1);
	m_pRecipeMgr->GetMatchedLayoutName(&strLayout, strRecipe);
	theApp.strRcp = strRecipe;
	theApp.strLay = strLayout;

	theApp.m_pLayoutMgr->ReadLayout(theApp.m_pLayout, theApp.strLay);
	theApp.ConvertLayout();

	::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);

	OnOK();
}


void CRecipeSelectDlg::OnBnClickedCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnCancel();
}
