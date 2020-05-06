// CassetteMgrDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "CassetteMgrDlg.h"


// CCassetteMgrDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CCassetteMgrDlg, CDialog)

CCassetteMgrDlg::CCassetteMgrDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CCassetteMgrDlg::IDD, pParent)
{

}

CCassetteMgrDlg::~CCassetteMgrDlg()
{
}

void CCassetteMgrDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_CSTMGR, m_List_Cstmgr);
}


BEGIN_MESSAGE_MAP(CCassetteMgrDlg, CDialog)
	ON_BN_CLICKED(IDOK, &CCassetteMgrDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CCassetteMgrDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// CCassetteMgrDlg 메시지 처리기입니다.

BOOL CCassetteMgrDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	InsertHeaderItemData();
	UpdateCst();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
void CCassetteMgrDlg::InsertHeaderItemData()
{
	CRect rect;
	CImageList m_image;

	m_List_Cstmgr.DeleteAllItems();

	m_image.Create(1,30,ILC_COLORDDB,1,0);    
	m_List_Cstmgr.SetImageList(&m_image,LVSIL_SMALL);  // Row size
	m_List_Cstmgr.SetExtendedStyle (LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_List_Cstmgr.GetClientRect(&rect);

	HFONT hNewFont;      
	hNewFont=CreateFont( 13,0,0,0,FW_BOLD,0,0,0,HANGEUL_CHARSET,3,2,1, VARIABLE_PITCH | FF_MODERN,_T("Arial"));
	m_List_Cstmgr.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);

	m_List_Cstmgr.InsertColumn(0,_T(""),LVCFMT_CENTER,0,-1);
	m_List_Cstmgr.InsertColumn(1,_T("POSITION"),LVCFMT_CENTER,0,-1);
	m_List_Cstmgr.InsertColumn(2,_T("Stage"),LVCFMT_CENTER,88,-1);
	m_List_Cstmgr.InsertColumn(3,_T("HANDLING"),LVCFMT_CENTER,88,-1);
}

// Delete
void CCassetteMgrDlg::OnBnClickedOk()
{
	POSITION pos = m_List_Cstmgr.GetFirstSelectedItemPosition();
	if( pos != NULL ){
		int index = m_List_Cstmgr.GetNextSelectedItem( pos );
		CMotionThread::Instance()->deleteCassette( index );
		CString strPos = m_List_Cstmgr.GetItemText(index, 1);

		AfxExtractSubString( theApp.Pos1, strPos, 0, ',' );
		AfxExtractSubString( theApp.Pos2, strPos, 1, ',' );

		m_List_Cstmgr.DeleteAllItems();
		UpdateCst();

		::SendMessage( GetParent()->GetSafeHwnd(), WM_POS, 0, 0 );
	}	
	
}

void CCassetteMgrDlg::OnBnClickedCancel()
{
  CDialog::OnCancel();	
}

void CCassetteMgrDlg::UpdateCst()
{
	int numCst = SharedMem::Instance()->GetRunningInfo()->NumCassete;
	CString pos, Handle, stageNum;
	

	for(int i=0; i<SharedMem::Instance()->GetRunningInfo()->NumCassete; i++){
		
		CCassete* p = CCasseteManager::Instance()->GetCassete(i);


		if( p->pos[0] == 0 && p->pos[1] < 2 )
		{
			stageNum.Format(_T("%d"), (p->pos[1]+1));
		}
		else if (p->pos[0] == 1 && p->pos[1] < 4 )
		{
			stageNum.Format(_T("%d"), (p->pos[1]+3));
		}
		else if (p->pos[0] == 2 && p->pos[1] < 6 )
		{
			stageNum.Format(_T("%d"), (p->pos[1]+5));
		}
		else if (p->pos[0] == 3 && p->pos[1] < 8 )
		{
			stageNum.Format(_T("%d"), (p->pos[1]+7));
		}
		else if (p->pos[0] == 4 && p->pos[1] < 10 )
		{
			stageNum.Format(_T("%d"), (p->pos[1]+9));
		}
		else if (p->pos[0] == 5 && p->pos[1] < 12 )
		{
			stageNum.Format(_T("%d"), (p->pos[1]+11));
		}
		else if (p->pos[0] == 6 && p->pos[1] < 14 )
		{
			stageNum.Format(_T("%d"), (p->pos[1]+13));
		}
		else if (p->pos[0] == 7 && p->pos[1] < 16 )
		{
			stageNum.Format(_T("%d"), (p->pos[1]+15));
		}
		else if (p->pos[0] == 8 && p->pos[1] < 18 )
		{
			stageNum.Format(_T("%d"), (p->pos[1]+17));
		}
		else if (p->pos[0] == 9 && p->pos[1] < 20 )
		{
			stageNum.Format(_T("%d"), (p->pos[1]+19));
		}
		//if( p->pos[0] == 0 && p->pos[1] < 4 ){
		//	stageNum.Format(_T("%d"), p->pos[1]+1);
		//}
		//else if( p->pos[0] == 1 && p->pos[1] < 8 ){
		//	stageNum.Format(_T("%d"), p->pos[1] +5);
		//}
		//else if( p->pos[0] == 2 &&  p->pos[1] < 12 ){
		//	stageNum.Format(_T("%d"), p->pos[1] +9);
		//}		
		//else if( p->pos[0] == 3 && p->pos[1] < 16 ){
		//	stageNum.Format(_T("%d"), p->pos[1] +13);
		//}
		//else if( p->pos[0] == 4 && p->pos[1] < 20 ){
		//	stageNum.Format(_T("%d"), p->pos[1] +17);
		//}
		//else if( p->pos[0] == 5 &&  p->pos[1] < 24 ){
		//	stageNum.Format(_T("%d"), p->pos[1] +21);			
		//}

		pos.Format(_T("%d,%d"), p->pos[0], p->pos[1]);
	
		m_List_Cstmgr.InsertItem(i, _T(""));
		m_List_Cstmgr.SetItemText(i, 1, pos);
		m_List_Cstmgr.SetItemText(i, 2, stageNum);
		if(p->IsHandle == TRUE){
			m_List_Cstmgr.SetItemText(i, 3, _T("o"));
		}
		
	}
}