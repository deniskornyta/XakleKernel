# 🏛️ XakleKernel Architecture Overview

XakleKernel is structured in a modular fashion to resemble professional operating system kernels:

```
XakleKernel/
├── include/        # Kernel header files (.h)
│   ├── kernel.h    # Main kernel declarations
│   ├── ports.h     # Low-level hardware I/O port operations
│   └── vga.h       # VGA text mode driver interface
├── src/            # Kernel implementation files (.cpp)
│   ├── vga.cpp     # VGA driver logic and screen management
│   └── ...
├── docs/           # Documentation and architecture notes
├── boot.asm        # Multiboot assembly bootloader
├── kernel.cpp      # Main kernel entry point (kmain)
├── linker.ld       # Memory linker script (1MB load address)
└── Makefile        # Build automation script
```

## 🧠 Memory Layout
- **Load Address**: `0x100000` (1 MB), compliant with the Multiboot specification.
- **VGA Buffer**: `0xB8000`, direct memory-mapped text display.
- **Stack**: 16 KB allocated in `.bss` section.
