#!/bin/bash

# Orion OS - Docker Build Script
# Build the kernel using Docker for cross-platform compatibility

set -e

echo "🚀 Building Orion OS in Docker container..."

# Build Docker image
echo "📦 Building Docker image..."
docker build -t orion-os-build .

# Run the build
echo "🔨 Building kernel..."
docker run --rm -v "$(pwd)":/orion_os orion-os-build make kernel

# Check if build succeeded
if [ -f "build/x86_64/debug/kernel.bin" ]; then
    echo "✅ Kernel build successful!"
    echo "📊 Kernel size: $(ls -lh build/x86_64/debug/kernel.bin | awk '{print $5}')"
else
    echo "❌ Kernel build failed!"
    exit 1
fi

# Test with QEMU if available
if command -v qemu-system-x86_64 &> /dev/null; then
    echo "🖥️  Testing kernel with QEMU..."
    docker run --rm -v "$(pwd)":/orion_os orion-os-build make qemu-test
else
    echo "⚠️  QEMU not available, skipping test"
fi

echo "🎉 Orion OS build complete!"
