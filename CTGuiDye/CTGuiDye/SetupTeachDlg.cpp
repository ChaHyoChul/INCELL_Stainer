// SetupTeachDlg.cpp : 구현 파일입니다.
//


#include "stdafx.h"
#include "CTGuiDye.h"
#include "SetupTeachDlg.h"


// CSetupTeachDlg 대화 상자입니다.

IMPLEMENT_DYNCREATE(CSetupTeachDlg, CDialogListPage)

CSetupTeachDlg::CSetupTeachDlg(CWnd* pParent /*=NULL*/)
: CDialogListPage(CSetupTeachDlg::IDD, pParent), m_Radio(0)

{
	hwndparent = NULL;
}

CSetupTeachDlg::~CSetupTeachDlg()
{
}

void CSetupTeachDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogListPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_TEACH, m_List_Teach);
	DDX_Radio(pDX, IDC_RADIO_STEP, (int&)m_Radio);
	DDX_Control(pDX, IDC_CHECK1, m_Demo);
	DDX_Control(pDX, IDC_CHECK_DEMO_CONT, m_Continue);
}

void CSetupTeachDlg::StartPageWork()
{
	MotionCtrl = CMotionThread::Instance()->MotionCtrl;
	SharedMem::Instance()->smCtrl.mot_pos_flag = true;
	SetTimer(1, 250, NULL);

}

void CSetupTeachDlg::StopPageWork()
{
	SharedMem::Instance()->smCtrl.mot_pos_flag = false;
	KillTimer(1);
}
BEGIN_MESSAGE_MAP(CSetupTeachDlg, CDialogListPage)
	ON_WM_CTLCOLOR()
	ON_CONTROL_RANGE(BN_CLICKED, IDC_RADIO_STEP,IDC_RADIO_CONTINUE, RadioCtrl)
	
	ON_MESSAGE(WM_NUMPAD, (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CSetupTeachDlg::OnNumpad)
	ON_MESSAGE(WM_PADCANCEL, (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CSetupTeachDlg::OnPadCancel)
	ON_MESSAGE(WM_SETJOG, (LRESULT (__cdecl CWnd::* )(WPARAM,LPARAM))&CSetupTeachDlg::OnSetJog)
	
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_TEACH, &CSetupTeachDlg::OnNMDblclkListTeach)
	ON_NOTIFY(NM_CLICK, IDC_LIST_TEACH, &CSetupTeachDlg::OnNMClickListTeach)
	ON_NOTIFY(LVN_KEYDOWN, IDC_LIST_TEACH, &CSetupTeachDlg::OnLvnKeydownListTeach)
	ON_BN_CLICKED(IDC_BTN_XPLUS2, &CSetupTeachDlg::OnBnClickedBtnXplus2)
	ON_BN_CLICKED(IDC_BTN_XMINUS2, &CSetupTeachDlg::OnBnClickedBtnXminus2)
	ON_BN_CLICKED(IDC_BTN_YPLUS2, &CSetupTeachDlg::OnBnClickedBtnYplus2)
	ON_BN_CLICKED(IDC_BTN_YMINUS2, &CSetupTeachDlg::OnBnClickedBtnYminus2)
	ON_BN_CLICKED(IDC_BTN_ZPLUS2, &CSetupTeachDlg::OnBnClickedBtnZplus2)
	ON_BN_CLICKED(IDC_BTN_ZMINUS2, &CSetupTeachDlg::OnBnClickedBtnZminus2)
	ON_BN_CLICKED(IDC_BTN_SET, &CSetupTeachDlg::OnBnClickedBtnSet)
	ON_BN_CLICKED(IDC_BTN_APPLY, &CSetupTeachDlg::OnBnClickedBtnApply)
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_CHECK1, &CSetupTeachDlg::OnBnClickedCheck1)
	ON_BN_CLICKED(IDC_BTN_HOLD, &CSetupTeachDlg::OnBnClickedBtnHold)
	ON_BN_CLICKED(IDC_BTN_EXIT, &CSetupTeachDlg::OnBnClickedBtnExit)
	ON_BN_CLICKED(IDC_CHECK_DEMO_CONT, &CSetupTeachDlg::OnBnClickedCheckDemoCont)
END_MESSAGE_MAP()


// CSetupTeachDlg 메시지 처리기입니다.

BOOL CSetupTeachDlg::OnInitDialog()
{
	CDialogListPage::OnInitDialog();

	m_pJogSet_ = NULL;
 	pNumKey_ = NULL;

	InsertHeaderItemData();
	CtrTeachDisplay();
	JogSetDlg();
	RadioCtrl(m_Radio);
	InitFont();
	m_Demo.SetCheck(0);
	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

HBRUSH CSetupTeachDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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

void CSetupTeachDlg::InitFont()
{
	static CFont     font, sfont;
	LOGFONT          LogFont;

	GetDlgItem(IDC_BTN_SET)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_APPLY)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_STATIC_STEPCON)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_AXIS)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_RADIO_STEP)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_RADIO_CONTINUE)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_BTN_XPLUS)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_XMINUS)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_YPLUS)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_YMINUS)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_ZPLUS)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_ZMINUS)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_BTN_XPLUS2)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_XMINUS2)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_YPLUS2)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_YMINUS2)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_ZPLUS2)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_ZMINUS2)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_STATIC_X)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_Y)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_Z)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_STATIC_XD)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_YD)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_ZD)->GetFont()->GetLogFont(&LogFont);

	GetDlgItem(IDC_CHECK1)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_STATIC_DEMO)->GetFont()->GetLogFont(&LogFont);
	GetDlgItem(IDC_BTN_HOLD)->GetFont()->GetLogFont(&LogFont);

	LogFont.lfWeight = 600;
	LogFont.lfHeight = 17;

	font.CreateFontIndirect(&LogFont);

	GetDlgItem(IDC_BTN_SET)->SetFont(&font);
	GetDlgItem(IDC_BTN_APPLY)->SetFont(&font);

	GetDlgItem(IDC_RADIO_STEP)->SetFont(&font);
	GetDlgItem(IDC_RADIO_CONTINUE)->SetFont(&font);

	GetDlgItem(IDC_STATIC_STEPCON)->SetFont(&font);
	GetDlgItem(IDC_STATIC_AXIS)->SetFont(&font);

	GetDlgItem(IDC_BTN_XPLUS)->SetFont(&font);
	GetDlgItem(IDC_BTN_XMINUS)->SetFont(&font);
	GetDlgItem(IDC_BTN_YPLUS)->SetFont(&font);
	GetDlgItem(IDC_BTN_YMINUS)->SetFont(&font);
	GetDlgItem(IDC_BTN_ZPLUS)->SetFont(&font);
	GetDlgItem(IDC_BTN_ZMINUS)->SetFont(&font);

	GetDlgItem(IDC_BTN_XPLUS2)->SetFont(&font);
	GetDlgItem(IDC_BTN_XMINUS2)->SetFont(&font);
	GetDlgItem(IDC_BTN_YPLUS2)->SetFont(&font);
	GetDlgItem(IDC_BTN_YMINUS2)->SetFont(&font);
	GetDlgItem(IDC_BTN_ZPLUS2)->SetFont(&font);
	GetDlgItem(IDC_BTN_ZMINUS2)->SetFont(&font);

	GetDlgItem(IDC_STATIC_X)->SetFont(&font);
	GetDlgItem(IDC_STATIC_Y)->SetFont(&font);
	GetDlgItem(IDC_STATIC_Z)->SetFont(&font);

	GetDlgItem(IDC_STATIC_XD)->SetFont(&font);
	GetDlgItem(IDC_STATIC_YD)->SetFont(&font);
	GetDlgItem(IDC_STATIC_ZD)->SetFont(&font);

	GetDlgItem(IDC_STATIC_DEMO)->SetFont(&font);
	GetDlgItem(IDC_CHECK1)->SetFont(&font);
	GetDlgItem(IDC_BTN_HOLD)->SetFont(&font);
}

void CSetupTeachDlg::InsertHeaderItemData()
{
	CRect rect;
	CImageList m_image;

	m_List_Teach.DeleteAllItems();

	m_image.Create(1,30,ILC_COLORDDB,1,0);    
	m_List_Teach.SetImageList(&m_image,LVSIL_SMALL);  // Row size
	m_List_Teach.SetExtendedStyle (LVS_EX_GRIDLINES|LVS_EX_FULLROWSELECT);
	m_List_Teach.GetClientRect(&rect);

	HFONT hNewFont;     
	hNewFont=CreateFont( 17,0,0,0,FW_BOLD,0,0,0,HANGEUL_CHARSET,3,2,1, VARIABLE_PITCH | FF_MODERN,_T("Arial")); 
	m_List_Teach.SendMessage( WM_SETFONT, (WPARAM)hNewFont, (LPARAM)TRUE);

	m_List_Teach.InsertColumn(0,_T("Position"),LVCFMT_CENTER,160,-1);
	m_List_Teach.InsertColumn(1,_T("X"),LVCFMT_CENTER,150,-1);
	m_List_Teach.InsertColumn(2,_T("Y"),LVCFMT_CENTER,150,-1);
	m_List_Teach.InsertColumn(3,_T("Z"),LVCFMT_CENTER,150,-1);
}

void CSetupTeachDlg::CtrTeachDisplay()
{
	CString str;

	for(int i=0; i<NUMBER_OF_TEACH; i++){
		str = SharedMem::Instance()->GetTeachPoint()[i].point_name;
		m_List_Teach.InsertItem(i, str);

		for(int x=0; x<NUMBER_OF_AXIS; x++){
			if(SharedMem::Instance()->GetTeachPoint()[i].using_axis[x] == TRUE)
			{
				str.Format(_T("%.3f"), SharedMem::Instance()->GetTeachPoint()[i].point[x]);
				m_List_Teach.SetItemText(i, x+1, str);
			}
			else
			{
				str.Format(_T("%s"), _T(" "));
				m_List_Teach.SetItemText(i, x+1, str);
			}
		}
	}
}
void CSetupTeachDlg::OnNMDblclkListTeach(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;

	iSavedItem = pNMView->iItem;
	iSavedSubItem = pNMView->iSubItem;

	if(iSavedItem != -1)
	{
		if(m_List_Teach.GetItemText(iSavedItem, iSavedSubItem) != _T(" ")){
			CRect rect;
			if(iSavedSubItem == 0)
			{
				m_List_Teach.GetItemRect(iSavedItem, rect, LVIR_BOUNDS);
				rect.right = rect.left + m_List_Teach.GetColumnWidth(0);
			}
			else
			{
				m_List_Teach.GetSubItemRect(iSavedItem, iSavedSubItem, LVIR_BOUNDS, rect);
				theApp.TeachValue_ = m_List_Teach.GetItemText(iSavedItem, iSavedSubItem);
			}
			m_List_Teach.ClientToScreen(rect);
			this->ScreenToClient(rect);
			GetDlgItem(IDC_EDIT_MODIFY)->SetWindowText(m_List_Teach.GetItemText(iSavedItem, iSavedSubItem));
			GetDlgItem(IDC_EDIT_MODIFY)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
			GetDlgItem(IDC_EDIT_MODIFY)->SetFocus();
			NumKeyPad();
		}
	}
	*pResult = 0;
}

void CSetupTeachDlg::OnNMClickListTeach(NMHDR *pNMHDR, LRESULT *pResult)
{
	NM_LISTVIEW* pNMView = (NM_LISTVIEW*)pNMHDR;

	iSavedItem = iSavedSubItem = -1;
	GetDlgItem(IDC_EDIT_MODIFY)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);

	if(pNMView->iItem != -1)
	{
		iSavedItem = pNMView->iItem;
		iSavedSubItem = pNMView->iSubItem;	
		CString Temp[4];

		if(iSavedSubItem != -1){
			Temp[0] = m_List_Teach.GetItemText(iSavedItem, 0);
			Temp[1] = m_List_Teach.GetItemText(iSavedItem, 1);
			Temp[2] = m_List_Teach.GetItemText(iSavedItem, 2);
			Temp[3] = m_List_Teach.GetItemText(iSavedItem, 3);
		}
		m_pJogSet_->SetListCtrValue(Temp);
	}
	*pResult = 0;
}

void CSetupTeachDlg::OnLvnKeydownListTeach(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLVKEYDOWN pLVKeyDow = reinterpret_cast<LPNMLVKEYDOWN>(pNMHDR);
	if(pLVKeyDow->wVKey == VK_F2)
	{
		if(iSavedItem != -1)
		{
			if(m_List_Teach.GetItemText(iSavedItem, iSavedSubItem) != _T(" ")){
				CRect rect;
				if(iSavedSubItem == 0)
				{
					m_List_Teach.GetItemRect(iSavedItem, rect, LVIR_BOUNDS);	
					rect.right = rect.left + m_List_Teach.GetColumnWidth(0);
				}
				else
				{
					m_List_Teach.GetSubItemRect(iSavedItem, iSavedSubItem, LVIR_BOUNDS, rect);
				}
				m_List_Teach.ClientToScreen(rect);	
				this->ScreenToClient(rect);		

				GetDlgItem(IDC_EDIT_MODIFY)->SetWindowText(m_List_Teach.GetItemText(iSavedItem, iSavedSubItem));
				GetDlgItem(IDC_EDIT_MODIFY)->SetWindowPos(NULL, rect.left, rect.top, rect.right-rect.left, rect.bottom-rect.top, SWP_SHOWWINDOW);
				GetDlgItem(IDC_EDIT_MODIFY)->SetFocus();
			}
		}
	}
	*pResult = 0;
}

BOOL CSetupTeachDlg::PreTranslateMessage(MSG* pMsg)
{
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN)
		{
			if(pMsg->hwnd == GetDlgItem(IDC_EDIT_MODIFY)->GetSafeHwnd())
			{
				CString str1;
				GetDlgItemText(IDC_EDIT_MODIFY, str1);
				m_List_Teach.SetItemText(iSavedItem, iSavedSubItem, str1);
				GetDlgItem(IDC_EDIT_MODIFY)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);
			}
			return TRUE;
		}
		if(pMsg->wParam == VK_ESCAPE)
		{
			return TRUE;
		}
	}
	///////////////////////////////////////////////////////////////////////////////////////////
	try{
		if(GetDlgItem(IDC_BTN_XPLUS)->GetSafeHwnd() == pMsg->hwnd)
		{
			if(((SharedMem::Instance()->Ctrl_Read().input_byte[1]) & (byte)1 << 0) == 0)
			{
				if(pMsg->message == WM_LBUTTONDOWN){  
					MotionCtrl->PRC->Cont_Jog('x', '+');
				}	
				else if(pMsg->message == WM_LBUTTONUP){
					MotionCtrl->PRC->Jog_Stop();
				}
			}
			else
			{
				MotionCtrl->PRC->Jog_Stop();
			}
		}
		else if(GetDlgItem(IDC_BTN_XMINUS)->GetSafeHwnd() == pMsg->hwnd)
		{
			if(((SharedMem::Instance()->Ctrl_Read().input_byte[1]) & (byte)1 << 1) == 0)
			{
				if(pMsg->message == WM_LBUTTONDOWN){
					MotionCtrl->PRC->Cont_Jog('x', '-');
				}
				else if(pMsg->message == WM_LBUTTONUP){
					MotionCtrl->PRC->Jog_Stop();
				}
			}
			else
			{
				MotionCtrl->PRC->Jog_Stop();
			}

		}
		else if(GetDlgItem(IDC_BTN_YPLUS)->GetSafeHwnd() == pMsg->hwnd)
		{
			if(((SharedMem::Instance()->Ctrl_Read().input_byte[1]) & (byte)1 << 2) == 0)
			{
				if(pMsg->message == WM_LBUTTONDOWN){
					MotionCtrl->PRC->Cont_Jog('y', '+');
				}
				else if(pMsg->message == WM_LBUTTONUP){
					MotionCtrl->PRC->Jog_Stop();
				}
			}
			else
			{
				MotionCtrl->PRC->Jog_Stop();
			}
		}
		else if(GetDlgItem(IDC_BTN_YMINUS)->GetSafeHwnd() == pMsg->hwnd)
		{
			if(((SharedMem::Instance()->Ctrl_Read().input_byte[1]) & (byte)1 << 3) == 0)
			{
				if(pMsg->message == WM_LBUTTONDOWN){
					MotionCtrl->PRC->Cont_Jog('y', '-');
				}
				else if(pMsg->message == WM_LBUTTONUP){
					MotionCtrl->PRC->Jog_Stop();
				}
			}
			else
			{
				MotionCtrl->PRC->Jog_Stop();
			}
		}
		else if(GetDlgItem(IDC_BTN_ZPLUS)->GetSafeHwnd() == pMsg->hwnd)
		{
			if(((SharedMem::Instance()->Ctrl_Read().input_byte[1]) & (byte)1 << 4) == 0)
			{
				if(pMsg->message == WM_LBUTTONDOWN){	
					MotionCtrl->PRC->Cont_Jog('z', '+');
				}
				else if(pMsg->message == WM_LBUTTONUP){
					MotionCtrl->PRC->Jog_Stop();
				}
			}
			else
			{
				MotionCtrl->PRC->Jog_Stop();
			}
		}
		else if(GetDlgItem(IDC_BTN_ZMINUS)->GetSafeHwnd() == pMsg->hwnd)
		{
			if(((SharedMem::Instance()->Ctrl_Read().input_byte[1]) & (byte)1 << 5) == 0)
			{
				if(pMsg->message == WM_LBUTTONDOWN){
					MotionCtrl->PRC->Cont_Jog('z', '-');
				}
				else if(pMsg->message == WM_LBUTTONUP){
					MotionCtrl->PRC->Jog_Stop();
				}
			}
			else
			{
				MotionCtrl->PRC->Jog_Stop();
			}
		}
	}
	catch (CMtException &e)
	{
		CMotionThread::Instance()->errProc(e);
	}
	return CDialogListPage::PreTranslateMessage(pMsg);
}

void CSetupTeachDlg::MotorPos()
{
	CString str;

	str.Format(_T("%.3f"),SharedMem::Instance()->Ctrl_Read().mot_pos_x);
	SetDlgItemText(IDC_STATIC_XD, str);

	str.Format(_T("%.3f"),SharedMem::Instance()->Ctrl_Read().mot_pos_y);
	SetDlgItemText(IDC_STATIC_YD, str);

	str.Format(_T("%.3f"),SharedMem::Instance()->Ctrl_Read().mot_pos_z);
	SetDlgItemText(IDC_STATIC_ZD, str);
}

void CSetupTeachDlg::OnBnClickedBtnXplus2()
{
	if(((SharedMem::Instance()->Ctrl_Read().input_byte[1]) & (byte)1 << 0) == 0)
	{
		MotionCtrl->PRC->Step_Jog('x', 1);
	}
}

void CSetupTeachDlg::OnBnClickedBtnXminus2()
{
	if(((SharedMem::Instance()->Ctrl_Read().input_byte[1]) & (byte)1 << 1) == 0)
	{
		MotionCtrl->PRC->Step_Jog('x', -1);
	}
}

void CSetupTeachDlg::OnBnClickedBtnYplus2()
{
	if(((SharedMem::Instance()->Ctrl_Read().input_byte[1]) & (byte)1 << 2) == 0)
	{
		MotionCtrl->PRC->Step_Jog('y', 1);
	}
}

void CSetupTeachDlg::OnBnClickedBtnYminus2()
{
	if(((SharedMem::Instance()->Ctrl_Read().input_byte[1]) & (byte)1 << 3) == 0)
	{
		MotionCtrl->PRC->Step_Jog('y', -1);
	}
}

void CSetupTeachDlg::OnBnClickedBtnZplus2()
{
	if(((SharedMem::Instance()->Ctrl_Read().input_byte[1]) & (byte)1 << 4) == 0)
	{
		MotionCtrl->PRC->Step_Jog('z', 1);
	}
}

void CSetupTeachDlg::OnBnClickedBtnZminus2()
{
	if(((SharedMem::Instance()->Ctrl_Read().input_byte[1]) & (byte)1 << 5) == 0)
	{
		MotionCtrl->PRC->Step_Jog('z', -1);
	}
}

void CSetupTeachDlg::RadioCtrl(UINT ID)
{
	UpdateData(TRUE);

	switch(m_Radio){
		case 0:	
			GetDlgItem(IDC_BTN_XPLUS)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_BTN_XMINUS)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_BTN_YPLUS)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_BTN_YMINUS)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_BTN_ZPLUS)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_BTN_ZMINUS)->ShowWindow(SW_HIDE);

			GetDlgItem(IDC_BTN_XPLUS2)->ShowWindow(SW_SHOW);	
			GetDlgItem(IDC_BTN_XMINUS2)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_BTN_YPLUS2)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_BTN_YMINUS2)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_BTN_ZPLUS2)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_BTN_ZMINUS2)->ShowWindow(SW_SHOW);
			break;

		case 1:
			GetDlgItem(IDC_BTN_XPLUS)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_BTN_XMINUS)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_BTN_YPLUS)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_BTN_YMINUS)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_BTN_ZPLUS)->ShowWindow(SW_SHOW);
			GetDlgItem(IDC_BTN_ZMINUS)->ShowWindow(SW_SHOW);

			GetDlgItem(IDC_BTN_XPLUS2)->ShowWindow(SW_HIDE);	
			GetDlgItem(IDC_BTN_XMINUS2)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_BTN_YPLUS2)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_BTN_YMINUS2)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_BTN_ZPLUS2)->ShowWindow(SW_HIDE);
			GetDlgItem(IDC_BTN_ZMINUS2)->ShowWindow(SW_HIDE);
			break;
	}
}
void CSetupTeachDlg::OnBnClickedBtnSet()
{
	CString str;
	double fTemp[3];
	GetDlgItemText(IDC_STATIC_XD, str);
	fTemp[0] = _wtof(str);
	GetDlgItemText(IDC_STATIC_YD, str);
	fTemp[1] = _wtof(str);
	GetDlgItemText(IDC_STATIC_ZD, str);
	fTemp[2] = _wtof(str);

	m_pJogSet_->SetPosition( fTemp );
	m_pJogSet_->SetJogCtrItem();
	m_pJogSet_->ShowWindow(SW_SHOW);
}

void CSetupTeachDlg::OnBnClickedBtnApply()
{
	if(IDNO == AfxMessageBox(_T("Do you want to apply change input value?"), MB_YESNO | MB_ICONMASK | MB_APPLMODAL)){
		m_List_Teach.DeleteAllItems();
		CtrTeachDisplay();
	}
	else
	{
		SharedMem::Teach_Point TeachPoint;
		CString Axis, PName;
		double point;
		int count = m_List_Teach.GetItemCount();

		for(int x=0; x<count; x++){
			PName = m_List_Teach.GetItemText(x, 0);

			for(int AxisNum=0; AxisNum<3; AxisNum++){
				Axis = m_List_Teach.GetItemText(x, AxisNum+1);
				if(Axis == _T(" ")){
					TeachPoint.using_axis[AxisNum] = false;
					point = 0;
					TeachPoint.point[AxisNum] = point;
				}
				else{
					TeachPoint.using_axis[AxisNum] = true;
					point = _wtof(Axis);
					TeachPoint.point[AxisNum] = point;
				}
			}
			TeachPoint.point_name = PName;
			SharedMem::Instance()->UpdateTeachPoint(TeachPoint, PName);
		}
		SharedMem::Instance()->UpdateTPConfigFile();
		m_List_Teach.DeleteAllItems();
		CtrTeachDisplay();
	}
}

void CSetupTeachDlg::NumKeyPad()
{
	pNumKey_ = new CNumPad;
	pNumKey_->SetParentWnd(this);
	pNumKey_->Create(IDD_DIALOG_NUMPAD, this);
	pNumKey_->ShowWindow(SW_SHOW);
}
 
void CSetupTeachDlg::JogSetDlg()
{
	m_pJogSet_ = new CJogSet;
	m_pJogSet_->SetJogParentWnd(this);
	m_pJogSet_->Create(IDD_DIALOG_JOGSET, this);
	m_pJogSet_->ShowWindow(SW_HIDE);
}

LRESULT CSetupTeachDlg::OnNumpad(WPARAM wparam, LPARAM lparam)
{
	UpdateData(TRUE);

	m_List_Teach.SetItemText( iSavedItem, iSavedSubItem, pNumKey_->str );
	GetDlgItem(IDC_EDIT_MODIFY)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);

	UpdateData(FALSE);
	return 0;
}

LRESULT CSetupTeachDlg::OnPadCancel(WPARAM wparam, LPARAM lparam)
{
	GetDlgItem(IDC_EDIT_MODIFY)->SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW);

	return 0;
}

LRESULT CSetupTeachDlg::OnSetJog(WPARAM wparam, LPARAM lparam)
{
	m_List_Teach.SetItemText(iSavedItem, 1, m_pJogSet_->SaveStr[0]);
	m_List_Teach.SetItemText(iSavedItem, 2, m_pJogSet_->SaveStr[1]);
	m_List_Teach.SetItemText(iSavedItem, 3, m_pJogSet_->SaveStr[2]);
	m_List_Teach.SetItemText(iSavedItem, 4, m_pJogSet_->SaveStr[3]);

	return 0;
}
void CSetupTeachDlg::OnTimer(UINT_PTR nIDEvent)
{
	if(nIDEvent == 1){
		MotorPos();

// 		if((SharedMem::Instance()->Ctrl_Read().mot_pos_x < 0
// 			|| SharedMem::Instance()->Ctrl_Read().mot_pos_y < 0
// 			||SharedMem::Instance()->Ctrl_Read().mot_pos_z < 0) && theApp.isLimit_ == true)
// 		{
// 			
// 			::PostMessage(hwndparent, WM_FINAL, 2,0 );
// 		}
// 		if(SharedMem::Instance()->Ctrl_Read().mot_pos_x >= 0
// 			&& SharedMem::Instance()->Ctrl_Read().mot_pos_y >= 0
// 			&& SharedMem::Instance()->Ctrl_Read().mot_pos_z >= 0)
// 		{
// 			theApp.isLimit_ = true;
// 		}



// 		if (m_Demo.GetCheck())
// 		{
// 			CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Demo Button Check"));
// 			CMotionThread::Instance()->DemoMode = true;
// 		}
// 		else
// 		{
// 			CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Demo Button Uncheck"));
// 			CMotionThread::Instance()->DemoMode = false;
// 		}
	}
	CDialogListPage::OnTimer(nIDEvent);
}

void CSetupTeachDlg::OnBnClickedCheck1()
{
// 	CButton* pBtn = (CButton*)GetDlgItem(IDC_CHECK1);
//	CMotionThread::Instance()->DemoMode = (bool)m_Demo.GetCheck();
	 if (m_Demo.GetCheck())
	 {
	 	CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Demo Button Check"));
	 	CMotionThread::Instance()->DemoMode = true;
	 }
	 else
	 {
		CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Demo Button Uncheck"));
	 	CMotionThread::Instance()->DemoMode = false;
	 }
}

void CSetupTeachDlg::OnBnClickedCheckDemoCont()
{
	if (m_Demo.GetCheck() == TRUE)
	{
		if (m_Continue.GetCheck()) 
		{
			CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Demo-Continue Button Check"));
			CMotionThread::Instance()->DemoContinueMode = true;
		}
		else 
		{
			CLogManager::Instance()->WriteLog(CLogManager::Exception,_T("Demo-Continue Button Uncheck"));
			CMotionThread::Instance()->DemoContinueMode = false;
		}
	}
}

void CSetupTeachDlg::OnBnClickedBtnHold()
{
	theApp.isPassword_ = false;
}

void CSetupTeachDlg::OnBnClickedBtnExit()
{
	//::PostQuitMessage(WM_QUIT);		
	AfxGetMainWnd()->PostMessage(WM_COMMAND,ID_APP_EXIT);	// 프로그램 종료하기
}

