/**
 * ============================================================================
 * Project: XakleKernel
 * File: src/vga.cpp
 * Description: VGA Text Mode Driver implementation.
 * ============================================================================
 */

#include "../include/vga.h"

namespace {
    const size_t VGA_WIDTH = 80;
    const size_t VGA_HEIGHT = 25;
    volatile uint16_t *const VGA_BUFFER = (volatile uint16_t *)0xB8000;

    size_t g_TerminalRow = 0;
    size_t g_TerminalColumn = 0;
    uint8_t g_TerminalColor = 0;

    inline uint8_t MakeColor(VGAColor Fg, VGAColor Bg) {
        return Fg | (Bg << 4);
    }

    inline uint16_t MakeVgaEntry(unsigned char Uc, uint8_t Color) {
        return (uint16_t)Uc | ((uint16_t)Color << 8);
    }
}

namespace VGA {
    void Initialize() {
        g_TerminalRow = 0;
        g_TerminalColumn = 0;
        g_TerminalColor = MakeColor(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);

        for(size_t y = 0; y < VGA_HEIGHT; y++) {
            for(size_t x = 0; x < VGA_WIDTH; x++) {
                VGA_BUFFER[y * VGA_WIDTH + x] = MakeVgaEntry(' ', g_TerminalColor);
            }
        }
    }

    void SetColor(uint8_t Color) {
        g_TerminalColor = Color;
    }

    void PutChar(char C) {
        if(C == '\n') {
            g_TerminalColumn = 0;
            if(++g_TerminalRow == VGA_HEIGHT) {
                g_TerminalRow = 0;
            }
            return;
        }

        VGA_BUFFER[g_TerminalRow * VGA_WIDTH + g_TerminalColumn] = MakeVgaEntry(C, g_TerminalColor);
        if(++g_TerminalColumn == VGA_WIDTH) {
            g_TerminalColumn = 0;
            if(++g_TerminalRow == VGA_HEIGHT) {
                g_TerminalRow = 0;
            }
        }
    }

    void WriteString(const char *PStr) {
        while(*PStr) {
            PutChar(*PStr++);
        }
    }

    void Clear() {
        Initialize();
    }
}
