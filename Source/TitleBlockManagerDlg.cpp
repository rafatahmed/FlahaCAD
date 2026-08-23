#include "stdafx.h"
#include "TitleBlockManagerDlg.h"

CTitleBlockManagerDlg::CTitleBlockManagerDlg(CWnd* parent)
    : CDialog(CTitleBlockManagerDlg::IDD, parent)
{
    m_data.scale = "1:100";
    m_data.revision = "P01";
    m_data.revisionDescription = "Initial issue";
    m_data.landscape = true;
}

BEGIN_MESSAGE_MAP(CTitleBlockManagerDlg, CDialog)
END_MESSAGE_MAP()

BOOL CTitleBlockManagerDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    GetDlgItem(IDC_TBM_PROJECT_NAME)->SetWindowText(m_data.projectName);
    GetDlgItem(IDC_TBM_PROJECT_NUMBER)->SetWindowText(m_data.projectNumber);
    GetDlgItem(IDC_TBM_CLIENT_NAME)->SetWindowText(m_data.clientName);
    GetDlgItem(IDC_TBM_DRAWING_TITLE)->SetWindowText(m_data.drawingTitle);
    GetDlgItem(IDC_TBM_DRAWING_NUMBER)->SetWindowText(m_data.drawingNumber);
    GetDlgItem(IDC_TBM_SCALE)->SetWindowText(m_data.scale);
    GetDlgItem(IDC_TBM_DATE)->SetWindowText(m_data.drawingDate);
    GetDlgItem(IDC_TBM_DRAWN_BY)->SetWindowText(m_data.drawnBy);
    GetDlgItem(IDC_TBM_CHECKED_BY)->SetWindowText(m_data.checkedBy);
    GetDlgItem(IDC_TBM_REVISION)->SetWindowText(m_data.revision);
    GetDlgItem(IDC_TBM_REVISION_DATE)->SetWindowText(m_data.revisionDate);
    GetDlgItem(IDC_TBM_REVISION_DESCRIPTION)->SetWindowText(m_data.revisionDescription);
    CheckRadioButton(IDC_TBM_LANDSCAPE, IDC_TBM_PORTRAIT,
                     m_data.landscape ? IDC_TBM_LANDSCAPE : IDC_TBM_PORTRAIT);
    return TRUE;
}

bool CTitleBlockManagerDlg::ReadRequired(int controlId, CString& value, const char* label)
{
    GetDlgItem(controlId)->GetWindowText(value);
    value.Trim();
    if (!value.IsEmpty())
        return true;

    CString message;
    message.Format("%s is required.", label);
    AfxMessageBox(message, MB_ICONEXCLAMATION);
    GetDlgItem(controlId)->SetFocus();
    return false;
}

void CTitleBlockManagerDlg::OnOK()
{
    if (!ReadRequired(IDC_TBM_PROJECT_NAME, m_data.projectName, "Project name") ||
        !ReadRequired(IDC_TBM_PROJECT_NUMBER, m_data.projectNumber, "Project number") ||
        !ReadRequired(IDC_TBM_CLIENT_NAME, m_data.clientName, "Client name") ||
        !ReadRequired(IDC_TBM_DRAWING_TITLE, m_data.drawingTitle, "Drawing title") ||
        !ReadRequired(IDC_TBM_DRAWING_NUMBER, m_data.drawingNumber, "Drawing number") ||
        !ReadRequired(IDC_TBM_SCALE, m_data.scale, "Scale") ||
        !ReadRequired(IDC_TBM_DATE, m_data.drawingDate, "Drawing date") ||
        !ReadRequired(IDC_TBM_DRAWN_BY, m_data.drawnBy, "Drawn by") ||
        !ReadRequired(IDC_TBM_REVISION, m_data.revision, "Revision") ||
        !ReadRequired(IDC_TBM_REVISION_DATE, m_data.revisionDate, "Revision date") ||
        !ReadRequired(IDC_TBM_REVISION_DESCRIPTION, m_data.revisionDescription,
                      "Revision description"))
        return;

    GetDlgItem(IDC_TBM_CHECKED_BY)->GetWindowText(m_data.checkedBy);
    m_data.checkedBy.Trim();
    m_data.landscape = IsDlgButtonChecked(IDC_TBM_LANDSCAPE) == BST_CHECKED;
    CDialog::OnOK();
}
