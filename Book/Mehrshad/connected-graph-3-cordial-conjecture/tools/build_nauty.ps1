$ErrorActionPreference = 'Stop'
$sourceRoot = Join-Path $PSScriptRoot 'nauty2_9_3'
if (-not (Test-Path -LiteralPath $sourceRoot)) {
    & tar -xzf (Join-Path $PSScriptRoot 'nauty2_9_3.tar.gz') -C $PSScriptRoot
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
$commonFiles = @('gtools.c','nauty.c','nautil.c','naugraph.c','schreier.c','naurng.c') | ForEach-Object { Join-Path $sourceRoot $_ }
foreach ($programName in @('geng','genbg')) {
    & gcc -O3 -DWORDSIZE=32 -DMAXN=32 -I $sourceRoot -o (Join-Path $PSScriptRoot ($programName+'.exe')) (Join-Path $sourceRoot ($programName+'.c')) @commonFiles
    if ($LASTEXITCODE -ne 0) { throw ($programName+' compilation failed') }
}
