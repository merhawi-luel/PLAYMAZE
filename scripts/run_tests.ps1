$ErrorActionPreference = "Stop"

$compiler = (Get-Command g++ -ErrorAction Stop).Source
New-Item -ItemType Directory -Force build | Out-Null
$coreSources = @(Get-ChildItem core/src -Filter *.cpp | ForEach-Object { $_.FullName })
$tests = @(Get-ChildItem tests -Filter test_*.cpp | Sort-Object Name)

foreach ($test in $tests) {
  $program = Join-Path (Resolve-Path build) ($test.BaseName + ".exe")
  $arguments = @("-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "-I", "core/include") + $coreSources + @($test.FullName, "-o", $program)
  & $compiler @arguments
  if ($LASTEXITCODE -ne 0) { throw "Compile failed: $($test.Name)" }
  & $program
  if ($LASTEXITCODE -ne 0) { throw "Test failed: $($test.Name)" }
  Write-Host "PASS: $($test.Name)"
}

$demo = Join-Path (Resolve-Path build) "maze_demo.exe"
$demoArguments = @("-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "-I", "core/include") + $coreSources + @("core/apps/main.cpp", "-o", $demo)
& $compiler @demoArguments
if ($LASTEXITCODE -ne 0) { throw "Compile failed: maze_demo" }
Write-Host "PASS: maze_demo compiled"
