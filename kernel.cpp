/**
 * ============================================================================
 * Project: XakleKernel (Educational x86 Bare-Metal Operating System Kernel)
 * Author: DenisProgramist & AI Assistant
 * License: MIT License (Open Source)
 * Description:
 *   This file serves as the main entry point for the custom OS kernel.
 *   The kernel runs in Protected Mode directly on bare-metal hardware
 *   (without any host OS like Windows or Linux). It uses direct memory-mapped
 *   I/O to the VGA text buffer (address 0xB8000) to output text to the screen.
 * ============================================================================
 */

#include <stdint.h>
#include <stddef.h>

// VGA text mode color constants (High 4 bits: Background, Low 4 bits: Foreground)
enum VGAColor {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_BLUE = 1,
    VGA_COLOR_GREEN = 2,
    VGA_COLOR_CYAN = 3,
    VGA_COLOR_RED = 4,
    VGA_COLOR_MAGENTA = 5,
    VGA_COLOR_BROWN = 6,
    VGA_COLOR_LIGHT_GREY = 7,
    VGA_COLOR_DARK_GREY = 8,
    VGA_COLOR_LIGHT_BLUE = 9,
    VGA_COLOR_LIGHT_GREEN = 10,
    VGA_COLOR_LIGHT_CYAN = 11,
    VGA_COLOR_LIGHT_RED = 12,
    VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_LIGHT_BROWN = 14,
    VGA_COLOR_WHITE = 15,
};

// Helper function to combine foreground and background colors into a VGA attribute byte
inline uint8_t vga_entry_color(enum VGAColor fg, enum VGAColor bg) {
    return fg | bg << 4;
}

// Helper function to combine a character and color attribute into a 16-bit VGA cell
inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t) uc | (uint16_t) color << 8;
}

// Standard VGA text mode dimensions (80 columns by 25 rows)
const size_t VGA_WIDTH = 80;
const size_t VGA_HEIGHT = 25;

// Terminal state variables
size_t terminal_row;
size_t terminal_column;
uint8_t terminal_color;
volatile uint16_t* terminal_buffer;

// Initialize terminal and clear the screen
extern "C" void terminal_initialize(void) {
    terminal_row = 0;
    terminal_column = 0;
    terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    terminal_buffer = (volatile uint16_t*) 0xB8000; // Physical address of VGA text buffer

    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t index = y * VGA_WIDTH + x;
            terminal_buffer[index] = vga_entry(' ', terminal_color);
        }
    }
}

// Put a single character at specific coordinates with a specific color
void terminal_putentryat(char c, uint8_t color, size_t x, size_t y) {
    const size_t index = y * VGA_WIDTH + x;
    terminal_buffer[index] = vga_entry(c, color);
}

// Handle character output and newlines
void terminal_putchar(char c) {
    if (c == '\n') {
        terminal_column = 0;
        if (++terminal_row == VGA_HEIGHT) {
            terminal_row = 0; // Wrap around to top on overflow
        }
        return;
    }

    terminal_putentryat(c, terminal_color, terminal_column, terminal_row);
    if (++terminal_column == VGA_WIDTH) {
        terminal_column = 0;
        if (++terminal_row == VGA_HEIGHT) {
            terminal_row = 0;
        }
    }
}

// Write a data buffer of given size to the terminal
extern "C" void terminal_write(const char* data, size_t size) {
    for (size_t i = 0; i < size; i++)
        terminal_putchar(data[i]);
}

// Write a null-terminated string to the terminal
void terminal_writestring(const char* data) {
    size_t datalen = 0;
    while (data[datalen] != '\0')
        datalen++;
    terminal_write(data, datalen);
}

// Main Kernel Entry Point (called from boot.asm)
extern "C" void kmain(void) {
    // Initialize the VGA terminal display
    terminal_initialize();

    // Print welcome banner
    terminal_writestring("====================================================\n");
    terminal_writestring("  Welcome to XakleKernel x86_64! (Open Source OS)  \n");
    terminal_writestring("====================================================\n\n");

    terminal_color = vga_entry_color(VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    terminal_writestring("[INFO] Kernel successfully booted in Protected/Long Mode!\n");
    terminal_writestring("[INFO] VGA text buffer initialized at 0xB8000.\n");
    terminal_writestring("[SUCCESS] Ready for multitasking and driver development.\n");

    // Infinite halt loop to keep the CPU running
    while (1) {
        __asm__ volatile("hlt"); // Halt CPU until next interrupt (saves power)
    }
}
