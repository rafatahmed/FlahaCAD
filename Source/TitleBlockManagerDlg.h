#pragma once

#include "resource.h"
#include "TitleBlock.h"

class CTitleBlockManagerDlg : public CDialog
{
public:
    CTitleBlockManagerDlg(CWnd* parent = NULL);
    const TitleBlockData& Data() const { return m_data; }

    enum { IDD = IDD_DIALOG_TITLE_BLOCK_MANAGER };

protected:
    virtual BOOL OnInitDialog();
    virtual void OnOK();
    DECLARE_MESSAGE_MAP()

private:
    bool ReadRequired(int controlId, CString& value, const char* label);
    TitleBlockData m_data;
};
