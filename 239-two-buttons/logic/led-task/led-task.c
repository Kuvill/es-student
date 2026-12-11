#include "led-task/led-task.h"
#include <stdbool.h>
#include "platform/platform.h"
#include "systime/systime.h"
static led_state_t state;
static bool on;
static uint32_t period_ms;
static uint64_t last_us;
void led_task_set_state(led_state_t next) {
    state = next; on = next != LED_OFF; platform_led_set(on); last_us = systime_us();
}
void led_task_init(void) { period_ms = 1000; led_task_set_state(LED_BLINK); }
void led_task_handle(void) {
    switch (state) {
    case LED_OFF: case LED_ON: break;
    case LED_BLINK:
        if (systime_period_elapsed(&last_us, (uint64_t)period_ms * 500)) { on = !on; platform_led_set(on); }
        break;
    }
}
void led_task_next_state(void) { led_task_set_state((led_state_t)((state + 1) % 3)); }
void led_task_set_period(uint32_t period) { if (period) { period_ms = period; last_us = systime_us(); } }
led_state_t led_task_get_state(void) { return state; }
uint32_t led_task_get_period(void) { return period_ms; }
void led_task_blink(void) { led_task_set_state(LED_BLINK); }
void led_task_next_period(void) {
    if (period_ms == 250) led_task_set_period(500);
    else if (period_ms == 500) led_task_set_period(1000);
    else led_task_set_period(250);
}

