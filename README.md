# 🖥️ XakleKernel (x86 Bare-Metal OS Kernel)

> Educational open-source operating system kernel written in C++ and Assembly, designed for x86 architecture.

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C++ / Assembly](https://img.shields.io/badge/Language-C++%20%2F%20Assembly-blue.svg)](https://github.com/topics/operating-system)

---

## 🚀 About

**XakleKernel** is a minimalist, educational operating system kernel that boots directly on bare-metal hardware (without any host OS like Windows or Linux). It implements the Multiboot standard, initializes the CPU protected mode, and outputs colorful text directly to the VGA video memory buffer (`0xB8000`).

---

## 📂 Repository Structure

- [`kernel.cpp`](kernel.cpp) — Main kernel logic in C++ (VGA text mode initialization and welcome banner).
- [`boot.asm`](boot.asm) — Assembly bootloader stub (Multiboot header and stack setup).
- [`linker.ld`](linker.ld) — Memory linker script (places the kernel at the `1MB` physical address).

---

## 🛠️ Build & Run

To build this project, you will need a cross-compiler (such as `i686-elf-gcc` / `nasm`) and the **QEMU** emulator:

1. Assemble the bootloader using NASM:
   ```bash
   nasm -f elf32 boot.asm -o boot.o
   ```
2. Compile the C++ kernel:
   ```bash
   i686-elf-g++ -c kernel.cpp -o kernel.o -ffreestanding -O2 -Wall -Wextra
   ```
3. Link the kernel using the linker script:
   ```bash
   i686-elf-ld -T linker.ld -o xakle_kernel.bin boot.o kernel.o -nostdlib
   ```
4. Run in QEMU:
   ```bash
   qemu-system-i386 -kernel xakle_kernel.bin
   ```

---

## 📜 License

This project is licensed under the [MIT License](LICENSE). You are free to use, modify, and distribute this code for educational or personal purposes.
