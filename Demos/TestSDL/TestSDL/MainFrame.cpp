#include "StdAfx.h"
#include "MainFrame.h"

#include "DialogModal.h"

CMainFrame::CMainFrame(void)
{
}


CMainFrame::~CMainFrame(void)
{

}

void CMainFrame::InitWindow()
{
	CDuiString s1 = _T("s");
//	CDuiString s2 = s1;
	s1.Append(s1);


	CGridUI* m_pGrid = static_cast<CGridUI*>(GetManager()->FindControl(_T("grid_main")));

	m_pGrid->SetCellType(1, celltypeCheckBox);
	m_pGrid->SetCellType(2, celltypeText);
	m_pGrid->SetCellType(3, celltypeEdit);
	m_pGrid->SetCellType(4, celltypeCombo);
	m_pGrid->SetCellType(5, celltypeDateTime);
	m_pGrid->SetCellType(6, celltypeDate);
	m_pGrid->SetCellType(7, celltypeTime);
	m_pGrid->SetCellType(8, celltypeContainer);
	m_pGrid->SetCellType(9, celltypePicture);

// 	m_pGrid->SetVirtualGrid(TRUE);
// 	m_pGrid->SetVirtualRowCount(10000);
	for (int i = 0; i < 100; i++)
	{
		int row = m_pGrid->InsertRow();
		for (int j = 1; j < m_pGrid->GetColumnCount(); j++)
		{
			CString temp;
			temp.Format(_T("%02d,%02d"), row, j);
			m_pGrid->Cell(row, j).SetText(temp);
		}
	}
}

bool CMainFrame::OnCustomMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	return false;
}

bool CMainFrame::OnMenuCommand(const MenuCmd *cmd)
{
	CString str;
	str.Format(_T("Äãµã»÷ÁË²Ëµ¥: name=%s, text=%s"), cmd->szName, cmd->szText);
	return false;
}

bool CMainFrame::OnMenuUpdateCommandUI(CMenuCmdUI *cmdUI)
{
	return false;
}

void CMainFrame::OnNotifyClick(TNotifyUI& msg)
{
	if (IsControl(msg, _T("dpi_96")))
	{
		GetManager()->SetAllDPI(96);
		GetManager()->ResetDPIAssets();
	}
	if (IsControl(msg, _T("dpi_120")))
	{
		GetManager()->SetAllDPI(120);
		GetManager()->ResetDPIAssets();
	}
	if (IsControl(msg, _T("dpi_144")))
	{
		GetManager()->SetAllDPI(144);
		GetManager()->ResetDPIAssets();
	}
	if (IsControl(msg, _T("dpi_168")))
	{
		GetManager()->SetAllDPI(168);
		GetManager()->ResetDPIAssets();
	}
	if (IsControl(msg, _T("dpi_192")))
	{
		GetManager()->SetAllDPI(192);
		GetManager()->ResetDPIAssets();
	}


	if (IsControl(msg, _T("btn_domodal")))
	{
		CDialogModal dlg;
		dlg.DoModal(this);
		return;
	}

	if (IsControl(msg, _T("btn_show_dialog")))
	{
		CDialogModal *dlg = new CDialogModal;
		dlg->ShowDialog(this);
		return;
	}

	if (IsControl(msg, _T("windowmenubtn")))
	{
		CreateMenu(_T("Menu.xml"));
	}
}