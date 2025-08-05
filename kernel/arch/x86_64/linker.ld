/**
 * Orion OS - Kernel Linker Script
 * Defines the memory layout for the kernel
 */

ENTRY(_start)

SECTIONS
{
    /* Kernel starts at 1MB physical address */
    . = 0x100000;
    
    /* Mark the beginning of the kernel */
    __kernel_start = .;
    
    /* PVH note section for QEMU */
    .note.Xen : {
        *(.note.Xen)
    }
    
    /* Text section - executable code */
    .text ALIGN(4K) : {
        *(.multiboot)
        *(.text)
        *(.text.*)
        *(.rodata)
        *(.rodata.*)
    }
    
    /* Data section - initialized data */
    .data ALIGN(4K) : {
        *(.data)
        *(.data.*)
    }
    
    /* BSS section - uninitialized data */
    .bss ALIGN(4K) : {
        __bss_start = .;
        *(.bss)
        *(.bss.*)
        *(COMMON)
        __bss_end = .;
    }
    
    /* Stack section */
    .stack ALIGN(4K) : {
        __stack_bottom = .;
        . += 64K; /* 64KB stack */
        __stack_top = .;
    }
    
    /* Heap section */
    .heap ALIGN(4K) : {
        __heap_start = .;
        . += 1M; /* 1MB initial heap */
        __heap_end = .;
    }
    
    /* Mark the end of the kernel */
    __kernel_end = .;
    
    /* Discard debug information */
    /DISCARD/ : {
        *(.comment)
        *(.eh_frame)
        *(.eh_frame_hdr)
        *(.note)
        *(.note.*)
    }
}

/* Export symbols for use in kernel code */
PROVIDE(__kernel_start_addr = __kernel_start);
PROVIDE(__kernel_end_addr = __kernel_end);
PROVIDE(__bss_start_addr = __bss_start);
PROVIDE(__bss_end_addr = __bss_end);
PROVIDE(__stack_bottom_addr = __stack_bottom);
PROVIDE(__stack_top_addr = __stack_top);
PROVIDE(__heap_start_addr = __heap_start);
PROVIDE(__heap_end_addr = __heap_end);
