# AutoCAD 2018 x64 migration

## What was changed

`ContourArx.sln` and `Source/ContourArx.vcxproj` replace the VC++ 6 x86 build
definition with Debug and Release **x64** configurations. The project emits
`ContourArx.arx`, uses the ObjectARX 2018 include and `lib-x64` directories,
and retains the existing MFC, resource, module-definition, and source layout.
The legacy external activation dependency has been removed for this MIT
licensed open-source build.

Assumptions made by this migration:

- The required host is 64-bit AutoCAD 2018, so the SDK must be the matching
  AutoCAD 2018 ObjectARX SDK and the build must use x64 libraries.
- The ObjectARX 2018 SDK was built with the Visual C++ 2015 (`v140`) ABI.
  This project uses Visual Studio 2022's `v143` toolset, which Microsoft
  documents as binary-compatible with v140 libraries; the VS 2022 MFC/ATL
  component is required.
- This open-source build does not use `LicenseAll.h` or `License.lib`.
  The former activation gate is replaced with an informational status string.

## Configure the machine

1. Install the AutoCAD 2018 ObjectARX SDK and the Visual Studio 2022 C++
   x64 and MFC/ATL components.
2. Copy `Source/ContourArx.Local.props.example` to
   `Source/ContourArx.Local.props` and set the three paths. The default SDK
   extraction folder is `C:\Autodesk\Autodesk_ObjectARX_2018_Win_64_and_32_Bit\`.
   The local file is
   ignored by Git.
3. Open `ContourArx.sln`, select `Release|x64`, and build.

The project stops before compilation with a clear error if the SDK headers,
x64 ObjectARX library, licensing header, or licensing library is missing.

## Porting and validation plan

The matching ObjectARX 2018 SDK must be configured on the build machine. Use
the compiler diagnostics produced by the configured build to update obsolete
APIs; do not substitute headers or libraries from another AutoCAD release.
The source tree includes a small `new.h` compatibility shim for an MFC header
that still references that retired MSVC header when building with VS 2022.
The project explicitly includes the Windows SDK UCRT path for `crtdbg.h`, which
some MFC debug configurations otherwise fail to inherit. It pins to the
installed Windows SDK 10.0.26100.0 for reproducible builds.
ObjectARX 2018 internally uses Unicode `ACHAR` APIs. The legacy MFC UI source,
however, uses ANSI `CString` and `char` buffers throughout, so the project
retains the MBCS character set. Any ObjectARX API returning or requiring an
`ACHAR` value must still be handled as Unicode at that API boundary.

The database-resident custom classes requiring drawing compatibility tests are:

- `CTINData` and `CDwgParamObj` (`AcDbObject`)
- `TINEntity`, `CCoOrdMarker`, `CHAlignment`, `CVAlignment`, and
  `NEAnnotationEntity` (`AcDbEntity`)

For each class, test creation, save, close/reopen, audit/recover, copy/paste,
and proxy display after unloading the ARX. Test 2018 drawings only; loading an
ARX built for a different AutoCAD release is unsupported.

Finally, load `Source/AutoLISP.Helper/XD.lsp` in AutoCAD 2018 and exercise its
commands against a test drawing. It has no build-time dependency on the C++
project, but command names and AutoLISP behavior should be smoke-tested.
