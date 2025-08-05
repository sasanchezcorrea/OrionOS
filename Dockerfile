# Use Ubuntu with LLVM for cross-compilation
FROM ubuntu:22.04

# Set environment variables
ENV DEBIAN_FRONTEND=noninteractive
ENV LLVM_VERSION=17

# Install dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    ninja-build \
    curl \
    wget \
    git \
    qemu-system-x86-64 \
    && rm -rf /var/lib/apt/lists/*

# Install LLVM/Clang
RUN wget -O - https://apt.llvm.org/llvm-snapshot.gpg.key | apt-key add - && \
    echo "deb http://apt.llvm.org/jammy/ llvm-toolchain-jammy-${LLVM_VERSION} main" > /etc/apt/sources.list.d/llvm.list && \
    apt-get update && \
    apt-get install -y \
    clang-${LLVM_VERSION} \
    llvm-${LLVM_VERSION} \
    lld-${LLVM_VERSION} \
    llvm-${LLVM_VERSION}-dev \
    && rm -rf /var/lib/apt/lists/*

# Create symlinks
RUN ln -sf /usr/bin/clang-${LLVM_VERSION} /usr/bin/clang && \
    ln -sf /usr/bin/clang++-${LLVM_VERSION} /usr/bin/clang++ && \
    ln -sf /usr/bin/lld-${LLVM_VERSION} /usr/bin/lld && \
    ln -sf /usr/bin/llvm-ar-${LLVM_VERSION} /usr/bin/llvm-ar && \
    ln -sf /usr/bin/llvm-objcopy-${LLVM_VERSION} /usr/bin/llvm-objcopy && \
    ln -sf /usr/bin/llvm-objdump-${LLVM_VERSION} /usr/bin/llvm-objdump

# Install Rust
RUN curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh -s -- -y && \
    /root/.cargo/bin/rustup target add x86_64-unknown-none-elf

# Set PATH
ENV PATH="/root/.cargo/bin:/usr/bin:${PATH}"
ENV LLVM_PREFIX="/usr/bin"

# Create working directory
WORKDIR /orion_os

# Copy project files
COPY . .

# Set the default command
CMD ["make", "all"]
