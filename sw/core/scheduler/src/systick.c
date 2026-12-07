#include "systick.h"
#include "scb.h"
#include "scheduler.h"
#include "systick_regs.h"

#define CPU_FREQ 84000000
#define SYSTICK_FREQ 1000
#define RELOAD_VAL ((CPU_FREQ / SYSTICK_FREQ) - 1)

void systick_init(void) {
    STK->LOAD = RELOAD_VAL;

    STK->VAL = 0;

    SCB->SHPR3 |= FIELD_VAL(SCB_SHPR3_PRI_15, 0xFF);

    STK->CTRL = FIELD_VAL(SYSTICK_CTRL_CLKSOURCE, 1) |
                FIELD_VAL(SYSTICK_CTRL_TICKINT, 1) |
                FIELD_VAL(SYSTICK_CTRL_ENABLE, 1);
}

void SysTick_Handler(void) { scheduler_run(); }
