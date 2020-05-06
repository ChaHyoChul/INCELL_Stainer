// SetupLayoutDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "SetupLayoutDlg.h"
#include "CTGuiDyeDlg.h"
#include "VirtualKeyBoardDlg.h"
#include "MessageDlg.h"
#include "LayoutSelectDlg.h"
#include "SaveLayoutDlg.h"
#include "MessageYNEx.h"

// CSetupLayoutDlg 대화 상자입니다.

#define NUMBER_OF_X 10
#define NUMBER_OF_Y 2
#define MAX_Bath NUMBER_OF_X*NUMBER_OF_Y


IMPLEMENT_DYNCREATE(CSetupLayoutDlg, CDialogListPage)

CSetupLayoutDlg::CSetupLayoutDlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupLayoutDlg::IDD, pParent)
{
	::InitializeCriticalSection( &LayoutDlgSync );
	::InitializeCriticalSection( &LayoutLoadSync );

	LayoutLoadLock = false;

	InitLayoutLock = false;


	m_pLayout_s = new CLayout;
	m_pLayoutMgr_s = theApp.m_pLayoutMgr;
}

CSetupLayoutDlg::~CSetupLayoutDlg()
{
	::DeleteCriticalSection( &LayoutDlgSync );
	::DeleteCriticalSection( &LayoutLoadSync );

	delete m_pLayout_s;
	//delete m_pLayoutMgr_s;
}

void CSetupLayoutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_LAYOUT, m_Combo_Layout);
	DDX_Control(pDX, IDC_LIST_LAYOUT, m_List_Layout);
}

void CSetupLayoutDlg::StartPageWork()
{
	//SelectedLayoutName = theApp.strLay;
	initLayout(theApp.strLay);
}

void CSetupLayoutDlg::StopPageWork()
{

}

BEGIN_MESSAGE_MAP(CSetupLayoutDlg, CDialogListPage)
	ON_WM_CTLCOLOR()
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_LAYOUT, &CSetupLayoutDlg::OnNMDblclkListLayout)
	ON_NOTIFY(NM_CLICK, IDC_LIST_LAYOUT, &CSetupLayoutDlg::OnNMClickListLayout)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LIST_LAYOUT, &CSetupLayoutDlg::OnLvnKeydownListLayout)
	ON_CBN_SELCHANGE(IDC_COMBO_LAYOUT, &CSetupLayoutDlg::OnCbnSelchangeComboLayout)
	ON_BN_CLICKED(IDC_BTN_LAYSAVE, &CSetupLayoutDlg::OnBnClickedBtnLaysave)
	ON_BN_CLICKED(IDC_BTN_LAYDEL, &CSetupLayoutDlg::OnBnClickedBtnLaydel)
	ON_BN_CLICKED(IDC_BTN_LKEYBOARD, &CSetupLayoutDlg::OnBnClickedBtnLkeyboard)
	ON_BN_CLICKED(IDC_BUTTON_LAYOUTDEL, &CSetupLayoutDlg::OnBnClickedButtonLayoutdel)
	ON_BN_CLICKED(IDC_BUTTON_ADDLAYOUT, &CSetupLayoutDlg::OnBnClickedButtonAddlayout)
	ON_BN_CLICKED(IDC_BUTTON_LAYOUTNAME, &CSetupLayoutDlg::OnBnClickedButtonLayoutname)
END_MESSAGE_MAP()


// CSetupLayoutDlg 메시지 처리기입니다.
BOOL CSetupLayoutDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	InsertHeadItemInit();
	theApp.LayNameIndex_ = 0;
	LayoutComboUpdate();
	InitFont();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
HBRUSH CSetupLayoutDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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


void CSetupLayoutDlg::InsertHeadItemInit()
{
	::EnterCriticalSection(&LayoutDlgSync);

	CRect rect;
	CImageList m_image;

	m_List_Layout.DeleteAllItems();

	m_image.Create(1,100,ILC_COLORDDB,1,0);    
	m_List_Layout.SetImageList(&m_image,LVSIL_SMALL);  // Row size
	m_List_Layout.SetExtendedStyle (LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_List_Layout.GetClientRect(&rect);

	HFONT hNewFont;     
	hNewFont=CreateFont( 10,0,0,0,FW_SEMIBOLD,0,0,0,HANGEUL_CHARSET,3,2,1, VARIABLE_PITCH | FF_MODERN,_T("Arial")); 
	m_List_Layout.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);

	m_List_Layout.InsertColumn(0,_T(""),LVCFMT_CENTER,0,-1);
	m_List_Layout.InsertColumn(1,_T(""),LVCFMT_CENTER,63,-1);
	m_List_Layout.InsertColumn(2,_T(""),LVCFMT_CENTER,63,-1);
	m_List_Layout.InsertColumn(3,_T(""),LVCFMT_CENTER,63,-1);
	m_List_Layout.InsertColumn(4,_T(""),LVCFMT_CENTER,63,-1);
	m_List_Layout.InsertColumn(5,_T(""),LVCFMT_CENTER,63,-1);
	m_List_Layout.InsertColumn(6,_T(""),LVCFMT_CENTER,63,-1);
	m_List_Layout.InsertColumn(7,_T(""),LVCFMT_CENTER,63,-1);
	m_List_Layout.InsertColumn(8,_T(""),LVCFMT_CENTER,63,-1);
	m_List_Layout.InsertColumn(9,_T(""),LVCFMT_CENTER,63,-1);
	m_List_Layout.InsertColumn(10,_T(""),LVCFMT_CENTER,63,-1);

	for(int i=0; i<NUMBER_OF_Y; i++){
		m_List_Layout.InsertItem(i, _T(""));
	}

	::LeaveCriticalSection(&LayoutDlgSync);

}

void CSetupLayoutDlg::InitFont()
{
	static CFont     font, font2, bfont;
	LOGFONT          LogFont, LogFont2, LogBtn; 

	GetDlgItem(IDC_EDIT_LAYOUT)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_COMBO_LAYOUT)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_BTN_LAYDEL)->GetFont()->GetLogFont(&LogBtn);
	GetDlgItem(IDC_BTN_LAYSAVE)->GetFont()->GetLogFont(&LogBtn);
	GetDlgItem(IDC_BTN_LKEYBOARD)->GetFont()->GetLogFont(&LogBtn);

	GetDlgItem(IDC_BUTTON_LAYOUTDEL)->GetFont()->GetLogFont(&LogBtn);

	GetDlgItem(IDC_BUTTON_LAYOUTNAME)->GetFont()->GetLogFont(&LogBtn);

	GetDlgItem(IDC_BUTTON_ADDLAYOUT)->GetFont()->GetLogFont(&LogBtn);


	GetDlgItem(IDC_STATIC_LAYOUTTITLE)->GetFont()->GetLogFont(&LogFont);


	LogFont.lfWeight = 800;
	LogFont.lfHeight = 16;

	LogFont2.lfWeight = 800;
	LogFont2.lfHeight = 13;

	LogBtn.lfWeight = 600;
	LogBtn.lfHeight = 13;

	font2.CreateFontIndirect(&LogFont2);
	
	font.CreateFontIndirect(&LogFont);	
	bfont.CreateFontIndirect(&LogBtn);

	GetDlgItem(IDC_EDIT_LAYOUT)->SetFont(&font2);
	GetDlgItem(IDC_COMBO_LAYOUT)->SetFont(&font);

	GetDlgItem(IDC_BTN_LAYDEL)->SetFont(&bfont);
	GetDlgItem(IDC_BTN_LAYSAVE)->SetFont(&bfont);
	GetDlgItem(IDC_BTN_LKEYBOARD)->SetFont(&bfont);
	GetDlgItem(IDC_BUTTON_LAYOUTDEL)->SetFont(&bfont);

	GetDlgItem(IDC_BUTTON_LAYOUTNAME)->SetFont(&bfont);

	GetDlgItem(IDC_BUTTON_ADDLAYOUT)->SetFont(&bfont);

	GetDlgItem(IDC_STATIC_LAYOUTTITLE)->SetFont(&bfont);
}

void CSetupLayoutDlg::LayoutComboUpdate()
{	
	m_Combo_Layout.ResetContent();
	int buff = 20;
	//CString* pLayName = new CString[buff];
	CString pLayName[20];
	m_pLayoutMgr_s->GetNameList(pLayName, buff);
	for(int x=0; x<buff; x++){
		if(pLayName[x].Trim() != _T(""))
			m_Combo_Layout.AddString(pLayName[x]);
	}

	//delete [] pLayName;	

//	LayoutLoad(SelectedLayoutName);
//	::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 0, 0);
}

void CSetupLayoutDlg::OnCbnSelchangeComboLayout() 
{
	CString strLayname;

//	theApp.LayNameIndex_ = 3;
	m_Combo_Layout.GetLBText(m_Combo_Layout.GetCurSel(), strLayname);
//	strLayname = theApp.strLay;
//	theApp.LastRcpLayNameSave();
//	theApp.LastRcpLayNameLoad();

//	SelectedLayoutName = strLayname;

	initLayout(strLayname);

//	::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 0, 0);
}

void CSetupLayoutDlg::OnBnClickedBtnLaysave()
{
	::EnterCriticalSection(&LayoutDlgSync);

	CSaveLayoutDlg SaveLayoutDlg;

	SaveLayoutDlg.m_SelectedLayoutName = SelectedLayoutName;

	int ret = SaveLayoutDlg.DoModal();


	if ( ret == IDOK)
	{
		CMessageDlg dlg;
		CString SName, LayName, BathNum;
		CLayout::Bath layout[MAX_Bath];
		int count = NUMBER_OF_Y;

//		GetDlgItemText(IDC_COMBO_LAYOUT, LayName);

		LayName = SaveLayoutDlg.m_SelectedLayoutName;

		if(LayName.Trim() == _T("")){
			theApp.Message = _T("You Should to input for Layout Name!"); 
			dlg.DoModal();
		}
		else{
			m_pLayout_s->layout_name = LayName;

			for(int x=0; x<10; x++){
				for(int i=0; i<count; i++){			

					SName = m_List_Layout.GetItemText(i, x+1);

					if(x == 0){
						layout[i].solution_name = SName;
						layout[i].pos[X_Axis] = x;
						layout[i].pos[Y_Axis] = i;					
					}				
					else if(x == 1){
						layout[i+2].solution_name = SName;
						layout[i+2].pos[X_Axis] = x;
						layout[i+2].pos[Y_Axis] = i;					
					}
					else if(x == 2){
						layout[i+4].solution_name = SName;
						layout[i+4].pos[X_Axis] = x;
						layout[i+4].pos[Y_Axis] = i;					
					}
					else if(x == 3){
						layout[i+6].solution_name = SName;
						layout[i+6].pos[X_Axis] = x;
						layout[i+6].pos[Y_Axis] = i;					
					}
					else if(x == 4){
						layout[i+8].solution_name = SName;
						layout[i+8].pos[X_Axis] = x;
						layout[i+8].pos[Y_Axis] = i;					
					}
					else if(x == 5){
						layout[i+10].solution_name = SName;
						layout[i+10].pos[X_Axis] = x;
						layout[i+10].pos[Y_Axis] = i;					
					}
					else if(x == 6){
						layout[i+12].solution_name = SName;
						layout[i+12].pos[X_Axis] = x;
						layout[i+12].pos[Y_Axis] = i;					
					}
					else if(x == 7){
						layout[i+14].solution_name = SName;
						layout[i+14].pos[X_Axis] = x;
						layout[i+14].pos[Y_Axis] = i;					
					}
					else if(x == 8){
						layout[i+16].solution_name = SName;
						layout[i+16].pos[X_Axis] = x;
						layout[i+16].pos[Y_Axis] = i;					
					}
					else if(x == 9){
						layout[i+18].solution_name = SName;
						layout[i+18].pos[X_Axis] = x;
						layout[i+18].pos[Y_Axis] = i;					
					}
					else if(x == 10){
						layout[i+20].solution_name = SName;
						layout[i+20].pos[X_Axis] = x;
						layout[i+20].pos[Y_Axis] = i;					
					}
				}
			}
			m_pLayout_s->SetLayout(layout, LayName);
			m_pLayoutMgr_s->WriteLayout(*m_pLayout_s, LayName);
			LayoutComboUpdate();
			initLayout(LayName);
			theApp.m_pRecipeMgr->ChangeMatchedLayout(theApp.strRcp, LayName);
			theApp.strLay = LayName;
	//		initLayName();

			theApp.Message = _T("Save layout is successfully finished.");
			dlg.DoModal();
		}
	}
	else
	{

	}

	::LeaveCriticalSection(&LayoutDlgSync);

}

void CSetupLayoutDlg::OnBnClickedBtnLaydel()
{
	CString str = _T("");
	m_List_Layout.SetItemText(LSavedItem, LSavedSubitem, str);
}

void CSetupLayoutDlg::LayoutLoad()
{
	CString tempStr(_T(""));

	try
	{
		long startTick = GetTickCount();

		while(LayoutLoadLock)
		{
			if(GetTickCount() - startTick > 5000)
			{
				break;
			}
		}

		LayoutLoadLock = true;

		::EnterCriticalSection(&LayoutLoadSync);
		tempStr.Format(_T("LockCount(LayoutLoad-S) %d\n"), LayoutLoadSync.LockCount);
		OutputDebugString(tempStr);

		m_List_Layout.DeleteAllItems();
		OutputDebugString(L"1\n");
		CString str;

		m_pLayout_s = theApp.m_pLayout;

		OutputDebugString(L"2\n");
		for(int i=0; i<NUMBER_OF_Y; i++){
			m_List_Layout.InsertItem(i, _T(""));
			OutputDebugString(L"3\n");
		}

		for( int x = 0; x<MAX_Bath; x++ ) {
			if(x < 2){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x, 1, str );
				OutputDebugString(L"4\n");
			}
			else if(x > 1 && x < 4){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-2, 2, str );
				OutputDebugString(L"5\n");
			}
			else if(x > 3 && x < 6){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-4, 3, str );
				OutputDebugString(L"6\n");
			}
			else if(x > 5 && x < 8){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-6, 4, str );
				OutputDebugString(L"7\n");
			}
			else if(x > 7 && x < 10){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-8, 5, str );
				OutputDebugString(L"8\n");
			}
			else if(x > 9 && x < 12){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-10, 6, str );
				OutputDebugString(L"9\n");
			}
			else if(x > 11 && x < 14){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-12, 7, str );
				OutputDebugString(L"10\n");
			}
			else if(x > 13 && x < 16){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-14, 8, str );
				OutputDebugString(L"11\n");
			}
			else if(x > 15 && x < 18){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-16, 9, str );
				OutputDebugString(L"12\n");
			}
			else if(x > 17 && x < 20){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-18, 10, str );
				OutputDebugString(L"13\n");
			}
		}

		for(int i = 0 ; i < MAX_Bath ;i++)
		{
			LaySolution[i] = m_pLayout_s->Layout[i].solution_name;
		}
		//for(int i=0; i<MAX_Bath; i++){
		//	if(i < 2){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 1);
		//		OutputDebugString(L"14\n");
		//	}
		//	else if(i > 1 && i < 4){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 2);
		//		OutputDebugString(L"15\n");
		//	}
		//	else if(i > 3 && i < 6){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 3);
		//		OutputDebugString(L"16\n");
		//	}
		//	else if(i > 5 && i < 8){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 4);
		//		OutputDebugString(L"17\n");
		//	}
		//	else if(i > 7 && i < 10){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 5);
		//		OutputDebugString(L"18\n");
		//	}
		//	else if(i > 9 && i < 12){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 6);
		//		OutputDebugString(L"19\n");
		//	}
		//	else if(i > 11 && i < 14){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 7);
		//		OutputDebugString(L"20\n");
		//	}
		//	else if(i > 13 && i < 16){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 8);
		//		OutputDebugString(L"21\n");
		//	}
		//	else if(i > 15 && i < 18){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 9);
		//		OutputDebugString(L"22\n");
		//	}
		//	else if(i > 17 && i < 20){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 10);
		//		OutputDebugString(L"23\n");
		//	}
		//}

		for(int i=0; i<20; i++){
			theApp.LayoutSol[i] = LaySolution[i];
			OutputDebugString(L"24\n");
		}

		::LeaveCriticalSection(&LayoutLoadSync);	

		tempStr.Format(_T("LockCount(LayoutLoad-E) %d\n"), LayoutLoadSync.LockCount);
		OutputDebugString(tempStr);
		LayoutLoadLock = false;

	}
	catch (CException& e)
	{
		OutputDebugString(L"Lock Error");
	}


}

void CSetupLayoutDlg::LayoutLoad(CString layoutname)
{
	CString tempStr(_T(""));

	try
	{
		long startTick = GetTickCount();

		while(LayoutLoadLock)
		{
			if(GetTickCount() - startTick > 5000)
			{
				break;
			}
		}

		LayoutLoadLock = true;

		::EnterCriticalSection(&LayoutLoadSync);
		tempStr.Format(_T("LockCount(LayoutLoad-S) %d\n"), LayoutLoadSync.LockCount);
		OutputDebugString(tempStr);

		m_List_Layout.DeleteAllItems();
		OutputDebugString(L"1\n");
		CString str;

		m_pLayoutMgr_s->ReadLayout(m_pLayout_s, layoutname);
//		m_pLayout_s = theApp.m_pLayout;

		OutputDebugString(L"2\n");
		for(int i=0; i<NUMBER_OF_Y; i++){
			m_List_Layout.InsertItem(i, _T(""));
			OutputDebugString(L"3\n");
		}

		for( int x = 0; x<MAX_Bath; x++ ) {
			if(x < 2){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x, 1, str );
				OutputDebugString(L"4\n");
			}
			else if(x > 1 && x < 4){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-2, 2, str );
				OutputDebugString(L"5\n");
			}
			else if(x > 3 && x < 6){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-4, 3, str );
				OutputDebugString(L"6\n");
			}
			else if(x > 5 && x < 8){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-6, 4, str );
				OutputDebugString(L"7\n");
			}
			else if(x > 7 && x < 10){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-8, 5, str );
				OutputDebugString(L"8\n");
			}
			else if(x > 9 && x < 12){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-10, 6, str );
				OutputDebugString(L"9\n");
			}
			else if(x > 11 && x < 14){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-12, 7, str );
				OutputDebugString(L"10\n");
			}
			else if(x > 13 && x < 16){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-14, 8, str );
				OutputDebugString(L"11\n");
			}
			else if(x > 15 && x < 18){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-16, 9, str );
				OutputDebugString(L"12\n");
			}
			else if(x > 17 && x < 20){
				str = m_pLayout_s->Layout[x].solution_name;
				m_List_Layout.SetItemText( x-18, 10, str );
				OutputDebugString(L"13\n");
			}
		}

		for(int i = 0 ; i < MAX_Bath ;i++)
		{
			LaySolution[i] = m_pLayout_s->Layout[i].solution_name;
		}
		//for(int i=0; i<MAX_Bath; i++){
		//	if(i < 2){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 1);
		//		OutputDebugString(L"14\n");
		//	}
		//	else if(i > 1 && i < 4){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 2);
		//		OutputDebugString(L"15\n");
		//	}
		//	else if(i > 3 && i < 6){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 3);
		//		OutputDebugString(L"16\n");
		//	}
		//	else if(i > 5 && i < 8){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 4);
		//		OutputDebugString(L"17\n");
		//	}
		//	else if(i > 7 && i < 10){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 5);
		//		OutputDebugString(L"18\n");
		//	}
		//	else if(i > 9 && i < 12){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 6);
		//		OutputDebugString(L"19\n");
		//	}
		//	else if(i > 11 && i < 14){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 7);
		//		OutputDebugString(L"20\n");
		//	}
		//	else if(i > 13 && i < 16){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 8);
		//		OutputDebugString(L"21\n");
		//	}
		//	else if(i > 15 && i < 18){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 9);
		//		OutputDebugString(L"22\n");
		//	}
		//	else if(i > 17 && i < 20){
		//		LaySolution[i] = m_List_Layout.GetItemText(i, 10);
		//		OutputDebugString(L"23\n");
		//	}
		//}

		for(int i=0; i<20; i++){
			theApp.LayoutSol[i] = LaySolution[i];
			OutputDebugString(L"24\n");
		}

		::LeaveCriticalSection(&LayoutLoadSync);	

		tempStr.Format(_T("LockCount(LayoutLoad-E) %d\n"), LayoutLoadSync.LockCount);
		OutputDebugString(tempStr);
		LayoutLoadLock = false;

	}
	catch (CException& e)
	{
		OutputDebugString(L"Lock Error");
	}


}


void CSetupLayoutDlg::LayoutClear()
{
	::EnterCriticalSection(&LayoutDlgSync);

	SelectedLayoutName = _T("");
	m_List_Layout.DeleteAllItems();

	CString str = _T("");

	m_List_Layout.InsertItem(0, _T(""));
	m_List_Layout.InsertItem(1, _T(""));

	for( int x = 0; x<MAX_Bath; x++ ) {
		
		if(x < 2){
			m_List_Layout.SetItemText( x, 1, str );
		}
		else if(x > 1 && x < 4){
			m_List_Layout.SetItemText( x-2, 2, str );
		}
		else if(x > 3 && x < 6){
			m_List_Layout.SetItemText( x-4, 3, str );
		}
		else if(x > 5 && x < 8){
			m_List_Layout.SetItemText( x-6, 4, str );
		}
		else if(x > 7 && x < 10){
			m_List_Layout.SetItemText( x-8, 5, str );
		}
		else if(x > 9 && x < 12){
			m_List_Layout.SetItemText( x-10, 6, str );
		}
		else if(x > 11 && x < 14){
			m_List_Layout.SetItemText( x-12, 7, str );
		}
		else if(x > 13 && x < 16){
			m_List_Layout.SetItemText( x-14, 8, str );
		}
		else if(x > 15 && x < 18){
			m_List_Layout.SetItemText( x-16, 9, str );
		}
		else if(x > 17 && x < 20){
			m_List_Layout.SetItemText( x-18, 10, str );
		}

	}

	::LeaveCriticalSection(&LayoutDlgSync);

}

void CSetupLayoutDlg::OnNMDblclkListLayout(NMHDR *pNMHDR, LRESULT *pResult)
{
	CVirtualKeyBoardDlg dlg;
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;

	LSavedItem = pNMView->iItem;
	LSavedSubitem = pNMView->iSubItem;

	if(LSavedItem != -1)
	{
		CRect rect;
		
		if(LSavedSubitem == 0){
			m_List_Layout.GetItemRect(LSavedItem, rect, LVIR_BOUNDS);
			rect.right = rect.left + m_List_Layout.GetColumnWidth(0);
		}
		else{
			m_List_Layout.GetSubItemRect(LSavedItem, LSavedSubitem, LVIR_BOUNDS, rect);
		}
		m_List_Layout.ClientToScreen(rect);
		this->ScreenToClient(rect);
		GetDlgItem(IDC_EDIT_LAYOUT)->SetWindowText(m_List_Layout.GetItemText(LSavedItem, LSavedSubitem));
		GetDlgItem(IDC_EDIT_LAYOUT)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
		GetDlgItem(IDC_EDIT_LAYOUT)->SetFocus();
		theApp.KeyboardIndex_ = 3;
		dlg.DoModal();
	}
	*pResult = 0;
}

void CSetupLayoutDlg::OnNMClickListLayout(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;

	LSavedItem = LSavedSubitem = -1;
	GetDlgItem(IDC_EDIT_LAYOUT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);

	if(pNMView->iItem != -1)
	{
		LSavedItem = pNMView->iItem;
		LSavedSubitem = pNMView->iSubItem;
	}

	*pResult = 0;
}

void CSetupLayoutDlg::OnLvnKeydownListLayout(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey == VK_F2)
	{
		if(LSavedItem != -1)
		{
			CRect rect;

			if(LSavedSubitem == 1){
				m_List_Layout.GetSubItemRect(LSavedItem, LSavedSubitem, LVIR_BOUNDS, rect);
				m_List_Layout.ClientToScreen(rect);
				this->ScreenToClient(rect);
				GetDlgItem(IDC_EDIT_LAYOUT)->SetWindowText(m_List_Layout.GetItemText(LSavedItem, LSavedSubitem));
				GetDlgItem(IDC_EDIT_LAYOUT)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
				GetDlgItem(IDC_EDIT_LAYOUT)->SetFocus();
			}
		}
	}
		*pResult = 0;
}

BOOL CSetupLayoutDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN)
		{
			if(pMsg->hwnd == GetDlgItem(IDC_EDIT_LAYOUT)->GetSafeHwnd())
			{
				CString str;
				GetDlgItemText(IDC_EDIT_LAYOUT, str);
				m_List_Layout.SetItemText(LSavedItem, LSavedSubitem, str);
				GetDlgItem(IDC_EDIT_LAYOUT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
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


void CSetupLayoutDlg::initLayout()
{
	::EnterCriticalSection( &LayoutDlgSync );

	m_Combo_Layout.SetWindowText(SelectedLayoutName);
	GetDlgItem(IDC_BUTTON_LAYOUTNAME)->SetWindowTextW(SelectedLayoutName);

	LayoutLoad(SelectedLayoutName);

	::LeaveCriticalSection( &LayoutDlgSync );
}

//void CSetupLayoutDlg::initLayout(CString selectedLayoutName_ )
//{
//	try
//	{
//		unsigned long startTick = GetTickCount();
//
//		while(InitLayoutLock)
//		{
//			if(GetTickCount() - startTick > 5000)
//			{
//				break;
//			}
//		}
//
//		InitLayoutLock = true;
//
//		::EnterCriticalSection( &LayoutDlgSync );
//
//		SelectedLayoutName = selectedLayoutName_;
//
//		m_Combo_Layout.SetWindowText(selectedLayoutName_);
//		GetDlgItem(IDC_BUTTON_LAYOUTNAME)->SetWindowTextW(selectedLayoutName_);
//
//		LayoutLoad(selectedLayoutName_);
//
//		::LeaveCriticalSection( &LayoutDlgSync );	
//
//		InitLayoutLock = false;
//
//	}
//	catch(CException& e)
//	{
//		OutputDebugString(L"Exception Error");
//	}
//}

void CSetupLayoutDlg::initLayout(CString selectedLayoutName_ )
{
	try
	{
		long startTick = GetTickCount();

		while(InitLayoutLock)
		{
			if(GetTickCount() - startTick > 5000)
			{
				break;
			}
		}

		InitLayoutLock = true;

		::EnterCriticalSection( &LayoutDlgSync );

		m_Combo_Layout.SetWindowText(selectedLayoutName_);
		GetDlgItem(IDC_BUTTON_LAYOUTNAME)->SetWindowTextW(selectedLayoutName_);
		SelectedLayoutName = selectedLayoutName_;

		if(selectedLayoutName_ != _T(""))
		{
			LayoutLoad();
		}

		::LeaveCriticalSection( &LayoutDlgSync );	

		InitLayoutLock = false;

	}
	catch(CException& e)
	{
		OutputDebugString(L"Exception Error");
	}
}

void CSetupLayoutDlg::initLayoutSelect(CString selectedLayoutName_ )
{
	try
	{
		long startTick = GetTickCount();

		while(InitLayoutLock)
		{
			if(GetTickCount() - startTick > 5000)
			{
				break;
			}
		}

		InitLayoutLock = true;

		::EnterCriticalSection( &LayoutDlgSync );

		SelectedLayoutName = selectedLayoutName_;

		m_Combo_Layout.SetWindowText(selectedLayoutName_);
		GetDlgItem(IDC_BUTTON_LAYOUTNAME)->SetWindowTextW(selectedLayoutName_);

		LayoutLoad(selectedLayoutName_);

		::LeaveCriticalSection( &LayoutDlgSync );	

		InitLayoutLock = false;

	}
	catch(CException& e)
	{
		OutputDebugString(L"Exception Error");
	}
}

void CSetupLayoutDlg::inputName()
{
	GetDlgItem(IDC_BUTTON_LAYOUTNAME)->SetWindowTextW(theApp.inputLay);
	m_Combo_Layout.SetWindowText(theApp.inputLay);
}

void CSetupLayoutDlg::inputLayout()
{
	m_List_Layout.SetItemText(LSavedItem, LSavedSubitem, theApp.inputLayName);
	GetDlgItem(IDC_EDIT_LAYOUT)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
}

void CSetupLayoutDlg::OnBnClickedBtnLkeyboard()
{
	CVirtualKeyBoardDlg dlg;
	theApp.KeyboardIndex_ = 1;
	dlg.DoModal();
}

void CSetupLayoutDlg::OnBnClickedButtonLayoutdel()
{
	::EnterCriticalSection( &LayoutDlgSync );
	
	CString selectedLayoutName = _T("");
	GetDlgItem(IDC_BUTTON_LAYOUTNAME)->GetWindowTextW(selectedLayoutName);

	// 1. Layout이 DB에 저장되어 있는 Layout이라면,
	if(selectedLayoutName != _T(""))
	{
		CMessageYNEx dlg;
	
		dlg.m_StrMessageYNEx = _T("Do you want to delete the Layout named ") + SelectedLayoutName + _T("?");
	
		int ret = dlg.DoModal();
	
		if(ret == IDOK)
		{
			theApp.LayNameIndex_ = 2;
			CString LayName = SelectedLayoutName;
			
			m_pLayoutMgr_s->DeleteLayout(LayName);
			m_List_Layout.DeleteAllItems();
			LayoutComboUpdate();
			initLayout(_T(""));
			theApp.LayNameIndex_ = 0;
	
			m_Combo_Layout.GetLBText(0, LayName);
	
			initLayout(LayName);
			initLayoutSelect(LayName);
			theApp.m_pRecipeMgr->ChangeMatchedLayout(theApp.strRcp, LayName);
			theApp.strLay = LayName;
		}
		else
		{
			::LeaveCriticalSection( &LayoutDlgSync );
			return;
		}
	}
	// 2. Layout이 임시 작성중인 Layout이라면, (아직 DB에 저장X)
	else
	{
		LayoutClear();
		initLayout(_T(""));
	}

	::LeaveCriticalSection( &LayoutDlgSync );
}

void CSetupLayoutDlg::deleteLayName()
{
	m_Combo_Layout.SetWindowText(_T(""));
}

void CSetupLayoutDlg::OnBnClickedButtonAddlayout()
{
	::EnterCriticalSection( &LayoutDlgSync );

	LayoutClear();

	initLayout(_T(""));

	/*
	CVirtualKeyBoardDlg dlg;

	theApp.KeyboardIndex_ = 0;

	int ret = dlg.DoModal();

	if( ret == IDCANCEL)
	{
//		SelectedLayoutName = theApp.strLay;

		initLayout(theApp.strLay);
	}
	*/

	::LeaveCriticalSection( &LayoutDlgSync );
}

void CSetupLayoutDlg::OnBnClickedButtonLayoutname()
{

	::EnterCriticalSection( &LayoutDlgSync );

	CString strrun;
	int Message;
	CString chn;
//	CNumCstDlg dlg;
//	CMessageDlg M_dlg;
//	CMessageYesNoDlg n_dlg;
	
	CLayoutSelectDlg LayoutSelectDlg;
	//	CMotionThread::Instance()->DemoMode = true;

	int buff = MAX_LAYOUT_NUM;

//	CString* pLayName = new CString[buff];
	CString pLayName[MAX_LAYOUT_NUM];

	m_pLayoutMgr_s->GetNameList(pLayName, buff);

	int numLayout = m_pLayoutMgr_s->GetMaxCount();

	CString tempMsgStr(_T(""));
	CMessageDlg dlg;
	if( numLayout <= 0 )
	{
		tempMsgStr.Format(_T("Layout DB is empty.\n Please save at least one layout."));
		theApp.Message = tempMsgStr;

		dlg.DoModal();
		dlg.DestroyWindow();

		::LeaveCriticalSection( &LayoutDlgSync );
		return;
	}
//	::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 0, 0);

	Message = LayoutSelectDlg.DoModal();

	if( Message == IDOK ){
		
//		initLayout(pLayName[LayoutSelectDlg.LSavedItem]);
		initLayoutSelect(pLayName[LayoutSelectDlg.LSavedItem]);

		CString strLayout = pLayName[LayoutSelectDlg.LSavedItem];
		theApp.m_pRecipeMgr->ChangeMatchedLayout(theApp.strRcp, strLayout);
		theApp.strLay = strLayout;

//		::SendMessage(GetParent()->GetSafeHwnd(), WM_LAYLOAD, 0, 0);
	}
	else if( Message == IDCANCEL ){
				
	}

//	delete [] pLayName;	

	::LeaveCriticalSection( &LayoutDlgSync );
}