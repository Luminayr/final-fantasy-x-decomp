#ifndef FFX_MDC_MODEL_H
#define FFX_MDC_MODEL_H

#include "common.h"

/* One entry per model exported by func_002A7140 or opus_mdc_make_mimic. */
typedef struct MdcModelEntry {
    u8 *pkt;
    void *mat;
    u16 flags;
    u16 model_idx;
    u32 padC;
} MdcModelEntry;

typedef struct MdcHdr {
    struct Chr *chr;
    u16 count;
    u8 mode;
    u8 pad7[9];
    MdcModelEntry entries[0];
} MdcHdr;

/* Character geometry can move after the model packet is built. Both
 * offsets are relative to the beginning of that packet. */
typedef struct MdcGeometryRefs {
    u8 pad00[8];
    s32 positionsOffset;
    s32 normalsOffset;
} MdcGeometryRefs;

typedef struct MdcTransferCue {
    struct Chr *chr;
    MdcHdr *model;
    u8 pad08[8];
} MdcTransferCue;

enum { MDC_TRANSFER_COUNT = 8 };
extern MdcTransferCue D_006F37E0[MDC_TRANSFER_COUNT];
void op_mdc_mem_transfer_cue_free(struct Chr *chr);

u8 *func_002A7318(const MdcHdr *model, s32 index);

#endif
