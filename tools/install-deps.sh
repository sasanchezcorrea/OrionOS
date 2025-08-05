#!/bin/bash

# Orion OS Dependency Installation Script
# Installs all required dependencies for building Orion OS

set -e

echo "Installing Orion OS dependencies..."

# Detect operating system
OS="$(uname -s)"
case "${OS}" in
    Linux*)     MACHINE=Linux;;
    Darwin*)    MACHINE=Mac;;
    *)          MACHINE="UNKNOWN:${OS}"
esac

echo "Detected OS: ${MACHINE}"

# Install dependencies based on OS
case "${MACHINE}" in
    Linux)
        echo "Installing dependencies for Linux..."
        
        # Update package manager
        sudo apt-get update
        
        # Install build tools
        sudo apt-get install -y \
            build-essential \
            make \
            cmake \
            ninja-build \
            git \
            curl \
            wget
        
        # Install LLVM/Clang
        wget -O - https://apt.llvm.org/llvm-snapshot.gpg.key | sudo apt-key add -
        echo "deb http://apt.llvm.org/$(lsb_release -cs)/ llvm-toolchain-$(lsb_release -cs)-17 main" | sudo tee /etc/apt/sources.list.d/llvm.list
        sudo apt-get update
        sudo apt-get install -y \
            clang-17 \
            llvm-17 \
            lld-17 \
            llvm-17-dev \
            libllvm17
        
        # Create symlinks
        sudo ln -sf /usr/bin/clang-17 /usr/bin/clang
        sudo ln -sf /usr/bin/clang++-17 /usr/bin/clang++
        sudo ln -sf /usr/bin/lld-17 /usr/bin/lld
        
        # Install QEMU
        sudo apt-get install -y qemu-system-x86-64
        
        # Install debugging tools
        sudo apt-get install -y gdb binutils
        
        echo "LLVM_PREFIX=/usr" >> ~/.bashrc
        ;;
        
    Mac)
        echo "Installing dependencies for macOS..."
        
        # Check if Homebrew is installed
        if ! command -v brew &> /dev/null; then
            echo "Installing Homebrew..."
            /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
        fi
        
        # Install build tools
        brew install \
            llvm \
            cmake \
            ninja \
            qemu \
            gdb
        
        # Add LLVM to PATH
        echo 'export PATH="/usr/local/opt/llvm/bin:$PATH"' >> ~/.zshrc
        echo 'export LLVM_PREFIX=/usr/local/opt/llvm' >> ~/.zshrc
        
        # Install Xcode command line tools
        xcode-select --install || true
        ;;
        
    *)
        echo "Unsupported operating system: ${MACHINE}"
        exit 1
        ;;
esac

# Install Rust
if ! command -v rustc &> /dev/null; then
    echo "Installing Rust..."
    curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh -s -- -y
    source ~/.cargo/env
fi

# Install Rust targets
echo "Installing Rust targets..."
rustup target add x86_64-unknown-none-elf
rustup target add x86_64-unknown-linux-gnu

# Install Rust tools
echo "Installing Rust tools..."
cargo install \
    cbindgen \
    cargo-watch \
    cargo-edit \
    cargo-audit

# Verify installations
echo "Verifying installations..."

# Check Clang
if command -v clang &> /dev/null; then
    echo "✓ Clang: $(clang --version | head -n1)"
else
    echo "✗ Clang not found"
    exit 1
fi

# Check LLVM
if command -v llvm-config &> /dev/null; then
    echo "✓ LLVM: $(llvm-config --version)"
else
    echo "✗ LLVM not found"
    exit 1
fi

# Check Rust
if command -v rustc &> /dev/null; then
    echo "✓ Rust: $(rustc --version)"
else
    echo "✗ Rust not found"
    exit 1
fi

# Check QEMU
if command -v qemu-system-x86_64 &> /dev/null; then
    echo "✓ QEMU: $(qemu-system-x86_64 --version | head -n1)"
else
    echo "✗ QEMU not found"
    exit 1
fi

echo ""
echo "All dependencies installed successfully!"
echo ""
echo "Next steps:"
echo "1. Reload your shell or run: source ~/.bashrc (Linux) or source ~/.zshrc (Mac)"
echo "2. Build the project: make all"
echo "3. Run in QEMU: make qemu"
echo ""
echo "For more information, see docs/SETUP.md"
