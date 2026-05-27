$ROOT = Split-Path -Parent (Split-Path -Parent $PSCommandPath)
$failed = $false

Write-Host "=== Running c tests (C/CTest) ===" -ForegroundColor Cyan
Push-Location (Join-Path $ROOT "c")
cmake -B build
cmake --build build
$exitCode = $LASTEXITCODE
if ($exitCode -ne 0) {
    Write-Host "CMake build failed" -ForegroundColor Red
    $failed = $true
} else {
    & ctest --test-dir build --output-on-failure
    if ($LASTEXITCODE -ne 0) {
        Write-Host "CTest failures detected" -ForegroundColor Red
        $failed = $true
    }
}
Pop-Location

Write-Host "=== Running rust/core-runtime tests (Rust/cargo) ===" -ForegroundColor Cyan
Push-Location (Join-Path $ROOT "rust" "core-runtime")
cargo test
if ($LASTEXITCODE -ne 0) {
    Write-Host "Cargo test failed" -ForegroundColor Red
    $failed = $true
}
Pop-Location

Write-Host "=== Running go/api-gateway tests (Go) ===" -ForegroundColor Cyan
Push-Location (Join-Path $ROOT "go" "api-gateway")
go test ./...
if ($LASTEXITCODE -ne 0) {
    Write-Host "Go test failed" -ForegroundColor Red
    $failed = $true
}
Pop-Location

if ($failed) {
    Write-Host "=== Some tests FAILED ===" -ForegroundColor Red
    exit 1
} else {
    Write-Host "=== All tests PASSED ===" -ForegroundColor Green
}
