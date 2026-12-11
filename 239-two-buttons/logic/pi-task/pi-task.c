#include "pi-task/pi-task.h"
#include "systime/systime.h"
#define PI_TERMS_PER_CALL 32u
static pi_state_t state;
static uint32_t count, target;
static double sum, sign, result;
static uint64_t start_us, elapsed_ms;
void pi_task_init(void) { state = PI_NOT_STARTED; }
bool pi_task_start(uint32_t terms) {
    if (state == PI_RUNNING || terms == 0) return false;
    count = 0; target = terms; sum = 0; sign = 1; start_us = systime_us(); state = PI_RUNNING; return true;
}
void pi_task_handle(void) {
    if (state != PI_RUNNING) return;
    for (unsigned i = 0; i < PI_TERMS_PER_CALL && count < target; ++i) {
        sum += sign / (2.0 * count + 1.0); sign = -sign; ++count;
    }
    if (count == target) { result = 4.0 * sum; elapsed_ms = (systime_us() - start_us) / 1000; state = PI_DONE; }
}
pi_state_t pi_task_state(void) { return state; }
double pi_task_result(void) { return result; }
uint64_t pi_task_elapsed_ms(void) { return elapsed_ms; }

