# FlahaCAD user guide

## Before you start

FlahaCAD is an AutoCAD 2018 plug-in. It is not a standalone program.

1. Start AutoCAD 2018 (64-bit).
2. Enter `APPLOAD`.
3. Load `x64\Debug\FlahaCAD.arx` while testing, or `x64\Release\FlahaCAD.arx` for normal use.
4. Confirm that the command line reports `FlahaCAD.arx successfully loaded.`

Load the ARX once per AutoCAD session. If you rebuild it, unload it or restart
AutoCAD before replacing the file.

## First contour workflow

Use a copy of the drawing while learning. The normal workflow is:

1. Run `SetParam` and enter the contour/TIN settings requested by AutoCAD.
2. Run `ImportData` to import survey or point data.
3. Optional: use `ChkContourPoints` to check imported points, `AddPoints` to
   add points manually, and `GenHardBreakLine` to add hard break lines.
4. Run `GenTIN` to create the terrain triangulation.
5. Run `DrawContour` to draw contours using the configured interval.
6. Run `SetAnnotationParam`, then `AnnotateAllContours` or
   `AnnotateSelContours` to add elevation labels.

For a single requested elevation rather than the configured contour series,
use `DrawUserSpecContour`.

## Cut/fill workflow

`CalcVolume` calculates the difference between the existing TIN surface and
one constant formation elevation inside a selected area. Use it for a small,
level platform or a preliminary estimate, after `GenTIN` has completed.

1. Draw a closed **2D polyline** around the proposed earthwork area.
2. Ensure that it contains straight segments only, is planar, and lies fully
   within the TIN boundary.
3. Run `CalcVolume` and select the closed polyline.
4. Review the minimum and maximum TIN elevations displayed at the command
   line, then enter the proposed formation level.
5. Choose `Yes` when prompted for a detailed calculation report if required.

The command reports **fill** when the formation level is above the average
existing level in the selected area, and **cut** when it is below it.

### Cut/fill limitations

- The formation level is a single constant elevation. The command does not
  calculate a varying road grade, crossfall, side slopes, or a finished road
  corridor surface.
- Treat the result as a preliminary estimate, rather than a certified
  earthwork quantity.
- A polyline with arcs, an open polyline, or an area extending outside the TIN
  will be rejected.

## Road profile and cross-section workflow

Cross-sections in the current plug-in are sampled from the existing TIN along
a horizontal alignment. They are useful for displaying existing ground and
for preliminary road investigation.

1. Complete the terrain workflow through `GenTIN`.
2. Run `HAlignment` and create the road centreline. Use `EditHAlignment` if
   you need to adjust it.
3. Optional: run `DrawProfile`, select the horizontal alignment, and place
   the existing-ground longitudinal profile.
4. Run `DrawXSection` and select the same horizontal alignment.
5. In the **Cross Section** dialog, set the following:
   - **Start Chainage**: the chainage at the start of the alignment.
   - **C/S Interval**: the main spacing between sections, for example 20 m.
   - **C/S Interval Minor**: the smaller sampling spacing, for example 5 m.
   - **Max Offset**: the distance sampled to each side of the centreline.
   - **Auto Datum**: recommended for a first run; otherwise define datum
     ranges manually.
   - Drawing scale, sheet size, text sizes, annotation tags, and layers.
6. Click **OK**, then choose the upper-left corner where the section sheets
   will be drawn.

The output includes existing-ground sections, offsets/elevations, and the
section locations in plan view.

### Road-design limitations

`VAlignment` can create a vertical-alignment entity, but the normal Release
workflow does not combine it with `DrawXSection` or `CalcVolume` to calculate
road cut/fill. The current tools therefore do not produce proposed road
sections or station-by-station corridor quantities. Validate all design and
earthwork quantities in dedicated road-design software before construction.

## Command reference

### Drafting title blocks

`FLTitleBlockManager` opens the Flaha Title Block Manager. Enter project,
project number, client, sheet, drawing, responsibility, and revision details,
then choose Landscape or Portrait. The manager creates a new paper-space sheet
when run from Model space, or uses the active Layout tab. It applies A3,
millimetres, 1:1 paper scale, and `DWG To PDF.pc3`, then inserts the title
block automatically at the lower-left corner. `FLTitleBlock` opens the same
manager for compatibility. Use `FLEditTitleBlock` to update a selected Flaha
title block.

| Command | Purpose |
| --- | --- |
| `AboutContour` | Shows FlahaCAD information. Use this first to confirm loading. |
| `SetParam` | Sets contour generation parameters. |
| `ImportData` | Imports point data for contour work. |
| `ChkContourPoints` | Checks and removes duplicate/invalid contour points. |
| `GenPoints` | Generates points. |
| `GenPtsFrMultiSeg` | Generates intermediate points from multiple segments. |
| `AddPoints` | Adds contour-compatible points manually. |
| `GenHardBreakLine` | Creates a hard break line for the terrain model. |
| `GenGridPoints` | Generates grid points. |
| `GenTIN` | Creates the TIN from the available point data. |
| `DrawContour` | Draws the configured contour set. |
| `DrawUserSpecContour` | Draws one contour at a user-specified elevation. |
| `CompactContourLines` | Compacts/simplifies generated contour lines. |
| `DelAllContours` | Deletes generated contours. Use carefully. |
| `SetAnnotationParam` | Sets contour-label text and spacing options. |
| `AnnotateAllContours` | Labels all generated contours. |
| `AnnotateSelContours` | Labels selected contours only. |
| `InstantAnnotatation` | Places a label interactively on a contour. |
| `ConvertSelPLinesAsContour` | Marks selected polylines as contour entities. |
| `DrawSpotLevOnSelPts` | Draws spot levels at selected points. |
| `DrawProfile` | Draws the existing-ground profile along a selected horizontal alignment. |
| `DrawXSection` | Draws existing-ground cross-sections along a selected horizontal alignment. |
| `CalcVolume` | Estimates cut or fill between the TIN and one constant formation level in a closed polyline. |
| `HAlignment` / `EditHAlignment` | Creates or edits a horizontal alignment. |
| `VAlignment` / `EditVAlignment` | Creates or edits a vertical alignment. |
| `AnnotateHAlignmentVertex` | Annotates horizontal-alignment vertices. |
| `RevertHAlignment` | Reverses the selected horizontal alignment. |
| `NEAnnotation` / `EditNEAnnotation` | Creates or edits northing/easting annotation. |
| `DrawCoOrdMarker` / `EditCoOrdMarker` | Creates or edits coordinate markers. |
| `InsCoOrdMarker` | Inserts a coordinate marker. |
| `DividePLine` | Divides a selected polyline into station points. |
| `RevertPLine` | Reverses a selected polyline. |
| `PurgeAll` | Removes plugin-generated data. Use carefully. |

## Troubleshooting

- **“Unknown command”**: Run `APPLOAD` and load the ARX again. Check that
  AutoCAD and the ARX are both 64-bit.
- **ARX file is locked during build**: close AutoCAD, or unload the ARX first.
- **System Variable Monitor warning**: this is an AutoCAD settings warning,
  not a FlahaCAD error. `MIRRTEXT` and `SDI` are not modified by FlahaCAD.
- **Start with a small test dataset**: confirm the points, TIN, and contour
  interval before processing a production survey.
