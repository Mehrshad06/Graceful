$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
  $compiler = (Get-Command g++ -ErrorAction Stop).Source
  foreach ($name in @('diagonal','matching','fixed_core','universal','image_lift','validate','discover_diagonal')) {
    & $compiler -O3 -static -std=c++17 -Wall -Wextra "$name.cpp" -o "$name.exe"
    if ($LASTEXITCODE -ne 0) { throw "Compilation failed: $name" }
  }
} finally { Pop-Location }


