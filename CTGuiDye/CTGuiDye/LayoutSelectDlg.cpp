// RecipeSelectDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "LayoutSelectDlg.h"
#include "MessageDlg.h"

// CLayoutSelectDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CLayoutSelectDlg, CDialog)


CLayoutSelectDlg::CLayoutSelectDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CLayoutSelectDlg::IDD, pParent)
{
	LSavedItem = -1;
	LSavedSubitem = 0;
	LayoutListIndex = -1;

	iMaxCount = 0;

	m_pLayout= new CLayout;
	m_pLayoutMgr = theApp.m_pLayoutMgr;
}


CLayoutSelectDlg::~CLayoutSelectDlg()
{
	delete m_pLayout;
	//delete m_pLayoutMgr;
}

void CLayoutSelectDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_LAYOUTSELECT, m_List_LayoutSelect);
}



void CLayoutSelectDlg::StartPageWork()
{

}

void CLayoutSelectDlg::StopPageWork()
{

}

BEGIN_MESSAGE_MAP(CLayoutSelectDlg, CDialog)
	ON_WM_CTLCOLOR()
	ON_NOTIFY(LVN_KEYDOWN, IDC_LIST_LAYOUTSELECT, &CLayoutSelectDlg::OnLvnKeydownListLayoutselect)
	ON_NOTIFY(NM_CLICK, IDC_LIST_LAYOUTSELECT, &CLayoutSelectDlg::OnNMClickListLayoutselect)
	ON_BN_CLICKED(IDC_BUTTON_LAYOUTSELECTUP, &CLayoutSelectDlg::OnBnClickedButtonLayoutselectup)
	ON_BN_CLICKED(IDC_BUTTON_LAYOUTSELECTDOWN, &CLayoutSelectDlg::OnBnClickedButtonLayoutselectdown)
	ON_BN_CLICKED(IDOK, &CLayoutSelectDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CSetupLayoutDlg 메시지 처리기입니다.
BOOL CLayoutSelectDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	InsertHeadItemInit();
	theApp.LayNameIndex_ = 0;

	LayoutListIndex = -1;

//	LayoutComboUpdate();
	InitFont();
//	LayoutListUpdate();

//	OnBnClickedButtonLayoutselectdown();

	int buff = MAX_LAYOUT_NUM;
	
	CString pLayName[MAX_LAYOUT_NUM];
	m_pLayoutMgr->GetNameList(pLayName, buff);
	iMaxCount = m_pLayoutMgr->GetMaxCount();
	
	if(iMaxCount <= 0)
		return TRUE;


	LSavedItem = 0;

	for(int x=0; x<buff; x++)
	{
		if(pLayName[x] != _T(""))
			m_List_LayoutSelect.SetItemText( x, 1, pLayName[x] );
		else
			break;

		if(pLayName[x] == theApp.strLay)
		{
			LSavedItem = x;
		}
	}

	m_List_LayoutSelect.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
	m_List_LayoutSelect.SetItemState(LSavedItem, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	m_List_LayoutSelect.EnsureVisible(LSavedItem, FALSE);
	m_List_LayoutSelect.SetFocus();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
HBRUSH CLayoutSelectDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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


void CLayoutSelectDlg::InsertHeadItemInit()
{
	CRect rect;
	CImageList m_image;

	m_List_LayoutSelect.DeleteAllItems();

	m_image.Create(1,35,ILC_COLORDDB,1,0);    
	m_List_LayoutSelect.SetImageList(&m_image,LVSIL_SMALL);  // Row size
	m_List_LayoutSelect.SetExtendedStyle (LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_List_LayoutSelect.GetClientRect(&rect);

	HFONT hNewFont;     
	hNewFont=CreateFont( 20,0,0,0,FW_BOLD,0,0,0,HANGEUL_CHARSET,3,2,1, VARIABLE_PITCH | FF_MODERN,_T("Arial")); 
	m_List_LayoutSelect.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);

	m_List_LayoutSelect.InsertColumn(-1,_T("Layout List"),LVCFMT_CENTER,300,-1);


	m_List_LayoutSelect.InsertColumn(0,_T(""),LVCFMT_CENTER,0,-1);
	m_List_LayoutSelect.InsertColumn(1,_T(""),LVCFMT_CENTER,300,-1);


	for(int i=0; i<MAX_LAYOUT_NUM; i++){
		m_List_LayoutSelect.InsertItem(i, _T(""));
	}
}

void CLayoutSelectDlg::InitFont()
{

	GetDlgItem(IDC_EDIT_LAYOUTSELECT)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_BUTTON_LAYOUTSELECTUP)->GetFont()->GetLogFont(&LogBtnFont);
	GetDlgItem(IDC_BUTTON_LAYOUTSELECTDOWN)->GetFont()->GetLogFont(&LogBtnFont);

	LogFont.lfWeight = 800;
	LogFont.lfHeight = 16;

	LogBtnFont.lfWeight = 1000;
	LogBtnFont.lfHeight = 13;


	font.CreateFontIndirect(&LogFont);

	bfont.CreateFontIndirect(&LogBtnFont);

	GetDlgItem(IDC_EDIT_LAYOUTSELECT)->SetFont(&font);
	GetDlgItem(IDC_BUTTON_LAYOUTSELECTUP)->SetFont(&bfont);
	GetDlgItem(IDC_BUTTON_LAYOUTSELECTDOWN)->SetFont(&bfont);
}


void CLayoutSelectDlg::LayoutListUpdate()
{	

	int buff = MAX_LAYOUT_NUM;
	//CString* pLayName = new CString[buff];
	CString pLayName[MAX_LAYOUT_NUM];
	m_pLayoutMgr->GetNameList(pLayName, buff);
	for(int x=0; x<buff; x++){
		if(pLayName[x] != _T(""))
			m_List_LayoutSelect.SetItemText( x, 1, pLayName[x] );
		else
			break;
	}
	iMaxCount = m_pLayoutMgr->GetMaxCount();
	//delete [] pLayName;	

//	::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 0, 0);
}

BOOL CLayoutSelectDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN)
		{
			if(pMsg->hwnd == GetDlgItem(IDC_EDIT_LAYOUTSELECT)->GetSafeHwnd())
			{
				CString str;
				GetDlgItemText(IDC_EDIT_LAYOUTSELECT, str);
				m_List_LayoutSelect.SetItemText(LSavedItem, LSavedSubitem, str);
				GetDlgItem(IDC_EDIT_LAYOUTSELECT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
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

void CLayoutSelectDlg::OnLvnKeydownListLayoutselect(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey == VK_F2)
	{
		if(LSavedItem != -1)
		{
			CRect rect;

			if(LSavedSubitem == 1){
				LayoutListIndex = 0;
				m_List_LayoutSelect.GetSubItemRect(LSavedItem, LSavedSubitem, LVIR_BOUNDS, rect);
				m_List_LayoutSelect.ClientToScreen(rect);
				this->ScreenToClient(rect);
				GetDlgItem(IDC_EDIT_LAYOUTSELECT)->SetWindowText(m_List_LayoutSelect.GetItemText(LSavedItem, LSavedSubitem));
				GetDlgItem(IDC_EDIT_LAYOUTSELECT)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
				GetDlgItem(IDC_EDIT_LAYOUTSELECT)->SetFocus();
			}
		}
	}
		*pResult = 0;
}

void CLayoutSelectDlg::OnNMClickListLayoutselect(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;

	LSavedItem = LSavedSubitem = -1;
	//GetDlgItem(IDC_EDIT_LAYOUTSELECT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
	
	iMaxCount = m_pLayoutMgr->GetMaxCount();
	
	if(pNMView->iItem != -1)
	{

		CString tempStr = m_List_LayoutSelect.GetItemText(pNMView->iItem, 1);

		if(tempStr != _T(""))
		{
			LSavedItem = pNMView->iItem;
			LSavedSubitem = pNMView->iSubItem;
		}
		else
		{
			LSavedItem = iMaxCount -1;
			m_List_LayoutSelect.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
			m_List_LayoutSelect.SetItemState(LSavedItem, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
			m_List_LayoutSelect.EnsureVisible(LSavedItem, FALSE);
			m_List_LayoutSelect.SetFocus();
		}
	}

	*pResult = 0;
}

void CLayoutSelectDlg::OnBnClickedButtonLayoutselectup()
{
	if(LayoutListIndex > 0)
		LayoutListIndex--;
	else
		LayoutListIndex = 0;

	m_List_LayoutSelect.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
	m_List_LayoutSelect.SetItemState(LayoutListIndex, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	m_List_LayoutSelect.EnsureVisible(LayoutListIndex, FALSE);
	m_List_LayoutSelect.SetFocus();

	LSavedItem = LayoutListIndex;
}

void CLayoutSelectDlg::OnBnClickedButtonLayoutselectdown()
{
	CString tempStr = m_List_LayoutSelect.GetItemText(LayoutListIndex+1, 1);

	if( LayoutListIndex < MAX_LAYOUT_NUM && tempStr != _T("") )
		LayoutListIndex++;
	else
		LayoutListIndex = 0;
	
	m_List_LayoutSelect.SetItemState( -1, 0, LVIS_SELECTED|LVIS_FOCUSED );
	m_List_LayoutSelect.SetItemState(LayoutListIndex, LVIS_FOCUSED | LVIS_SELECTED, LVIS_FOCUSED | LVIS_SELECTED);
	m_List_LayoutSelect.EnsureVisible(LayoutListIndex, FALSE);
	m_List_LayoutSelect.SetFocus();

	LSavedItem = LayoutListIndex;
}

void CLayoutSelectDlg::OnBnClickedOk()
{
	// CSetupLayoutDlg::OnBnClickedButtonLayoutname() 에서 if( Message == IDOK )일 때 참고.


	//CString strLayout = m_List_LayoutSelect.GetItemText(LSavedItem, 1);
	//m_pRecipeMgr->ChangeMatchedLayout(theApp.strRcp, strLayout);
	
	//CReceipe* rcp = CReceipe::Instance();
	//m_pRecipeMgr->ReadReceipe(rcp, theApp.strRcp);
	//m_pRecipeMgr->WriteReceipe(*rcp, theApp.strRcp, strLayout);
	//theApp.strLay = strLayout;
	OnOK();
}
