[CmdletBinding()]
param(
    [string]$ProjectPath
)
$ErrorActionPreference = 'Stop'
if (-not $PSBoundParameters.ContainsKey('ProjectPath')) {
    $candidates = @(
        (Join-Path $PSScriptRoot 'FIGCharts.vcxproj')
        (Join-Path $env:USERPROFILE 'source\FIGCollection\FIGCharts\FIGCharts.vcxproj')
        'D:\source\FIGCollection\FIGCharts\FIGCharts.vcxproj'
    )
    $ProjectPath = $candidates | Where-Object { Test-Path -LiteralPath $_ -PathType Leaf } | Select-Object -First 1
    if (-not $ProjectPath) { throw 'Cannot locate FIGCharts.vcxproj. Supply its path with -ProjectPath.' }
}
$project = Get-Item -LiteralPath $ProjectPath
if ($project.PSIsContainer -or $project.Name -ine 'FIGCharts.vcxproj') {
    throw "Expected a FIGCharts.vcxproj file at $ProjectPath"
}

# The existing deployment script builds Release before packaging it.
& (Join-Path $project.DirectoryName 'Build-Deploy.ps1') -SourceDirectory $project.DirectoryName
