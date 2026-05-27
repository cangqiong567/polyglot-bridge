# PolyLink — Multi-Language Polyglot Project

## Architecture

```
typescript/web-console → HTTP/REST
    → go/api-gateway → gRPC
        → rust/core-runtime ── FFI ──→ c (compute-primitives)
        │                   └── gRPC ──→ python/ai-service
        │                               → java/analytics
        │
        └── cpp (C++ wrappers around C library)
```

## Key Principles

- **No cross-service source imports** — services communicate only via protobuf contracts
- **Each service independently buildable** — own build system, own dependencies
- **Proto/ is the single source of truth** — all service contracts defined in `proto/polylink/`
- **Environment variables for config** — 12-factor app style (CORE_RUNTIME_ADDR, AI_SERVICE_PORT, etc.)

## Build Order

1. `c/` (C) — cmake
2. `proto/` — protobuf definitions (no build needed, used by gen-proto)
3. `rust/core-runtime/` (Rust) — cargo (depends on proto + c)
4. `python/ai-service/` (Python) — pip install (depends on proto)
5. `go/api-gateway/` (Go) — go build (depends on proto)
6. `typescript/web-console/` (TypeScript) — npm build
7. `cpp/` (C++) — cmake (depends on c)
8. `java/analytics/` (Java) — mvn compile (depends on proto)

## Quick Start

```bash
# Build everything
make all

# Or build individual components
make build-compute build-core

# Run all tests
make test-all

# Start dev environment
make dev
```

## Services

| Service | Language | Path | Port | Description |
|---------|----------|------|------|-------------|
| c | C | `c/` | — | Shared library (matrix, signal, image ops) |
| rust/core-runtime | Rust | `rust/core-runtime/` | 50051 | gRPC compute orchestrator |
| python/ai-service | Python | `python/ai-service/` | 50052 | gRPC AI inference |
| java/analytics | Java | `java/analytics/` | 50053 | gRPC analytics (stats, correlation) |
| go/api-gateway | Go | `go/api-gateway/` | 8080 | REST → gRPC proxy |
| typescript/web-console | TypeScript | `typescript/web-console/` | 3000 | React frontend |
| cpp | C++17 | `cpp/` | — | Header-only C++ wrappers (templates, RAII) |

## Compute Features

| Domain | Operations | C | Rust | Go | TS | C++ | Java |
|--------|-----------|:-:|:----:|:--:|:--:|:---:|:----:|
| Matrix | create, destroy, mul, add, sub | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| Matrix | transpose, fill | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| Matrix | trace, determinant, inverse | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ |
| Matrix | hadamard (element-wise) | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| Signal | create, destroy, lowpass, highpass | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| Signal | generate sine | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| Signal | FFT, bandpass, moving average | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| Signal | convolve | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| Image | create, destroy, resize, conv2d | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| Image | threshold, histogram equalize | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| Image | flip, rotate, adjust brightness | ✓ | ✓ | ✓ | ✓ | ✓ | — |
| Analytics | matrix stats, signal stats | — | — | — | — | — | ✓ |
| Analytics | Pearson correlation | — | — | — | — | — | ✓ |
| AI | image classification | — | — | ✓ | ✓ | — | — |
| AI | signal analysis | — | — | ✓ | ✓ | — | — |

## Language Demos (for PPT)

Each language module demonstrates a distinct paradigm:
- **C** (`c/`) — procedural, manual memory management, out-parameter error patterns
- **C++** (`cpp/`) — templates, operator overloading, RAII, builder pattern, method chaining
- **Rust** (`rust/core-runtime/`) — ownership/borrowing, trait-based error conversion, tonic gRPC
- **Go** (`go/api-gateway/`) — goroutines, interfaces, ServeMux routing, REST↔gRPC translation
- **Java** (`java/analytics/`) — JVM gRPC, builder pattern, Streams API, POJO model, Maven
- **Python** (`python/ai-service/`) — asyncio, dynamic dispatch, ML serving patterns
- **TypeScript** (`typescript/web-console/`) — React hooks, canvas rendering, async/await API client

## Proto Regeneration

After changing `.proto` files, regenerate stubs:

```bash
./scripts/gen-proto.sh    # Linux/macOS
./scripts/gen-proto.ps1   # Windows
```

Note: Rust handles proto compilation in `rust/core-runtime/build.rs` automatically.
