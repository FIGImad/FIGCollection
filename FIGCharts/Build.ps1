param(
    [ValidateSet('Debug','Release')][string]$Configuration = 'Release',
    [string]$ProjectPath = (Join-Path $PSScriptRoot 'FIGCharts.vcxproj')
)
$ErrorActionPreference = 'Stop'
if (-not (Test-Path -LiteralPath $ProjectPath -PathType Leaf)) {
    throw "Project file missing: $ProjectPath. Use -ProjectPath to specify the path to FIGCharts.vcxproj."
}
$project = (Get-Item -LiteralPath $ProjectPath).FullName
$locator = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$msbuild = & $locator -latest -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
if (-not $msbuild) { throw 'Visual Studio C++ build tools were not found.' }
Write-Host "Building $project ($Configuration, x64)..."
& $msbuild $project "/p:Configuration=$Configuration" /p:Platform=x64 /nologo /v:minimal
if ($LASTEXITCODE -ne 0) { throw "FIGCharts build failed ($LASTEXITCODE)." }
Write-Host "Build succeeded ($Configuration, x64)."
