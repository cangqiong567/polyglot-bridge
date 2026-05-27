# Contributing to PolyLink

## Prerequisites

| Tool | Version | Purpose |
|------|---------|---------|
| CMake | ≥ 3.10 | C library build |
| C compiler | C11 | c (C library) |
| Rust/Cargo | ≥ 1.75 | rust/core-runtime |
| Go | ≥ 1.22 | go/api-gateway |
| Python | ≥ 3.11 | python/ai-service |
| Node.js | ≥ 20 | typescript/web-console |
| protoc | latest | Proto compilation |
| protoc-gen-go | latest | Go proto stubs |
| protoc-gen-go-grpc | latest | Go gRPC stubs |

## Development Workflow

### Quick Start (Full Build)

```bash
# Linux/macOS
make all

# Windows
.\scripts\build-all.ps1
```

### Start Development Environment

```bash
# Linux/macOS
make dev

# Windows
.\scripts\dev.ps1
```

This starts all four services:
- **rust/core-runtime** on port 50051
- **python/ai-service** on port 50052
- **go/api-gateway** on port 8080
- **typescript/web-console** on port 3000

### Run Tests

```bash
# All tests
make test-all

# Individual
make test-compute
make test-core
```

## Proto Changes

When modifying `.proto` files, regenerate stubs:

```bash
./scripts/gen-proto.sh    # Linux/macOS
./scripts/gen-proto.ps1   # Windows
```

**Note:** Rust proto compilation is handled automatically in `rust/core-runtime/build.rs`.

## Project Structure

```
PolyLink/
├── c/                   # C shared library (matrix, signal, image)
│   ├── include/compute/ # Public headers
│   ├── src/             # Implementation
│   └── tests/           # CTest unit tests
├── rust/
│   └── core-runtime/    # Rust gRPC server (FFI bridge)
│       ├── src/ffi/     # C FFI bindings + safe wrappers
│       └── src/server/  # gRPC service implementations
├── python/
│   └── ai-service/      # Python gRPC AI service
│       └── src/polylink_ai/ # Server + stub models
├── go/
│   └── api-gateway/     # Go REST→gRPC proxy
│       └── internal/    # Handlers, middleware, gRPC client
├── typescript/
│   └── web-console/     # TypeScript/React frontend
│       └── src/         # Pages, components, API client
├── cpp/                 # C++17 wrappers around C library
├── java/
│   └── analytics/       # Java gRPC analytics service
├── proto/               # Protobuf contracts
│   └── polylink/        # Compute + AI + Analytics definitions
├── scripts/             # Build/dev/test scripts
└── docs/                # Documentation
```

## Design Guidelines

1. **Never import another service's source code** — use proto contracts only
2. **Stateless RPCs** — carry all data in each request
3. **Environment variables** for all configuration (no config files)
4. **Frontend types** are hand-written to match REST JSON (no proto compilation for web)
