#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "led.h"
#include "log.h"
#include "device.h"
#include "clock.h"
#include "profiling.h"
#include "memory.h"

const uint BLINK_HALF_PERIOD_MS = 500;
static uint64_t last_toggle_us;
static void blink(void)
{
    uint64_t now_us = time_us_64();
    if (now_us - last_toggle_us >= BLINK_HALF_PERIOD_MS * 1000) {
        last_toggle_us = now_us;
        led_toggle();
    }
}
// estimate: four double operations cost 585 cycles per term; 1,000,000 terms
// at 125 MHz take about 4.7 seconds.
const uint CALC_PI_TERMS = 1000000;
static double calc_pi(uint terms)
{
    double sum = 0.0, sign = 1.0;
    for (uint k = 0; k < terms; ++k) {
        sum += sign / (2.0 * k + 1.0);
        sign = -sign;
    }
    return 4.0 * sum;
}
static volatile double pi_result;
static void cmd_calc_pi(void)
{
    uint64_t start_us = time_us_64();
    pi_result = calc_pi(CALC_PI_TERMS);
    uint64_t spent_us = time_us_64() - start_us;
    printf("pi: %.8f\n", pi_result);
    printf("time: %llu ms\n", (unsigned long long)(spent_us / 1000));
}
static void cmd_main_time_exec(void) { printf("iteration avg %.2f us, max %u us\n", profiling_avg_us(), (unsigned)profiling_max_us()); }
static void cmd_main_time_reset(void) { profiling_reset_max(); printf("max reset\n"); }
struct command { const char *name; void (*handler)(void); };
static const struct command commands[] = {
    {"clk_info", clk_info}, {"uptime", uptime}, {"clk_sys_low", clk_sys_low}, {"clk_sys_default", clk_sys_default},
    {"calc_pi", cmd_calc_pi}, {"main_time_exec", cmd_main_time_exec}, {"main_time_reset", cmd_main_time_reset},
    {"info", device_info}, {"boot_info", boot_info}, {"version", log_version}
};
static void read_line(void)
{
    static char line[32]; static unsigned length;
    int c;
    while ((c = getchar_timeout_us(0)) != PICO_ERROR_TIMEOUT) {
        if (c == '\r' || c == '\n') {
            if (!length) continue;
            line[length] = 0;
            for (unsigned i = 0; i < sizeof(commands)/sizeof(commands[0]); ++i)
                if (!strcmp(line, commands[i].name)) { commands[i].handler(); length = 0; return; }
            LOG_ERR("unknown command: %s\n", line); length = 0; return;
        }
        if (length + 1 < sizeof(line)) line[length++] = (char)c;
    }
}
int main(void)
{
    stdio_init_all();
    led_init();
    profiling_init();
    while (1) {
        profiling_iteration();
        blink();
        read_line();
    }
}
