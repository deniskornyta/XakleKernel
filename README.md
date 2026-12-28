# 🖥️ XakleKernel (x86 Bare-Metal OS Kernel)

> Educational open-source operating system kernel written in C++ and Assembly, designed for x86 architecture.

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Language: C++ / Assembly](https://img.shields.io/badge/Language-C++%20%2F%20Assembly-blue.svg)](https://github.com/topics/operating-system)

---

## 🚀 Проєкт (About)

**XakleKernel** — це мінімалістичне навчальне ядро операційної системи, яке завантажується безпосередньо «на залізо» (немає хост-ОС на зразок Windows чи Linux). Воно підтримує стандарт Multiboot, ініціалізує захищений режим процесора та виводить кольоровий текст через прямий доступ до відеопам'яті VGA (`0xB8000`).

---

## 📂 Структура репозиторію (Repository Structure)

- [`kernel.cpp`](kernel.cpp) — Головна логіка ядра на C++ (ініціалізація VGA тексту та виведення привітання).
- [`boot.asm`](boot.asm) — Асемблерний завантажувач (Multiboot заголовки та ініціалізація стека).
- [`linker.ld`](linker.ld) — Лінкер-скрипт пам'яті (розміщення ядра на адресі `1MB`).

---

## 🛠️ Як зібрати та запустити (Build & Run)

Для збірки вам знадобиться крос-компілятор (наприклад, `i686-elf-gcc` / `nasm`) та емулятор **QEMU**:

1. Зберіть завантажувач за допомогою NASM:
   ```bash
   nasm -f elf32 boot.asm -o boot.o
   ```
2. Скомпілюйте ядро на C++:
   ```bash
   i686-elf-g++ -c kernel.cpp -o kernel.o -ffreestanding -O2 -Wall -Wextra
   ```
3. Зілінкуйте ядро за допомогою скрипта:
   ```bash
   i686-elf-ld -T linker.ld -o xakle_kernel.bin boot.o kernel.o -nostdlib
   ```
4. Запустіть в QEMU:
   ```bash
   qemu-system-i386 -kernel xakle_kernel.bin
   ```

---

## 📜 Ліцензія (License)

Цей проєкт поширюється під ліцензією [MIT](LICENSE). Ви можете вільно використовувати, змінювати та поширювати код у навчальних чи власних цілях.
