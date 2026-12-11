#pragma once
#include <stdbool.h>
#include <stdint.h>
typedef enum { PI_NOT_STARTED, PI_RUNNING, PI_DONE } pi_state_t;
void pi_task_init(void);
void pi_task_handle(void);
bool pi_task_start(uint32_t terms);
pi_state_t pi_task_state(void);
double pi_task_result(void);
uint64_t pi_task_elapsed_ms(void);

