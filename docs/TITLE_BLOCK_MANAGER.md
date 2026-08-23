# Title Block Manager

## Purpose

The Title Block Manager is the single entry point for creating and maintaining
FlahaCAD sheets. It owns sheet setup, reusable project metadata, template
selection, and title-block attribute updates. Individual title-block commands
must use this model rather than collecting unrelated prompts.

## Core principle

Project and client are independent records. A project can therefore produce
sheets for multiple clients, packages, consultants, or scopes of work.

## Manager data model

### Project metadata

| Field | Required | Notes |
| --- | --- | --- |
| Project name | Yes | Primary project identity |
| Project number | Yes | Office/project reference |
| Client name | Yes | Independent from the project |
| Client reference | No | Client's internal reference if applicable |
| Drawn by | Yes | Default for new sheets |
| Checked by | No | Default for new sheets |

### Sheet metadata

| Field | Required | Notes |
| --- | --- | --- |
| Sheet size | Yes | A0, A1, A2, A3, or custom |
| Orientation | Yes | Landscape or portrait |
| Drawing title | Yes | Sheet-specific title |
| Drawing number | Yes | Sheet-specific identifier |
| Scale | Yes | Displayed title-block scale; viewport creation follows later |
| Revision | Yes | Starts at P01 by default |
| Revision date | Yes | Sheet-specific issue date |
| Revision description | Yes | Initial issue by default |

## Release sequence

### Release 1 — Create Sheet — Complete (2026-08-23)

- `FLTITLEBLOCKMANAGER` modal dialog
- Independent project, project-number, client, and sheet metadata fields
- A3 landscape or portrait selection
- `DWG To PDF.pc3` page setup with a safe fallback
- Create and activate a `FLAHA-SHEET-##` layout from Model Space
- Automatically place an attributed Flaha title block at the lower-left corner
- Flaha Agri Tech vector logo, controlled Arial title-block text, and aligned
  values

### Release 2 — Manage Existing Sheets — Current

- List Flaha title blocks in the current drawing
- Select a sheet and edit its attributes
- Apply project/client changes to selected sheets
- Replace an outdated template while preserving matching attribute values

### Release 3 — Standards and Batch Operations

- A0, A1, A2, A3, and custom templates
- Native portrait title-block templates
- Batch attribute editor across drawings
- Revision-table rows and revision-cloud tools

### Release 4 — Shared Data

- Flaha Admin project/client library integration
- Sheet Set property mapping
- Auto-numbering, sheet-list generation, and publish support

## Initial commands

| Command | Responsibility |
| --- | --- |
| `FLTITLEBLOCKMANAGER` | Opens the manager and creates a sheet in Release 1 |
| `FLTITLEBLOCK` | Compatibility shortcut; later forwards to the manager's Create Sheet action |
| `FLEDITTITLEBLOCK` | Edits one existing title block; becomes a manager action in Release 2 |

## Release 1 acceptance record

All Release 1 acceptance criteria are complete:

1. A user can create a sheet without manually creating a Layout tab.
2. The manager retains independent Project, Project Number, and Client fields.
3. A3 Landscape and Portrait configure the intended page orientation and place
   the title block visibly.
4. The inserted title block contains all supplied values and the Flaha Agri
   Tech branding.
5. Cancelling leaves no partially created layout or title block.
