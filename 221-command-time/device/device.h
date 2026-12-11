#pragma once
#define DEVICE_NAME "es-led-module"
#define FIRMWARE_VERSION "1.1.0"
#define DEVICE_PROJECT "221-command-time"
#define DEVICE_REPO "https://github.com/kuvill/es-student"
#ifndef DEVICE_BOARD
#define DEVICE_BOARD "unknown"
#endif
void device_info(void);
