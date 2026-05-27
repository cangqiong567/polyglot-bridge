param(
    [ValidateSet("Debug", "Release")]
    [string]$Config = "Release"
)

$ROOT = Split-Path -Parent (Split-Path -Parent $PSCommandPath)

Write-Host "=== Building c (C) ===" -ForegroundColor Cyan
Push-Location (Join-Path $ROOT "c")
cmake -B build -DCMAKE_BUILD_TYPE=$Config
if ($LASTEXITCODE -ne 0) { throw "CMake configuration failed" }
cmake --build build
if ($LASTEXITCODE -ne 0) { throw "CMake build failed" }
Pop-Location

Write-Host "=== Generating protobuf stubs ===" -ForegroundColor Cyan
& (Join-Path $ROOT "scripts" "gen-proto.ps1")

Write-Host "=== Building rust/core-runtime (Rust) ===" -ForegroundColor Cyan
Push-Location (Join-Path $ROOT "rust" "core-runtime")
cargo build --release
if ($LASTEXITCODE -ne 0) { throw "Cargo build failed" }
Pop-Location

Write-Host "=== Building python/ai-service (Python) ===" -ForegroundColor Cyan
Push-Location (Join-Path $ROOT "python" "ai-service")
pip install -e .
if ($LASTEXITCODE -ne 0) { throw "pip install failed" }
Pop-Location

Write-Host "=== Building go/api-gateway (Go) ===" -ForegroundColor Cyan
Push-Location (Join-Path $ROOT "go" "api-gateway")
go build ./cmd/polylink
if ($LASTEXITCODE -ne 0) { throw "go build failed" }
Pop-Location

Write-Host "=== Building typescript/web-console (TypeScript/React) ===" -ForegroundColor Cyan
Push-Location (Join-Path $ROOT "typescript" "web-console")
npm ci
if ($LASTEXITCODE -eq 0) {
    npm run build
}
Pop-Location

Write-Host "=== Build complete ===" -ForegroundColor Green
