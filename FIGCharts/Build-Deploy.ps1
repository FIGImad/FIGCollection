[CmdletBinding()]
param(
    [string]$EnigmaDirectory = 'C:\Roots\Enigma',
    [string]$DestinationDirectory = 'C:\Roots\Backtesting',
    [string]$EnigmaConsole = "${env:ProgramFiles(x86)}\Enigma Virtual Box\enigmavbconsole.exe",
    [string]$SourceDirectory = $PSScriptRoot
)
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
$SourceDirectory = [IO.Path]::GetFullPath($SourceDirectory)
foreach ($sourceFile in @('FIGCharts.vcxproj', 'Build.ps1')) {
    if (-not (Test-Path -LiteralPath (Join-Path $SourceDirectory $sourceFile) -PathType Leaf)) {
        throw "Source file missing: $SourceDirectory\$sourceFile. Use -SourceDirectory to specify the FIGCharts source checkout."
    }
}
$EnigmaDirectory = [IO.Path]::GetFullPath($EnigmaDirectory)
$DestinationDirectory = [IO.Path]::GetFullPath($DestinationDirectory)
$project = Join-Path $EnigmaDirectory 'FIGCharts.evb'
$inputExe = Join-Path $EnigmaDirectory 'FIGCharts.exe'
$boxedExe = Join-Path $EnigmaDirectory 'FIGCharts_boxed.exe'
$destination = Join-Path $DestinationDirectory 'FIGCharts.exe'
if (Test-Path -LiteralPath $DestinationDirectory) {
    $pending = @(Get-ChildItem -LiteralPath $DestinationDirectory -Filter 'FIGCharts.deploy-*.exe' -File)
    if ($pending.Count) { throw 'A staged FIGCharts update already exists. Close the running chart and let it finish before deploying again. If its cleanup worker was interrupted by a restart, remove the staged file and rerun.' }
}
foreach ($required in @($project, $EnigmaConsole)) {
    if (-not (Test-Path -LiteralPath $required -PathType Leaf)) { throw "Required file not found: $required" }
}
if ($EnigmaDirectory.TrimEnd('\') -ieq $DestinationDirectory.TrimEnd('\')) {
    throw 'Packaging and deployment directories must be different.'
}
& (Join-Path $SourceDirectory 'Build.ps1') -Configuration Release
$release = Join-Path $SourceDirectory 'bin\x64\Release'
Copy-Item -LiteralPath (Join-Path $release 'FIGCharts.exe') -Destination $inputExe -Force
Copy-Item -LiteralPath (Join-Path $release 'chartdir70.dll') -Destination (Join-Path $EnigmaDirectory 'chartdir70.dll') -Force
# Never deploy a stale package after a failed packaging run.
if (Test-Path -LiteralPath $boxedExe) { Remove-Item -LiteralPath $boxedExe -Force }
Push-Location $EnigmaDirectory
try {
    & $EnigmaConsole $project -input $inputExe -output $boxedExe
    if ($LASTEXITCODE -ne 0) { throw "Enigma packaging failed ($LASTEXITCODE)." }
} finally { Pop-Location }
if (-not (Test-Path -LiteralPath $boxedExe -PathType Leaf)) { throw 'Enigma did not produce FIGCharts_boxed.exe.' }
if ((Get-Item -LiteralPath $boxedExe).Length -eq 0) { throw 'Enigma produced an empty executable.' }
New-Item -ItemType Directory -Path $DestinationDirectory -Force | Out-Null
$token = [Guid]::NewGuid().ToString('N')
$staged = Join-Path $DestinationDirectory "FIGCharts.deploy-$token.exe"
$retired = Join-Path $DestinationDirectory "FIGCharts.retired-$token.exe"
$oldRenamed = $false
$deferred = $false
try {
    Move-Item -LiteralPath $boxedExe -Destination $staged
    $check = Start-Process -FilePath $staged -ArgumentList '--self-test' -WorkingDirectory $DestinationDirectory -WindowStyle Hidden -PassThru
    if (-not $check.WaitForExit(60000)) {
        $check.Kill()
        $check.WaitForExit()
        throw 'Packaged self-test timed out; existing deployment was not changed.'
    }
    if ($check.ExitCode -ne 0) { throw "Packaged self-test failed ($($check.ExitCode)); existing deployment was not changed." }
    if (Test-Path -LiteralPath $destination) {
        # Keep the old executable for rollback; Windows allows renaming a running image.
        try { Move-Item -LiteralPath $destination -Destination $retired }
        catch {
            # Some boxed images hold a handle without FILE_SHARE_DELETE, blocking
            # even renaming. Keep the tested package and finish after it is released.
            $deferredCode = @"
`$ErrorActionPreference = 'Stop'
`$destination = '$($destination.Replace("'", "''"))'
`$retired = '$($retired.Replace("'", "''"))'
`$staged = '$($staged.Replace("'", "''"))'
while (Test-Path -LiteralPath `$staged) {
    try { Move-Item -LiteralPath `$destination -Destination `$retired }
    catch { Start-Sleep -Seconds 5; continue }
    try { Move-Item -LiteralPath `$staged -Destination `$destination }
    catch {
        Move-Item -LiteralPath `$retired -Destination `$destination
        Start-Sleep -Seconds 5
        continue
    }
    while (Test-Path -LiteralPath `$retired) {
        try { Remove-Item -LiteralPath `$retired -Force; break }
        catch { Start-Sleep -Seconds 5 }
    }
    break
}
"@
            $encoded = [Convert]::ToBase64String([Text.Encoding]::Unicode.GetBytes($deferredCode))
            Start-Process -FilePath (Join-Path $env:SystemRoot 'System32\WindowsPowerShell\v1.0\powershell.exe') -ArgumentList @('-NoProfile', '-NonInteractive', '-EncodedCommand', $encoded) -WindowStyle Hidden | Out-Null
            $deferred = $true
            Write-Warning "Windows blocks renaming the running chart. The tested update is staged at $staged and will install automatically after the chart exits."
            return
        }
        $oldRenamed = $true
    }
    try { Move-Item -LiteralPath $staged -Destination $destination }
    catch {
        if ($oldRenamed) { Move-Item -LiteralPath $retired -Destination $destination }
        throw
    }
} finally {
    if (-not $deferred -and (Test-Path -LiteralPath $staged)) { Remove-Item -LiteralPath $staged -Force }
}
if ($oldRenamed) {
    try { Remove-Item -LiteralPath $retired -Force }
    catch {
        # Retry only this exact retired file. Never stop the user's running chart.
        $literalPath = $retired.Replace("'", "''")
        $cleanup = @"
`$retired = '$literalPath'
while (Test-Path -LiteralPath `$retired) {
    try { Remove-Item -LiteralPath `$retired -Force -ErrorAction Stop; break }
    catch { Start-Sleep -Seconds 5 }
}
"@
        $encoded = [Convert]::ToBase64String([Text.Encoding]::Unicode.GetBytes($cleanup))
        $powershell = Join-Path $env:SystemRoot 'System32\WindowsPowerShell\v1.0\powershell.exe'
        try {
            Start-Process -FilePath $powershell -ArgumentList @('-NoProfile', '-NonInteractive', '-EncodedCommand', $encoded) -WindowStyle Hidden | Out-Null
            Write-Host "The running chart can stay open. Cleanup will remove $retired when it is released."
        } catch { Write-Warning "Deployed successfully, but cleanup could not start. Remove $retired after closing the old chart. $_" }
    }
}
Write-Host "Release packaged, self-tested, and deployed to $destination"
