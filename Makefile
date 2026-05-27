.PHONY: all build-compute build-proto build-core build-ai build-gateway build-web test-compute test-core test-ai test-gateway test-web test-all dev clean

all: build-compute build-core build-ai build-gateway build-web

# --- C Library ---
build-compute:
	cd c && cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build

test-compute:
	cd c && cmake -B build && cmake --build build && ctest --test-dir build --output-on-failure

# --- Proto ---
build-proto:
	./scripts/gen-proto.sh

# --- Rust Core Runtime ---
build-core:
	cd rust/core-runtime && cargo build --release

test-core:
	cd rust/core-runtime && cargo test

# --- Python AI Service ---
build-ai:
	cd python/ai-service && pip install -e .

test-ai:
	cd python/ai-service && python -m pytest

# --- Go API Gateway ---
build-gateway:
	cd go/api-gateway && go build ./cmd/polylink

test-gateway:
	cd go/api-gateway && go test ./...

# --- TypeScript Web Console ---
build-web:
	cd typescript/web-console && npm ci && npm run build

# --- Meta ---
dev:
	./scripts/dev.sh

test-all: test-compute test-core test-ai test-gateway

clean:
	rm -rf c/build
	cd rust/core-runtime && cargo clean
	rm -rf go/api-gateway/internal/pb
	rm -rf python/ai-service/src/polylink_ai/pb
	rm -rf typescript/web-console/node_modules typescript/web-console/dist
