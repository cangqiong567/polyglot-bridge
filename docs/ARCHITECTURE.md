# PolyLink Architecture

## Overview

PolyLink is a multi-language polyglot compute platform. Each service is implemented in the language best suited to its role, and they communicate through well-defined protobuf contracts. The project spans 7 programming languages across 3 paradigms (procedural, OOP, functional).

## System Architecture

```
typescript/web-console (React)
    │  HTTP/REST (JSON)
    ▼
go/api-gateway (Go)
    │  gRPC (protobuf)
    ▼
rust/core-runtime (Rust)  ◄─────►  python/ai-service via gRPC
    │                     │   ◄─────►  java/analytics via gRPC
    │ FFI (C ABI)         │              │
    ▼                     │ stub ML      │ stats, correlation
c (C shared library)     │ models       │
    │                     └──────────────┘
    │ C++ wrappers (header-only, RAII)
    ▼
cpp (C++17 templates)
```

## Core Principles

### 1. Decoupling via Protobuf Contracts

- All inter-service communication uses protobuf messages defined in `proto/polylink/`
- No service directly imports another service's source code
- Each service generates its own stubs from the canonical `.proto` files

### 2. Independent Buildability

Each service has its own build system and dependency management:

| Service | Language | Directory | Build System |
|---------|----------|-----------|-------------|
| c | C11 | `c/` | CMake |
| cpp | C++17 | `cpp/` | CMake |
| rust/core-runtime | Rust 2021 | `rust/core-runtime/` | Cargo |
| python/ai-service | Python ≥3.11 | `python/ai-service/` | hatchling/pip |
| java/analytics | Java 17 | `java/analytics/` | Maven |
| go/api-gateway | Go 1.22 | `go/api-gateway/` | Go modules |
| typescript/web-console | TypeScript 5.7 | `typescript/web-console/` | Vite/npm |

### 3. Stateless Compute RPCs

All compute RPCs carry full data in request and response (no server-side resource IDs). This keeps the Rust runtime stateless and eliminates resource cleanup logic.

### 4. Environment Variable Configuration

Following 12-factor app principles:

| Variable | Default | Used By |
|----------|---------|---------|
| CORE_RUNTIME_ADDR | [::1]:50051 | rust/core-runtime, go/api-gateway |
| AI_SERVICE_PORT | 50052 | python/ai-service |
| AI_SERVICE_ADDR | [::1]:50052 | rust/core-runtime |
| ANALYTICS_SERVICE_PORT | 50053 | java/analytics |
| ANALYTICS_SERVICE_ADDR | [::1]:50053 | rust/core-runtime (optional) |
| API_GATEWAY_ADDR | :8080 | go/api-gateway |

## Data Flow

1. User interacts with **typescript/web-console** (React SPA)
2. **typescript/web-console** sends HTTP/REST JSON requests to **go/api-gateway**
3. **go/api-gateway** translates REST → gRPC and forwards to **rust/core-runtime**
4. **rust/core-runtime** performs computation via FFI to **c** (C shared library)
5. For AI operations, **rust/core-runtime** forwards to **python/ai-service** via gRPC
6. For analytics operations, **java/analytics** serves as standalone gRPC service
7. Results flow back through the chain

## Build Dependencies

```
c (C) ───────────────────────────────────┐
                                          ├── rust/core-runtime ── go/api-gateway ── typescript/web-console
proto/ ───────────────────────────────────┘         │
                  ┌──────────────────────────────────┤
                  ▼                                  ▼
        java/analytics                        python/ai-service

cpp ── depends on c only
```

## Proto Packages

- `polylink.compute.v1` — Matrix, Signal, Image compute services (12 RPCs)
- `polylink.ai.v1` — AI inference service (image classification, signal analysis)
- `polylink.analytics.v1` — Analytics service (statistics, correlation)

## Module Deep-Dive

### c (C — `c/`)
- Shared library (.dll/.so) implementing all compute kernels
- Out-parameter error pattern: functions return `pl_error_t`, output via pointer
- Caller allocates, callee fills; explicit `_destroy()` calls
- Matrix: naive O(n³) multiply, LU decomposition for determinant, Gauss-Jordan for inverse
- Signal: 1-pole IIR filters, Cooley-Tukey radix-2 FFT
- Image: bilinear resize, convolution, CDF-based histogram equalization

### cpp (C++17 — `cpp/`)
- Header-only wrappers around the C library
- `Matrix<T>` class template with `operator+`, `operator-`, `operator*`
- `Signal` class with fluent API (method chaining: `s.generateSine().lowPass()`)
- `Image` class with `ImageBuilder` pattern
- RAII via constructors/destructors (no manual `_destroy`)
- `std::vector<std::complex<float>>` interop for FFT results

### rust/core-runtime (Rust — `rust/core-runtime/`)
- gRPC server with tonic framework
- FFI bridge to C library via `extern "C"` declarations
- Safe wrappers in `ffi/` module convert C errors to Rust `Result`
- gRPC handlers in `server/` module convert Rust errors to tonic `Status`

### java/analytics (Java — `java/analytics/`)
- Standalone gRPC server on port 50053
- `StatisticsService` uses Java Streams API for functional data analysis
- `CorrelationService` computes Pearson r with interpretation
- `ReportingService` uses Java text blocks for formatted output
- Builder pattern for POJO model classes

### go/api-gateway (Go — `go/api-gateway/`)
- Go 1.22 `http.NewServeMux` with method-based routing
- Each handler: decode JSON → convert to protobuf → gRPC call → encode JSON
- CORS, rate limiting, and logging middleware

### typescript/web-console (TypeScript/React — `typescript/web-console/`)
- Canvas-based visualization (MatrixViewer, SignalPlot, ImageViewer)
- OffscreenCanvas for image rendering
- Type-safe API client with typed interfaces

## Code Examples (for PPT)

### C++ — Templates + Operator Overloading + RAII
```cpp
Matrix<float> result = (a * b).inverse();
float d = result.determinant();

Signal s(1000, 44100);
s.generateSine(440.0f).lowPass(500.0f);  // fluent API

auto img = ImageBuilder().size(256, 256).fill(0.5f).set(128,128,1.0f).build();
```

### Java — Streams API + Builder Pattern
```java
double variance = Arrays.stream(data)
    .map(v -> (v - mean) * (v - mean))
    .average().orElse(0);

MatrixStats stats = new MatrixStats.Builder()
    .rows(3).cols(3).mean(4.5).stddev(2.1).build();
```
