[CmdletBinding()]
param(
    [Parameter(Mandatory)]
    [string] $Premake,
    [ValidateSet('Debug', 'Release')]
    [string] $Configuration = 'Release'
)

$ErrorActionPreference = 'Stop'
$worldSource = Join-Path $PSScriptRoot 'assets\World3D'
$worldTarget = Join-Path $PSScriptRoot 'bin\Data\World3D'
$worldFiles = @(Get-ChildItem -LiteralPath $worldSource -File |
    Where-Object { $_.Extension -in '.glb', '.png' })
$characterAssets = @(
    'watchman.glb', 'watchwoman.glb', 'nightlord.glb', 'nightlady.glb', 'dryad.glb',
    'warden.glb', 'ranger.glb', 'nocturne.glb', 'verdant.glb',
    'hems.png', 'brocade.png',
    'visages.png', 'regalia.png', 'crests.png', 'textiles.png'
)
foreach ($name in $characterAssets) {
    if ($worldFiles.Name -notcontains $name) {
        throw "Missing character asset: $worldSource\$name"
    }
}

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

    # MSBuild can skip the Client post-link copy on an art-only update.
    # Verify the deployed files directly so the development fallback to
    # ../assets cannot hide an incomplete distribution.
    New-Item -ItemType Directory -Path $worldTarget -Force | Out-Null
    foreach ($file in $worldFiles) {
        $target = Join-Path $worldTarget $file.Name
        $hash = (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash
        if (!$file.Length -or !$hash) { throw "Empty World3D asset: $($file.FullName)" }
        if (!(Test-Path -LiteralPath $target -PathType Leaf) -or
                (Get-FileHash -LiteralPath $target -Algorithm SHA256).Hash -ne $hash) {
            Copy-Item -LiteralPath $file.FullName -Destination $target -Force
            if ((Get-FileHash -LiteralPath $target -Algorithm SHA256).Hash -ne $hash) {
                throw "World3D asset copy failed: $target"
            }
        }
    }
    Write-Host "Verified $($worldFiles.Count) World3D assets in $worldTarget"
}
finally {
    Pop-Location
}
