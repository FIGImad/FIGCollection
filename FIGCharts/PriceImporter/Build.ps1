param([ValidateSet('Debug','Release')][string]$Configuration = 'Release', [switch]$Publish)
$ErrorActionPreference = 'Stop'
$project = Join-Path $PSScriptRoot 'PriceImporter.csproj'
if ($Publish) {
    & dotnet publish $project -c $Configuration -p:Platform=x64 -p:PublishProfile=FolderProfile
} else {
    & dotnet build $project -c $Configuration -p:Platform=x64
}
if ($LASTEXITCODE -ne 0) { throw 'PriceImporter build/publish failed.' }
