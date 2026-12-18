$ErrorActionPreference = 'Stop'
$vendorRoot = Join-Path $PSScriptRoot 'third_party'
$sourceRoot = Join-Path $vendorRoot 'nauty2_9_3'
if (-not (Test-Path -LiteralPath $sourceRoot)) {
    & tar -xzf (Join-Path $vendorRoot 'nauty2_9_3.tar.gz') -C $vendorRoot
    if ($LASTEXITCODE -ne 0) { throw 'Cannot extract nauty archive' }
}
foreach ($headerName in @('nauty.h','naututil.h','gtools.h')) {
    $headerPath = Join-Path $sourceRoot $headerName
    $headerText = Get-Content -LiteralPath $headerPath -Raw
    foreach ($featureName in @('HAVE_FLOCKFILE','HAS_STDIO_UNLOCK','HAVE_WAIT','HAVE_WAIT_H','HAVE_FORK','HAVE_ENDIAN_H','HAVE_SIGACTION','HAVE_SIGPROCMASK','ALLOW_INTERRUPT','HAVE_TIMES','HAVE_GETRUSAGE','HAVE_CLOCK_GETTIME','HAVE_CRYPTO')) {
        $headerText = [regex]::Replace($headerText, '(?m)^(#define '+$featureName+' )\s*\S+', '${1}0')
    }
    Set-Content -LiteralPath $headerPath -Value $headerText -Encoding utf8
}
$commonNames = @('nauty.c','nautil.c','naugraph.c','schreier.c','naurng.c')
$commonFiles = $commonNames | ForEach-Object { Join-Path $sourceRoot $_ }
& gcc -O3 -DWORDSIZE=32 -DMAXN=32 -I $sourceRoot -o (Join-Path $PSScriptRoot 'genbg.exe') (Join-Path $sourceRoot 'genbg.c') (Join-Path $sourceRoot 'gtools.c') @commonFiles
if ($LASTEXITCODE -ne 0) { throw 'genbg compilation failed' }
& gcc -O3 -DWORDSIZE=32 -DMAXN=32 -I $sourceRoot -o (Join-Path $PSScriptRoot 'canonicalize.exe') (Join-Path $PSScriptRoot 'canonicalize.c') @commonFiles
if ($LASTEXITCODE -ne 0) { throw 'canonical checker compilation failed' }
