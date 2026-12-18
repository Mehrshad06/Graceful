$ErrorActionPreference='Stop'
foreach ($programName in @('certify_g6','verify_witnesses')) {
    & g++ -O3 -std=c++17 -I $PSScriptRoot (Join-Path $PSScriptRoot ($programName+'.cpp')) -o (Join-Path $PSScriptRoot ($programName+'.exe'))
    if ($LASTEXITCODE -ne 0) { throw ($programName+' build failed') }
}
$sourceRoot=Join-Path $PSScriptRoot 'tools/nauty2_9_3'
if (-not (Test-Path -LiteralPath $sourceRoot)) { $sourceRoot=Join-Path $PSScriptRoot '../tools/nauty2_9_3' }
if (Test-Path -LiteralPath $sourceRoot) {
    $commonFiles=@('nauty.c','nautil.c','naugraph.c','schreier.c','naurng.c') | ForEach-Object { Join-Path $sourceRoot $_ }
    & gcc -O3 -DWORDSIZE=32 -DMAXN=32 -I $sourceRoot (Join-Path $PSScriptRoot 'find_asymmetric.c') @commonFiles -o (Join-Path $PSScriptRoot 'find_asymmetric.exe')
    if ($LASTEXITCODE -ne 0) { throw 'asymmetry checker build failed' }
}
