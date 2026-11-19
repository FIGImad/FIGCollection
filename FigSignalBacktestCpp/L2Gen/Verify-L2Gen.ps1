param(
    [Parameter(Mandatory)][string]$PricesCsv,
    [Parameter(Mandatory)][string]$ParametersDir,
    [Parameter(Mandatory)][string]$ReferenceDll,
    [int]$MaxBars = 0,
    [ValidateSet(2,3)][int]$FigDataVersion = 3,
    [string]$ReferenceExe = "$PSScriptRoot/../../FIGSignalBacktest/bin/Release/net10.0/FIGSignalBacktest.exe",
    [string]$NativeExe = "$PSScriptRoot/../bin/Release/FIGSignalBacktest.exe",
    [string]$NativeDll = "$PSScriptRoot/../bin/Release/Plugins/L2Gen/FIG.StudyCollections.L2Gen.dll"
)
# Run in PowerShell 7. Preserve both outputs for inspection.
$ErrorActionPreference = 'Stop'
$work = New-Item -ItemType Directory (Join-Path ([IO.Path]::GetTempPath()) ("L2Gen-" + [guid]::NewGuid()))
$isolated = New-Item -ItemType Directory (Join-Path $work isolated)
Copy-Item -LiteralPath $NativeExe,$NativeDll -Destination $isolated
$common = @('--backtest-batch','--collection','L2','--signal','L2_SIDE',
    '--parameters-dir',(Resolve-Path $ParametersDir).Path,'--prices-csv',(Resolve-Path $PricesCsv).Path,
    '--interval-minutes','1','--jobs','1','--max-bars',"$MaxBars",'--figdata-version',"$FigDataVersion",'--fixed-output-dir')
$start = [Diagnostics.ProcessStartInfo]::new((Join-Path $isolated (Split-Path $NativeExe -Leaf)))
$start.UseShellExecute = $false
$start.WorkingDirectory = $isolated.FullName
foreach ($arg in $common + @('--collection-dll',(Join-Path $isolated (Split-Path $NativeDll -Leaf)),'--output-dir',"$work/native")) {
    $start.ArgumentList.Add($arg)
}
$process = [Diagnostics.Process]::Start($start)
$seenPlugin = $false
while (!$process.HasExited) {
    $process.Refresh()
    foreach ($module in $process.Modules) {
        if ($module.ModuleName -in 'coreclr.dll','clr.dll','clrjit.dll','mscoree.dll','hostfxr.dll','hostpolicy.dll','nethost.dll') {
            throw "Managed runtime module loaded: $($module.ModuleName)"
        }
        if ($module.ModuleName -eq (Split-Path $NativeDll -Leaf)) { $seenPlugin = $true }
    }
    [void]$process.WaitForExit(50)
}
if ($process.ExitCode -ne 0 -or !$seenPlugin) { throw "Native run failed or plugin was not observed. Output: $work" }
& $ReferenceExe @common --collection-dll (Resolve-Path $ReferenceDll).Path --output-dir "$work/reference"
if ($LASTEXITCODE) { throw "C# reference failed. Output: $work" }
$reference = @(Get-ChildItem "$work/reference" -File | Sort-Object Name)
$native = @(Get-ChildItem "$work/native" -File | Sort-Object Name)
if (Compare-Object $reference.Name $native.Name) { throw "File lists differ: $work" }
foreach ($file in $reference) {
    $other = Join-Path "$work/native" $file.Name
    if ($file.Name -eq 'batch-settings.txt') {
        $a = (Get-Content $file.FullName) -cnotmatch '^CollectionDLL='
        $b = (Get-Content $other) -cnotmatch '^CollectionDLL='
        if (($a -join "`n") -cne ($b -join "`n")) { throw "Batch settings differ: $work" }
    } elseif ((Get-FileHash $file.FullName).Hash -ne (Get-FileHash $other).Hash) {
        throw "Content differs: $($file.Name). Output: $work"
    }
}
"L2Gen parity verified. Output: $work"
