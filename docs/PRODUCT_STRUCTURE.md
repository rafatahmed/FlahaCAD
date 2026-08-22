# FlahaCAD product structure

## Purpose

This document defines the target FlahaCAD Ribbon information architecture.
Each top-level item is intended to be a Ribbon tab, with the listed content
organized into panels, split buttons, galleries, or dialogs as appropriate.

This is a product roadmap. Only the functionality described as **current** is
available in the existing FlahaCAD plug-in; all other areas are planned.

## Ribbon map

```text
FlahaCAD Ribbon
├── Flaha Admin
│   ├── Project settings
│   ├── Design standards
│   ├── Libraries
│   └── Units
├── Civil 3D
│   ├── Surfaces
│   ├── Grading
│   └── Volumes
├── Drafting
│   └── General productivity tools
├── Landscape
│   ├── Zoning
│   ├── Amenities
│   └── Concept tools
├── Hardscape
│   ├── Paving
│   ├── Walls
│   └── Furniture
├── Water Feature
│   ├── Ponds
│   ├── Fountains
│   └── Streams
├── Irrigation
│   └── Full irrigation design
├── Plantation
│   ├── Planting design
│   └── Plant schedules
└── Reports & Schedules
    ├── Quantity reports
    └── Export
```

## Tab definitions

| Ribbon tab | Main content | Status |
| --- | --- | --- |
| **Flaha Admin** | Project settings, standards, libraries, and units | Planned |
| **Civil 3D** | Surface, grading, and volume tools | Partly current through FlahaCAD terrain, TIN, contour, and preliminary volume tools |
| **Drafting** | General drafting and productivity utilities | Partly current through FlahaCAD annotation, coordinate, polyline, and point utilities |
| **Landscape** | Zoning, amenities, and concept-design tools | Planned |
| **Hardscape** | Paving, walls, and site furniture tools | Planned |
| **Water Feature** | Pond, fountain, and stream design tools | Planned |
| **Irrigation** | Irrigation layout, design, and documentation tools | Planned |
| **Plantation** | Planting design and plant schedules | Planned |
| **Reports & Schedules** | Quantity reports and export workflows across all FlahaCAD modules | Planned |

## Current FlahaCAD placement

| FlahaCAD capability | Recommended FlahaCAD tab |
| --- | --- |
| Point import, TIN, break lines, contours | Civil 3D |
| Constant-elevation cut/fill | Civil 3D |
| Horizontal/vertical alignments, profiles, cross-sections | Civil 3D |
| Labels, coordinate markers, polyline utilities | Drafting |
| Contour and profile reports | Reports & Schedules, when the reporting module is introduced |

## Common product conventions

- **Flaha Admin** owns project-wide defaults, units, standards, and reusable
  libraries; feature tabs consume these settings rather than duplicating them.
- Each design tab should follow the same flow: create or import, edit, annotate,
  quantify, then export.
- **Reports & Schedules** aggregates data from all design tabs and provides
  consistent preview, quantity, and export behavior.
- Modules must clearly distinguish preliminary estimates from construction-ready
  calculations.

## Delivery sequence

1. Establish Flaha Admin project settings, units, standards, and shared library
   services.
2. Organize existing FlahaCAD functionality under Civil 3D and
   Drafting Ribbon tabs.
3. Add shared reporting and export infrastructure.
4. Deliver the domain modules: Landscape, Hardscape, Water Feature, Irrigation,
   and Plantation.
