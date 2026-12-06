# Bare-Metal Systems

[![CodeQL](https://github.com/doruk-d/bare-metal-systems/actions/workflows/github-code-scanning/codeql/badge.svg)](https://github.com/doruk-d/bare-metal-systems/actions/workflows/github-code-scanning/codeql) [![flawfinder](https://github.com/doruk-d/bare-metal-systems/actions/workflows/flawfinder.yml/badge.svg)](https://github.com/doruk-d/bare-metal-systems/actions/workflows/flawfinder.yml) [![Static Analysis](https://github.com/doruk-d/bare-metal-systems/actions/workflows/static_analysis.yml/badge.svg)](https://github.com/doruk-d/bare-metal-systems/actions/workflows/static_analysis.yml)


Bare-metal firmware for the STM32F401RE (ARM Cortex-M4), written in C and assembly without HAL or CMSIS. Registers, startup code and the linker script are all defined in this repository.

## Components

| Path | Contents |
|---|---|
| `sw/core/scheduler` | Preemptive round-robin scheduler with cooperative yield (SysTick, SVC, PendSV) |
| `sw/core/mem/allocator` | Heap allocator with block splitting and coalescing |
| `sw/drivers/uart` | Interrupt-driven USART2 driver with a minimal `printf` |
| `sw/bsp/stm32f4x` | Startup code, linker script, clock setup, MPU configuration and fault handlers |
| `sw/regs` | Register definitions |
| `sw/include` | Shared headers |
| `sw/app` | Demo application using the scheduler, allocator and UART |
| `sw/tests` | Test programs that run on the target |
| `sw/archive` | Earlier STM32F1 blink project |

## Requirements

- `arm-none-eabi-gcc`
- CMake 3.31 or newer
- OpenOCD and an ST-LINK, for flashing

## Build

From the repository root:

```bash
cmake -S sw -B sw/build
cmake --build sw/build
```

## Flash

```bash
cmake --build sw/build --target flash_app
```

Each test has its own target, named `flash_<test_name>`, for example `flash_test_scheduler`.

Serial output is on USART2 at 115200 baud.
