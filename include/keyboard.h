/**
 * ============================================================================
 * Project: XakleKernel
 * File: include/keyboard.h
 * Description: PS/2 Keyboard Driver header file for hardware input handling.
 * ============================================================================
 */

#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>

namespace Keyboard {
    // Initialize keyboard driver
    void Initialize();

    // Read scancode from keyboard data port (0x60)
    uint8_t ReadScancode();

    // Convert basic scancode to ASCII character
    char ScancodeToAscii(uint8_t Scancode);
}

#endif // KEYBOARD_H
