[CmdletBinding()]
param(
    [Parameter(Mandatory)]
    [string] $Premake,
    [ValidateSet('Debug', 'Release')]
    [string] $Configuration = 'Release'
)

$ErrorActionPreference = 'Stop'
$premakeExe = (Get-Command $Premake -CommandType Application).Source
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$msbuild = & $vswhere -latest -products '*' -requires Microsoft.Component.MSBuild -find 'MSBuild\Current\Bin\amd64\MSBuild.exe' | Select-Object -First 1
if (!$msbuild) {
    throw 'Visual Studio 2022 MSBuild was not found.'
}

Push-Location $PSScriptRoot
try {
    cmake -S cmake/raylib -B build/raylib -G 'Visual Studio 17 2022' -A Win32
    if ($LASTEXITCODE) { throw 'raylib configuration failed.' }

    cmake --build build/raylib --config $Configuration --parallel
    if ($LASTEXITCODE) { throw 'raylib build failed.' }

    & $premakeExe vs2022
    if ($LASTEXITCODE) { throw 'Premake generation failed.' }

    & $msbuild build/raylib-client/D1Solution.sln /maxCpuCount:4 /verbosity:minimal /property:Configuration=$Configuration /property:Platform=Win32
    if ($LASTEXITCODE) { throw 'Client and tools build failed.' }
}
finally {
    Pop-Location
}
