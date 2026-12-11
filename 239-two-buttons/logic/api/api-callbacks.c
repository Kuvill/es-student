#include "api/api-commands.h"
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "firmware.h"
#include "device/device.h"
#include "systime/systime.h"
#include "profiling/profiling.h"
#include "led-task/led-task.h"
#include "button-task/button-task.h"
#include "pi-task/pi-task.h"
static bool number(const char *s, uint32_t *value) {
    if (!s || !*s) return false;
    for (const char *p = s; *p; ++p) if (*p < '0' || *p > '9') return false;
    errno = 0; char *end; unsigned long v = strtoul(s, &end, 10);
    if (errno == ERANGE || *end || v > UINT32_MAX) return false;
    *value = (uint32_t)v; return true;
}
static void info(const command_t *cmd) {
    (void)cmd; device_info_t d; device_get_info(&d);
    printf("name: %s\nversion: %s\nproject: %s\nrepo: %s\n", FIRMWARE_NAME, FIRMWARE_VERSION, FIRMWARE_PROJECT, FIRMWARE_REPO);
    printf("board: %s\nserial: %s\nchip: manufacturer 0x%03x, part 0x%04x, revision %u\npico-sdk: %s\n",
        d.board, d.serial, (unsigned)d.manufacturer, (unsigned)d.part, (unsigned)d.revision, d.sdk_version);
}
static void uptime(const command_t *cmd) { (void)cmd; printf("uptime: %llu ms\n", (unsigned long long)systime_ms()); }
static void led_report(void) {
    const char *names[] = { "off", "on", "blink" };
    printf("led: %s, period %u ms\n", names[led_task_get_state()], (unsigned)led_task_get_period());
}
static void led_enable(const command_t *cmd) { (void)cmd; led_task_set_state(LED_ON); led_report(); }
static void led_disable(const command_t *cmd) { (void)cmd; led_task_set_state(LED_OFF); led_report(); }
static void led_blink(const command_t *cmd) { (void)cmd; led_task_set_state(LED_BLINK); led_report(); }
static void led_period(const command_t *cmd) {
    uint32_t period;
    if (cmd->argc != 1 || !number(cmd->argv[0], &period)) { printf("error: usage led_period <period_ms>\n"); return; }
    if (!period) { printf("error: period_ms must be greater than 0\n"); return; }
    led_task_set_period(period); led_report();
}
static void button(const command_t *cmd) {
    (void)cmd;
    for (unsigned i = 0; i < PLATFORM_BUTTON_COUNT; ++i) {
        platform_button_t id = (platform_button_t)i;
        printf("button %u: %s, presses %u\n", i + 1, button_task_is_pressed(id) ? "pressed" : "released", (unsigned)button_task_get_press_count(id));
    }
}
static void pi_start(const command_t *cmd) {
    uint32_t terms = 1000000;
    if (cmd->argc > 1 || (cmd->argc && !number(cmd->argv[0], &terms))) { printf("error: usage pi_start [<terms>]\n"); return; }
    if (!terms) { printf("error: terms must be greater than 0\n"); return; }
    if (!pi_task_start(terms)) { printf("error: pi is busy\n"); return; }
    printf("pi: started, %u terms\n", (unsigned)terms);
}
static void pi(const command_t *cmd) {
    (void)cmd;
    switch (pi_task_state()) {
    case PI_NOT_STARTED: printf("pi: not started\n"); break;
    case PI_RUNNING: printf("pi: running\n"); break;
    case PI_DONE: printf("pi: %.9f in %llu ms\n", pi_task_result(), (unsigned long long)pi_task_elapsed_ms()); break;
    }
}
static void profiling(const command_t *cmd) {
    (void)cmd;
#if PROFILING_ENABLED
    for (unsigned i = 0; i < PROFILING_COUNT; ++i) {
        profiling_result_t r;
        if (profiling_get(i, &r)) printf("%-10s count %llu mean %.2f us max %u us\n", r.name, (unsigned long long)r.count, r.mean_us, (unsigned)r.max_us);
    }
#else
    printf("profiling is disabled in this build\n");
#endif
}
static void reset(const command_t *cmd) { (void)cmd; profiling_reset(); printf("profiling reset\n"); }
const api_command_t api_commands[] = {
    { "info", "device passport", info }, { "uptime", "time since reset", uptime },
    { "led_enable", "turn LED on", led_enable }, { "led_disable", "turn LED off", led_disable },
    { "led_blink", "blink LED", led_blink }, { "led_period", "set blink period", led_period },
    { "button", "button state and count", button }, { "pi_start", "start calculation", pi_start },
    { "pi", "calculation status", pi }, { "profiling", "stopwatch results", profiling },
    { "profiling_reset", "reset stopwatches", reset }
};
const size_t api_command_count = sizeof(api_commands) / sizeof(api_commands[0]);

