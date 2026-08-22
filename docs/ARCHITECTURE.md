# Architecture overview

## Product boundary

**FlahaCAD** is the AutoCAD 2018 x64 plug-in and product boundary. It retains
the existing capabilities formerly delivered as FlahaCAD.

## Runtime model

```text
AutoCAD 2018
  └── FlahaCAD.arx
        ├── Command registration and application lifecycle
        ├── Terrain and contour tools
        ├── Alignment, profile, and cross-section tools
        ├── Annotation and coordinate tools
        └── Drawing-resident custom objects and parameters
```

`Source/FlahaCAD.cpp` is the legacy-named ARX entry point. It initializes the MFC module,
registers AutoCAD commands, and handles application/drawing lifecycle events.

## Main components

| Area | Primary source | Responsibility |
| --- | --- | --- |
| Application lifecycle | `FlahaCAD.cpp`, `ContourApp.*` | ARX initialization, command groups, toolbars |
| Terrain | `ImportPts.*`, `TIN*`, `DrawContourLines.*` | Survey points, TIN, contours, labels |
| Earthwork | `Volume.*` | Constant-level cut/fill estimate |
| Alignment | `HAlignment.*`, `VAlignment.*` | Horizontal and vertical alignment entities |
| Sections | `Profile.*`, `XSection.*`, `XSectionDwg.*` | Existing-ground profiles and cross-sections |
| Annotation | `ContourAnnotation.*`, `NEAnnotationEntity.*`, `CoOrdMarker.*` | Labels, northing/easting annotation, markers |
| Persistence | `DwgParamObj.*`, `TINData.*`, entity classes | Data stored in AutoCAD drawings |
| Compatibility | `LegacyArxCompat.h` | ANSI/MBCS adaptation at ObjectARX Unicode boundaries |

## Persistence and compatibility

Several custom classes are persisted in drawings. Compatibility is therefore
defined by the AutoCAD 2018 ObjectARX SDK and must be tested through drawing
save/reopen, recovery, copy/paste, and proxy-display scenarios. See the
[migration guide](../MIGRATION-AUTOCAD-2018.md) for the full validation list.

## Design constraints

- The module uses legacy MFC and MBCS source conventions while ObjectARX APIs
  are Unicode; see the [encoding policy](ENCODING.md).
- The output ARX is version-specific to AutoCAD 2018 x64.
- Cut/fill is a preliminary constant-elevation calculation, not a full corridor
  design engine.
