#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
PROTO_DIR="$ROOT/proto"

echo "=== Generating Go protobuf stubs ==="
GO_PB_DIR="$ROOT/go/api-gateway/internal/pb"
mkdir -p "$GO_PB_DIR/polylink/compute/v1"
mkdir -p "$GO_PB_DIR/polylink/ai/v1"
mkdir -p "$GO_PB_DIR/polylink/analytics/v1"

protoc --proto_path="$PROTO_DIR" \
  --go_out="$GO_PB_DIR" --go_opt=paths=source_relative \
  --go-grpc_out="$GO_PB_DIR" --go-grpc_opt=paths=source_relative \
  "$PROTO_DIR/polylink/compute/v1/matrix.proto" \
  "$PROTO_DIR/polylink/compute/v1/signal.proto" \
  "$PROTO_DIR/polylink/compute/v1/image.proto" \
  "$PROTO_DIR/polylink/ai/v1/ai_service.proto" \
  "$PROTO_DIR/polylink/analytics/v1/analytics.proto"

echo "=== Generating Python protobuf stubs ==="
PY_PB_DIR="$ROOT/python/ai-service/src/polylink_ai/pb"
mkdir -p "$PY_PB_DIR"

python -m grpc_tools.protoc --proto_path="$PROTO_DIR" \
  --python_out="$PY_PB_DIR" --grpc_python_out="$PY_PB_DIR" \
  "$PROTO_DIR/polylink/compute/v1/matrix.proto" \
  "$PROTO_DIR/polylink/compute/v1/signal.proto" \
  "$PROTO_DIR/polylink/compute/v1/image.proto" \
  "$PROTO_DIR/polylink/ai/v1/ai_service.proto"

echo "=== Proto generation complete ==="
