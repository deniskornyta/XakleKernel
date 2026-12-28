/**
 * ============================================================================
 * Project: XakleKernel
 * File: src/keyboard.cpp
 * Description: PS/2 Keyboard Driver implementation.
 * ============================================================================
 */

#include "../include/keyboard.h"
#include "../include/ports.h"

namespace Keyboard {
    const uint16_t KEYBOARD_DATA_PORT = 0x60;

    void Initialize() {
        // Keyboard initialization stub (can be extended with IRQ1 setup)
    }

    uint8_t ReadScancode() {
        return CPU::InByte(KEYBOARD_DATA_PORT);
    }

    char ScancodeToAscii(uint8_t Scancode) {
        // Simplified US QWERTY scancode translation table for standard keys
        static const char ScancodeLookup[] = {
            0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
            '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
            0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
            0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
            '*', 0, ' '
        };

        if (Scancode < sizeof(ScancodeLookup)) {
            return ScancodeLookup[Scancode];
        }
        return 0;
    }
}
