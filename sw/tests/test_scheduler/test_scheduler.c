#include "dwt.h"
#include "measure_gpio.h"
#include "scheduler.h"
#include "uart.h"
#include <stddef.h>
#include <stdint.h>

void task1(void *ptr);
void task2(void *ptr);
void task3(void *ptr);
void task4(void *ptr);
void task5(void *ptr);
void task6(void *ptr);
void task7(void *ptr);
void task8(void *ptr);
void task9(void *ptr);
void task10(void *ptr);

int main(void) {
    uart_init(115200);

    gpio_init();

    uint32_t x = 9;

    if (task_create(NULL, &task1) == ERROR)
        uart_printf("ERROR_1\n");
    if (task_create(NULL, &task2) == ERROR)
        uart_printf("ERROR_2\n");
    if (task_create(NULL, NULL) == ERROR)
        uart_printf("ERROR_3\n");
    if (task_create(NULL, &task4) == ERROR)
        uart_printf("ERROR_4\n");
    if (task_create((void *)"xyz", &task5) == ERROR)
        uart_printf("ERROR_5\n");
    if (task_create(NULL, &task6) == ERROR)
        uart_printf("ERROR_6\n");
    if (task_create(NULL, &task7) == ERROR)
        uart_printf("ERROR_7\n");
    if (task_create(&x, &task8) == ERROR)
        uart_printf("ERROR_8\n");
    if (task_create(NULL, &task9) == ERROR)
        uart_printf("ERROR_9\n");
    if (task_create(NULL, &task10) == ERROR)
        uart_printf("ERROR_10\n");

    if (dwt_init() == ERROR)
        while (1)
            ;

    scheduler_init();
}

void task1(void *ptr) {
    (void)ptr;
    uart_printf("TASK_1 running...\n");
    yield();
}

void task2(void *ptr) {
    (void)ptr;
    uart_printf("TASK_2 running...\n");
    while (1)
        ;
}

void task3(void *ptr) {
    (void)ptr;
    uart_printf("TASK_3 running...\n");
    while (1)
        ;
}

void task4(void *ptr) {
    (void)ptr;
    uart_printf("TASK_4 running...\n");
    while (1)
        ;
}

void task5(void *ptr) {
    uart_printf("TASK_5 running...\n");
    char *p = (char *)ptr;
    uart_printf("%s\n", p);
    while (1)
        ;
}

void task6(void *ptr) {
    (void)ptr;
    uart_printf("TASK_6 running...\n");
    while (1)
        ;
}

void task7(void *ptr) {
    (void)ptr;
    uart_printf("TASK_7 running...\n");
    while (1)
        ;
}

void task8(void *ptr) {
    uart_printf("TASK_8 running...\n");
    uint32_t p = *((uint32_t *)ptr);
    uart_printf("%d\n", p);
    while (1)
        ;
}

void task9(void *ptr) {
    (void)ptr;
    uart_printf("TASK_9 running...\n");
    while (1)
        ;
}

void task10(void *) {
    uart_printf("TASK_10 running...\n");
    while (1)
        ;
}
