# Drafting module

## Purpose and status

The Drafting tab provides general productivity, annotation, dimensioning, and
sheet-production tools for FlahaCAD. This document is the approved feature
breakdown for its first seven Ribbon panels.

Existing FlahaCAD annotation, coordinate-marker, point, and polyline utilities
form the baseline. The features below are planned unless already available
through an existing AutoCAD command.

## 1. Layers & Standards

### Layer Manager

- Flaha Layer Manager palette with tree view, search, and category filtering
- Create the complete landscape layer set: Civil, Hardscape, Softscape,
  Irrigation, Annotation, Details, and related categories
- Edit layer color, linetype, lineweight, transparency, plot style,
  description, and category tags
- Import and export layer standards in `.las` or a Flaha-defined format
- Set the current layer from a selected object
- Rename layers with smart find-and-replace

### Standards Checker

- Audit a drawing against a selected Flaha office-standard profile
- Check layer names, colors, linetypes, lineweights, and transparency
- Check text, dimension, and multileader styles
- Produce violation reports with one-click fixes
- Run standards checks across multiple drawings
- Save and load profiles such as Qatar Projects, Residential, and Commercial

### Isolate Tools

- Isolate selected objects by layer
- Isolate by category: Hardscape, Softscape, Irrigation, Civil, or Annotation
- Isolate by object type or drawing data
- Freeze/thaw and lock/unlock layers by selection or category
- Restore the previous isolation state
- Temporary isolation mode that restores automatically when exited

## 2. Annotation

### Text Tools

- Flaha Text Styles Manager for Title, Subtitle, Body, Notes, Schedule, and Label
- Place single-line or multi-line text on the correct layer automatically
- Text align, justify, and spacing tools
- Match text properties
- Convert text to MText and MText to text
- Find and replace drawing text, including attributes
- Annotation-scale-aware text

### Multi-Leader Tools

- Flaha Multi-Leader Styles Manager for Plant, Hardscape, Irrigation, Detail,
  and General styles
- Place multi-leaders with content options for plant codes, materials, notes,
  and detail references
- Collect and align multi-leaders
- Edit multi-leader content and landings
- Convert leaders to multi-leaders and multi-leaders to leaders
- Batch-update multi-leader styles
- Populate content from object data, such as plant names from Plantation objects

### Notes Tools

- Predefined libraries for General, Planting, Irrigation, Hardscape, and Legend notes
- Place a note block or MText note in one action
- Note Manager palette to edit, organize, and insert notes
- Numbered and bulleted note lists
- Revision-note tools
- Note balloons and callouts with automatic numbering

## 3. Dimensions

### Dimension Styles & Tools

- Flaha Dimension Styles Manager for Linear, Aligned, Angular, Ordinate,
  Radius, Diameter, and Arc Length dimensions
- Landscape-optimized styles for site plans, details, sections, and profiles
- Quick, continuous, baseline, and chain dimension tools
- Ordinate dimensions for X/Y or station-offset values
- Elevation and spot-level dimensions
- Match dimension properties and update all dimensions to the current style
- Dimension break and jog tools
- Associative dimensions for landscape objects
- Annotation-scale-aware dimensions
- Site-work tolerance and precision controls in metres and millimetres

## 4. Sheets & Layouts

### Title Block

- Release 1 complete (2026-08-23): Title Block Manager creates an A3 layout
  and inserts the branded, attributed title block.
- Release 2 current: manage existing sheets—list title blocks, select a sheet,
  edit attributes, apply project/client changes, and replace templates while
  preserving matching values.
- Smart title blocks populated with project name, number, client, scale, date,
  drawn by, checked by, and revision fields
- Project and client are independent fields: a project may contain sheets for
  different clients or scoped work packages.
- Auto-fill data from Flaha Admin project settings or Sheet Set
- Revision cloud and revision-table tools
- A0, A1, A2, A3, and custom templates
- Batch title-block attribute editor

Implementation detail: see [Title Block Manager](TITLE_BLOCK_MANAGER.md) for
the shared data model and staged delivery plan.

### Sheet Set

- Flaha Sheet Set Manager integration
- Create Sheet Sets from templates
- Add, remove, and organize sheets
- Manage sheet number, title, description, and category properties
- Publish or plot a complete Sheet Set or selected subset
- Generate sheet-list tables
- Synchronize callouts and view labels with Sheet Set data
- Automatic sheet numbering

### Viewports

- Create rectangular, polygonal, or object-based viewports
- Viewport Scale Manager with standard landscape scales and custom scales
- Lock and unlock viewports
- Per-viewport layer freeze and thaw
- Viewport clipping, alignment, and maximize/minimize tools
- Automatic viewport labels and scale bars
- Named-view and viewport linking

## 5. Callouts & Details

### Detail Bubbles & Callouts

- Create circular, rectangular, hexagonal, and custom-shape detail bubbles
- Assign sequential or Sheet-Set-driven detail numbers
- Place bubbles with or without leaders, from existing geometry or by free placement
- Automatically update detail number and sheet-number references
- Edit bubble content, scale, and style through a Detail Bubble Styles Manager
- Collect and align multiple bubbles
- Link a bubble to its detail viewport or sheet, and highlight the linked detail on click

### Section & Elevation Markers

- Create single, double, and continuous section cut lines and elevation markers
- Assign automatic section lettering and numbering, such as A-A and B-B
- Add direction arrows, labels, depth indicators, and cut-plane options
- Place sections from two points or along a polyline
- Configure line type, arrows, and text in a Section Marker Styles Manager
- Link markers to their section views and sheets, updating references when sheets change

### Additional Callouts

- Key-plan callouts
- Detail key and legend generation
- Cross-references between plan and detail sheets
- Category-based callout visibility controls

## 6. Take-off & Reports

### Area & Length Tools

- Calculate areas from closed objects or picked points, and lengths from lines,
  polylines, and arcs
- Display real-time area and length values with unit conversion
- Calculate cumulative values, areas by layer or hatch pattern, and lengths by
  layer or object type
- Produce combined perimeter-and-area reports
- Export selected measurements to Excel or the clipboard
- Extract areas from all hatches automatically

### Data Extraction

- Simplified Flaha Data Extraction wizard for landscape workflows
- Extract blocks, attributes, polylines, hatches, and Flaha custom objects
- Filter by layer, object type, or Flaha category such as Plantation,
  Hardscape, and Irrigation
- Create live in-drawing tables and export to Excel, CSV, or PDF
- Provide templates for Plant Schedules, Hardscape Quantities, Irrigation
  Equipment Counts, Area Summaries, and Length Summaries
- Refresh extraction tables in one action and link their data to schedules in
  other modules

### Additional Take-off Tools

- Count objects by block name or layer
- Produce basic volume estimates from area and depth
- Generate quantity reports with the project header

## 7. Cleanup & Present

### Presentation Mode

- Toggle a one-click Presentation Mode that applies presentation layer states,
  lineweights, colors, transparency, color washes, and solid fills
- Hide construction and temporary layers while Presentation Mode is active
- Save and load Client Presentation, Concept, Construction, and custom styles
- Restore the previous drawing state on exit
- Apply viewport-specific presentation overrides

### Purge & Cleanup Tools

- Smart Purge for unused layers, blocks, styles, linetypes, and related data
- Purge Regapps, orphaned data, unused scales, and annotation scales
- Remove duplicate or overlapping geometry with Overkill tools
- Flatten drawings to 2D and provide Audit and Recover actions
- Provide a step-by-step Drawing Cleanup wizard
- Remove empty text and zero-length objects

### North Arrow, Scale & Presentation Tools

- North-arrow library with simple, ornate, and custom styles
- Place north arrows aligned to true north or plan north, including dynamic
  UCS-aware arrows
- Generate graphic and text scale bars, linked automatically to viewport scale
- Generate legends and keys
- Provide drawing-status tools for units, scale, and coordinate display
- Apply color washes, control lineweight by layer or object, and hide or
  isolate presentation views
- Export clean-presentation PDF presets

## Delivery guidance

Build shared Flaha Admin standards, units, libraries, and project metadata
first. Layer, style, note, title-block, and report tools must consume those
shared definitions rather than maintaining separate settings.

The next Drafting panels to define are Blocks & Symbols, Areas & Hatches, and
Edit & Productivity.
