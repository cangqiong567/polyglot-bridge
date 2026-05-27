param()

$ROOT = Split-Path -Parent (Split-Path -Parent $PSCommandPath)
$PROTO_DIR = Join-Path $ROOT "proto"

Write-Host "=== Generating Go protobuf stubs ==="
$GO_PB_DIR = Join-Path $ROOT "go" "api-gateway" "internal" "pb"
New-Item -ItemType Directory -Force -Path (Join-Path $GO_PB_DIR "polylink/compute/v1") | Out-Null
New-Item -ItemType Directory -Force -Path (Join-Path $GO_PB_DIR "polylink/ai/v1") | Out-Null
New-Item -ItemType Directory -Force -Path (Join-Path $GO_PB_DIR "polylink/analytics/v1") | Out-Null

protoc --proto_path="$PROTO_DIR" `
  --go_out="$GO_PB_DIR" --go_opt=paths=source_relative `
  --go-grpc_out="$GO_PB_DIR" --go-grpc_opt=paths=source_relative `
  "$PROTO_DIR/polylink/compute/v1/matrix.proto" `
  "$PROTO_DIR/polylink/compute/v1/signal.proto" `
  "$PROTO_DIR/polylink/compute/v1/image.proto" `
  "$PROTO_DIR/polylink/ai/v1/ai_service.proto" `
  "$PROTO_DIR/polylink/analytics/v1/analytics.proto"

Write-Host "=== Generating Python protobuf stubs ==="
$PY_PB_DIR = Join-Path $ROOT "python" "ai-service" "src" "polylink_ai" "pb"
New-Item -ItemType Directory -Force -Path $PY_PB_DIR | Out-Null

python -m grpc_tools.protoc --proto_path="$PROTO_DIR" `
  --python_out="$PY_PB_DIR" --grpc_python_out="$PY_PB_DIR" `
  "$PROTO_DIR/polylink/compute/v1/matrix.proto" `
  "$PROTO_DIR/polylink/compute/v1/signal.proto" `
  "$PROTO_DIR/polylink/compute/v1/image.proto" `
  "$PROTO_DIR/polylink/ai/v1/ai_service.proto"

Write-Host "=== Proto generation complete ==="
