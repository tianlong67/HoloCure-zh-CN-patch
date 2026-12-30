[CmdletBinding()]
param(
    [string]$GameDir = "C:\Program Files (x86)\Steam\steamapps\common\HoloCure"
)

$ErrorActionPreference = "Stop"
$packageRoot = Split-Path -Parent $MyInvocation.MyCommand.Path

if (-not (Test-Path -LiteralPath (Join-Path $GameDir "HoloCure.exe") -PathType Leaf)) {
    throw "HoloCure.exe was not found under: $GameDir"
}
if (Get-Process -Name HoloCure -ErrorAction SilentlyContinue) {
    throw "Please close HoloCure before removing the patch."
}

$languageDir = Join-Path $GameDir "LanguagePacks"
foreach ($name in @("eng.lang", "SimplifiedChinese.lang", "fusion-pixel-12px-zh-cn-sub.ttf", "SavedLanguage")) {
    $target = Join-Path $languageDir $name
    if (Test-Path -LiteralPath $target -PathType Leaf) {
        Remove-Item -LiteralPath $target -Force
        Write-Host "Removed: $target"
    }
}

$stockDll = Join-Path $packageRoot "restore-stock\HoloCureLanguagePackMod.v1.1.1.stock.dll"
$dllDest = Join-Path $GameDir "mods\aurie\HoloCureLanguagePackMod.dll"
if (-not (Test-Path -LiteralPath $stockDll -PathType Leaf)) {
    throw "Stock DLL backup is missing from the package: $stockDll"
}
Copy-Item -LiteralPath $stockDll -Destination $dllDest -Force
Write-Host "Restored stock HoloCureLanguagePackMod v1.1.1 DLL."
Write-Host "The game's original data.win and save files were not changed."
