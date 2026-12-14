#ifndef OVL_09168_PART_BINDINGS_H
#define OVL_09168_PART_BINDINGS_H

#include "ffx/script_slot.h"

typedef struct {
    unsigned short key;
    unsigned short callbackIndex;
    /* Nonzero entries select bytes relative to ScriptWork.data. */
    unsigned short offsets[13];
    unsigned char pad1E[0x22];
} PartBinding;

typedef struct {
    struct PppMngFull *owner;
    void *reserved;
    char *data[13];
} PartPointers;

extern PartPointers D_01B00520;
void func_01B00F98(struct ScriptWork *work, void *context);

#endif
