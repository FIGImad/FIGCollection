# Run in PowerShell 7 from an x64 Visual Studio developer shell.
param(
    [Parameter(Mandatory)][string]$PricesCsv,
    [Parameter(Mandatory)][string]$ParametersDir,
    [Parameter(Mandatory)][string]$ManagedMarketTrendDll,
    [string]$ReleaseDir = "$PSScriptRoot/bin/Release",
    [int]$MaxBars = 20000
)
$ErrorActionPreference='Stop'
$rel=(Resolve-Path $ReleaseDir).Path
$iso=Get-Item "$rel/NativeOnly"
$d=New-Item -ItemType Directory (Join-Path ([IO.Path]::GetTempPath()) ("FigRuntimeTest-"+[guid]::NewGuid()))
$managed=New-Item -ItemType Directory "$d/managed"
$dump=(Get-Command dumpbin.exe -ErrorAction Stop).Source
foreach($f in Get-ChildItem $iso -File){
    $imports= & $dump /imports $f.FullName | Select-String '^\s+([\w.-]+\.dll)\s*$' | ForEach-Object {$_.Matches[0].Groups[1].Value}
    if(!$imports){throw "No imports for $($f.Name)"}
    if($imports -match '^(MSVCP\d|VCRUNTIME|CONCRT|VCOMP|ucrtbase|api-ms-win-crt|coreclr|hostfxr|nethost|mscoree)'){throw "Unexpected runtime import in $($f.Name): $imports"}
    "$($f.Name): $($imports.Count) system imports, no VC++ or .NET runtime imports"
}
Get-ChildItem "$rel/*.dll","$rel/FigBacktest.Engine*.json","$rel/FigSignalBacktestCpp.exe" -File | Where-Object Name -ne 'FIGStudyCollection.ADX.dll' | Copy-Item -Destination $managed -Force
& "$iso/FigSignalBacktestCpp.exe" --self-test
if($LASTEXITCODE){throw 'Host self-test failed'}
$common=@('--backtest-batch','--collection','MT','--signal','MT_SIGNAL','--interval-minutes','5','--prices-csv',(Resolve-Path $PricesCsv).Path,'--max-bars',"$MaxBars",'--jobs','1','--parameters-dir',(Resolve-Path $ParametersDir).Path,'--fixed-output-dir')
foreach($path in @($iso,$managed)){
    $isNative=$path.FullName -eq $iso.FullName
    $dll=if($isNative){"$iso/FIG.StudyCollections.MarketTrend.dll"}else{(Resolve-Path $ManagedMarketTrendDll).Path}
    $psi=[Diagnostics.ProcessStartInfo]::new("$path/FigSignalBacktestCpp.exe")
    $psi.UseShellExecute=$false
    foreach($argument in $common+@('--collection-dll',$dll,'--output-dir',"$d/$($path.Name)-out")){$psi.ArgumentList.Add($argument)}
    $process=[Diagnostics.Process]::Start($psi)
    $mods=@{}
    while(!$process.HasExited){$process.Refresh();foreach($m in $process.Modules){$mods[$m.ModuleName]=$true};[void]$process.WaitForExit(25)}
    if($process.ExitCode){throw "$($path.Name) failed: $($process.ExitCode)"}
    $runtime=@($mods.Keys|Where-Object {$_ -match '^(msvcp\d|vcruntime|concrt|hostfxr|coreclr|clrjit|hostpolicy|nethost|mscoree)'})
    if($isNative -and ($runtime.Count -or !$mods.ContainsKey('FIG.StudyCollections.MarketTrend.dll'))){throw "Unexpected native modules: $runtime"}
    if(!$isNative -and !$mods.ContainsKey('coreclr.dll')){throw 'CLR was not observed in managed mode'}
    "$($path.Name) runtime modules: $runtime"
}
foreach($f in Get-ChildItem "$d/NativeOnly-out" -File|Where-Object Name -ne 'batch-settings.txt'){
    if((Get-FileHash $f.FullName).Hash -ne (Get-FileHash "$d/managed-out/$($f.Name)").Hash){throw "Different $($f.Name)"}
}
'Native and managed charts, trades and reports match.'

