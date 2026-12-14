#include "common.h"

typedef struct {
    u8 pad00[0x40];
    float pos[4];
    s32 rot[4];
    float scale[4];
    u8 pad70[0x10];
} PppObj;

extern float D_01B00954;
extern PppObj D_01B00B10[];
extern s32 D_01B00F58;
extern s32 D_01B00F60[];

typedef struct {
    u8 pad00[0x10];
    int *params;
} Config;

extern Config *D_01B009D0;
extern int D_01B009BC;
extern void *D_006A3924;
extern u8 D_01B009D8[];
extern u8 *D_01B00F54;
extern void *MsGetChrHandle(int);
extern int func_001C5E90(int, int, int);
struct PppMngFull;
extern void _pppStartPart(struct PppMngFull *mng, s32 a1, u32 *pdt, s32 a3);
struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);

int func_01B02488(PppObj *p)
{
    int index = p - D_01B00B10;
    void *actor;
    float scale;

    if (D_01B00F58 - 1 < index) {
        return 1;
    }
    if (!D_01B00F60[index]) {
        func_001C5E90(D_01B009BC, D_01B00F54[index], 0);
        return 1;
    }
    actor = MsGetChrHandle(D_01B00F54[index]);
    {
        Config *cfg;
        int *args;
        void **slot;
        slot = &D_006A3924;
        cfg = D_01B009D0;
        args = cfg->params;
        *slot = D_01B009D8;
        _pppStartPart((struct PppMngFull *)p, 0x1000, (u32 *)args[2], 1);
    }
    Ch_OptposGet(actor, 16, p->pos);
    {
        int one;
        p->rot[0] = 0;
        one = 1;
        scale = D_01B00954;
        *(volatile float *)&p->scale[3] = 1.0f;
        p->rot[3] = one;
        *(volatile float *)&p->scale[2] = scale;
        p->rot[1] = 0;
        *(volatile int *)&p->rot[2] = 0;
        p->scale[0] = scale;
        *(volatile float *)&p->scale[1] = scale;
    }
    return 1;
}
