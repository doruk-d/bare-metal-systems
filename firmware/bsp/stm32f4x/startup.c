#include "fault_handlers.h"
#include "mpu_config.h"
#include "system_clock.h"
#include <stdint.h>

extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss_mpu;

void ResetHandler(void);
void DefaultHandler(void);
void SVC_Handler(void) __attribute__((weak, alias("DefaultHandler")));
void PendSV_Handler(void) __attribute__((weak, alias("DefaultHandler")));
void SysTick_Handler(void) __attribute__((weak, alias("DefaultHandler")));
void USART2_IRQHandler(void) __attribute__((weak, alias("DefaultHandler")));

typedef void (*isr_t)(void);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Woverride-init"

__attribute__((section(".isr_vector")))

const isr_t vector_table[] = {(isr_t)&_estack,
                              ResetHandler,
                              [2 ... 100] = DefaultHandler,
                              [3] = HardFaultHandler,
                              [4] = MemManageHandler,
                              [11] = SVC_Handler,
                              [14] = PendSV_Handler,
                              [15] = SysTick_Handler,
                              [54] = USART2_IRQHandler};
#pragma GCC diagnostic pop

void DefaultHandler(void) { __asm__ volatile("bkpt #0"); }

void ResetHandler(void) {
    const uint32_t *src_fdata = &_sidata;
    uint32_t *dest_sdata = &_sdata;
    const uint32_t *dest_edata = &_edata;
    uint32_t *s_bss = &_sbss;
    const uint32_t *e_bss = &_ebss_mpu;

    while ((uintptr_t)dest_sdata < (uintptr_t)dest_edata)
        *dest_sdata++ = *src_fdata++;

    while ((uintptr_t)s_bss < (uintptr_t)e_bss)
        *s_bss++ = 0;

    // call mpu_init as early as possible; in this case right after memory and
    // stack model set up
    mpu_init();

    system_clock_init();

    extern int main(void);
    main();
}
