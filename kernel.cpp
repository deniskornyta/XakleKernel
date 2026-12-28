/**
 * ============================================================================
 * Project: XakleKernel (Educational x86 Bare-Metal Operating System Kernel)
 * Author: DenisProgramist & AI Assistant
 * License: MIT License (Open Source)
 * Description:
 *   Main kernel entry point. Initializes drivers and runs the core kernel loop.
 * ============================================================================
 */

#include "include/vga.h"
#include "include/ports.h"

extern "C" void kmain(void) {
    // Initialize the modular VGA text mode driver
    VGA::Initialize();

    // Print welcome banner
    VGA::WriteString("====================================================\n");
    VGA::WriteString("  Welcome to XakleKernel x86_64! (Modular OS)       \n");
    VGA::WriteString("====================================================\n\n");

    VGA::SetColor(VGA_COLOR_LIGHT_CYAN | (VGA_COLOR_BLACK << 4));
    VGA::WriteString("[INFO] Kernel successfully booted with modular architecture!\n");
    VGA::WriteString("[INFO] VGA driver and port I/O abstractions loaded.\n");
    VGA::WriteString("[SUCCESS] Ready for advanced OS development.\n");

    // Infinite halt loop to keep the CPU running
    while (1) {
        __asm__ volatile("hlt");
    }
}
