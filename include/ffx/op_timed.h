#ifndef FFX_OP_TIMED_H
#define FFX_OP_TIMED_H

#include "common.h"

/* Each EE argument holds a pointer or a 32-bit value such as a slot or priority. */
typedef void (*OpTimedHandler)(void *arg0, void *arg1);

/* Registration returns a bank-local ID or -1. A zero count repeats until removal. */
s32 func_002B2D58(OpTimedHandler fn, void *arg0, void *arg1, u16 count, s32 bank);
s32 func_002B2DF0(OpTimedHandler fn, void *arg0, void *arg1, u16 count);
s32 func_002B2E10(OpTimedHandler fn, void *arg0, void *arg1, u16 count);
s32 func_002B2E30(OpTimedHandler fn, void *arg0, void *arg1, u16 count);
s32 func_002B2E50(OpTimedHandler fn, void *arg0, void *arg1, u16 count);
void func_002B2E70(u32 id, s32 bank);
void func_002B2F10(u32 id);
void func_002B2F18(u32 id);
void func_002B2F20(u32 id);
void func_002B2F28(u32 id);

#endif
