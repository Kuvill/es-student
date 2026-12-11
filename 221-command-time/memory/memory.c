#include "memory.h"
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/regs/addressmap.h"
#include "led.h"
void boot_info(void)
{
    volatile uint32_t *vectors = (volatile uint32_t *)0x10000100u;
    volatile uint32_t *gpio_in = (volatile uint32_t *)(SIO_BASE + 0x04);
    uint pin = led_pin();
    printf("vector table   0x%08x\n", (unsigned)vectors);
    printf("  stack top    0x%08x\n", (unsigned)vectors[0]);
    printf("  reset        0x%08x\n", (unsigned)vectors[1]);
    printf("  reset (even) 0x%08x\n", (unsigned)(vectors[1] & ~1u));
    printf("gpio in        0x%08x\n", (unsigned)gpio_in);
    printf("  led bit      %u\n", (unsigned)((*gpio_in >> pin) & 1u));
    printf("  gpio_get     %u\n", (unsigned)gpio_get(pin));
}
