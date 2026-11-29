#ifndef MICROPY_INCLUDED_RPI_RPI_H
#define MICROPY_INCLUDED_RPI_RPI_H
#include <stdint.h>

int rpi_init();
void aros_mode_raw(int mode);
int aros_ctrl_c(void);
uint32_t rpi_freq_core();
void aros_disable(void);
void aros_enable(void);
uint64_t aros_ticks_us(void);
void aros_delay_us(uint64_t us);
void aros_delay_ms(uint32_t delay);
void rpi_deinit();

#endif // MICROPY_INCLUDED_RPI_RPI_H
