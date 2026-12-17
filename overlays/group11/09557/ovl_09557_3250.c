#include "common.h"

typedef struct {
    u8 pad00[0x18];
    int state;
    int timer;
    u8 pad20[0x2C8];
    int flags;
} Obj9557;

typedef struct {
    void *p0;
    Obj9557 *o;
} TaskArg;

extern void func_01B0F1F0(void *);

#define SHARED_FN func_01B03250
#include "shared/func_01B02CD8_09557.inc.c"
#undef SHARED_FN
