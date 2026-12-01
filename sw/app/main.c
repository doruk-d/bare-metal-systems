#include "my_malloc.h"
#include "scheduler.h"
#include "uart.h"
#include <stdint.h>

typedef struct {
    int x, y;
} math_args_t;

typedef struct {
    uint8_t *arr;
    size_t len;
} buffer_t;

void user_input(void *arg);
void dead_end(void *arg);
void math(void *arg);

int main(void) {
    uart_init(115200);

    static math_args_t arg = {.x = 0, .y = 0};

    task_create(NULL, user_input);
    task_create(NULL, dead_end);
    task_create(&arg, math);

    uart_printf("STARTING THE SCHEDULER\n\t");
    scheduler_init();
    while (1)
        ;
}

void user_input(void *arg) {
    (void)arg;
    buffer_t buffer;
    buffer.len = 20;
    buffer.arr = my_malloc(buffer.len * sizeof(char));

    uart_printf("Enter your input: \n\t");
    for (size_t i = 0; i < buffer.len; i++) {
        buffer.arr[i] = uart_getc();
        if (i == buffer.len - 1) {
            uart_printf("Character limit reached!\n\t");
        }
    }

    uart_printf("Entered text as follows: \n\t");
    uart_printf("%s", buffer.arr);

    my_free(buffer.arr);

    while (1)
        ;
}

void dead_end(void *arg) {
    (void)arg;
    uart_printf("This function will terminate! \n\t");
}

void math(void *arg) {
    math_args_t *args = (math_args_t *)arg;
    uart_printf("Enter the numbers you want to add: \n\t");

    uint8_t c;
    while ((c = uart_getc()) != '\n') {
        args->x = args->x * 10 + (c - '0');
    }

    while ((c = uart_getc()) != '\n') {
        args->y = args->y * 10 + (c - '0');
    }

    int result = args->x + args->y;
    uart_printf("Result: %d\n\t", result);

    while (1)
        ;
}
