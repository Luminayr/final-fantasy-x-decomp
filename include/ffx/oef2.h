#ifndef FFX_OEF2_H
#define FFX_OEF2_H

#include "common.h"

/* Resource offsets are relative to the header. Slot 15 points to the
 * relocation header, whose cnt[0] marks whether fixups have run. */
typedef struct Oef2Hdr {
    u32 off[16];
    u16 cnt[16];
} __attribute__((aligned(8))) Oef2Hdr;

void *op_oef2_a_get(Oef2Hdr *base, int kind, int index);

#endif
