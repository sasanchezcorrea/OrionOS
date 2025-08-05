# Orion Language Compiler Build System

BUILD_DIR ?= ../build
TARGET_DIR = $(BUILD_DIR)/lang
COMPILER_NAME = orion-compiler

# Rust configuration for the compiler - Use native macOS target
RUST_TARGET = aarch64-apple-darwin
RUST_FEATURES = cranelift-backend

# Source files
RUST_SOURCES = $(shell find src -name "*.rs")

# Tools
RUSTC = rustc
CARGO = cargo

# Flags
RUSTFLAGS = -C opt-level=3 -C target-cpu=native

.PHONY: all clean test

all: $(BUILD_DIR)/$(COMPILER_NAME)

$(BUILD_DIR)/$(COMPILER_NAME): $(RUST_SOURCES) Cargo.toml
	@mkdir -p $(TARGET_DIR)
	@echo "Building Orion language compiler..."
	RUSTFLAGS="$(RUSTFLAGS)" $(CARGO) build --release --target $(RUST_TARGET) --features $(RUST_FEATURES)
	@cp target/$(RUST_TARGET)/release/$(COMPILER_NAME) $(BUILD_DIR)/$(COMPILER_NAME)

test:
	@echo "Running Orion compiler tests..."
	$(CARGO) test --features $(RUST_FEATURES)

clean:
	$(CARGO) clean
	rm -rf $(TARGET_DIR)

install:
	@echo "Installing Orion compiler dependencies..."
	rustup target add $(RUST_TARGET)
	cargo install --force cbindgen

format:
	cargo fmt

lint:
	cargo clippy -- -D warnings

.PHONY: all clean test install format lint
