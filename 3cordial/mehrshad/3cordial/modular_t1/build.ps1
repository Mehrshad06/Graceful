$ErrorActionPreference='Stop'
Push-Location $PSScriptRoot
try {
  $compiler=(Get-Command g++ -ErrorAction Stop).Source
  foreach($name in @('modular','large','small','validate_arithmetic','make_tables','verify_basis')) {
    & $compiler -O3 -static -std=c++17 "$name.cpp" -o "$name.exe"
    if($LASTEXITCODE -ne 0){throw "Failed: $name"}
  }
  & $compiler -O3 -static -std=c++17 certify_small_n.cpp -lgmpxx -lgmp -o certify_small_n.exe
  if($LASTEXITCODE -ne 0){throw 'Failed: certify_small_n (GMP required)'}
} finally {Pop-Location}

