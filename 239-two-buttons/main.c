#include "firmware.h"
#include "platform/platform.h"
#include "logging/log.h"
#include "stdio-text-protocol/stdio-text-protocol.h"
#include "profiling/profiling.h"
#include "api/api.h"
#include "led-task/led-task.h"
#include "button-task/button-task.h"
#include "pi-task/pi-task.h"
enum { WATCH_LOOP, WATCH_COMMAND, WATCH_LED, WATCH_BUTTON, WATCH_PI };
int main(void) {
    platform_init(); LOG_INF("%s %s\n", FIRMWARE_NAME, FIRMWARE_VERSION);
    stdio_text_protocol_init(); led_task_init();
    button_task_init(PLATFORM_BUTTON_LED, led_task_next_state, led_task_blink);
    button_task_init(PLATFORM_BUTTON_PERIOD, led_task_next_period, NULL);
    pi_task_init();
    profiling_stopwatch_init(WATCH_LOOP, "loop"); profiling_stopwatch_init(WATCH_COMMAND, "command");
    profiling_stopwatch_init(WATCH_LED, "led"); profiling_stopwatch_init(WATCH_BUTTON, "button");
    profiling_stopwatch_init(WATCH_PI, "pi");
    while (1) {
        profiling_start(WATCH_LOOP);
        profiling_start(WATCH_COMMAND);
        const command_t *command = stdio_text_protocol_handle();
        if (command) api_handle(command);
        profiling_stop(WATCH_COMMAND);
        profiling_start(WATCH_LED); led_task_handle(); profiling_stop(WATCH_LED);
        profiling_start(WATCH_BUTTON); button_task_handle(); profiling_stop(WATCH_BUTTON);
        profiling_start(WATCH_PI); pi_task_handle(); profiling_stop(WATCH_PI);
        profiling_stop(WATCH_LOOP);
    }
}

