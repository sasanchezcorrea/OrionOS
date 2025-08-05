# Orion OS Development Setup Guide

This guide will help you set up the development environment for Orion OS.

## Prerequisites

### System Requirements

- **Operating System**: Linux (Ubuntu 20.04+ recommended) or macOS (10.15+)
- **Architecture**: x86_64 (ARM64 support coming later)
- **Memory**: At least 4GB RAM (8GB recommended)
- **Storage**: At least 10GB free space

### Required Tools

#### Core Development Tools

1. **LLVM/Clang 17+**
   ```bash
   # Ubuntu/Debian
   sudo apt-get install clang-17 llvm-17 lld-17
   
   # macOS (Homebrew)
   brew install llvm
   
   # Add to PATH
   export PATH="/usr/local/opt/llvm/bin:$PATH"
   ```

2. **Rust Toolchain**
   ```bash
   curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh
   rustup target add x86_64-unknown-none-elf
   ```

3. **Build Tools**
   ```bash
   # Ubuntu/Debian
   sudo apt-get install build-essential make cmake ninja-build
   
   # macOS
   xcode-select --install
   brew install cmake ninja
   ```

4. **QEMU for Testing**
   ```bash
   # Ubuntu/Debian
   sudo apt-get install qemu-system-x86-64
   
   # macOS
   brew install qemu
   ```

#### Optional Tools

1. **GDB for Debugging**
   ```bash
   # Ubuntu/Debian
   sudo apt-get install gdb
   
   # macOS
   brew install gdb
   ```

2. **Hexdump/objdump for Analysis**
   ```bash
   # Usually included with binutils
   sudo apt-get install binutils
   ```

## Quick Start

1. **Clone the repository**
   ```bash
   git clone <repository-url>
   cd orion_os
   ```

2. **Install dependencies**
   ```bash
   make install
   ```

3. **Build the kernel**
   ```bash
   make kernel
   ```

4. **Build the Orion compiler**
   ```bash
   make compiler
   ```

5. **Run in QEMU**
   ```bash
   make qemu
   ```

## Development Workflow

### Building Components

```bash
# Build everything
make all

# Build only the kernel
make kernel

# Build only the compiler
make compiler

# Build with debug symbols
make BUILD_TYPE=debug

# Build for different architecture (future)
make ARCH=aarch64
```

### Testing

```bash
# Run unit tests
make test

# Run integration tests
make test-integration

# Run benchmarks
make benchmark

# Run in QEMU with debugging
make qemu-debug
```

### Code Quality

```bash
# Format code
make format

# Run linter
make lint

# Check for memory leaks (when available)
make check-memory
```

## IDE Setup

### VS Code

1. Install recommended extensions:
   - C/C++ Extension Pack
   - Rust Extension Pack
   - LLVM Extension

2. Configure workspace settings:
   ```json
   {
     "C_Cpp.default.compilerPath": "/usr/local/opt/llvm/bin/clang",
     "C_Cpp.default.cStandard": "c17",
     "C_Cpp.default.cppStandard": "c++20",
     "C_Cpp.default.includePath": [
       "${workspaceFolder}/kernel/include"
     ]
   }
   ```

### CLion

1. Open the project
2. Configure toolchain to use LLVM/Clang
3. Set up run configurations for QEMU

## Debugging

### QEMU + GDB

1. Start QEMU with debugging:
   ```bash
   make qemu-debug
   ```

2. In another terminal, connect GDB:
   ```bash
   gdb build/x86_64/debug/kernel.bin
   (gdb) target remote :1234
   (gdb) break kernel_main
   (gdb) continue
   ```

### Serial Output

QEMU redirects serial output to stdout, which is useful for kernel debugging:

```c
// In kernel code
serial_puts("Debug message\n");
```

## Common Issues

### Build Failures

1. **LLVM not found**
   - Make sure LLVM is installed and in PATH
   - Check `LLVM_PREFIX` in Makefile

2. **Rust target not installed**
   ```bash
   rustup target add x86_64-unknown-none-elf
   ```

3. **Permission denied with QEMU**
   - On Linux, add user to kvm group:
     ```bash
     sudo usermod -a -G kvm $USER
     ```

### Runtime Issues

1. **Kernel panic on boot**
   - Check multiboot header alignment
   - Verify memory layout in linker script

2. **No output in QEMU**
   - Ensure VGA driver is properly initialized
   - Check serial output configuration

## Contributing

1. **Code Style**
   - Use `make format` before committing
   - Follow the existing code style
   - Add comprehensive comments

2. **Testing**
   - Write tests for new features
   - Ensure all tests pass before submitting

3. **Documentation**
   - Update documentation for new features
   - Add examples where appropriate

## Performance Optimization

### Build Optimization

```bash
# Release build with maximum optimization
make BUILD_TYPE=release

# Profile-guided optimization (future)
make BUILD_TYPE=pgo
```

### Profiling

```bash
# Profile kernel performance
make profile

# Analyze performance bottlenecks
make analyze-performance
```

## Troubleshooting

### Getting Help

1. Check the documentation in `docs/`
2. Look at existing issues in the repository
3. Ask questions in the development chat
4. Submit detailed bug reports

### Useful Commands

```bash
# Clean build artifacts
make clean

# Show build configuration
make config

# Generate compile_commands.json for IDE
make compile_commands

# Check kernel size
make size-report
```

## Next Steps

Once you have the development environment set up:

1. Read the [Architecture Guide](ARCHITECTURE.md)
2. Study the [Orion Language Specification](lang/LANGUAGE_SPEC.md)
3. Try the [Tutorial](TUTORIAL.md)
4. Explore the [Examples](examples/)

## Resources

- [LLVM Documentation](https://llvm.org/docs/)
- [Rust Book](https://doc.rust-lang.org/book/)
- [OSDev Wiki](https://wiki.osdev.org/)
- [x86_64 Architecture Reference](https://www.intel.com/content/www/us/en/architecture-and-technology/64-ia-32-architectures-software-developer-vol-1-manual.html)
