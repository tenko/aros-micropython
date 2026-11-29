#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "py/mphal.h"
#include "py/runtime.h"

#include "rpi.h"

// CLI
extern int mp_interrupt_char;
int mp_hal_get_interrupt_char(void) {
    return mp_interrupt_char;
}

void mp_aros_hook(void) {
    if (aros_ctrl_c() == 1) {
        if (MP_STATE_MAIN_THREAD(mp_pending_exception) == MP_OBJ_FROM_PTR(&MP_STATE_VM(mp_kbd_exception))) {
            // this is the second time we are called, so die straight away
            exit(1);
        }
        mp_sched_keyboard_interrupt();
    }
}

void mp_hal_stdio_mode_raw(void) {
    aros_mode_raw(1);
}

void mp_hal_stdio_mode_orig(void) {
    aros_mode_raw(0);
}

// Interrupts
uint32_t mp_hal_disable(void) {
    aros_disable();
    return 0;
}

void mp_hal_enable(uint32_t i) {
    aros_enable();
}

// Time and delay

void mp_hal_delay_ms(mp_uint_t ms) {
    aros_delay_us(ms * 1000);
}

void mp_hal_delay_us(mp_uint_t us) {
    aros_delay_us(us);
}

mp_uint_t mp_hal_get_cpu_freq(void) {
    return rpi_freq_core();
}

mp_uint_t mp_hal_ticks_cpu(void) {
    return aros_ticks_us();
}

mp_uint_t mp_hal_ticks_us(void) {
    return aros_ticks_us();
}

mp_uint_t mp_hal_ticks_ms(void) {
    return aros_ticks_us() / 1000;
}

void mp_hal_get_random(size_t n, uint8_t *buf) {
    for (size_t i = 0; i < n; ++i) {
        buf[i] = random() & 0xFF;
    }
}
