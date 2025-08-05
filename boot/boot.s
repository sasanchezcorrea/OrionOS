/**
 * Orion OS - Minimal 64-bit Entry Point
 * 
 * This provides a simple entry point for QEMU -kernel loading.
 * QEMU handles the multiboot protocol internally when using -kernel.
 */

# Multiboot2 header (for completeness, though -kernel may bypass it)
.set MAGIC,    0xe85250d6                # multiboot2 magic number  
.set ARCH,     0                         # i386 protected mode
.set LENGTH,   multiboot_header_end - multiboot_header
.set CHECKSUM, -(MAGIC + ARCH + LENGTH)

.section .multiboot
.align 8
multiboot_header:
    .long MAGIC
    .long ARCH
    .long LENGTH
    .long CHECKSUM
    
    # End tag
    .short 0    # type
    .short 0    # flags  
    .long 8     # size

multiboot_header_end:

# PVH note section for QEMU kernel loading
.section .note.Xen,"a",@note
.align 4
.long 4         # namesz
.long 4         # descsz  
.long 18        # type (XEN_ELFNOTE_PHYS32_ENTRY)
.asciz "Xen"    # name
.align 4
.long _start    # desc (entry point)

# Entry point
.section .text
.global _start
.type _start, @function

_start:
    # QEMU -kernel may start us in 64-bit mode already
    # Clear interrupts
    cli
    
    # Set up stack
    movq $stack_top, %rsp
    
    # Clear direction flag
    cld
    
    # For now, assume QEMU passes multiboot info properly
    # Parameters should be in %edi (magic) and %esi (info) for x86_64 ABI
    
    # Call kernel main
    call kernel_main
    
    # If kernel_main returns, halt
halt_loop:
    cli
    hlt
    jmp halt_loop

# Stack section
.section .bss
.align 16
stack_bottom:
.skip 16384  # 16KB stack
stack_top:
