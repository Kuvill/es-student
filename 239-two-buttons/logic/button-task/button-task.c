#include "button-task/button-task.h"
#include "systime/systime.h"
#define DEBOUNCE_US 20000u
#define LONG_PRESS_US 1000000u
typedef enum { RELEASED, DEBOUNCE_PRESS, PRESSED, DEBOUNCE_RELEASE } button_state_t;
typedef struct {
    button_state_t state;
    uint64_t changed_us, pressed_us;
    uint32_t presses;
    bool long_fired;
    button_task_callback_t on_press, on_long_press;
} button_t;
static button_t buttons[PLATFORM_BUTTON_COUNT];
void button_task_init(platform_button_t id, button_task_callback_t on_press, button_task_callback_t on_long_press) {
    if (id >= PLATFORM_BUTTON_COUNT) return;
    buttons[id] = (button_t){ .on_press = on_press, .on_long_press = on_long_press };
}
void button_task_handle(void) {
    uint64_t now = systime_us();
    for (unsigned i = 0; i < PLATFORM_BUTTON_COUNT; ++i) {
        button_t *b = &buttons[i]; bool down = platform_button_read((platform_button_t)i);
        switch (b->state) {
        case RELEASED: if (down) { b->state = DEBOUNCE_PRESS; b->changed_us = now; } break;
        case DEBOUNCE_PRESS:
            if (!down) b->state = RELEASED;
            else if (now - b->changed_us >= DEBOUNCE_US) {
                b->state = PRESSED; b->pressed_us = now; b->long_fired = false; b->presses++;
                if (!b->on_long_press && b->on_press) b->on_press();
            }
            break;
        case PRESSED:
            if (!down) { b->state = DEBOUNCE_RELEASE; b->changed_us = now; }
            else if (b->on_long_press && !b->long_fired && now - b->pressed_us >= LONG_PRESS_US) {
                b->long_fired = true; b->on_long_press();
            }
            break;
        case DEBOUNCE_RELEASE:
            if (down) b->state = PRESSED;
            else if (now - b->changed_us >= DEBOUNCE_US) {
                b->state = RELEASED;
                if (b->on_long_press && !b->long_fired && b->on_press) b->on_press();
            }
            break;
        }
    }
}
bool button_task_is_pressed(platform_button_t id) {
    if (id >= PLATFORM_BUTTON_COUNT) return false;
    return buttons[id].state == PRESSED || buttons[id].state == DEBOUNCE_RELEASE;
}
uint32_t button_task_get_press_count(platform_button_t id) { return id < PLATFORM_BUTTON_COUNT ? buttons[id].presses : 0; }

