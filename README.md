# 🖥️ XakleKernel (x86 Bare-Metal OS Kernel)

> Educational open-source operating system kernel written in C++ and Assembly, designed for x86 architecture.

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C++ / Assembly](https://img.shields.io/badge/Language-C++%20%2F%20Assembly-blue.svg)](https://github.com/topics/operating-system)

---

## 🚀 About

**XakleKernel** is a minimalist, modular educational operating system kernel that boots directly on bare-metal hardware. It implements the Multiboot standard, initializes CPU protected mode, and features a clean modular architecture (`include/`, `src/`, `docs/`) with hardware port I/O and PS/2 keyboard driver stubs.

---

## 📂 Repository Structure

- [`include/`](include/) — Kernel header files (`vga.h`, `ports.h`, `keyboard.h`)
- [`src/`](src/) — Kernel implementation files (`vga.cpp`, `keyboard.cpp`)
- [`docs/`](docs/) — Architectural documentation (`architecture.md`)
- [`kernel.cpp`](kernel.cpp) — Main kernel entry point (`kmain`)
- [`boot.asm`](boot.asm) — Assembly bootloader stub
- [`linker.ld`](linker.ld) — Memory linker script (`1MB` load address)

---

## 🛠️ Build & Run

To build this project, you will need a cross-compiler (`i686-elf-gcc` / `nasm`) and **QEMU**:

1. Assemble the bootloader:
   ```bash
   nasm -f elf32 boot.asm -o boot.o
   ```
2. Compile the kernel sources:
   ```bash
   i686-elf-g++ -c kernel.cpp src/vga.cpp src/keyboard.cpp -ffreestanding -O2 -Wall -Wextra
   ```
3. Link the kernel:
   ```bash
   i686-elf-ld -T linker.ld -o xakle_kernel.bin boot.o kernel.o vga.o keyboard.o -nostdlib
   ```
4. Run in QEMU:
   ```bash
   qemu-system-i386 -kernel xakle_kernel.bin
   ```

---

## 📜 License

Licensed under the [MIT License](LICENSE).
