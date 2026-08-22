# Changelog

All notable changes to FlahaCAD are documented in this file.

The project follows the principles of [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)
and uses the categories Added, Changed, Deprecated, Removed, Fixed, and Security.

## [Unreleased]

## [0.1.0] - 2026-08-23

### Added

- Initial tracked FlahaCAD repository baseline.
- FlahaCAD source, Visual Studio solution, sample data, user guide, and
  AutoCAD 2018 migration documentation.
- Repository hygiene rules through `.gitignore` and `.gitattributes`.
- Project, development, architecture, and audit documentation.
- A self-hosted Windows `Release|x64` build workflow and repeatable MSBuild
  helper script.
- A controlled AutoCAD smoke-test checklist and compiler warning baseline.
- A P3 decision package for ownership and MIT license-metadata alignment.

### Changed

- Renamed the application, projects, resources, and output artifacts to
  FlahaCAD while retaining the existing AutoCAD command set and functionality.
- Aligned the MIT copyright notice with Flaha Agri Tech and Rafat Al Khashan.

### Fixed

- Added capacity-aware string-copy helpers for fixed-size legacy buffers.
- Reject overlong contour, annotation, profile, and cross-section dialog input
  before it is persisted in drawing data.
- Made AutoCAD drawing-data string extraction capacity-aware.
- Replaced fixed-buffer datum-label assembly with dynamic `CString` values.
- Removed fixed Visual Studio, Windows SDK, and AutoCAD paths from the tracked
  build project.

### Security

- No security fixes have been released yet. See [the audit record](docs/AUDIT.md)
  for identified risks awaiting remediation.
