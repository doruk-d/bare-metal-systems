#include "mpu_config.h"
#include "system_clock.h"
#include <stdint.h>

extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;
extern uint32_t _estack;
extern uint32_t _sstack;

void ResetHandler(void);
void HardFaultHandler(void);
void DefaultHandler(void);
void USART2_IRQHandler(void);

typedef void (*isr_t)(void);

__attribute__((section(".isr_vector")))

const isr_t vector_table[] = {(isr_t)&_estack, ResetHandler,
                              [2 ... 100] = DefaultHandler,
                              [3] = HardFaultHandler, [54] = USART2_IRQHandler};

void ResetHandler() {
    const uint32_t *f_data = &_sidata;
    uint32_t *s_data = &_sdata;
    const uint32_t *e_data = &_edata;
    uint32_t *s_bss = &_sbss;
    const uint32_t *e_bss = &_ebss;
    volatile uint32_t *s_stack = &_sstack;

    uint32_t current_sp;

    __asm__ volatile("mrs %0, msp" : "=r"(current_sp)::);

    while ((uintptr_t)s_data < (uintptr_t)e_data)
        *s_data++ = *f_data++;

    while ((uintptr_t)s_bss < (uintptr_t)e_bss)
        *s_bss++ = 0;

    while ((uintptr_t)s_stack < (uintptr_t)current_sp)
        *s_stack++ = 0xDEADBEEF;

    mpu_init();
    system_clock_init();

    extern int main(void);
    main();
}

void HardFaultHandler() {
    while (1)
        ;
}

void DefaultHandler() {
    while (1)
        ;
}
