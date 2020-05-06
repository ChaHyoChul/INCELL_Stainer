// SetupIODlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "SetupIODlg.h"


// CSetupIODlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupIODlg, CDialogListPage)

CSetupIODlg::CSetupIODlg(CWnd* pParent /*=NULL*/)
	: CDialogListPage(CSetupIODlg::IDD, pParent)
{

}

CSetupIODlg::~CSetupIODlg()
{
}

void CSetupIODlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_INPUT, m_List_input);
	DDX_Control(pDX, IDC_LIST_OUTPUT, m_List_output);
}

void CSetupIODlg::StartPageWork()
{
	MotionCtr = CMotionThread::Instance()->MotionCtrl;
	SetTimer(1, 250, NULL);
}

void CSetupIODlg::StopPageWork()
{
	KillTimer(1);
}
BEGIN_MESSAGE_MAP(CSetupIODlg, CDialogListPage)
	ON_WM_CTLCOLOR()
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_OUTPUT, &CSetupIODlg::OnNMDblclkListOutput)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CSetupIODlg 메시지 처리기입니다.

BOOL CSetupIODlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	InitListCtrl();
	DisplayCtrInput();
	DisplayCtrOutput();

	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

HBRUSH CSetupIODlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

void CSetupIODlg::InitListCtrl()
{
	CRect rect;
	CImageList m_image;
	int i = 0;
	int j = 0;

	m_List_input.DeleteAllItems();
	m_List_input.DeleteAllItems();

	m_image.Create(1,30,ILC_COLORDDB,1,0);    
	m_List_input.SetImageList(&m_image,LVSIL_SMALL);  // Row size
	m_List_input.SetExtendedStyle (LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_List_input.GetClientRect(&rect);

	HFONT hNewFont;     
	hNewFont=CreateFont( 16,0,0,0,FW_BOLD,0,0,0,HANGEUL_CHARSET,3,2,1, VARIABLE_PITCH | FF_MODERN,_T("Arial")); 
	m_List_input.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);
	m_List_output.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);

	m_List_input.InsertColumn(0,_T(""),LVCFMT_CENTER,0);
	m_List_input.InsertColumn(1,_T("NO."),LVCFMT_CENTER,45);
	m_List_input.InsertColumn(2,_T("STATE"),LVCFMT_CENTER,60);
	m_List_input.InsertColumn(3,_T("REPORT"),LVCFMT_CENTER,200);

	for(int x=0; x<32; x++){
		CString str;
		i++;
		str.Format(_T("%d"), i);
		m_List_input.InsertItem(x, _T(""));
		m_List_input.SetItemText(x, 1, str);
	}

	m_List_output.SetImageList(&m_image,LVSIL_SMALL); // Row size
	m_List_output.SetExtendedStyle (LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_List_output.GetClientRect(&rect);
	m_List_output.InsertColumn(0,_T(""),LVCFMT_CENTER,0);
	m_List_output.InsertColumn(1,_T("NO."),LVCFMT_CENTER,45);
	m_List_output.InsertColumn(2,_T("STATE"),LVCFMT_CENTER,60);
	m_List_output.InsertColumn(3,_T("REPORT"),LVCFMT_CENTER,200);

	for(int x=0; x<32; x++){
		CString str;
		j++;
		str.Format(_T("%d"),j);
		m_List_output.InsertItem(x, _T(""));
		m_List_output.SetItemText(x, 1, str);
	}
}

void CSetupIODlg::DisplayCtrInput()
{
	static int PREV_STATE[4][8] = 
	{
		-1, -1, -1, -1, -1, -1, -1, -1, 
		-1, -1, -1, -1, -1, -1, -1, -1, 
		-1, -1, -1, -1, -1, -1, -1, -1, 
		-1, -1, -1, -1, -1, -1, -1, -1
	};
	byte mask = 1;

	for(int ch=0; ch<INPUT_NO; ch++){
		for(int bit=0; bit<8; bit++){				
			int state = (int)( ((SharedMem::Instance()->Ctrl_Read().input_byte[ch]) & mask<<bit) == 0 ? 0 : 1);

			if( PREV_STATE[ch][bit] != state ) {
				PREV_STATE[ch][bit] = state;
				if( state == 1 ) {
					m_List_input.SetItemText((ch*8)+bit, 2, _T("ON"));
					m_List_input.SetItemText(0, 3, _T("STOP SWITCH"));
					m_List_input.SetItemText(5, 3, _T("X-AXIS ORIGIN POSION SENSOR"));
					m_List_input.SetItemText(6, 3, _T("Y-AXIS ORIGIN POSION SENSOR"));
					m_List_input.SetItemText(7, 3, _T("Z-AXIS ORIGIN POSION SENSOR"));
					m_List_input.SetItemText(8, 3, _T("X-AXIS (+)LIMIT SENSOR"));
					m_List_input.SetItemText(9, 3, _T("X-AXIS (-)LIMIT SENSOR"));
					m_List_input.SetItemText(10, 3, _T("Y-AXIS (+)LIMIT SENSOR"));
					m_List_input.SetItemText(11, 3, _T("Y-AXIS (-)LIMIT SENSOR"));
					m_List_input.SetItemText(12, 3, _T("Z-AXIS (+)LIMIT SENSOR"));
					m_List_input.SetItemText(13, 3, _T("Z-AXIS (-)LIMIT SENSOR"));
					m_List_input.SetItemText(15, 3, _T("CASSETTE DETECT SENSOR"));
				} else {
					m_List_input.SetItemText((ch*8)+bit, 2, _T("OFF"));
					m_List_input.SetItemText(0, 3, _T("STOP SWITCH"));
					m_List_input.SetItemText(5, 3, _T("X-AXIS ORIGIN POSION SENSOR"));
					m_List_input.SetItemText(6, 3, _T("Y-AXIS ORIGIN POSION SENSOR"));
					m_List_input.SetItemText(7, 3, _T("Z-AXIS ORIGIN POSION SENSOR"));
					m_List_input.SetItemText(8, 3, _T("X-AXIS (+)LIMIT SENSOR"));
					m_List_input.SetItemText(9, 3, _T("X-AXIS (-)LIMIT SENSOR"));
					m_List_input.SetItemText(10, 3, _T("Y-AXIS (+)LIMIT SENSOR"));
					m_List_input.SetItemText(11, 3, _T("Y-AXIS (-)LIMIT SENSOR"));
					m_List_input.SetItemText(12, 3, _T("Z-AXIS (+)LIMIT SENSOR"));
					m_List_input.SetItemText(13, 3, _T("Z-AXIS (-)LIMIT SENSOR"));
					m_List_input.SetItemText(15, 3, _T("CASSETTE DETECT SENSOR"));
				}
			}
		}
	}	
}	

void CSetupIODlg::DisplayCtrOutput()
{
	static int PREV_STATE[4][8] = 
	{
		-1, -1, -1, -1, -1, -1, -1, -1, 
		-1, -1, -1, -1, -1, -1, -1, -1, 
		-1, -1, -1, -1, -1, -1, -1, -1, 
		-1, -1, -1, -1, -1, -1, -1, -1
	};
	byte mask = 1;

	for(int ch=0; ch<INPUT_NO; ch++){
		for(int bit=0; bit<8; bit++){				
			int state = (int)( ((SharedMem::Instance()->Ctrl_Read().output_byte[ch]) & mask<<bit) == 0 ? 0 : 1);

			if( PREV_STATE[ch][bit] != state ) {
				PREV_STATE[ch][bit] = state;

				//for(int i= 0; i < 8 ; i++)
				//{
				//	m_List_output.SetItemText( ((ch) * 8) + i+1, 3, _T(""));
				//}

				if( state == 1 ) {
					m_List_output.SetItemText((ch*8)+bit, 2, _T("ON"));
					m_List_output.SetItemText(5, 3, _T("Z-AXIS BRAKE"));
					m_List_output.SetItemText(6, 3, _T("WATER SOL-VALVE"));
				} else {
					m_List_output.SetItemText((ch*8)+bit, 2, _T("OFF"));
					m_List_output.SetItemText(5, 3, _T("Z-AXIS BRAKE"));
					m_List_output.SetItemText(6, 3, _T("WATER SOL-VALVE"));
				}
			}
		}
	}
}
void CSetupIODlg::OnNMDblclkListOutput(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;
	IOTST io;
	int channel;
	int bit;
	channel = (int)(pNMView->iItem/8)+1;
	bit = pNMView->iItem%8;

	if(pNMView->iItem != -1)
	{
		CString strState = m_List_output.GetItemText(pNMView->iItem, 2);
		if(strState == _T("ON")){
			io.ch = channel;
			io.bit = bit;
			io.sign = '-';
			MotionCtr->PRC->iot(&io, 1);
		}
		else{
			io.ch = channel;
			io.bit = bit;
			io.sign = '+';
			MotionCtr->PRC->iot(&io, 1);
		}
	}		
	*pResult = 0;
}

void CSetupIODlg::OnTimer(UINT_PTR nIDEvent)
{	
	if(nIDEvent == 1){
		DisplayCtrInput();
		DisplayCtrOutput();
	}
	
	CDialogListPage::OnTimer(nIDEvent);
}
