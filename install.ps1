[CmdletBinding()]
param(
    [string]$GameDir = "C:\Program Files (x86)\Steam\steamapps\common\HoloCure"
)

$ErrorActionPreference = "Stop"
$packageRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
$languageSource = Join-Path $packageRoot "LanguagePacks"
$dllSource = Join-Path $packageRoot "mods\aurie\HoloCureLanguagePackMod.dll"

if (-not (Test-Path -LiteralPath (Join-Path $GameDir "HoloCure.exe") -PathType Leaf)) {
    throw "HoloCure.exe was not found under: $GameDir"
}
if (Get-Process -Name HoloCure -ErrorAction SilentlyContinue) {
    throw "Please close HoloCure before installing the patch."
}

$aurieDir = Join-Path $GameDir "mods\aurie"
foreach ($required in @("YYToolkit.dll", "CallbackManagerMod.dll")) {
    if (-not (Test-Path -LiteralPath (Join-Path $aurieDir $required) -PathType Leaf)) {
        throw "Missing prerequisite mod: $aurieDir\$required"
    }
}
foreach ($required in @("eng.lang", "fusion-pixel-12px-zh-cn-sub.ttf", "SavedLanguage")) {
    if (-not (Test-Path -LiteralPath (Join-Path $languageSource $required) -PathType Leaf)) {
        throw "Package file is missing: $languageSource\$required"
    }
}

$languageDest = Join-Path $GameDir "LanguagePacks"
New-Item -ItemType Directory -Path $languageDest -Force | Out-Null
# v1.0.0 used a separate SimplifiedChinese slot. Remove it when upgrading so
# the game does not keep a stale second copy of the language pack.
$legacyLanguage = Join-Path $languageDest "SimplifiedChinese.lang"
if (Test-Path -LiteralPath $legacyLanguage -PathType Leaf) {
    Remove-Item -LiteralPath $legacyLanguage -Force
}
foreach ($name in @("eng.lang", "fusion-pixel-12px-zh-cn-sub.ttf", "SavedLanguage")) {
    Copy-Item -LiteralPath (Join-Path $languageSource $name) -Destination (Join-Path $languageDest $name) -Force
}

$dllDest = Join-Path $aurieDir "HoloCureLanguagePackMod.dll"
if (Test-Path -LiteralPath $dllDest -PathType Leaf) {
    $installedHash = (Get-FileHash -Algorithm SHA256 -LiteralPath $dllDest).Hash
    $packageHash = (Get-FileHash -Algorithm SHA256 -LiteralPath $dllSource).Hash
    $backupPath = "$dllDest.stock.bak"
    if ($installedHash -ne $packageHash -and -not (Test-Path -LiteralPath $backupPath -PathType Leaf)) {
        Copy-Item -LiteralPath $dllDest -Destination $backupPath
        Write-Host "Backed up existing DLL to: $backupPath"
    }
}
Copy-Item -LiteralPath $dllSource -Destination $dllDest -Force

Write-Host "HoloCure Simplified Chinese patch installed."
Write-Host "Game directory: $GameDir"
Write-Host "Language pack: eng.lang (occupied native eng slot to preserve dynamic notifications)"
