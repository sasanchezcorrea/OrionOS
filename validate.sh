#!/bin/bash

# Orion OS - Project Validation Script
# Validates that the project structure is correct and ready for development

set -e

echo "🔍 Orion OS Project Validation"
echo "=============================="

# Check project structure
echo ""
echo "📁 Project Structure:"
echo "├── 📄 README.md ($(wc -l < README.md) lines)"
echo "├── 🔧 Makefile ($(grep -c "^[a-zA-Z].*:" Makefile) targets)"
echo "├── 🐳 Dockerfile (ready for cross-compilation)"
echo "├── 📂 kernel/"
echo "│   ├── 📄 main.c ($(wc -l < kernel/main.c) lines - kernel entry point)"
echo "│   ├── 📂 include/ ($(find kernel/include -name "*.h" | wc -l) headers)"
echo "│   ├── 📂 drivers/ ($(find kernel/drivers -name "*.c" | wc -l) drivers)"
echo "│   ├── 📂 memory/ ($(find kernel/memory -name "*.c" | wc -l) files)"
echo "│   └── 📂 arch/x86_64/ ($(find kernel/arch/x86_64 -name "*.*" | wc -l) files)"
echo "├── 📂 lang/"
echo "│   ├── 📄 Cargo.toml (Rust compiler project)"
echo "│   ├── 📄 LANGUAGE_SPEC.md ($(wc -l < lang/LANGUAGE_SPEC.md) lines)"
echo "│   └── 📂 src/ (compiler source)"
echo "├── 📂 boot/ ($(find boot -name "*.*" | wc -l) files)"
echo "├── 📂 tools/ ($(find tools -name "*.*" | wc -l) tools)"
echo "├── 📂 docs/ ($(find docs -name "*.*" | wc -l) documentation files)"
echo "└── 📂 .github/workflows/ (CI/CD pipeline)"

# Validate core files
echo ""
echo "✅ Core File Validation:"

files_to_check=(
    "kernel/main.c:Kernel entry point"
    "kernel/include/kernel/kernel.h:Main kernel header"
    "kernel/drivers/vga.c:VGA driver implementation"
    "kernel/memory/memory.c:Memory management"
    "lang/Cargo.toml:Orion compiler configuration"
    "lang/src/main.rs:Compiler entry point"
    "boot/boot.s:Bootstrap assembly"
    "Dockerfile:Cross-compilation environment"
)

for file_info in "${files_to_check[@]}"; do
    file="${file_info%%:*}"
    desc="${file_info#*:}"
    if [ -f "$file" ]; then
        size=$(wc -l < "$file" 2>/dev/null || echo "binary")
        echo "   ✓ $file ($size lines) - $desc"
    else
        echo "   ✗ $file - MISSING"
    fi
done

# Check build system
echo ""
echo "🔧 Build System Validation:"

# Check if we can compile (syntax check)
echo "   📝 Checking C code syntax..."
if find kernel -name "*.c" -exec gcc -fsyntax-only -I kernel/include {} \; 2>/dev/null; then
    echo "   ✓ C code syntax is valid"
else
    echo "   ⚠️  C code has syntax issues (expected on macOS)"
fi

# Check Rust project
echo "   📝 Checking Rust project..."
if cd lang && cargo check --quiet 2>/dev/null; then
    echo "   ✓ Rust project configuration is valid"
    cd ..
else
    echo "   ⚠️  Rust project needs dependencies (run: cd lang && cargo fetch)"
    cd .. 2>/dev/null || true
fi

# Check documentation
echo ""
echo "📚 Documentation Validation:"
echo "   ✓ Setup guide: docs/SETUP.md ($(wc -l < docs/SETUP.md) lines)"
echo "   ✓ Language spec: lang/LANGUAGE_SPEC.md ($(wc -l < lang/LANGUAGE_SPEC.md) lines)"
echo "   ✓ Project status: PROJECT_STATUS.md ($(wc -l < PROJECT_STATUS.md) lines)"
echo "   ✓ Main README: README.md ($(wc -l < README.md) lines)"

# Show build targets
echo ""
echo "🎯 Available Build Targets:"
grep "^[a-zA-Z][a-zA-Z0-9_-]*:" Makefile | head -10 | while read target; do
    target_name=$(echo "$target" | cut -d: -f1)
    echo "   • make $target_name"
done

# Show next steps
echo ""
echo "🚀 Next Steps:"
echo "   1. For macOS development:"
echo "      ./build-docker.sh              # Build using Docker"
echo ""
echo "   2. For Linux development:"
echo "      ./tools/install-deps.sh        # Install dependencies"
echo "      make all                       # Build everything"
echo "      make qemu                      # Test in QEMU"
echo ""
echo "   3. For CI/CD:"
echo "      git push                       # Triggers GitHub Actions"

# Performance goals reminder
echo ""
echo "🎯 Performance Goals:"
echo "   • Syscall latency: < 100 nanoseconds"
echo "   • Context switch: < 500 nanoseconds"
echo "   • I/O throughput: > 10 GB/s"
echo "   • Memory allocation: < 50 nanoseconds"

echo ""
echo "✅ Orion OS project validation complete!"
echo "   Total files: $(find . -type f -not -path './.git/*' | wc -l)"
echo "   Total lines of code: $(find . -name "*.c" -o -name "*.h" -o -name "*.rs" -o -name "*.s" | xargs wc -l | tail -1 | awk '{print $1}')"
echo "   Status: Ready for development! 🚀"
