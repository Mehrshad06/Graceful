$ErrorActionPreference = 'Stop'
foreach ($name in @('sum_t1','sum_general','enumerate_cores','verify_sum_certificates')) {
    & g++ -O3 -static -std=c++17 (Join-Path $PSScriptRoot ($name+'.cpp')) -o (Join-Path $PSScriptRoot ($name+'.exe'))
    if ($LASTEXITCODE -ne 0) { throw "Compilation failed: $name" }
}
