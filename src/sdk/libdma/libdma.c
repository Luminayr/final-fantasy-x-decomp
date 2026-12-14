/* tu_348 0x2dba00-0x2dc110: medium; libdma (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/w11.h"
#include "ffx/v7.h"
#include "ffx/s2.h"

/* DEBT(CAST) */ /* DEBT(FAKE) */
s32 func_002DBA00(s32 arg0) {
    s32 p;
    register s32 m1 __asm__("$3");

    p = 0x10000000;
    m1 = 0xFFFF0000;
    __asm__("" : "+r"(p), "+r"(m1));
    p |= 0xE060;
    m1 |= 0xFFFF;
    p = *(s32 *)p;
    if (arg0 != m1) {
        *(s32 *)0x1000E060 = arg0;
    }
    return p;
}

static inline int dmaActive(const DmaControl *control)
{
    return control->bits.start;
}

static inline void dmaStopOnTimeout(volatile V7DmaChan *channel)
{
    DmaControl updated;
    DmaControl current;

    func_002EF240(D_005769B0);
    current.word = channel->chcr;
    if (dmaActive(&current)) {
        do {
            updated = current;
            updated.bits.start = 0;
            current = updated;
        } while (dmaActive(&current));
        channel->chcr = current.word;
    }
}

static inline void dmaWait(volatile V7DmaChan *channel)
{
    int timeout = 0x1000000;

    while (channel->chcr & 0x100) {
        timeout--;
        if (timeout < 0) {
            dmaStopOnTimeout(channel);
        }
    }
}

void func_002DBA28(void *address, int memory) {
    volatile V7DmaChan *channel = address;
    DmaControl control;

    dmaWait(channel);
    if (channel->tadr != 0xffffffffU) {
        channel->tadr = memory;
    }
    control.word = channel->chcr;
    channel->qwc = 0;
    control.bits.mode = 1;
    control.bits.direction = 1;
    control.bits.start = 1;
    channel->chcr = control.word;
}

void func_002DBB00(void *address, int memory, int count) {
    volatile V7DmaChan *channel = address;
    DmaControl control;

    dmaWait(channel);
    if (channel->madr != 0xffffffffU) {
        channel->madr = memory;
    }
    control.word = channel->chcr;
    channel->qwc = count;
    control.bits.mode = 0;
    control.bits.direction = 1;
    control.bits.start = 1;
    channel->chcr = control.word;
}

void func_002DBBE8(void *address, int memory, int count) {
    volatile V7DmaChan *channel = address;
    DmaControl control;

    dmaWait(channel);
    if (channel->madr != 0xffffffffU) {
        channel->madr = memory;
    }
    control.word = channel->chcr;
    channel->qwc = count;
    control.bits.mode = 2;
    control.bits.direction = 1;
    control.bits.start = 1;
    channel->chcr = control.word;
}

void func_002DBCD0(void *address) {
    volatile V7DmaChan *channel = address;
    DmaControl control;

    dmaWait(channel);
    control.word = channel->chcr;
    channel->qwc = 0;
    control.bits.mode = 1;
    control.bits.direction = 0;
    control.bits.start = 1;
    channel->chcr = control.word;
}

void func_002DBD98(void *address, int memory, int count) {
    volatile V7DmaChan *channel = address;
    DmaControl control;

    dmaWait(channel);
    if (channel->madr != 0xffffffffU) {
        channel->madr = memory;
    }
    control.word = channel->chcr;
    channel->qwc = count;
    control.bits.mode = 0;
    control.bits.direction = 0;
    control.bits.start = 1;
    channel->chcr = control.word;
}

void func_002DBE88(void *address, int memory, int count) {
    volatile V7DmaChan *channel = address;
    DmaControl control;

    dmaWait(channel);
    if (channel->madr != 0xffffffffU) {
        channel->madr = memory;
    }
    control.word = channel->chcr;
    channel->qwc = count;
    control.bits.mode = 2;
    control.bits.direction = 0;
    control.bits.start = 1;
    channel->chcr = control.word;
}

int func_002DBF78(int address, int mode, int timeout) {
    /* DEBT(CAST): callers pass the DMA register address as an integer. */
    volatile V7DmaChan *channel = (volatile V7DmaChan *)address;

    if (mode == 1) {
        return (channel->chcr >> 8) & 1;
    }
    if (timeout == 0) {
        timeout = 0x1000000;
    }
    while (channel->chcr & 0x100) {
        timeout--;
        if (timeout < 0) {
            dmaStopOnTimeout(channel);
        }
    }
    return 0;
}

int func_002DC040(void *address, unsigned int end, int mode, int timeout) {
    volatile V7DmaChan *channel = address;

    if (mode == 1) {
        return channel->madr < end;
    }
    if (timeout == 0) {
        timeout = 0x1000000;
    }
    while (channel->madr < end) {
        timeout--;
        if (timeout < 0) {
            dmaStopOnTimeout(channel);
        }
    }
    return 0;
}
