/**
 * ============================================================================
 * Project: XakleKernel
 * File: include/ports.h
 * Description: Low-level CPU hardware port I/O functions (inb, outb).
 * ============================================================================
 */

#ifndef PORTS_H
#define PORTS_H

#include <stdint.h>

namespace CPU {
    inline void OutByte(uint16_t Port, uint8_t Value) {
        __asm__ volatile("outb %0, %1" : : "a"(Value), "Nd"(Port));
    }

    inline uint8_t InByte(uint16_t Port) {
        uint8_t Result;
        __asm__ volatile("inb %1, %0" : "=a"(Result) : "Nd"(Port));
        return Result;
    }
}

#endif // PORTS_H
