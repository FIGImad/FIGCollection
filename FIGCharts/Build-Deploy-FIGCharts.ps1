[CmdletBinding()]
param(
    [string]$SourceDirectory = 'C:\Users\Imad\source\FIGCollection\FIGCharts',
    [string]$EnigmaDirectory = 'C:\Roots\Enigma',
    [string]$DestinationDirectory = 'C:\Roots\Backtesting',
    [string]$EnigmaConsole = "${env:ProgramFiles(x86)}\Enigma Virtual Box\enigmavbconsole.exe"
)
$ErrorActionPreference = 'Stop'
$deployScript = Join-Path $SourceDirectory 'Build-Deploy.ps1'
if (-not (Test-Path -LiteralPath $deployScript -PathType Leaf)) {
    throw "Deployment script missing: $deployScript. Set -SourceDirectory to the FIGCharts source checkout."
}
& $deployScript -SourceDirectory $SourceDirectory -EnigmaDirectory $EnigmaDirectory -DestinationDirectory $DestinationDirectory -EnigmaConsole $EnigmaConsole
