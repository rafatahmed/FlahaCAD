[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)]
    [ValidateNotNullOrEmpty()]
    [string]$ObjectArx2018Dir,

    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Release',

    [ValidateNotNullOrEmpty()]
    [string]$Platform = 'x64'
)

$ErrorActionPreference = 'Stop'
$repositoryRoot = Split-Path -Parent $PSScriptRoot
$solutionPath = Join-Path $repositoryRoot 'FlahaCAD.sln'
$msbuildCommand = Get-Command MSBuild.exe -ErrorAction SilentlyContinue
if ($msbuildCommand) {
    $msbuildPath = $msbuildCommand.Source
}
else {
    $vswherePath = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (-not (Test-Path -LiteralPath $vswherePath)) {
        throw 'MSBuild.exe was not found. Install Visual Studio Build Tools or run from a Visual Studio developer prompt.'
    }

    $installationPath = & $vswherePath -latest -products * -requires Microsoft.Component.MSBuild -property installationPath
    $candidatePath = Join-Path $installationPath 'MSBuild\Current\Bin\MSBuild.exe'
    if ([string]::IsNullOrWhiteSpace($installationPath) -or -not (Test-Path -LiteralPath $candidatePath)) {
        throw 'A Visual Studio installation with MSBuild was not found.'
    }

    $msbuildPath = $candidatePath
}

$sdkRoot = [System.IO.Path]::GetFullPath($ObjectArx2018Dir)
$requiredHeader = Join-Path $sdkRoot 'inc\acdb.h'
$requiredLibrary = Join-Path $sdkRoot 'lib-x64\acad.lib'

if (-not (Test-Path -LiteralPath $requiredHeader) -or -not (Test-Path -LiteralPath $requiredLibrary)) {
    throw "ObjectARX 2018 SDK is incomplete at '$sdkRoot'. Expected inc\\acdb.h and lib-x64\\acad.lib."
}

& $msbuildPath $solutionPath "/t:Build" "/m" "/p:Configuration=$Configuration" "/p:Platform=$Platform" "/p:ObjectArx2018Dir=$sdkRoot" "/v:minimal"
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

$artifactPath = Join-Path $repositoryRoot "x64\\$Configuration\\FlahaCAD.arx"
if (-not (Test-Path -LiteralPath $artifactPath)) {
    throw "Build completed but expected artifact was not produced: $artifactPath"
}

Write-Host "Build succeeded: $artifactPath"
