// RecipeLayoutChangeDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "RecipeLayoutChangeDlg.h"
#include "MessageDlg.h"


// CRecipeLayoutChangeDlg 대화 상자입니다.

#define MAX_RECIPE_NUM 20

IMPLEMENT_DYNAMIC(CRecipeLayoutChangeDlg, CDialog)

CRecipeLayoutChangeDlg::CRecipeLayoutChangeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRecipeLayoutChangeDlg::IDD, pParent)
{
	m_pRecipeMgr = theApp.m_pRecipeMgr;	


	m_pLayout= new CLayout;
	m_pLayoutMgr = theApp.m_pLayoutMgr;	

	m_NumLayout = 0;
	m_NumRecipe = 0;

	RecipeListIndex = -1; 
}

CRecipeLayoutChangeDlg::~CRecipeLayoutChangeDlg()
{
	delete m_pLayout;
}

void CRecipeLayoutChangeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	
	DDX_Control(pDX, IDC_LIST_RECIPELAYOUTCHANGE_RECIPELIST, m_List_RecipeList);

	DDX_Control(pDX, IDC_LIST_RECIPELAYOUTCHANGE_LAYOUTLIST, m_List_LayoutList);
}


BEGIN_MESSAGE_MAP(CRecipeLayoutChangeDlg, CDialog)
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
	ON_NOTIFY(NM_CLICK, IDC_LIST_RECIPELAYOUTCHANGE_RECIPELIST, &CRecipeLayoutChangeDlg::OnNMClickListRecipelayoutchangeRecipelist)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LIST_RECIPELAYOUTCHANGE_RECIPELIST, &CRecipeLayoutChangeDlg::OnLvnKeydownListRecipelayoutchangeRecipelist)
	ON_BN_CLICKED(IDC_BUTTON_RECIPELAYOUTCHANGE_RECIPELISTDOWN, &CRecipeLayoutChangeDlg::OnBnClickedButtonRecipelayoutchangeRecipelistdown)
	ON_BN_CLICKED(IDC_BUTTON_RECIPELAYOUTCHANGE_RECIPELISTUP, &CRecipeLayoutChangeDlg::OnBnClickedButtonRecipelayoutchangeRecipelistup)
	ON_BN_CLICKED(IDC_BUTTON_RECIPELAYOUTCHANGE_LAYOUTLISTUP, &CRecipeLayoutChangeDlg::OnBnClickedButtonRecipelayoutchangeLayoutlistup)
	ON_BN_CLICKED(IDC_BUTTON_RECIPELAYOUTCHANGE_LAYOUTLISTDOWN, &CRecipeLayoutChangeDlg::OnBnClickedButtonRecipelayoutchangeLayoutlistdown)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LIST_RECIPELAYOUTCHANGE_LAYOUTLIST, &CRecipeLayoutChangeDlg::OnLvnKeydownListRecipelayoutchangeLayoutlist)
	ON_NOTIFY(NM_CLICK, IDC_LIST_RECIPELAYOUTCHANGE_LAYOUTLIST, &CRecipeLayoutChangeDlg::OnNMClickListRecipelayoutchangeLayoutlist)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_LIST_RECIPELAYOUTCHANGE_RECIPELIST, &CRecipeLayoutChangeDlg::OnNMCustomdrawListRecipelayoutchangeRecipelist)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_LIST_RECIPELAYOUTCHANGE_LAYOUTLIST, &CRecipeLayoutChangeDlg::OnNMCustomdrawListRecipelayoutchangeLayoutlist)
	ON_BN_CLICKED(IDOK, &CRecipeLayoutChangeDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CRecipeLayoutChangeDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// CRecipeLayoutChangeDlg 메시지 처리기입니다.
HBRUSH CRecipeLayoutChangeDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

void CRecipeLayoutChangeDlg::OnDestroy()
{
	delete [] pRcpName;	

	delete [] pLayName;	
	CDialog::OnDestroy();
}

// CSetupLayoutDlg 메시지 처리기입니다.
BOOL CRecipeLayoutChangeDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

//	m_List_RecipeList.EnableWindow(FALSE);
//	m_List_LayoutList.EnableWindow(FALSE);

	InsertHeadItemInit();
	InsertHeadItemInit2();
	theApp.LayNameIndex_ = 0;

	InitFont();

	m_NumLayout = 0;
	m_NumRecipe = 0;

	RecipeListUpdate();

	RecipeListIndex = (getCurruntRecipeIndex() == -1 ? 0 : getCurruntRecipeIndex());

	LayoutListUpdate();

	OnBnClickedButtonRecipelayoutchangeRecipelistdown();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

int CRecipeLayoutChangeDlg::getCurruntRecipeIndex()
{
	int i = 0;
	int rtn = -1;

	for( i = 0; i < MAX_RECIPE_NUM; i++)
	{
		if( theApp.strRcp == pRcpName[i] )
		{
			rtn = i;
		}
	}
	return rtn;
}

void CRecipeLayoutChangeDlg::InsertHeadItemInit()
{
	CRect rect;
	CImageList m_image;

	m_List_RecipeList.DeleteAllItems();

	m_image.Create(1,35,ILC_COLORDDB,1,0);    
	m_List_RecipeList.SetImageList(&m_image,LVSIL_SMALL);  // Row size
	m_List_RecipeList.SetExtendedStyle (LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_List_RecipeList.GetClientRect(&rect);

	HFONT hNewFont;     
	hNewFont=CreateFont( 20,0,0,0,FW_BOLD,0,0,0,HANGEUL_CHARSET,3,2,1, VARIABLE_PITCH | FF_MODERN,_T("Arial")); 
	m_List_RecipeList.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);

	m_List_RecipeList.InsertColumn(0,_T("Recipe List"),LVCFMT_CENTER,210,-1);


	m_List_RecipeList.InsertColumn(0,_T(""),LVCFMT_CENTER,0,-1);
	m_List_RecipeList.InsertColumn(1,_T(""),LVCFMT_CENTER,210,-1);


	for(int i=0; i<MAX_RECIPE_NUM; i++){
		m_List_RecipeList.InsertItem(i, _T(""));
	}
}

void CRecipeLayoutChangeDlg::InsertHeadItemInit2()
{
	CRect rect;
	CImageList m_image;

	m_List_LayoutList.DeleteAllItems();

	m_image.Create(1,35,ILC_COLORDDB,1,0);    
	m_List_LayoutList.SetImageList(&m_image,LVSIL_SMALL);  // Row size
	m_List_LayoutList.SetExtendedStyle (LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_List_LayoutList.GetClientRect(&rect);

	HFONT hNewFont;     
	hNewFont=CreateFont( 20,0,0,0,FW_BOLD,0,0,0,HANGEUL_CHARSET,3,2,1, VARIABLE_PITCH | FF_MODERN,_T("Arial")); 
	m_List_LayoutList.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);

	m_List_LayoutList.InsertColumn(0,_T("Layout List"),LVCFMT_CENTER,210,-1);


	m_List_LayoutList.InsertColumn(0,_T(""),LVCFMT_CENTER,0,-1);
	m_List_LayoutList.InsertColumn(1,_T(""),LVCFMT_CENTER,210,-1);


	for(int i=0; i<MAX_LAYOUT_NUM; i++){
		m_List_LayoutList.InsertItem(i, _T(""));
	}
}

void CRecipeLayoutChangeDlg::InitFont()
{

	//GetDlgItem(IDC_EDIT_RECIPESELECT)->GetFont()->GetLogFont(&LogFont);


	LogFont.lfWeight = 800;
	LogFont.lfHeight = 16;

	LogBtn.lfWeight = 600;
	LogBtn.lfHeight = 13;
	
	font.CreateFontIndirect(&LogFont);	
	bfont.CreateFontIndirect(&LogBtn);

	//GetDlgItem(IDC_EDIT_RECIPESELECT)->SetFont(&font);

}

void CRecipeLayoutChangeDlg::RecipeListUpdate()       // Setup Recipe combobox update
{	

	int buff = MAX_RECIPE_NUM;
	pRcpName = new CString[buff];
	m_pRecipeMgr->GetNameList(pRcpName, buff);

	m_NumRecipe = 0;

	for(int x=0; x<buff; x++){
		if(pRcpName[x] != _T(""))
		{
			m_NumRecipe++;
			m_List_RecipeList.SetItemText( x, 1, pRcpName[x] );
		}
	}

}

void CRecipeLayoutChangeDlg::LayoutListUpdate()
{	

	int buff = MAX_LAYOUT_NUM;
	pLayName = new CString[buff];
	m_pLayoutMgr->GetNameList(pLayName, buff);

	m_NumLayout = 0;

	for(int x=0; x<buff; x++){
		if(pLayName[x] != _T(""))
		{
			m_NumLayout++;
			m_List_LayoutList.SetItemText( x, 1, pLayName[x] );
		}
		else
			break;
	}

//	::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 0, 0);
}


void CRecipeLayoutChangeDlg::MatchedLayoutSelection()
{
		CString matchedLayoutName = _T("");

		m_pRecipeMgr->GetMatchedLayoutName( &matchedLayoutName, pRcpName[RecipeListIndex] );

		if(matchedLayoutName == _T(""))
		{
			CMessageDlg dlg;
			theApp.Message = _T("There is no matched layout with selected recipe, Please choose layout.");
			dlg.DoModal();		
			LSavedItemLayout = 0;
		}
		else
		{
			int index = 0;

			for(index = 0; index< m_NumLayout; index++)
			{
				if(pLayName[index] == matchedLayoutName )
					break;
			}
			
			if(index < m_NumLayout)
			{
				LSavedItemLayout = index;
			}
			else
			{
				CMessageDlg dlg;
				theApp.Message = _T("There is no matched layout with selected recipe, Please choose layout.");
				dlg.DoModal();		
				LSavedItemLayout = 0;
			}
		}

		LayoutListIndex = LSavedItemLayout;
		m_List_LayoutList.Invalidate();
		m_List_LayoutList.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
		m_List_LayoutList.SetItemState(LSavedItemLayout, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
		m_List_LayoutList.EnsureVisible(LSavedItemLayout, FALSE);
		m_List_LayoutList.SetFocus();
		
		//CString strLayoutID = _T("-1");

		//m_pLayoutMgr->ReadIDFromLayoutMgr( &strLayoutID, matchedLayoutName);

		//int LayoutID = _ttoi(strLayoutID);

		//if(LayoutID < 0)
		//{
		//	LayoutID = 0;
		//	
		//	CMessageDlg dlg;

		//	theApp.Message = _T("There is no matched layout with selected recipe, Please choose layout.");

		//	dlg.DoModal();		
		//}
		//else
		//{
		//	LayoutListIndex = LayoutID;

		//	OnBnClickedButtonRecipelayoutchangeLayoutlistdown();
			//m_List_LayoutList.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
			//m_List_LayoutList.SetItemState(LayoutListIndex, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
			//m_List_LayoutList.EnsureVisible(LayoutListIndex, FALSE);
		//}
}

BOOL CRecipeLayoutChangeDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN)
		{
//			if(pMsg->hwnd == GetDlgItem(IDC_EDIT_RECIPESELECT)->GetSafeHwnd())
			{
				CString str;
//				GetDlgItemText(IDC_EDIT_RECIPESELECT, str);
				m_List_RecipeList.SetItemText(LSavedItemRecipe, LSavedSubitemRecipe, str);
//				GetDlgItem(IDC_EDIT_RECIPESELECT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
			}
			return TRUE;
		}
		if(pMsg->wParam == VK_ESCAPE)
		{
			return TRUE;
		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}


void CRecipeLayoutChangeDlg::OnLvnKeydownListRecipelayoutchangeLayoutlist(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey == VK_F2)
	{
		if(LSavedItemLayout != -1)
		{
			CRect rect;

			if(LSavedSubitemLayout == 1){
				m_List_LayoutList.GetSubItemRect(LSavedItemLayout, LSavedSubitemLayout, LVIR_BOUNDS, rect);
				m_List_LayoutList.ClientToScreen(rect);
				this->ScreenToClient(rect);
//				GetDlgItem(IDC_EDIT_RECIPESELECT)->SetWindowText(m_List_RecipeSelect.GetItemText(LSavedItemRecipe, LSavedSubitemRecipe));
//				GetDlgItem(IDC_EDIT_RECIPESELECT)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
//				GetDlgItem(IDC_EDIT_RECIPESELECT)->SetFocus();
			}
		}
	}
		*pResult = 0;
}

void CRecipeLayoutChangeDlg::OnNMClickListRecipelayoutchangeLayoutlist(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;

	LSavedItemLayout = LSavedSubitemLayout = -1;
//	GetDlgItem(IDC_EDIT_RECIPESELECT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);

	if(pNMView->iItem != -1)
	{
		CString tempStr = m_List_LayoutList.GetItemText(pNMView->iItem, 1);
		if(tempStr != _T(""))
		{
			LSavedItemLayout = pNMView->iItem;
			LSavedSubitemLayout = pNMView->iSubItem;
		}
		else
		{
			LSavedItemLayout = m_NumLayout -1;
			//m_List_LayoutList.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
			//m_List_LayoutList.SetItemState(LSavedItemLayout, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
			//m_List_LayoutList.EnsureVisible(LSavedItemLayout, FALSE);
			//m_List_LayoutList.SetFocus();
		}
		LayoutListIndex = LSavedItemLayout;
		m_List_LayoutList.Invalidate();
		m_List_LayoutList.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
		m_List_LayoutList.SetItemState(LSavedItemLayout, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
		m_List_LayoutList.EnsureVisible(LSavedItemLayout, FALSE);
		m_List_LayoutList.SetFocus();
	}


	//if(pNMView->iItem != -1)
	//{
	//	LSavedItemLayout = pNMView->iItem;
	//	LSavedSubitemLayout = pNMView->iSubItem;
	//	LayoutListIndex = LSavedItemLayout;
	//
	//	m_List_LayoutList.Invalidate();
	//	LayoutListIndex--;
	//	OnBnClickedButtonRecipelayoutchangeLayoutlistdown();
	//}

	*pResult = 0;
}


void CRecipeLayoutChangeDlg::OnNMClickListRecipelayoutchangeRecipelist(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;

	LSavedItemRecipe = LSavedSubitemRecipe = -1;
//	GetDlgItem(IDC_EDIT_RECIPESELECT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);

	
	if(pNMView->iItem != -1)
	{
		CString tempStr = m_List_RecipeList.GetItemText(pNMView->iItem, 1);
		if(tempStr != _T(""))
		{
			LSavedItemRecipe = pNMView->iItem;
			LSavedSubitemRecipe = pNMView->iSubItem;
		}
		else
		{
			LSavedItemRecipe = m_NumRecipe -1;
			//m_List_RecipeList.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
			//m_List_RecipeList.SetItemState(LSavedItemRecipe, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
			//m_List_RecipeList.EnsureVisible(LSavedItemRecipe, FALSE);
			//m_List_RecipeList.SetFocus();
		}

		RecipeListIndex = LSavedItemRecipe;
		m_List_RecipeList.Invalidate();
		m_List_RecipeList.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
		m_List_RecipeList.SetItemState(LSavedItemRecipe, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
		m_List_RecipeList.EnsureVisible(LSavedItemRecipe, FALSE);
		m_List_RecipeList.SetFocus();

		MatchedLayoutSelection();
	}

	//if(pNMView->iItem != -1)
	//{
	//	LSavedItemRecipe = pNMView->iItem;
	//	LSavedSubitemRecipe = pNMView->iSubItem;
	//	RecipeListIndex = LSavedItemRecipe;
	//
	//	m_List_RecipeList.Invalidate();
	//	RecipeListIndex--;
	//	OnBnClickedButtonRecipelayoutchangeRecipelistdown();
	//}

	*pResult = 0;
}

void CRecipeLayoutChangeDlg::OnLvnKeydownListRecipelayoutchangeRecipelist(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey == VK_F2)
	{
		if(LSavedItemRecipe != -1)
		{
			CRect rect;

			if(LSavedSubitemRecipe == 1){
				m_List_RecipeList.GetSubItemRect(LSavedItemRecipe, LSavedSubitemRecipe, LVIR_BOUNDS, rect);
				m_List_RecipeList.ClientToScreen(rect);
				this->ScreenToClient(rect);
//				GetDlgItem(IDC_EDIT_RECIPESELECT)->SetWindowText(m_List_RecipeSelect.GetItemText(LSavedItemRecipe, LSavedSubitemRecipe));
//				GetDlgItem(IDC_EDIT_RECIPESELECT)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
//				GetDlgItem(IDC_EDIT_RECIPESELECT)->SetFocus();
			}

		}
	}
		*pResult = 0;
}

void CRecipeLayoutChangeDlg::OnBnClickedButtonRecipelayoutchangeRecipelistdown()
{

	if( RecipeListIndex < MAX_RECIPE_NUM )
	{
		if(pRcpName[RecipeListIndex] == _T(""))
		{
			RecipeListIndex = 0;
		}
	}
	
	m_List_RecipeList.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
	m_List_RecipeList.SetItemState(RecipeListIndex, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	m_List_RecipeList.EnsureVisible(RecipeListIndex, FALSE);
//	m_List_RecipeList.SetFocus();


	LSavedItemRecipe = RecipeListIndex;

	MatchedLayoutSelection();
}

void CRecipeLayoutChangeDlg::OnBnClickedButtonRecipelayoutchangeRecipelistup()
{
	if(RecipeListIndex > 0)
		RecipeListIndex--;
	else
		RecipeListIndex = 0;

	m_List_RecipeList.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
	m_List_RecipeList.SetItemState(RecipeListIndex, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	m_List_RecipeList.EnsureVisible(RecipeListIndex, FALSE);
//	m_List_RecipeList.SetFocus();

	LSavedItemRecipe = RecipeListIndex;

	MatchedLayoutSelection();
}

void CRecipeLayoutChangeDlg::OnBnClickedButtonRecipelayoutchangeLayoutlistup()
{
	if(LayoutListIndex > 0)
		LayoutListIndex--;
	else
		LayoutListIndex = 0;

	m_List_LayoutList.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
	m_List_LayoutList.SetItemState(LayoutListIndex, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	m_List_LayoutList.EnsureVisible(LayoutListIndex, FALSE);
//	m_List_LayoutList.SetFocus();

	LSavedItemLayout = LayoutListIndex;
}

void CRecipeLayoutChangeDlg::OnBnClickedButtonRecipelayoutchangeLayoutlistdown()
{

	if(LayoutListIndex < MAX_LAYOUT_NUM)
	{
		if(pLayName[LayoutListIndex + 1] != _T(""))
		{
			LayoutListIndex++;
		}
	}

	m_List_LayoutList.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
	m_List_LayoutList.SetItemState(LayoutListIndex, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	m_List_LayoutList.EnsureVisible(LayoutListIndex, FALSE);
//	m_List_LayoutList.SetFocus();


	LSavedItemLayout = LayoutListIndex;
}

void CRecipeLayoutChangeDlg::OnNMCustomdrawListRecipelayoutchangeRecipelist(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

	if(pNMCD->dwDrawStage == CDDS_PREPAINT){
		*pResult = (LRESULT)CDRF_NOTIFYITEMDRAW; 
		return; // 여기서 함수를 빠져 나가야 *pResult 값이 유지된다.
	}
 
	if(pNMCD->dwDrawStage == CDDS_ITEMPREPAINT){ 

        // 한 줄 (row) 가 그려질 때. 여기서만 설정하면 한 줄이 모두 동일하게 설정이 된다.
		if(m_List_RecipeList.GetItemData(pNMCD->dwItemSpec) == 0){//dwItemSpec 이 현재 그려지는 row index
			NMLVCUSTOMDRAW *pDraw = (NMLVCUSTOMDRAW*)(pNMHDR); 
 			pDraw->clrText = RGB(0,0,0);
			pDraw->clrTextBk = RGB(255,255,255);
//			*pResult = (LRESULT)CDRF_NEWFONT;//여기서 나가면 sub-item 이 변경되지 않는다.
			*pResult = (LRESULT)CDRF_NOTIFYSUBITEMDRAW;//sub-item 을 변경하기 위해서. 

			return;//여기서 중단해야 *pResult 값이 유지된다.
		}
		else{ // When all matrices are already made. 
			NMLVCUSTOMDRAW *pDraw = (NMLVCUSTOMDRAW*)(pNMHDR); 
 			pDraw->clrText = 0x0; 
			pDraw->clrTextBk = RGB(255,255,196);  
			*pResult = (LRESULT)CDRF_NEWFONT; 
			return; 
		}
	}
	else if(pNMCD->dwDrawStage == (CDDS_SUBITEM | CDDS_ITEMPREPAINT)){	
                // sub-item 이 그려지는 순간. 위에서 *pResult 에 CDRF_NOTIFYSUBITEMDRAW 를 해서 여기로

                // 올 수 있었던 것이다.

		NMLVCUSTOMDRAW *pDraw = (NMLVCUSTOMDRAW*)(pNMHDR);
		CString text= m_List_RecipeList.GetItemText(pNMCD->dwItemSpec, pDraw->iSubItem);

		int tempSavedItem = LSavedItemRecipe;

		if(tempSavedItem < 0)
		{
			tempSavedItem = 0;
		}

		if(pNMCD->dwItemSpec == tempSavedItem){
 			pDraw->clrText = RGB(255,255,255);
			pDraw->clrTextBk = RGB(0,0,132);
		}
		else{
 			pDraw->clrText = RGB(0,0,0);
			pDraw->clrTextBk = RGB(255,255,255);
		}
		
		*pResult = (LRESULT)CDRF_NEWFONT; // 이렇게 해야 설정한 대로 그려진다.
		return;
	}
	//else
	//{
	//	NMLVCUSTOMDRAW *pDraw = (NMLVCUSTOMDRAW*)(pNMHDR); 
	//	CString text= m_List_RecipeList.GetItemText(pNMCD->dwItemSpec, pDraw->iSubItem); 

	//	pDraw->clrText = RGB(0,0,0);
	//	pDraw->clrTextBk = RGB(255,255,255);

	//	*pResult = (LRESULT)CDRF_NEWFONT; // 이렇게 해야 설정한 대로 그려진다.
	//}
 
	*pResult = 0;
}

void CRecipeLayoutChangeDlg::OnNMCustomdrawListRecipelayoutchangeLayoutlist(NMHDR *pNMHDR, LRESULT *pResult)
{
	//LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	//// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//*pResult = 0;

	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);

	if(pNMCD->dwDrawStage == CDDS_PREPAINT){
		*pResult = (LRESULT)CDRF_NOTIFYITEMDRAW; 
		return; // 여기서 함수를 빠져 나가야 *pResult 값이 유지된다.
	}
 
	if(pNMCD->dwDrawStage == CDDS_ITEMPREPAINT){ 

        // 한 줄 (row) 가 그려질 때. 여기서만 설정하면 한 줄이 모두 동일하게 설정이 된다.
		if(m_List_RecipeList.GetItemData(pNMCD->dwItemSpec) == 0){//dwItemSpec 이 현재 그려지는 row index
			NMLVCUSTOMDRAW *pDraw = (NMLVCUSTOMDRAW*)(pNMHDR); 
 			pDraw->clrText = RGB(0,0,0);
			pDraw->clrTextBk = RGB(255,255,255);
//			*pResult = (LRESULT)CDRF_NEWFONT;//여기서 나가면 sub-item 이 변경되지 않는다.
			*pResult = (LRESULT)CDRF_NOTIFYSUBITEMDRAW;//sub-item 을 변경하기 위해서. 

			return;//여기서 중단해야 *pResult 값이 유지된다.
		}
		else{ // When all matrices are already made. 
			NMLVCUSTOMDRAW *pDraw = (NMLVCUSTOMDRAW*)(pNMHDR); 
 			pDraw->clrText = 0x0; 
			pDraw->clrTextBk = RGB(255,255,196);  
			*pResult = (LRESULT)CDRF_NEWFONT; 
			return; 
		}
	}
	else if(pNMCD->dwDrawStage == (CDDS_SUBITEM | CDDS_ITEMPREPAINT)){	
                // sub-item 이 그려지는 순간. 위에서 *pResult 에 CDRF_NOTIFYSUBITEMDRAW 를 해서 여기로

                // 올 수 있었던 것이다.

		NMLVCUSTOMDRAW *pDraw = (NMLVCUSTOMDRAW*)(pNMHDR); 
		CString text= m_List_RecipeList.GetItemText(pNMCD->dwItemSpec, pDraw->iSubItem); 

		int tempSavedItem = LSavedItemLayout;

		if(tempSavedItem < 0)
		{
			tempSavedItem = 0;
		}

		if(pNMCD->dwItemSpec == tempSavedItem){
 			pDraw->clrText = RGB(255,255,255);
			pDraw->clrTextBk = RGB(0,0,132);
		}
		else{
 			pDraw->clrText = RGB(0,0,0);
			pDraw->clrTextBk = RGB(255,255,255);
		}
		
		*pResult = (LRESULT)CDRF_NEWFONT; // 이렇게 해야 설정한 대로 그려진다.
		return;
	}
 
	*pResult = 0;
}

void CRecipeLayoutChangeDlg::OnBnClickedOk()
{
	// COperGui2Dlg::OnRecipeLayoutChangeBtn(WPARAM wparam, LPARAM lparam) 참고.

	//m_pRecipeMgr->ChangeMatchedLayout(pRcpName[RecipeListIndex], pLayName[LayoutListIndex]);
	//CReceipe* rcp = CReceipe::Instance();
	//m_pRecipeMgr->ReadReceipe(rcp, pRcpName[RecipeListIndex]);
	//m_pRecipeMgr->WriteReceipe(*rcp, pRcpName[RecipeListIndex], pLayName[LayoutListIndex]);

	theApp.strRcp = pRcpName[RecipeListIndex];
	theApp.strLay = pLayName[LayoutListIndex];

	OnOK();

	//m_pRecipeMgr->ChangeMatchedLayout(pRcpName[RecipeListIndex], pLayName[LayoutListIndex]);

	//theApp.strRcp = pRcpName[RecipeListIndex];

	//::SendMessage(GetParent()->GetSafeHwnd(), WM_RCPLOAD, 0, 0);
	//theApp.LayNameIndex_ = 0;
	//::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 3, 0);
}

void CRecipeLayoutChangeDlg::OnBnClickedCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnCancel();
}
