#ifndef FFX_MODEL_WORK_H
#define FFX_MODEL_WORK_H

#include "common.h"

struct Chr;

void *Sg_PacketGetPtr(void);
void func_002A7140(void *buffer, struct Chr *chr, s32 mode, s32 flag, s32 check_mimic, void *work);
void func_002A72F8(void *buffer, struct Chr *chr, s32 mode, void *work);
void func_002A7308(void *buffer, struct Chr *chr, s32 mode, void *work);

#endif
