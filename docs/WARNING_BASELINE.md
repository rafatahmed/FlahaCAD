# Compiler warning baseline

## Status

FlahaCAD builds `Release|x64`, but legacy warnings remain. This baseline is a
control mechanism: warnings are recorded, targeted by category, and new code
must not increase them.

## Known categories

| Code | Meaning | Initial action |
| --- | --- | --- |
| D9035 | Deprecated `/Zc:forScope-` option | Retain only while the VC6-era GridCtrl dependency requires it; remove after that dependency is modernized. |
| D9025 | `/Zc:forScope-` overrides the default option | Resolves together with D9035. |
| C4840 | `CString` passed to a variadic function | Replace calls with `.GetString()` in touched code, then migrate remaining sites. |
| C4267 / C4244 | Potentially narrowing conversions | Use an explicit, range-checked conversion or correct-size type. |
| C4456 | Local variable hides a prior local declaration | Rename the inner variable in touched code. |
| C4100 | Unreferenced parameter | Omit the parameter name where it is intentionally unused. |

## Policy

1. Run `scripts/Invoke-FlahaCADBuild.ps1` before merging changes that touch
   C++ source or project configuration.
2. Do not introduce new warning codes or increase a warning category in files
   changed by the pull request.
3. Fix C4840 and C4267/C4244 first because they can conceal portability or
   data-loss defects.
4. Do not enable `/WX` globally until the legacy baseline is reduced. When the
   warning set is stable, enable warnings-as-errors for newly added targets or
   a dedicated modernized component first.

## Re-baselining

When a warning is fixed or a toolchain changes, capture the build log, update
this document with the affected code and reason, and run the AutoCAD smoke-test
checklist when the changed warning could affect runtime behavior.
