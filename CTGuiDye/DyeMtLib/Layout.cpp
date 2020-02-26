#include "StdAfx.h"
#include "Layout.h"

CLayout::CLayout(void)
{
}

CLayout::~CLayout(void)
{
}

void CLayout::SetLayout(Bath* layout, CString name)
{

	for (int i=0; i<MAX_Bath;i++)
	{
			Layout[i].solution_name = _T("");
			Layout[i] = layout[i];
		
		
	}
	layout_name = name;
}

void CLayout::GetLayout(Bath* layout, CString* name)
{
	for (int i=0; i<MAX_Bath;i++)
	{
		layout[i] = Layout[i];
	}
	*name = layout_name;
}