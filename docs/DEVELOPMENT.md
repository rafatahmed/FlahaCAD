# Development guide

## Scope

FlahaCAD is built for AutoCAD 2018 x64. It is an ARX module loaded by AutoCAD;
it is not a standalone
executable.

## Local setup

1. Install AutoCAD 2018 (64-bit).
2. Install the AutoCAD 2018 ObjectARX SDK and Visual Studio 2022 C++,
   MFC/ATL, and x64 build components.
3. Copy `Source/FlahaCAD.Local.props.example` to
   `Source/FlahaCAD.Local.props`.
4. Set `ObjectArx2018Dir` to the local ObjectARX SDK root. Optionally set the
   AutoCAD executable and working directory for F5 debugging. Do not commit the
   local props file.

The project validates the required ObjectARX headers and x64 libraries before
compilation.

## Build

Open `FlahaCAD.sln`, select `Release | x64`, and build. The expected output is
`x64\Release\FlahaCAD.arx`.

The project is intentionally configured for the AutoCAD 2018 ObjectARX ABI.
Do not substitute ObjectARX headers or libraries from another AutoCAD release.

## Validate changes

Run the following checks in proportion to the change:

1. Build `Release | x64` with no new compiler warnings where practical.
2. Load the ARX in AutoCAD 2018 with `APPLOAD`.
3. Run `AboutContour`, then exercise the changed command against a copy of a
   representative drawing.
4. For database-resident custom objects, test create, save, close/reopen,
   audit/recover, copy/paste, and proxy display after unloading the ARX.
5. Update the user guide and changelog when behavior or commands change.

## Repository rules

- Keep source, documentation, and intentional sample data under version control.
- Do not commit ObjectARX SDKs, personal Visual Studio settings, generated
  binaries, or AutoCAD recovery files.
- Preserve the local-property pattern for machine-specific SDK paths.
- Treat drawing data and earthwork outputs as engineering artifacts: validate
  them in AutoCAD and appropriate design software before operational use.
