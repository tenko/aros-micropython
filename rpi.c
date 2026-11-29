#include "rpi.h"
#define asm __asm__
#include <stdio.h>
#include <string.h>
#include <limits.h>

#include <devices/timer.h>

#include <proto/dos.h>
#include <proto/exec.h>
#include <proto/timer.h>
#include <proto/kernel.h>
#include <proto/mbox.h>

#include <hardware/bcm2708.h>
#include <hardware/videocore.h>

#include "bcm283x.h"
#include "bcm283x_systimer.h"

/* BCM2712 moved the mailbox within the peripheral window. */
#define VCMB_OFFSET_BCM2712             0x013880
#define RPI_VCMB_BASE(peri)             ((void *)(IPTR)((peri) + \
    (((peri) == BCM2712_PERIIOBASE) ? VCMB_OFFSET_BCM2712 : VCMB_OFFSET)))

uint32_t periiobase;
static uint32_t freq_core = 250000000;

struct Device *TimerBase = NULL;
struct timerequest GlobalTimeReq;

// Console input mode
void aros_mode_raw(int mode) {
    if (mode == 0) {
        SetMode(Input(), 0);
    } else {
        SetMode(Input(), 1);
    }
}

// Ctrl + C signal
int aros_ctrl_c(void) {
    if (CheckSignal(SIGBREAKF_CTRL_C)) {
        return 1;
    }
    return 0;
}

// Disable interrupts
void aros_disable(void) {
    Disable();
}

// Enable interrupts
void aros_enable(void) {
    Enable();
}

// System Timers

uint64_t aros_ticks_us(void)
{
    struct EClockVal val;
    ReadEClock(&val);
    return ((uint64_t)val.ev_hi << 32) | (uint64_t)val.ev_lo;
}

void aros_delay_us(uint64_t us)
{
    struct timerequest req;
    struct MsgPort port;

    memset(&port, 0, sizeof(struct MsgPort));
    port.mp_Node.ln_Type = NT_MSGPORT;
    port.mp_SigBit = SIGB_SINGLE;
    port.mp_Flags = PA_SIGNAL;
    port.mp_SigTask = FindTask(NULL);
    NEWLIST(&port.mp_MsgList);

    req.tr_node.io_Message.mn_Node.ln_Type = 0;
    req.tr_node.io_Message.mn_ReplyPort = &port;
    req.tr_node.io_Device = GlobalTimeReq.tr_node.io_Device;
    req.tr_node.io_Unit = GlobalTimeReq.tr_node.io_Unit;
    req.tr_node.io_Command = TR_ADDREQUEST;
    req.tr_time.tv_secs = us / 1000000ULL;
    req.tr_time.tv_micro = us % 1000000;

    DoIO((struct IORequest *)&req);
}

void aros_delay_ms(uint32_t delay) {
    aros_delay_us(1000*delay);
}

// Clock

static UQUAD vcQueryCoreClock(void)
{
    APTR MBoxBase = NULL;
    unsigned int *raw, *msg;
    UQUAD rate = 0;

    if ((MBoxBase = OpenResource((const unsigned char *)"mbox.resource")) == NULL)
        return 0;

    raw = AllocMem(MBOX_MSG_ALIGN + (MBOX_MSG_ALIGN - 1), MEMF_PUBLIC | MEMF_CLEAR);
    if (!raw)
        return 0;
    msg = (unsigned int *)((((IPTR)raw) + (MBOX_MSG_ALIGN - 1)) & ~(IPTR)(MBOX_MSG_ALIGN - 1));

    msg[0] = AROS_LONG2LE(8 * sizeof(unsigned int));
    msg[1] = AROS_LONG2LE(VCTAG_REQ);
    msg[2] = AROS_LONG2LE(VCTAG_GETCLKRATE);
    msg[3] = AROS_LONG2LE(2 * sizeof(unsigned int));    /* value buffer size */
    msg[4] = 0;                                         /* req/resp code */
    msg[5] = AROS_LONG2LE(VCCLOCK_CORE);
    msg[6] = 0;
    msg[7] = 0;                                         /* end tag */

    if (MBoxCall((void *)RPI_VCMB_BASE(periiobase), VCMB_PROPCHAN, msg) == (volatile unsigned int *)msg &&
            (AROS_LE2LONG(msg[4]) & VCTAG_RESP))
    {
        rate = AROS_LE2LONG(msg[6]);
    }
    FreeMem(raw, MBOX_MSG_ALIGN + (MBOX_MSG_ALIGN - 1));
    return rate;
}

// Core clock speed
uint32_t rpi_freq_core() {
    return freq_core;
}

int rpi_init() {
    APTR KernelBase = OpenResource((const unsigned char *)"kernel.resource");
    periiobase = (uint32_t)(KernelBase ? (IPTR)KrnGetSystemAttr(KATTR_PeripheralBase) : 0);
    if ((periiobase == 0) || (periiobase == BCM2712_PERIIOBASE)) // RPi5 not supported
        goto fail;

    freq_core = vcQueryCoreClock();
    if (freq_core == 0)
        goto fail;

    if (OpenDevice("timer.device", UNIT_MICROHZ, &GlobalTimeReq.tr_node, 0) != 0)
		goto fail;

    TimerBase = (struct Library *)GlobalTimeReq.tr_node.io_Device;

    return 1;
fail:
    return 0;
}

void rpi_deinit() {
    if (GlobalTimeReq.tr_node.io_Device)
	{
		CloseDevice(&GlobalTimeReq.tr_node);
		GlobalTimeReq.tr_node.io_Device = NULL;
		TimerBase = NULL;
	}
}
