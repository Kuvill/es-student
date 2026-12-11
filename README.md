# es-student

[![2.2.1](https://github.com/kuvill/es-student/actions/workflows/check-2-2-1.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-2-1.yml)

[![2.2.2](https://github.com/kuvill/es-student/actions/workflows/check-2-2-2.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-2-2.yml)

[![2.2.3](https://github.com/kuvill/es-student/actions/workflows/check-2-2-3.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-2-3.yml)

[![2.2.4](https://github.com/kuvill/es-student/actions/workflows/check-2-2-4.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-2-4.yml)

[![2.2.5](https://github.com/kuvill/es-student/actions/workflows/check-2-2-5.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-2-5.yml)

## Lesson 2.3

Build the two projects with the local SDK configuration:

    source build/exports.sh
    cmake -S 231-firmware-template -B build/231
    cmake --build build/231
    cmake -S 239-two-buttons -B build/239
    cmake --build build/239

Flash the 231 firmware and run 0python check-2-3-8.py0 from the 231-firmware-template directory to capture the acceptance log; the script requires pyserial. Connect the button between GP15 and ground. Test the LED and button manually too.

The 239 project adds a button between GP14 and ground. A short press on GP15 changes the LED mode on release, while a one-second hold selects blinking. GP14 cycles the blink period. Test both buttons manually.

To disable profiling, configure with 0-DPROFILING_ENABLED=00.

[![2.3.1](https://github.com/kuvill/es-student/actions/workflows/check-2-3-1.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-3-1.yml)

[![2.3.2](https://github.com/kuvill/es-student/actions/workflows/check-2-3-2.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-3-2.yml)

[![2.3.3](https://github.com/kuvill/es-student/actions/workflows/check-2-3-3.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-3-3.yml)

[![2.3.4](https://github.com/kuvill/es-student/actions/workflows/check-2-3-4.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-3-4.yml)

[![2.3.5](https://github.com/kuvill/es-student/actions/workflows/check-2-3-5.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-3-5.yml)

[![2.3.6](https://github.com/kuvill/es-student/actions/workflows/check-2-3-6.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-3-6.yml)

[![2.3.7](https://github.com/kuvill/es-student/actions/workflows/check-2-3-7.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-3-7.yml)

[![2.3.8](https://github.com/kuvill/es-student/actions/workflows/check-2-3-8.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-3-8.yml)

[![2.3.9](https://github.com/kuvill/es-student/actions/workflows/check-2-3-9.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-3-9.yml)

[![2.3.9d](https://github.com/kuvill/es-student/actions/workflows/check-2-3-9d.yml/badge.svg)](https://github.com/kuvill/es-student/actions/workflows/check-2-3-9d.yml)
