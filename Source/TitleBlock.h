#pragma once

struct TitleBlockData
{
    CString projectName;
    CString projectNumber;
    CString clientName;
    CString drawingTitle;
    CString drawingNumber;
    CString scale;
    CString drawingDate;
    CString drawnBy;
    CString checkedBy;
    CString revision;
    CString revisionDate;
    CString revisionDescription;
    bool landscape;
};

// Paper-space title block commands for the Drafting module.
class CTitleBlock
{
public:
    // Compatibility command: opens the Title Block Manager.
    static void InsertA3Landscape();
    static void CreateSheet(const TitleBlockData& data);
    static void EditSelected();
};
