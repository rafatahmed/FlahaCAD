# AutoCAD smoke-test checklist

## Purpose

Use this controlled manual test after a successful `Release|x64` build and
before releasing an ARX. It validates behavior that cannot run on a standard
CI runner because it needs a licensed AutoCAD 2018 host and representative
drawing data.

## Test environment

Record the following with every test run:

- FlahaCAD commit or release candidate
- AutoCAD product, version, and update level
- ObjectARX SDK version and Windows version
- Test operator and date
- Test drawing paths; do not commit client drawings or confidential data

## Pre-flight

- [ ] Start a supported AutoCAD 2018 x64 installation with a clean profile.
- [ ] Load `FlahaCAD.arx` with `APPLOAD`; verify that loading reports no error.
- [ ] Confirm the About command identifies the application as FlahaCAD.
- [ ] Start a new drawing from the approved metric template and save a copy as
      the test drawing.

## Core geometry and terrain

- [ ] Import representative point data, including a maximum-length description
      and an overlong description; confirm the latter is rejected clearly.
- [ ] Create or import TIN data, break lines, and contours.
- [ ] Run preliminary volume and constant-elevation cut/fill workflows.
- [ ] Confirm generated entities redraw after zoom, pan, regen, and reopen.

## Alignment, profile, and cross-section

- [ ] Create and edit a horizontal alignment.
- [ ] Create a vertical alignment and a profile.
- [ ] Create and edit cross-section data.
- [ ] Verify dialog fields accept the documented maximum input length and
      reject one additional character without corrupting stored values.

## Annotation, persistence, and proxy display

- [ ] Create annotations, coordinate markers, and polyline-related output.
- [ ] Save, close, and reopen the drawing; confirm terrain, profiles,
      cross-sections, labels, and parameters persist.
- [ ] Run AutoCAD `AUDIT` and resolve or record every reported issue.
- [ ] Open the drawing in a host without FlahaCAD loaded and confirm proxy
      graphics and proxy notices behave as expected.

## Completion

- [ ] Unload FlahaCAD and verify AutoCAD remains stable.
- [ ] Attach the build log and completed checklist to the release record.
- [ ] Record failures with reproduction steps, expected behavior, and drawing
      data classification; never attach confidential project drawings.
