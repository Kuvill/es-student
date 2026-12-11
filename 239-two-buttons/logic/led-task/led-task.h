#pragma once
#include <stdint.h>
typedef enum { LED_OFF, LED_ON, LED_BLINK } led_state_t;
void led_task_init(void);
void led_task_handle(void);
void led_task_set_state(led_state_t state);
void led_task_next_state(void);
void led_task_set_period(uint32_t period_ms);
led_state_t led_task_get_state(void);
uint32_t led_task_get_period(void);
void led_task_next_period(void);
void led_task_blink(void);

