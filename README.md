# Bare-Metal Systems

[![CodeQL](https://github.com/doruk-d/bare-metal-systems/actions/workflows/github-code-scanning/codeql/badge.svg)](https://github.com/doruk-d/bare-metal-systems/actions/workflows/github-code-scanning/codeql) [![flawfinder](https://github.com/doruk-d/bare-metal-systems/actions/workflows/flawfinder.yml/badge.svg)](https://github.com/doruk-d/bare-metal-systems/actions/workflows/flawfinder.yml) [![Static Analysis](https://github.com/doruk-d/bare-metal-systems/actions/workflows/static_analysis.yml/badge.svg)](https://github.com/doruk-d/bare-metal-systems/actions/workflows/static_analysis.yml)

Bare-metal firmware for the STM32F401RE (ARM Cortex-M4), written in C and assembly without HAL or CMSIS. Registers, startup code and the linker script are all defined in this repository.

## Components

| Path | Contents |
| --- | --- |
| `firmware/core/scheduler` | Preemptive round-robin scheduler with cooperative yield (SysTick, SVC, PendSV) |
| `firmware/core/mem/allocator` | Heap allocator with block splitting and coalescing |
| `firmware/drivers/uart` | Interrupt-driven USART2 driver with a minimal `printf` |
| `firmware/bsp/stm32f4x` | Startup code, linker script, clock setup, MPU configuration and fault handlers |
| `firmware/regs` | Register definitions |
| `firmware/include` | Shared headers |
| `firmware/app` | Demo application using the scheduler, allocator and UART |
| `firmware/tests` | Test programs that run on the target |
| `firmware/archive` | Earlier STM32F1 blink project |

## Requirements

- `arm-none-eabi-gcc`
- CMake 3.31 or newer
- OpenOCD and an ST-LINK, for flashing

## Build

From the repository root:

```bash
cmake -S firmware -B firmware/build
cmake --build firmware/build
```

## Flash

```bash
cmake --build firmware/build --target flash_app
```

Each test has its own target, named `flash_<test_name>`, for example `flash_test_scheduler`.

Serial output is on USART2 at 115200 baud.
