// RecipeLayoutChange2Dlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "CTGuiDye.h"
#include "RecipeLayoutChange2Dlg.h"


// CRecipeLayoutChange2Dlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CRecipeLayoutChange2Dlg, CDialog)

CRecipeLayoutChange2Dlg::CRecipeLayoutChange2Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CRecipeLayoutChange2Dlg::IDD, pParent)
{

}

CRecipeLayoutChange2Dlg::~CRecipeLayoutChange2Dlg()
{
}

void CRecipeLayoutChange2Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_RECIPELAYOUTCHANGE2_RECIPE, m_ListBox_Recipe);
	DDX_Control(pDX, IDC_LIST_RECIPELAYOUTCHANGE2_LAYOUT, m_ListBox_Layout);
}


BEGIN_MESSAGE_MAP(CRecipeLayoutChange2Dlg, CDialog)
	ON_LBN_SELCHANGE(IDC_LIST_RECIPELAYOUTCHANGE2_RECIPE, &CRecipeLayoutChange2Dlg::OnLbnSelchangeListRecipelayoutchange2Recipe)
	ON_LBN_SELCHANGE(IDC_LIST_RECIPELAYOUTCHANGE2_LAYOUT, &CRecipeLayoutChange2Dlg::OnLbnSelchangeListRecipelayoutchange2Layout)
	ON_BN_CLICKED(IDC_BUTTON_RECIPELAYOUTCHANGE2_RECIPE_UP, &CRecipeLayoutChange2Dlg::OnBnClickedButtonRecipelayoutchange2RecipeUp)
	ON_BN_CLICKED(IDC_BUTTON_RECIPELAYOUTCHANGE2_RECIPE_DOWN, &CRecipeLayoutChange2Dlg::OnBnClickedButtonRecipelayoutchange2RecipeDown)
	ON_BN_CLICKED(IDC_BUTTON_RECIPELAYOUTCHANGE2_LATOUT_UP, &CRecipeLayoutChange2Dlg::OnBnClickedButtonRecipelayoutchange2LatoutUp)
	ON_BN_CLICKED(IDC_BUTTON_RECIPELAYOUTCHANGE2_LATOUT_DOWN, &CRecipeLayoutChange2Dlg::OnBnClickedButtonRecipelayoutchange2LatoutDown)
END_MESSAGE_MAP()


// CRecipeLayoutChange2Dlg 메시지 처리기입니다.

void CRecipeLayoutChange2Dlg::OnLbnSelchangeListRecipelayoutchange2Recipe()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CRecipeLayoutChange2Dlg::OnLbnSelchangeListRecipelayoutchange2Layout()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CRecipeLayoutChange2Dlg::OnBnClickedButtonRecipelayoutchange2RecipeUp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CRecipeLayoutChange2Dlg::OnBnClickedButtonRecipelayoutchange2RecipeDown()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CRecipeLayoutChange2Dlg::OnBnClickedButtonRecipelayoutchange2LatoutUp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CRecipeLayoutChange2Dlg::OnBnClickedButtonRecipelayoutchange2LatoutDown()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}
