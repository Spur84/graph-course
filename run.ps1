param([string]$Problem)
$ErrorActionPreference = "Stop"
$buildDir = Join-Path $PSScriptRoot "build"
cmake -S $PSScriptRoot -B $buildDir
if ($LASTEXITCODE) { exit $LASTEXITCODE }
cmake --build $buildDir --config Release
if ($LASTEXITCODE) { exit $LASTEXITCODE }
ctest --test-dir $buildDir -C Release --output-on-failure
if ($LASTEXITCODE) { exit $LASTEXITCODE }
$exe = Join-Path $buildDir "Release/graph_demo.exe"
if (!(Test-Path $exe)) { $exe = Join-Path $buildDir "graph_demo.exe" }
if ($Problem) { & $exe $Problem } else { & $exe }
exit $LASTEXITCODE
