#include "stdafx.h"
#include "TitleBlock.h"
#include "TitleBlockManagerDlg.h"
#include "ResourceHelper.h"

#include <dbents.h>
#include <dbsymtb.h>
#include <AcDbLMgr.h>
#include <dbapserv.h>
#include <dblayout.h>
#include <dbplotsetval.h>

extern HINSTANCE _hdllInstance;

namespace
{
// Bump the definition name whenever its structure changes.  This prevents an
// older definition already stored in a customer drawing from being reused.
const char kBlockName[] = "FLAHA_TITLEBLOCK_A3_V5";
const char kLogoBlockName[] = "FLAHA_LOGO_160";
const char kTextStyleName[] = "FLAHA_TITLE_TEXT";
const double kWidth = 420.0;
const double kHeight = 75.0;

struct TitleBlockValue
{
    const char* tag;
    const char* prompt;
    CString value;
};

bool FindLogoFile(CString& logoFile)
{
    char modulePath[MAX_PATH] = {};
    if (::GetModuleFileNameA(_hdllInstance, modulePath, _countof(modulePath)) == 0)
        return false;

    CString directory(modulePath);
    const int separator = directory.ReverseFind('\\');
    if (separator < 0)
        return false;
    directory = directory.Left(separator);

    // Development and deployed builds can have different ARX output folders.
    // Walk upward until the shared Data folder is found.
    for (int parent = 0; parent < 5; ++parent)
    {
        logoFile = directory + "\\Data\\Flaha_logo_160X160.dwg";
        if (::GetFileAttributesA(logoFile) != INVALID_FILE_ATTRIBUTES)
            return true;

        const int parentSeparator = directory.ReverseFind('\\');
        if (parentSeparator < 0)
            break;
        directory = directory.Left(parentSeparator);
    }
    return false;
}

bool GetLogoBlock(AcDbObjectId& logoBlockId)
{
    AcDbDatabase* database = acdbCurDwg();
    AcDbBlockTable* table = NULL;
    if (database->getBlockTable(table, AcDb::kForRead) != Acad::eOk)
        return false;

    LegacyAChar logoName(kLogoBlockName);
    Acad::ErrorStatus status = table->getAt(logoName.get(), logoBlockId);
    table->close();
    if (status == Acad::eOk)
        return true;

    CString logoFile;
    if (!FindLogoFile(logoFile))
        return false;

    AcDbDatabase logoDatabase(Adesk::kFalse, Adesk::kTrue);
    LegacyAChar sourceFile(logoFile);
    if (logoDatabase.readDwgFile(sourceFile.get()) != Acad::eOk)
        return false;
    logoDatabase.closeInput(true);

    return database->insert(logoBlockId, logoName.get(), &logoDatabase, true) == Acad::eOk;
}

bool IsPaperSpace()
{
    resbuf value = {};
    value.restype = RTSHORT;
    return acedGetVar("TILEMODE", &value) == RTNORM && value.resval.rint == 0;
}

bool ConfigureA3Layout(AcDbLayout* layout, bool landscape)
{
    AcDbPlotSettingsValidator* validator =
        acdbHostApplicationServices()->plotSettingsValidator();
    if (validator == NULL ||
        validator->setPlotCfgName(layout, ACRX_T("DWG To PDF.pc3")) != Acad::eOk)
        return false;

    validator->refreshLists(layout);
    const double paperWidth = landscape ? 420.0 : 297.0;
    const double paperHeight = landscape ? 297.0 : 420.0;
    // OEM installations may expose only local media names, so choose the
    // closest matching metric page first and then fall back to the standard
    // ISO canonical name.
    Acad::ErrorStatus mediaStatus = validator->setClosestMediaName(
        layout, paperWidth, paperHeight, AcDbPlotSettings::kMillimeters,
        Adesk::kFalse);
    if (mediaStatus != Acad::eOk)
        mediaStatus = validator->setCanonicalMediaName(
            layout, ACRX_T("ISO_A3_(420.00_x_297.00_MM)"));
    if (mediaStatus != Acad::eOk ||
        validator->setPlotPaperUnits(layout, AcDbPlotSettings::kMillimeters) != Acad::eOk)
        return false;

    // AutoCAD's canonical ISO A3 medium is 420 x 297 mm (landscape).  A zero
    // rotation therefore preserves landscape; 90 degrees produces portrait.
    if (validator->setPlotRotation(layout, landscape
        ? AcDbPlotSettings::k0degrees
        : AcDbPlotSettings::k90degrees) != Acad::eOk)
        return false;
    validator->setPlotType(layout, AcDbPlotSettings::kLayout);
    validator->setUseStandardScale(layout, Adesk::kTrue);
    validator->setStdScaleType(layout, AcDbPlotSettings::k1_1);
    return true;
}

bool ConfigureActiveA3Sheet(bool landscape)
{
    AcDbLayoutManager* manager = acdbHostApplicationServices()->layoutManager();
    if (manager == NULL)
        return false;

    AcDbBlockTableRecord* paperSpace = NULL;
    const AcDbObjectId paperSpaceId = manager->getActiveLayoutBTRId(acdbCurDwg());
    if (acdbOpenObject(paperSpace, paperSpaceId, AcDb::kForRead) != Acad::eOk ||
        !paperSpace->isLayout())
    {
        if (paperSpace != NULL)
            paperSpace->close();
        return false;
    }
    const AcDbObjectId layoutId = paperSpace->getLayoutId();
    paperSpace->close();

    AcDbLayout* layout = NULL;
    if (acdbOpenObject(layout, layoutId, AcDb::kForWrite) != Acad::eOk)
        return false;
    const bool configured = ConfigureA3Layout(layout, landscape);
    layout->close();
    return configured;
}

// Creates a drawing-resident sheet when the command is launched from Model.
// This keeps title-block insertion a sheet-production action, rather than
// forcing the drafter to prepare a Layout tab manually first.
bool CreateFlahaSheet(CString& layoutName)
{
    AcDbLayoutManager* manager = acdbHostApplicationServices()->layoutManager();
    if (manager == NULL)
        return false;

    for (int number = 1; number < 1000; ++number)
    {
        layoutName.Format("FLAHA-SHEET-%02d", number);
        LegacyAChar candidate(layoutName);
        if (!manager->layoutExists(candidate.get(), acdbCurDwg()))
            break;
    }

    AcDbObjectId layoutId;
    AcDbObjectId layoutBtrId;
    LegacyAChar name(layoutName);
    if (manager->createLayout(name.get(), layoutId, layoutBtrId, acdbCurDwg()) != Acad::eOk ||
        manager->setCurrentLayoutId(layoutId) != Acad::eOk)
        return false;

    acedUpdateDisplay();
    return true;
}

bool GetValue(TitleBlockValue& field)
{
    char value[256] = {};
    CString prompt;
    if (field.value.IsEmpty())
        prompt.Format("\\n%s: ", field.prompt);
    else
        prompt.Format("\\n%s <%s>: ", field.prompt, field.value.GetString());
    if (ads_getstring(1, prompt.GetString(), value) != RTNORM)
        return false;

    if (value[0] != '\0')
        field.value = value;
    return true;
}

bool GetValues(TitleBlockValue* fields, const size_t count)
{
    for (size_t index = 0; index < count; ++index)
    {
        if (!GetValue(fields[index]))
            return false;
    }
    return true;
}

bool GetSheetOrientation(bool& landscape)
{
    char orientation[32] = {};
    acedInitGet(0, "Landscape Portrait");
    const int status = ads_getkword(
        "\\nSheet orientation [Landscape/Portrait] <Landscape>: ", orientation);
    if (status == RTNONE)
    {
        landscape = true;
        return true;
    }
    if (status != RTNORM)
        return false;

    landscape = CString(orientation).CompareNoCase("Portrait") != 0;
    return true;
}

Acad::ErrorStatus AppendEntity(AcDbBlockTableRecord* record, AcDbEntity* entity)
{
    AcDbObjectId entityId;
    const Acad::ErrorStatus status = record->appendAcDbEntity(entityId, entity);
    entity->close();
    return status;
}

void AddLine(AcDbBlockTableRecord* record, double x1, double y1, double x2, double y2)
{
    AppendEntity(record, new AcDbLine(AcGePoint3d(x1, y1, 0.0),
                                      AcGePoint3d(x2, y2, 0.0)));
}

AcDbObjectId GetTitleTextStyle()
{
    AcDbTextStyleTable* table = NULL;
    AcDbObjectId styleId;
    if (acdbCurDwg()->getTextStyleTable(table, AcDb::kForWrite) != Acad::eOk)
        return styleId;

    LegacyAChar styleName(kTextStyleName);
    if (table->getAt(styleName.get(), styleId) == Acad::eOk)
    {
        table->close();
        return styleId;
    }

    AcDbTextStyleTableRecord* style = new AcDbTextStyleTableRecord();
    style->setName(styleName.get());
    style->setFileName(ACRX_T("arial.ttf"));
    if (table->add(styleId, style) == Acad::eOk)
        style->close();
    else
        delete style;
    table->close();
    return styleId;
}

void AddLabel(AcDbBlockTableRecord* record, const char* value, double x, double y,
              double height = 2.2)
{
    AcDbText* text = new AcDbText();
    const AcGePoint3d position(x, y, 0.0);
    text->setPosition(position);
    text->setAlignmentPoint(position);
    text->setHorizontalMode(AcDb::kTextLeft);
    text->setVerticalMode(AcDb::kTextBase);
    text->setHeight(height);
    const AcDbObjectId textStyleId = GetTitleTextStyle();
    if (!textStyleId.isNull())
        text->setTextStyle(textStyleId);
    text->setTextString(LegacyAChar(value).get());
    AppendEntity(record, text);
}

void AddAttribute(AcDbBlockTableRecord* record, const char* tag, const char* prompt,
                  double x, double y, double height = 3.5)
{
    AcDbAttributeDefinition* attribute = new AcDbAttributeDefinition();
    const AcGePoint3d position(x, y, 0.0);
    attribute->setPosition(position);
    attribute->setAlignmentPoint(position);
    attribute->setHorizontalMode(AcDb::kTextLeft);
    attribute->setVerticalMode(AcDb::kTextBase);
    attribute->setHeight(height);
    const AcDbObjectId textStyleId = GetTitleTextStyle();
    if (!textStyleId.isNull())
        attribute->setTextStyle(textStyleId);
    attribute->setTag(LegacyAChar(tag).get());
    attribute->setPrompt(LegacyAChar(prompt).get());
    attribute->setTextString(ACRX_T(""));
    AppendEntity(record, attribute);
}

bool AddLogo(AcDbBlockTableRecord* record)
{
    AcDbObjectId logoBlockId;
    if (!GetLogoBlock(logoBlockId))
        return false;

    AcDbBlockTableRecord* logoBlock = NULL;
    if (acdbOpenObject(logoBlock, logoBlockId, AcDb::kForRead) != Acad::eOk)
        return false;

    AcDbExtents extents;
    const Acad::ErrorStatus extentStatus = extents.addBlockExt(logoBlock);
    logoBlock->close();
    if (extentStatus != Acad::eOk)
        return false;

    const double logoWidth = extents.maxPoint().x - extents.minPoint().x;
    const double logoHeight = extents.maxPoint().y - extents.minPoint().y;
    if (logoWidth <= 0.0 || logoHeight <= 0.0)
        return false;

    const double scaleX = 34.0 / logoWidth;
    const double scaleY = 14.0 / logoHeight;
    const double scale = scaleX < scaleY ? scaleX : scaleY;
    AcDbBlockReference* logo = new AcDbBlockReference(
        AcGePoint3d(304.0 - extents.minPoint().x * scale,
                    56.0 - extents.minPoint().y * scale, 0.0), logoBlockId);
    logo->setScaleFactors(AcGeScale3d(scale));
    return AppendEntity(record, logo) == Acad::eOk;
}

Acad::ErrorStatus CreateDefinition(AcDbObjectId& blockId)
{
    AcDbDatabase* database = acdbCurDwg();
    AcDbBlockTable* table = NULL;
    Acad::ErrorStatus status = database->getBlockTable(table, AcDb::kForWrite);
    if (status != Acad::eOk)
        return status;

    LegacyAChar blockName(kBlockName);
    status = table->getAt(blockName.get(), blockId);
    if (status == Acad::eOk)
    {
        table->close();
        return Acad::eOk;
    }
    if (status != Acad::eKeyNotFound)
    {
        table->close();
        return status;
    }

    AcDbBlockTableRecord* record = new AcDbBlockTableRecord();
    record->setName(blockName.get());
    record->setOrigin(AcGePoint3d::kOrigin);
    status = table->add(blockId, record);
    table->close();
    if (status != Acad::eOk)
    {
        delete record;
        return status;
    }

    // A3 landscape title-block frame. Coordinates are millimetres in paper space.
    AddLine(record, 0.0, 0.0, kWidth, 0.0);
    AddLine(record, kWidth, 0.0, kWidth, kHeight);
    AddLine(record, kWidth, kHeight, 0.0, kHeight);
    AddLine(record, 0.0, kHeight, 0.0, 0.0);
    AddLine(record, 130.0, 0.0, 130.0, kHeight);
    AddLine(record, 300.0, 0.0, 300.0, kHeight);
    AddLine(record, 130.0, 12.0, kWidth, 12.0);
    AddLine(record, 130.0, 32.0, kWidth, 32.0);
    AddLine(record, 300.0, 22.0, kWidth, 22.0);
    AddLine(record, 300.0, 52.0, kWidth, 52.0);
    AddLine(record, 365.0, 0.0, 365.0, 32.0);
    AddLine(record, 130.0, 62.0, 300.0, 62.0);
    AddLine(record, 130.0, 50.0, 300.0, 50.0);
    AddLine(record, 230.0, 62.0, 230.0, 75.0);
    AddLine(record, 0.0, 62.0, 130.0, 62.0);
    AddLine(record, 0.0, 50.0, 130.0, 50.0);
    AddLine(record, 0.0, 38.0, 130.0, 38.0);
    AddLine(record, 30.0, 0.0, 30.0, 62.0);

    AddLabel(record, "REV", 3.0, 56.0);
    AddLabel(record, "DATE", 34.0, 56.0);
    AddLabel(record, "DESCRIPTION", 34.0, 34.0);
    AddLabel(record, "PROJECT", 134.0, 71.0);
    AddLabel(record, "PROJECT NO.", 234.0, 71.0);
    AddLabel(record, "CLIENT", 134.0, 58.0);
    AddLabel(record, "DRAWING TITLE", 134.0, 46.0);
    AddLabel(record, "DRAWING NO.", 304.0, 46.0);
    AddLabel(record, "SCALE", 304.0, 29.0);
    AddLabel(record, "DATE", 369.0, 29.0);
    AddLabel(record, "DRAWN BY", 304.0, 19.0);
    AddLabel(record, "CHECKED BY", 369.0, 19.0);
    if (!AddLogo(record))
        AddLabel(record, "FLAHA", 304.0, 62.0, 4.0);
    AddLabel(record, "Flaha Agri Tech", 342.0, 63.0, 3.4);

    AddAttribute(record, "REVISION", "Revision", 4.0, 42.0, 3.0);
    AddAttribute(record, "REVISION_DATE", "Revision date", 34.0, 42.0, 3.0);
    AddAttribute(record, "REVISION_DESCRIPTION", "Revision description", 34.0, 25.0, 3.0);
    AddAttribute(record, "PROJECT_NAME", "Project name", 134.0, 65.0, 3.0);
    AddAttribute(record, "PROJECT_NUMBER", "Project number", 234.0, 65.0, 3.0);
    AddAttribute(record, "CLIENT_NAME", "Client name", 134.0, 53.0, 3.0);
    AddAttribute(record, "DRAWING_TITLE", "Drawing title", 134.0, 37.0, 4.0);
    AddAttribute(record, "DRAWING_NUMBER", "Drawing number", 304.0, 38.0, 3.0);
    AddAttribute(record, "SCALE", "Scale", 304.0, 24.0, 2.8);
    AddAttribute(record, "DATE", "Drawing date", 369.0, 24.0, 2.8);
    AddAttribute(record, "DRAWN_BY", "Drawn by", 304.0, 14.0, 2.8);
    AddAttribute(record, "CHECKED_BY", "Checked by", 369.0, 14.0, 2.8);
    record->close();
    return Acad::eOk;
}

bool IsTitleBlock(const AcDbBlockReference* reference)
{
    AcDbObjectId blockId = reference->blockTableRecord();
    AcDbBlockTableRecord* record = NULL;
    if (acdbOpenObject(record, blockId, AcDb::kForRead) != Acad::eOk)
        return false;
    const ACHAR* name = NULL;
    const Acad::ErrorStatus nameStatus = record->getName(name);
    const CString blockName = nameStatus == Acad::eOk
        ? LegacyCStringFromAChar(name) : CString();
    const bool matches = nameStatus == Acad::eOk &&
                         blockName.Left(20).CompareNoCase("FLAHA_TITLEBLOCK_A3_") == 0;
    record->close();
    return matches;
}
}

void CTitleBlock::InsertA3Landscape()
{
    CTemporaryResourceOverride resourceOverride;
    CTitleBlockManagerDlg dialog(CWnd::FromHandle(adsw_acadMainWnd()));
    if (dialog.DoModal() != IDOK)
        return;
    CreateSheet(dialog.Data());
}

void CTitleBlock::CreateSheet(const TitleBlockData& data)
{
    const bool landscape = data.landscape;
    TitleBlockValue fields[] = {
        { "PROJECT_NAME", "Project name", data.projectName },
        { "PROJECT_NUMBER", "Project number", data.projectNumber },
        { "CLIENT_NAME", "Client name", data.clientName },
        { "DRAWING_TITLE", "Drawing title", data.drawingTitle },
        { "DRAWING_NUMBER", "Drawing number", data.drawingNumber },
        { "SCALE", "Scale", data.scale },
        { "DATE", "Drawing date", data.drawingDate },
        { "DRAWN_BY", "Drawn by", data.drawnBy },
        { "CHECKED_BY", "Checked by", data.checkedBy },
        { "REVISION", "Revision", data.revision },
        { "REVISION_DATE", "Revision date", data.revisionDate },
        { "REVISION_DESCRIPTION", "Revision description", data.revisionDescription }
    };

    // A title block belongs at the layout's lower-left corner. The command
    // deliberately does not ask for a point, so Enter never cancels insertion.
    ads_point point = { 0.0, 0.0, 0.0 };
    if (!IsPaperSpace())
    {
        CString layoutName;
        if (!CreateFlahaSheet(layoutName))
        {
            acutPrintf("\\nUnable to create a Flaha paper-space sheet.");
            return;
        }
        acutPrintf("\\nCreated and activated sheet: %s", layoutName.GetString());
    }
    if (ConfigureActiveA3Sheet(landscape))
        acutPrintf("\\nA3 %s sheet configured with DWG To PDF.pc3.",
                   landscape ? "landscape" : "portrait");
    else
        acutPrintf("\\nWarning: AutoCAD could not apply the PDF page setup. The sheet and title block will still be created.");

    AcDbObjectId definitionId;
    if (CreateDefinition(definitionId) != Acad::eOk)
    {
        acutPrintf("\\nUnable to create the Flaha A3 title-block definition.");
        return;
    }

    AcDbBlockReference* reference = new AcDbBlockReference(
        AcGePoint3d(point[0], point[1], point[2]), definitionId);
    // The definition is drafted to the full 420 mm A3 landscape width.  On a
    // portrait A3 sheet, fit that frame to the 297 mm paper width rather than
    // letting it extend outside the printable area.
    if (!landscape)
        reference->setScaleFactors(AcGeScale3d(297.0 / kWidth));
    // The block definition uses Layer 0; keep the reference there as well so
    // it cannot inherit an off, frozen, or viewport-frozen working layer.
    reference->setLayer(ACRX_T("0"));
    AcDbBlockTableRecord* currentSpace = NULL;
    Acad::ErrorStatus status = acdbOpenObject(currentSpace, acdbCurDwg()->currentSpaceId(), AcDb::kForWrite);
    if (status == Acad::eOk)
    {
        AcDbObjectId referenceId;
        status = currentSpace->appendAcDbEntity(referenceId, reference);
        currentSpace->close();
    }
    if (status != Acad::eOk)
    {
        delete reference;
        acutPrintf("\\nUnable to insert the Flaha A3 title block.");
        return;
    }

    // The frame itself is now resident in the layout. Attribute problems must
    // not make an inserted frame appear to have failed.
    acutPrintf("\\nFlaha A3 title-block frame inserted.");

    AcDbBlockTableRecord* definition = NULL;
    if (acdbOpenObject(definition, definitionId, AcDb::kForRead) != Acad::eOk)
    {
        reference->close();
        acedUpdateDisplay();
        acutPrintf("\\nFrame attributes could not be created.");
        return;
    }
    AcDbBlockTableRecordIterator* iterator = NULL;
    if (definition->newIterator(iterator) != Acad::eOk || iterator == NULL)
    {
        definition->close();
        reference->close();
        acedUpdateDisplay();
        acutPrintf("\\nFrame attributes could not be created.");
        return;
    }
    for (iterator->start(); !iterator->done(); iterator->step())
    {
        AcDbEntity* entity = NULL;
        iterator->getEntity(entity, AcDb::kForRead);
        AcDbAttributeDefinition* definitionAttribute = AcDbAttributeDefinition::cast(entity);
        if (definitionAttribute != NULL && !definitionAttribute->isConstant())
        {
            const CString attributeTag = LegacyCStringFromAChar(definitionAttribute->tagConst());
            for (size_t fieldIndex = 0; fieldIndex < _countof(fields); ++fieldIndex)
            {
                if (attributeTag.CompareNoCase(fields[fieldIndex].tag) != 0)
                    continue;

                AcDbAttribute* attribute = new AcDbAttribute();
                // This initializes the attribute from its definition and the
                // block transform, including its tag, text style and exact
                // placement. setPropertiesFrom alone does not do that.
                if (attribute->setAttributeFromBlock(
                        definitionAttribute, reference->blockTransform()) != Acad::eOk)
                {
                    delete attribute;
                    break;
                }
                attribute->setTextString(LegacyAChar(fields[fieldIndex].value).get());
                // Recalculate the text extents after assigning the real value.
                // This keeps the final attribute tightly aligned to its defined
                // baseline instead of retaining a placeholder's extents.
                attribute->adjustAlignment(acdbCurDwg());
                AcDbObjectId attributeId;
                if (reference->appendAttribute(attributeId, attribute) == Acad::eOk)
                    attribute->close();
                else
                    delete attribute;
                break;
            }
        }
        entity->close();
    }
    delete iterator;
    definition->close();
    reference->close();
    acedUpdateDisplay();
    acutPrintf("\\nFlaha A3 %s title-block attributes populated.",
               landscape ? "landscape" : "portrait");
}

void CTitleBlock::EditSelected()
{
    ads_name selection;
    ads_point pickPoint;
    if (acedEntSel("\\nSelect Flaha title block: ", selection, pickPoint) != RTNORM)
        return;

    AcDbObjectId id;
    if (acdbGetObjectId(id, selection) != Acad::eOk)
        return;
    AcDbBlockReference* reference = NULL;
    if (acdbOpenObject(reference, id, AcDb::kForWrite) != Acad::eOk || !IsTitleBlock(reference))
    {
        if (reference != NULL)
            reference->close();
        acutPrintf("\\nSelected object is not a Flaha A3 title block.");
        return;
    }

    AcDbObjectIterator* iterator = reference->attributeIterator();
    for (; !iterator->done(); iterator->step())
    {
        AcDbAttribute* attribute = NULL;
        if (acdbOpenObject(attribute, iterator->objectId(), AcDb::kForWrite) != Acad::eOk)
            continue;
        CString prompt = LegacyCStringFromAChar(attribute->tag());
        TitleBlockValue field = { "", prompt.GetString(),
                                  LegacyCStringFromAChar(attribute->textString()) };
        if (GetValue(field))
            attribute->setTextString(LegacyAChar(field.value).get());
        attribute->close();
    }
    delete iterator;
    reference->close();
    acutPrintf("\\nFlaha title block updated.");
}
