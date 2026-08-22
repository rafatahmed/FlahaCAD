# Engineering audit record

Last reviewed: 2026-08-23

## Validation status

- Release `x64` build: passed with the configured AutoCAD 2018 ObjectARX SDK.
- AutoCAD runtime smoke test: not performed as part of this repository audit.
- Automated unit/integration test suite: not present.
- Repeatable build workflow: configured for a secure self-hosted Windows runner
  with the licensed ObjectARX 2018 SDK; not yet executed on that runner.
- AutoCAD runtime smoke-test checklist: documented but not yet executed.

## Open findings

### High — bounded string handling

Several dialogs copy user-provided `CString` values into fixed-size character
arrays with `strcpy`. Examples include contour, profile, and cross-section
parameter dialogs. Add explicit length validation and bounded copy helpers
before accepting production input.

### Medium — ANSI/MBCS compatibility boundary

FlahaCAD relies on ANSI/MBCS-to-Unicode adapters for ObjectARX APIs. This can
lose characters outside the active Windows code page. Establish expected
Unicode behavior before expanding international input support.

### Medium — build portability

The Visual Studio project contains hard-coded Visual Studio, Windows SDK, and
AutoCAD paths. Move machine-specific toolchain paths into local property files
or standard MSBuild discovery where feasible.

### Medium — test coverage

A repeatable self-hosted build workflow and manual AutoCAD smoke-test checklist
are now available. They still require execution on a controlled Windows runner
and licensed AutoCAD host. No automated unit or integration suite yet verifies
drawing persistence or command behavior.

### Low — compiler warnings

The Release build reports legacy warnings, including deprecated compiler
options, narrowing conversions, shadowed variables, and non-portable variadic
`CString` calls. The warning baseline records the categories and reduction
policy. Address them incrementally and avoid enabling warnings as errors until
the existing baseline is reduced.

### Low — ownership and license metadata

The README identifies Flaha Agri Tech as owner and Rafat Al Khashan as creator.
The MIT notice is approved as `Copyright (c) 2026 Flaha Agri Tech and Rafat Al
Khashan`. The [P3 legal metadata package](LEGAL_METADATA_P3.md) records that
decision.

## Suggested remediation order

1. Replace or bound unsafe fixed-buffer copies.
2. Make the build portable across supported developer machines.
3. Resolve warning categories that can affect runtime behavior.
4. Add repeatable build and AutoCAD smoke-test automation.
5. Define and document the Unicode strategy.

See the [remediation plan](REMEDIATION_PLAN.md) for implementation scope and
acceptance criteria.
