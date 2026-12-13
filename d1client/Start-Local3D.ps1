[CmdletBinding()]
param(
    [ValidateSet('Slayer','Vampire','Ousters','Select')]
    [string] $Race = 'Slayer'
)
$ErrorActionPreference = 'Stop'
$bin = Join-Path $PSScriptRoot 'bin'
$secretPath = Join-Path $bin 'local-playtest.dpapi'
if (!(Test-Path -LiteralPath $secretPath)) {
    throw 'Local test fixture is missing. Use bin\Start-LocalClient.cmd for normal login.'
}
$services = Get-NetTCPConnection -State Listen -ErrorAction SilentlyContinue
if (@($services | Where-Object LocalPort -eq 3306).Count -eq 0) {
    docker desktop start
    $deadline = [datetime]::UtcNow.AddSeconds(120)
    do {
        $ready = docker info --format '{{.ServerVersion}}' 2>$null
        if ($ready) { break }
        Start-Sleep -Seconds 2
    } while ([datetime]::UtcNow -lt $deadline)
    if (!$ready) { throw 'Docker Desktop failed to start.' }
    docker start dk2005-mysql
    if ($LASTEXITCODE) { throw 'The local game database container is not available.' }
    $deadline = [datetime]::UtcNow.AddSeconds(60)
    do {
        docker exec dk2005-mysql mysqladmin ping --silent 2>$null | Out-Null
        if (!$LASTEXITCODE) { break }
        Start-Sleep -Seconds 1
    } while ([datetime]::UtcNow -lt $deadline)
    if ($LASTEXITCODE) { throw 'The local game database did not become ready.' }
}
& (Join-Path $PSScriptRoot '..\d1server\bin\Start-LocalServers.ps1') | Out-Null
$secret = Get-Content -LiteralPath $secretPath -Raw | ForEach-Object { ConvertTo-SecureString $_.Trim() }
$info = [System.Diagnostics.ProcessStartInfo]::new()
$info.FileName = Join-Path $bin 'Client.exe'
$info.WorkingDirectory = $bin
$info.Arguments = 'NEWSTART 0|0|local|manual'
$info.UseShellExecute = $false
$info.EnvironmentVariables['DK_LOCAL_PLAYTEST'] = [System.Net.NetworkCredential]::new('qaworld3',$secret).Password
$info.EnvironmentVariables['DK_LOCAL_SLOT'] = @{Slayer='1';Vampire='2';Ousters='3';Select='0'}[$Race]
try {
    [System.Diagnostics.Process]::Start($info) | Select-Object Id, ProcessName
} finally {
    $info.EnvironmentVariables.Remove('DK_LOCAL_PLAYTEST')
    $secret.Dispose()
}
