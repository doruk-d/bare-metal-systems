#include "uart.h"

int main(void) {
    if (uart_init(115200) == ERROR)
        goto exit_main;

    uart_printf("enter the input: \r\n");

    while (1) {
        int c;
        c = uart_getc();
        uart_putc((char)c);
    }

exit_main:
    while (1)
        ;
}
