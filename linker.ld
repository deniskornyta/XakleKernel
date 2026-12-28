/* ============================================================================
 * Project: XakleKernel (Educational x86 Bare-Metal Operating System Kernel)
 * File: linker.ld
 * Description:
 *   Linker script defining how different code sections (.multiboot, .text, .data, .bss)
 *   are mapped in physical memory when loaded (loads the kernel at 1MB).
 * ============================================================================
 */

ENTRY(start)

SECTIONS
{
    /* Load kernel at 1 Megabyte (standard address for Multiboot) */
    . = 1M;

    .text :
    {
        *(.multiboot)
        *(.text)
    }

    .rodata :
    {
        *(.rodata*)
    }

    .data :
    {
        *(.data)
    }

    .bss :
    {
        *(COMMON)
        *(.bss)
        *(STACK)
    }
}
