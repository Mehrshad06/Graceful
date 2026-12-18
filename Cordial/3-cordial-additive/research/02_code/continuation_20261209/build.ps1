$ErrorActionPreference = 'Stop'
$includeRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
foreach ($program in @('certify_g6','verify_witnesses','universal_outer','exact_ala','generate_samples')) {
    & g++ -O3 -std=c++17 -I $includeRoot (Join-Path $PSScriptRoot ($program+'.cpp')) -o (Join-Path $PSScriptRoot ($program+'.exe'))
    if ($LASTEXITCODE -ne 0) { throw "Compilation failed: $program" }
}
