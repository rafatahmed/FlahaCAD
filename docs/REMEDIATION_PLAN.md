# Remediation plan

## Goal

Resolve the audit findings without changing FlahaCAD command names, drawing
data formats, or established AutoCAD workflows unless a migration is explicitly
approved.

## Audit scope

The 2026-08-23 review identified 78 calls to `strcpy`, `strcat`, `wcscpy`, or
`wcscat`, and 101 dialog text reads. The greatest risk is user or drawing data
being copied into fixed-size `char` arrays without a destination size.

## Work items

| ID | Priority | Work item | Scope | Acceptance criteria |
| --- | --- | --- | --- |
| SAFE-01 | P0 | Add bounded-copy helpers | `LegacyArxCompat.h` | Helpers accept destination arrays by reference, always terminate output, and return an explicit truncated/error result. No global macro silently converts `strcpy` into an unchecked helper. |
| SAFE-02 | P0 | Secure dialog persistence | Contour, profile, cross-section, and annotation dialogs | Every `GetWindowText`/`GetLBText` value copied to a persisted fixed buffer is length-validated; overlong input is rejected with a clear message rather than silently truncated. |
| SAFE-03 | P0 | Secure drawing-data extraction | `Util.h` and every caller of `XtractStrFrEntData` | The API takes destination capacity; data from AutoCAD `resbuf` values cannot overrun its caller buffer. |
| SAFE-04 | P1 | Replace unsafe string assembly | `QProfile.cpp`, `XSectionDwg.cpp`, related helpers | Datum/label strings are formatted with a bounded API or `CString`; tests cover maximum permitted label length. |
| SAFE-05 | P1 | Audit constructor/import paths | Cross-section definitions, point import, compatibility adapters | Each remaining copy site is classified as compile-time-safe, capacity-checked, or migrated. No unreviewed raw copy remains. |
| ENC-01 | P1 | Define the Unicode boundary | `LegacyArxCompat.h`, user-input paths | Publish an encoding decision: whether persisted fields remain legacy ANSI or migrate versionedly to Unicode. Non-ASCII acceptance behavior is documented and tested. |
| BUILD-01 | P1 | Remove workstation build pins | `.vcxproj`, local props example | No repository-tracked path includes a user-specific Visual Studio installation or MSVC patch version. SDK and AutoCAD paths are configurable through ignored local props or documented MSBuild properties. |
| CI-01 | P2 | Add repeatable build validation | CI configuration and scripts | A secure self-hosted runner with licensed AutoCAD/ObjectARX dependencies builds `Release|x64`; SDK binaries and credentials are never committed. |
| TEST-01 | P2 | Add command smoke-test checklist | `docs/`, AutoCAD test drawings | A versioned manual smoke test exercises load, terrain, contour, profile, cross-section, persistence, and proxy display. |
| WARN-01 | P2 | Establish warning baseline | Build configuration and source | Capture warning codes, eliminate C4840 and narrowing warnings first, then enable warnings-as-errors for new or touched code. |
| META-01 | P3 | Confirm legal metadata | README and LICENSE | Flaha Agri Tech ownership, Rafat Al Khashan creator attribution, and MIT copyright wording are approved by the owner before license text changes. |

## Delivery order

### Milestone 1 — memory safety

Deliver SAFE-01 through SAFE-03 together. They share the same API boundary and
must be reviewed as one migration to avoid mixing checked and unchecked copies.

Required validation:

1. Build `Release|x64`.
2. Enter values at the permitted maximum, one character beyond it, and an empty
   value for each changed dialog field.
3. Import a point file containing maximum-length and overlong descriptions.
4. Create, save, close/reopen, and audit a drawing containing the changed data.

**Implementation status (2026-08-23):** SAFE-01, SAFE-02, and SAFE-03 are
implemented and compile-validated. AutoCAD runtime and drawing-persistence
validation remains required before this milestone is considered released.

### Milestone 2 — data correctness and portability

Deliver SAFE-04, SAFE-05, ENC-01, and BUILD-01. Do not alter persisted string
encoding until the drawing-version and backward-compatibility plan is approved.

Required validation:

1. Rebuild using a clean local-property file on a second supported developer
   machine or toolchain installation.
2. Test representative Arabic and other non-ASCII values against the accepted
   encoding behavior.
3. Repeat drawing persistence and proxy-display tests.

**Implementation status (2026-08-23):** SAFE-04, SAFE-05, ENC-01, and
BUILD-01 are implemented and await validation on a second configured developer
machine plus AutoCAD runtime/persistence testing.

### Milestone 3 — sustainable validation

Deliver CI-01, TEST-01, and WARN-01. CI should begin with compilation only;
AutoCAD runtime validation belongs on a licensed, controlled Windows runner.

**Implementation status (2026-08-23):** A self-hosted Windows build workflow,
repeatable MSBuild script, manual AutoCAD smoke-test checklist, and warning
baseline policy are in place. The workflow requires an internal runner with
the licensed SDK configured; it has not been executed from this repository.

### Milestone 4 — metadata

Complete META-01 only after written confirmation of the intended copyright and
licensing holder. This avoids making an unauthorized legal representation.

**Implementation status (2026-08-23):** The repository owner approved the MIT
notice `Copyright (c) 2026 Flaha Agri Tech and Rafat Al Khashan`. The license,
README attribution, and P3 decision record are aligned; META-01 is complete.

## Non-goals

- Renaming or removing existing AutoCAD commands
- Changing drawing-resident class formats without a migration design
- Bundling Autodesk SDK files, AutoCAD files, credentials, or licensed tools in
  the repository
- Claiming a release has completed before AutoCAD runtime validation
