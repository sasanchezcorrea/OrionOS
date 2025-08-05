/**
 * Orion OS - x86_64 CPU Initialization
 * CPU detection and initialization routines
 */

#include <kernel/arch/x86_64/arch.h>
#include <kernel/kernel.h>
#include <kernel/drivers/vga.h>

// CPU information structure
static struct {
    char vendor[13];
    char model[49];
    uint32_t features;
    uint32_t family;
    uint32_t model_id;
    uint32_t stepping;
    bool initialized;
} cpu_info;

/**
 * Initialize CPU
 */
void cpu_init(void) {
    // Detect CPU features
    cpu_detect_features();
    
    // Enable necessary CPU features
    uint64_t cr0 = read_cr0();
    cr0 |= CR0_PE | CR0_MP | CR0_NE | CR0_WP;
    cr0 &= ~(CR0_EM | CR0_TS);
    write_cr0(cr0);
    
    // Enable PAE, PGE, PSE, and other features
    uint64_t cr4 = read_cr4();
    cr4 |= CR4_PAE | CR4_PGE | CR4_PSE | CR4_OSFXSR | CR4_OSXMMEXCPT;
    
    // Enable SMEP and SMAP if available
    if (cpu_info.features & CPU_FEATURE_FPU) {
        cr4 |= CR4_SMEP | CR4_SMAP;
    }
    
    write_cr4(cr4);
    
    // Enable long mode
    uint64_t efer = read_msr(MSR_EFER);
    efer |= EFER_LME | EFER_SCE | EFER_NXE;
    write_msr(MSR_EFER, efer);
    
    cpu_info.initialized = true;
    
    vga_puts("CPU: ");
    vga_puts(cpu_info.vendor);
    vga_puts(" ");
    vga_puts(cpu_info.model);
    vga_puts(" initialized\n");
}

/**
 * Detect CPU features and information
 */
void cpu_detect_features(void) {
    uint32_t eax, ebx, ecx, edx;
    
    // Get vendor string
    cpuid(0, &eax, &ebx, &ecx, &edx);
    *(uint32_t*)&cpu_info.vendor[0] = ebx;
    *(uint32_t*)&cpu_info.vendor[4] = edx;
    *(uint32_t*)&cpu_info.vendor[8] = ecx;
    cpu_info.vendor[12] = '\0';
    
    // Get processor info and features
    cpuid(1, &eax, &ebx, &ecx, &edx);
    cpu_info.family = (eax >> 8) & 0xF;
    cpu_info.model_id = (eax >> 4) & 0xF;
    cpu_info.stepping = eax & 0xF;
    cpu_info.features = edx;
    
    // Get processor brand string
    cpuid(0x80000000, &eax, &ebx, &ecx, &edx);
    if (eax >= 0x80000004) {
        cpuid(0x80000002, &eax, &ebx, &ecx, &edx);
        *(uint32_t*)&cpu_info.model[0] = eax;
        *(uint32_t*)&cpu_info.model[4] = ebx;
        *(uint32_t*)&cpu_info.model[8] = ecx;
        *(uint32_t*)&cpu_info.model[12] = edx;
        
        cpuid(0x80000003, &eax, &ebx, &ecx, &edx);
        *(uint32_t*)&cpu_info.model[16] = eax;
        *(uint32_t*)&cpu_info.model[20] = ebx;
        *(uint32_t*)&cpu_info.model[24] = ecx;
        *(uint32_t*)&cpu_info.model[28] = edx;
        
        cpuid(0x80000004, &eax, &ebx, &ecx, &edx);
        *(uint32_t*)&cpu_info.model[32] = eax;
        *(uint32_t*)&cpu_info.model[36] = ebx;
        *(uint32_t*)&cpu_info.model[40] = ecx;
        *(uint32_t*)&cpu_info.model[44] = edx;
        
        cpu_info.model[48] = '\0';
        
        // Trim whitespace
        char* p = cpu_info.model;
        while (*p == ' ') p++;
        if (p != cpu_info.model) {
            int len = kstrlen(p);
            kmemcpy(cpu_info.model, p, len + 1);
        }
    } else {
        kstrcpy(cpu_info.model, "Unknown");
    }
}

/**
 * Get CPU features
 */
uint32_t cpu_get_features(void) {
    return cpu_info.features;
}

/**
 * Get CPU vendor string
 */
const char* cpu_get_vendor(void) {
    return cpu_info.vendor;
}

/**
 * Get CPU model string
 */
const char* cpu_get_model(void) {
    return cpu_info.model;
}
