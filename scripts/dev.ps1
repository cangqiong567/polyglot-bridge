$ROOT = Split-Path -Parent (Split-Path -Parent $PSCommandPath)

Write-Host "Starting PolyLink development environment..." -ForegroundColor Cyan

# Build C library first if not already built
if (-not (Test-Path (Join-Path $ROOT "c" "build"))) {
    Write-Host "Building c first..." -ForegroundColor Yellow
    Push-Location (Join-Path $ROOT "c")
    cmake -B build -DCMAKE_BUILD_TYPE=Debug
    cmake --build build
    Pop-Location
}

# Generate proto stubs if needed
$goPbDir = Join-Path $ROOT "go" "api-gateway" "internal" "pb" "polylink"
if (-not (Test-Path $goPbDir)) {
    Write-Host "Generating protobuf stubs..." -ForegroundColor Yellow
    & (Join-Path $ROOT "scripts" "gen-proto.ps1")
}

# Start core-runtime
Write-Host "Starting rust/core-runtime (port 50051)..." -ForegroundColor Cyan
$jobCore = Start-Job -ScriptBlock {
    param($dir)
    Set-Location $dir
    $env:CORE_RUNTIME_ADDR = "[::1]:50051"
    cargo run
} -ArgumentList (Join-Path $ROOT "rust" "core-runtime")

# Start ai-service
Write-Host "Starting python/ai-service (port 50052)..." -ForegroundColor Cyan
$jobAi = Start-Job -ScriptBlock {
    param($dir)
    Set-Location $dir
    $env:AI_SERVICE_PORT = "50052"
    python -m polylink_ai
} -ArgumentList (Join-Path $ROOT "python" "ai-service")

# Start api-gateway
Write-Host "Starting go/api-gateway (port 8080)..." -ForegroundColor Cyan
$jobGateway = Start-Job -ScriptBlock {
    param($dir)
    Set-Location $dir
    $env:CORE_RUNTIME_ADDR = "[::1]:50051"
    $env:API_GATEWAY_ADDR = ":8080"
    go run ./cmd/polylink
} -ArgumentList (Join-Path $ROOT "go" "api-gateway")

# Start web-console
Write-Host "Starting typescript/web-console (port 3000)..." -ForegroundColor Cyan
$jobWeb = Start-Job -ScriptBlock {
    param($dir)
    Set-Location $dir
    npm run dev
} -ArgumentList (Join-Path $ROOT "typescript" "web-console")

Write-Host ""
Write-Host "All services started. Press any key to stop all..." -ForegroundColor Green
Write-Host "  rust/core-runtime    : port 50051"
Write-Host "  python/ai-service   : port 50052"
Write-Host "  go/api-gateway      : port 8080"
Write-Host "  typescript/web-console : port 3000"

$null = $Host.UI.RawUI.ReadKey("NoEcho,IncludeKeyDown")

Write-Host "Stopping all services..." -ForegroundColor Yellow
$jobCore | Stop-Job | Remove-Job
$jobAi | Stop-Job | Remove-Job
$jobGateway | Stop-Job | Remove-Job
$jobWeb | Stop-Job | Remove-Job
Write-Host "All services stopped." -ForegroundColor Green
