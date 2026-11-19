# Regenerates checked-in C++ from the sibling C# source and its Release - Static build.
# Run in PowerShell 7 on .NET 10 with Node.js available.
$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $true
$src = (Resolve-Path "$PSScriptRoot/../../../../FIGSignalCollection/FIG.StudyCollections.L2Gen").Path
$dest = (Resolve-Path "$PSScriptRoot/..").Path
$temp = New-Item -Type Directory (Join-Path ([IO.Path]::GetTempPath()) ("L2Source-"+[guid]::NewGuid()))
node "$PSScriptRoot/indicators.mjs" $src $temp
& "$PSScriptRoot/graph.ps1" -Destination $temp
node "$PSScriptRoot/layout.mjs" $temp
node "$dest/../generate_l2_rules.mjs" $src "$temp/static_rules.hpp"
node "$PSScriptRoot/generate_position.mjs" $src "$PSScriptRoot/keys.json" $temp
foreach ($name in 'indicators.inc','layout.inc','position_inputs.hpp','static_rules.hpp') {
    Copy-Item -LiteralPath "$temp/$name" -Destination $dest -Force
}

