$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    foreach ($name in @('search_core', 'cover_core', 'test_search', 'generate_samples', 'enumerate_strong')) {
        & g++ -O3 -std=c++17 "$name.cpp" -o "$name.exe"
        if ($LASTEXITCODE -ne 0) { throw "Compilation failed: $name" }
    }
} finally { Pop-Location }
