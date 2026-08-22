#pragma once

// Dialog fields are persisted in legacy fixed-size drawing-data structures.
// Reject oversized input rather than truncating or overflowing that storage.
template <size_t bufferSize>
inline BOOL CopyDialogStringOrShowError(CWnd* dialog, const int controlId,
                                        char (&destination)[bufferSize],
                                        const CString& source,
                                        const char* fieldName)
{
    if (LegacyTryCopy(destination, source))
        return TRUE;

    CString message;
    message.Format("ERROR: %s is too long. Maximum length is %u characters.",
                   fieldName, static_cast<unsigned int>(bufferSize - 1U));
    AfxMessageBox(message, MB_ICONSTOP);

    CWnd* control = dialog->GetDlgItem(controlId);
    if (control != NULL) {
        control->SetFocus();
        if (control->IsKindOf(RUNTIME_CLASS(CEdit)))
            static_cast<CEdit*>(control)->SetSel(0, -1);
    }
    return FALSE;
}
