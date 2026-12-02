# RA2 P9 native driver. Workflow based on tools/exelink/README.md, gibbo101/ra2-decomp
# commit 308c005, MIT (c) 2026 ra2-decomp contributors. See LICENSE.
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Project,
    [string]$Work = 'D:/CodexTemp/RedAlert2Temp',
    [string]$Build = (Join-Path $Work 'build/P9_i2'),
    [string]$Vc6 = (Join-Path $Work 'tools/portable/vc6'),
    [string]$Uasm = (Join-Path $Work 'tools/portable/uasm-2.57r/uasm64.exe'),
    [string]$FunctionMap = (Join-Path $Work 'analysis/level2/function_map.json'),
    [string]$Original = (Join-Path $Project 'RA2Original/GAME.EXE'),
    [string]$Python = 'python'
)
$ErrorActionPreference = 'Stop'
$claims = Join-Path $Project 'metadata/level2_functions.json'
$compile = Join-Path $Build 'compile'
$link = Join-Path $Build 'link'
$results = Join-Path $Build 'map'
foreach ($file in @($claims, $Original, $FunctionMap, (Join-Path $Vc6 'VC98/BIN/CL.EXE'), (Join-Path $Vc6 'VC98/BIN/LINK.EXE'))) {
    if (!(Test-Path -LiteralPath $file -PathType Leaf)) { throw "Missing required input: $file" }
}
$manifest = Join-Path $compile 'objects.json'
$started = [DateTime]::UtcNow
& $Python -B (Join-Path $PSScriptRoot 'compile.py') --project $Project --vc6 $Vc6 --uasm $Uasm --build $compile
$compileExit = $LASTEXITCODE
if (!(Test-Path -LiteralPath $manifest) -or (Get-Item -LiteralPath $manifest).LastWriteTimeUtc -lt $started) {
    throw "The compilation did not produce a fresh manifest (exit $compileExit)."
}
if ($compileExit -ne 0) { throw "Compilation failed. Inspect $manifest before linking." }
$null = New-Item -ItemType Directory -Path $results -Force
$repeatEvidence = Join-Path $results 'repeated_claims.json'
& $Python -B (Join-Path $PSScriptRoot 'repeated_claims.py') --project $Project --objects $manifest --original $Original --output $repeatEvidence
if ($LASTEXITCODE -ne 0) { throw "Repeated-claim analysis failed." }
& $Python -B (Join-Path $PSScriptRoot 'link.py') --project $Project --objects $manifest --build $link --original $Original --function-map $FunctionMap --link (Join-Path $Vc6 'VC98/BIN/LINK.EXE') --vc-common (Join-Path $Vc6 'COMMON/MSDEV98/BIN') --repeat-evidence $repeatEvidence
if ($LASTEXITCODE -ne 0) { throw "Native link failed. Inspect $link." }
& $Python -B (Join-Path $PSScriptRoot 'mapcheck.py') --claims $claims --plan (Join-Path $link 'plan.json') --map (Join-Path $link 'stub.map') --json (Join-Path $results 'mapcheck.json') --report (Join-Path $results 'REPORT.md')
if ($LASTEXITCODE -ne 0) { throw "Mapcheck failed. Inspect $results." }
& $Python -B (Join-Path $PSScriptRoot 'verify_map.py') --claims $claims --rows (Join-Path $results 'mapcheck.json') --map (Join-Path $link 'stub.map') --image (Join-Path $link 'stub.exe')
if ($LASTEXITCODE -ne 0) { throw "Independent placement verification failed." }
& $Python -B (Join-Path $PSScriptRoot 'analyze_layout.py') --plan (Join-Path $link 'plan.json') --map (Join-Path $link 'stub.map') --mapcheck (Join-Path $results 'mapcheck.json') --symbols (Join-Path $Project 'metadata/level2_symbols.json') --function-map $FunctionMap --objects $manifest --original $Original --report (Join-Path $results 'layout_analysis.md')
if ($LASTEXITCODE -ne 0) { throw "Layout analysis failed." }
Write-Output "Placement report: $results"
