[CmdletBinding()]
param(
    [Parameter(Mandatory)]
    [string] $Premake,
    [ValidateSet('Debug', 'Release')]
    [string] $Configuration = 'Release',
    [switch] $RebuildSprites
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

    New-Item -ItemType Directory -Force -Path bin/HD | Out-Null
    Copy-Item -Path art/HD/* -Destination bin/HD -Force
    if ($RebuildSprites -or !(Test-Path -LiteralPath 'bin/Sprites.hd4')) {
        & .\bin\UpgradeSprites.exe client/Data bin/Sprites.hd4 bin/Data
        if ($LASTEXITCODE) { throw 'HD4 material conversion or verification failed.' }
    }
    if ($RebuildSprites -or !(Test-Path -LiteralPath 'bin/Sprites.d32')) {
        & .\bin\UpgradeSprites.exe client/Data bin/Sprites.d32 bin/Data
        if ($LASTEXITCODE) { throw 'RGBA32 conversion or verification failed.' }
    }
}
finally {
    Pop-Location
}
