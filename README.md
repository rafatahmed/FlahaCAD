# FlahaCAD

FlahaCAD is an AutoCAD-based civil-design tool suite for terrain modelling,
contouring, road and railway design support, and preliminary earthwork
assessment.

**Owned by:** Flaha Agri Tech

**Created by:** Rafat Al Khashan

## Included tools

FlahaCAD is a C++/MFC ObjectARX application for **AutoCAD 2018 x64**. It
retains the full feature set of the former FlahaCAD module, including:

- Survey-point import, checking, and manual point creation
- TIN generation, break lines, contour drawing, and contour annotation
- Existing-ground longitudinal profiles and cross-sections
- Horizontal and vertical alignment utilities
- Preliminary constant-level cut/fill calculations
- Coordinate markers and drawing-annotation utilities

See the [user guide](USER_GUIDE.md) for workflows, commands, and known
limitations.

## Requirements

- AutoCAD 2018, 64-bit
- Autodesk ObjectARX 2018 SDK, 64-bit
- Visual Studio 2022 with Desktop C++ and MFC/ATL components
- Windows SDK 10.0.26100.0

FlahaCAD is an AutoCAD plug-in, not a standalone application. An ARX built
for a different AutoCAD release must not be loaded in AutoCAD 2018.

## Build

1. Install the required AutoCAD, ObjectARX SDK, and Visual Studio components.
2. Copy `Source/FlahaCAD.Local.props.example` to
   `Source/FlahaCAD.Local.props`.
3. Set the ObjectARX SDK paths in the local props file. This file is
   intentionally excluded from version control.
4. Open [FlahaCAD.sln](FlahaCAD.sln) in Visual Studio.
5. Select `Release | x64` and build.

The resulting plug-in is `x64\Release\FlahaCAD.arx`. For detailed SDK and
toolset configuration, see the [AutoCAD 2018 migration guide](MIGRATION-AUTOCAD-2018.md).

## Run FlahaCAD

1. Start AutoCAD 2018 (64-bit).
2. Run `APPLOAD`.
3. Load `x64\Release\FlahaCAD.arx` for normal use, or the Debug build while
   testing.
4. Run `AboutContour` to verify that the plug-in loaded correctly.

A typical terrain workflow is `SetParam` → `ImportData` → `GenTIN` →
`DrawContour` → contour annotation. Use a copy of a drawing while learning or
testing.

## Documentation

Start with the [documentation index](docs/README.md) for the intended reading
path. The primary project documents are:

- [User guide](USER_GUIDE.md) — commands and operating workflows
- [Development guide](docs/DEVELOPMENT.md) — local setup, build, and validation
- [Architecture overview](docs/ARCHITECTURE.md) — tool boundaries and code map
- [Product structure](docs/PRODUCT_STRUCTURE.md) — target Ribbon tabs and modules
- [Migration guide](MIGRATION-AUTOCAD-2018.md) — AutoCAD 2018 SDK details
- [Audit record](docs/AUDIT.md) — current engineering risks and priorities
- [Changelog](CHANGELOG.md) — notable repository changes

## Repository layout

| Path | Purpose |
| --- | --- |
| `Source/` | FlahaCAD C++ source, resources, legacy project files, and AutoLISP helpers |
| `Data/` | Sample point data and drawing files |
| `FlahaCAD.sln` | Visual Studio solution for the AutoCAD 2018 x64 target |
| `USER_GUIDE.md` | Command reference and operating workflows |
| `MIGRATION-AUTOCAD-2018.md` | Build migration and compatibility guidance |
| `docs/` | Development, architecture, and audit documentation |

## Scope and limitations

The included cut/fill tool estimates the difference between the TIN and a
single, constant formation elevation. It does not calculate a full road
corridor, variable grade, crossfall, side slopes, or certified quantities.
Validate design and earthwork quantities in dedicated engineering software
before construction.

## References

CivilRoadDesignUtilArx is one of several projects referenced during the
development of FlahaCAD. FlahaCAD is not a fork of, nor derived from, that
project.

## License

This project is licensed under the [MIT License](LICENSE).
