; ============================================================================
; Project: XakleKernel (Educational x86 Bare-Metal Operating System Kernel)
; File: boot.asm
; Description:
;   Assembly bootloader entry point. Complies with the Multiboot standard (GRUB),
;   sets up the CPU stack, and transfers execution control to the C++ kmain() function.
; ============================================================================

MBOOT_PAGE_ALIGN   equ 1<<0    ; Align loaded modules on page boundaries
MBOOT_MEM_INFO     equ 1<<1    ; Provide memory map information from bootloader
MBOOT_HEADER_MAGIC equ 0x1BADB002 ; Multiboot magic number (Multiboot 1)
MBOOT_HEADER_FLAGS equ MBOOT_PAGE_ALIGN | MBOOT_MEM_INFO
MBOOT_CHECKSUM     -(MBOOT_HEADER_MAGIC + MBOOT_HEADER_FLAGS)

[BITS 32]                    ; Operating in 32-bit protected mode

section .multiboot
align 4
    dd MBOOT_HEADER_MAGIC
    dd MBOOT_HEADER_FLAGS
    dd MBOOT_CHECKSUM

section .text
global start
extern kmain

start:
    ; Set up the CPU stack (allocate 16 KB for the kernel stack)
    mov esp, stack_top

    ; Call the main C++ kernel entry point
    call kmain

    ; If kmain ever returns, hang the CPU in an infinite loop
.hang:
    cli
    hlt
    jmp .hang

section .bss
align 16
stack_bottom:
    resb 16384                ; 16 Kilobytes of stack memory
stack_top:
