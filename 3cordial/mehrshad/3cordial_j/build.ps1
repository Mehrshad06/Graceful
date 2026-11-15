$ErrorActionPreference = 'Stop'
foreach ($name in @('sum_t1','sum_general','enumerate_cores','verify_sum_certificates','sum_families','validate_families','enumerate_refined','certify_balanced_core','verify_strong_cores','validate_core_composition','generate_neighbor_balanced','probe_fixed_B','probe_balanced_core','certify_core_packages','verify_core_packages','probe_two_extra_signature')) {
    & g++ -O3 -static -std=c++17 (Join-Path $PSScriptRoot ($name+'.cpp')) -o (Join-Path $PSScriptRoot ($name+'.exe'))
    if ($LASTEXITCODE -ne 0) { throw "Compilation failed: $name" }
}



