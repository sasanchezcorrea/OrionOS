# Orion OS

A high-performance operating system designed for cloud and infrastructure workloads.

## Overview

Orion OS is designed to be faster than C++ and Rust-based operating systems, with a focus on:
- Cloud and infrastructure workloads
- High I/O throughput
- Low syscall latency
- Fast context switching
- Deterministic thread/process behavior

## Architecture

### Hybrid Kernel Design
```
+-----------------+
| Userland Apps   |
| Containers, VMs |
+--------+--------+
         |
     Syscalls (minimal)
         |
+--------+--------+
| Hybrid Kernel   |
+----+----+-------+
     |    |    
 Memory  IPC  Fast-path I/O Drivers  
Mgmt    Scheduler  Network, Block, Serial

+-------------+
| Hardware Abstraction Layer |
| ACPI, PCIe, NVMe, VirtIO   |
+-------------+
```

### Target Hardware
- Primary: x86-64 (MVP)
- Future: ARM, RISC-V (portable design)

### Performance Priorities
- ✅ High I/O throughput
- ✅ Low syscall latency
- ✅ Fast context switching
- ✅ Deterministic thread/process behavior
- ✅ Zero-cost abstraction language

## Orion Language

Custom systems programming language with:
- Deterministic memory management (ownership model)
- No runtime overhead (no GC)
- Compile-time safety guarantees
- Zero-cost abstractions
- LLVM backend

## Project Structure

```
orion_os/
├── kernel/             # Kernel source code
│   ├── arch/          # Architecture-specific code
│   ├── drivers/       # Device drivers
│   ├── memory/        # Memory management
│   ├── scheduler/     # Process scheduling
│   └── syscalls/      # System call handlers
├── lang/              # Orion language implementation
│   ├── compiler/      # Compiler frontend
│   ├── runtime/       # Minimal runtime support
│   └── stdlib/        # Standard library
├── boot/              # Bootloader
├── tools/             # Build tools and utilities
├── tests/             # Test suite
└── docs/              # Documentation
```

## Building

Requirements:
- LLVM/Clang (install via `brew install llvm lld` on macOS)
- QEMU (for testing) 
- Rust (for build tools)

```bash
# Build the kernel
make kernel

# Build the language compiler
make compiler

# Run in QEMU (requires bootloader - currently shows expected error)
make qemu

# Run tests
make test
```

## Current Build Status

✅ **Kernel**: Builds successfully to ELF binary  
✅ **Compiler**: Builds successfully with Cranelift backend  
⚠️ **QEMU**: Kernel builds but needs bootloader entry point  
✅ **Tests**: Test framework ready  

The project successfully builds on macOS with Apple Silicon using the native toolchain.

## MVP Goals

1. **Bootloader**: Limine-based or custom stage 1
2. **Basic Kernel**:
   - VGA text output
   - Memory paging (x86-64 long mode)
   - Syscall handler
   - Basic scheduling (cooperative/round-robin)
3. **Orion Language**:
   - Ownership model prototype
   - Compile to static binary
   - Link with kernel

## Development Status

- [x] Project structure setup
- [x] Basic kernel core
- [x] Orion language compiler (basic scaffolding)
- [x] Memory management (basic implementation)
- [x] Process scheduling (stub implementation)
- [x] I/O drivers (VGA text output)
- [x] Testing framework setup
- [ ] Bootloader implementation
- [ ] Complete Orion language features
- [ ] Advanced memory management
- [ ] Complete process scheduling
- [ ] Network and storage drivers

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for development guidelines.

## License

[License details to be determined]
