# Orion OS Build System
# High-performance OS for cloud and infrastructure workloads

# Configuration
ARCH ?= x86_64
BUILD_TYPE ?= debug
BUILD_DIR = build
TARGET_DIR = $(BUILD_DIR)/$(ARCH)/$(BUILD_TYPE)

# Tools - Check for available LLVM tools
# Use Homebrew LLVM if available, otherwise fall back to system tools
ifneq (,$(wildcard /opt/homebrew/bin/clang))
    LLVM_PREFIX = /opt/homebrew/bin
    CC = $(LLVM_PREFIX)/clang
    CXX = $(LLVM_PREFIX)/clang++
    LD = $(LLVM_PREFIX)/ld.lld
    AR = $(LLVM_PREFIX)/llvm-ar
    OBJCOPY = $(LLVM_PREFIX)/llvm-objcopy
    OBJDUMP = $(LLVM_PREFIX)/llvm-objdump
else
    CC = /usr/bin/clang
    CXX = /usr/bin/clang++
    LD = /opt/homebrew/bin/ld.lld
    AR = /usr/bin/ar
    OBJCOPY = /usr/bin/objcopy
    OBJDUMP = /usr/bin/objdump
endif

# Orion compiler (will be built)
ORION_COMPILER = $(BUILD_DIR)/orion-compiler

# Flags
CFLAGS = -target $(ARCH)-unknown-none-elf -ffreestanding -fno-stack-protector \
         -fno-stack-check -fno-lto -fno-PIC -m64 -march=x86-64 -mabi=sysv \
         -mno-80387 -mno-mmx -mno-sse -mno-sse2 -mno-red-zone \
         -mcmodel=kernel -MMD -MP

CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti

LDFLAGS = -T kernel/arch/$(ARCH)/linker.ld -nostdlib -static

ifeq ($(BUILD_TYPE), debug)
    CFLAGS += -g -O0 -DDEBUG
    CXXFLAGS += -g -O0 -DDEBUG
else
    CFLAGS += -O2 -DNDEBUG
    CXXFLAGS += -O2 -DNDEBUG
endif

# Source files
KERNEL_SOURCES = $(shell find kernel -name "*.c" -o -name "*.cpp" -o -name "*.s")
KERNEL_OBJECTS = $(patsubst %.c,$(TARGET_DIR)/%.o,$(patsubst %.cpp,$(TARGET_DIR)/%.o,$(patsubst %.s,$(TARGET_DIR)/%.o,$(KERNEL_SOURCES))))

BOOT_SOURCES = $(shell find boot -name "*.c" -o -name "*.s")
BOOT_OBJECTS = $(patsubst %.c,$(TARGET_DIR)/%.o,$(patsubst %.s,$(TARGET_DIR)/%.o,$(BOOT_SOURCES)))

# Targets
.PHONY: all clean kernel compiler boot qemu test install

all: kernel compiler

# Kernel build
kernel: $(TARGET_DIR)/kernel.bin

$(TARGET_DIR)/kernel.bin: $(KERNEL_OBJECTS) $(BOOT_OBJECTS)
	@mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) -o $@ $^

# Generic object file compilation
$(TARGET_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I kernel/include -c $< -o $@

$(TARGET_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -I kernel/include -c $< -o $@

# Assembly compilation
$(TARGET_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Orion language compiler
compiler: $(ORION_COMPILER)

$(ORION_COMPILER):
	@echo "Building Orion language compiler..."
	@cd lang && $(MAKE) BUILD_DIR=../$(BUILD_DIR)

# Bootloader
boot: $(TARGET_DIR)/boot.bin

$(TARGET_DIR)/boot.bin: $(BOOT_OBJECTS)
	@mkdir -p $(dir $@)
	$(LD) -T boot/linker.ld -o $@ $^

# Create ISO image
iso: kernel boot
	@echo "Creating ISO image..."
	@mkdir -p $(TARGET_DIR)/iso/boot
	@cp $(TARGET_DIR)/kernel.bin $(TARGET_DIR)/iso/boot/
	@cp $(TARGET_DIR)/boot.bin $(TARGET_DIR)/iso/boot/
	@grub-mkrescue -o $(TARGET_DIR)/orion.iso $(TARGET_DIR)/iso

# QEMU testing
qemu: kernel
	@echo "Starting QEMU..."
	qemu-system-x86_64 -kernel $(TARGET_DIR)/kernel.bin -serial stdio -m 512M

qemu-debug: kernel
	@echo "Starting QEMU with debug..."
	qemu-system-x86_64 -kernel $(TARGET_DIR)/kernel.bin -serial stdio -m 512M -s -S

# Format checking
format-check:
	@echo "Checking code format..."
	@find kernel lang -name "*.c" -o -name "*.cpp" -o -name "*.h" -o -name "*.hpp" | xargs clang-format --dry-run --Werror

# QEMU test target
qemu-test:
	@echo "Running QEMU test..."
	qemu-system-x86_64 -kernel $(TARGET_DIR)/kernel.bin -serial stdio -m 512M -display none -no-reboot

# Test targets
test-unit:
	@echo "Running unit tests..."
	@echo "Unit tests not yet implemented"

test-integration:
	@echo "Running integration tests..."
	@echo "Integration tests not yet implemented"

# Static analysis
static-analysis:
	@echo "Running static analysis..."
	@echo "Static analysis not yet implemented"

# Additional targets
compile_commands:
	@echo "Generating compile_commands.json..."
	bear -- make kernel

size-report:
	@echo "Kernel size report:"
	@ls -lh $(TARGET_DIR)/kernel.bin || echo "Kernel not built yet"

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)

# Install dependencies
install:
	@echo "Installing dependencies..."
	@tools/install-deps.sh

# Documentation
docs:
	@echo "Building documentation..."
	@cd docs && $(MAKE)

# Development helpers
format:
	@echo "Formatting code..."
	@find kernel lang -name "*.c" -o -name "*.cpp" -o -name "*.h" -o -name "*.hpp" | xargs clang-format -i

lint:
	@echo "Linting code..."
	@find kernel lang -name "*.c" -o -name "*.cpp" -o -name "*.h" -o -name "*.hpp" | xargs clang-tidy

# Show build configuration
config:
	@echo "Build Configuration:"
	@echo "  Architecture: $(ARCH)"
	@echo "  Build Type: $(BUILD_TYPE)"
	@echo "  Build Directory: $(BUILD_DIR)"
	@echo "  Target Directory: $(TARGET_DIR)"
	@echo "  CC: $(CC)"
	@echo "  CXX: $(CXX)"
	@echo "  LD: $(LD)"

# Include dependency files
-include $(KERNEL_OBJECTS:.o=.d)
-include $(BOOT_OBJECTS:.o=.d)
