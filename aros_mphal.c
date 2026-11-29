#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "py/mphal.h"
#include "py/runtime.h"

#include "rpi.h"

// CLI
static int mp_interrupt_char = -1;

void mp_hal_set_interrupt_char(int c) {
    mp_interrupt_char = c;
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
