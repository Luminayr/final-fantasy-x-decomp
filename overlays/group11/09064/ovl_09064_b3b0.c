#include "common.h"

typedef struct {
    u8 pad00[0x10];
    int *w10;
} TtCfg;

typedef struct {
    u8 pad00[0x40];
    float pos[4];
    int rot[4];
    float scale[4];
    u8 pad70[0x10];
} TtPart;

extern TtCfg *D_01B004F4;
extern u8 D_01B004F8[];
extern TtPart D_01B00530[];
extern void *D_006A3924;
extern void func_00267658(TtPart *, int, int, int);

void func_01B0B3B0(TtPart *p) {
    int idx = p - D_01B00530;
    if (idx == 0) {
        TtCfg *cfg = D_01B004F4;
        int *w10 = cfg->w10;
        register u8 *env __asm__("$3") = D_01B004F8;
        void **slot = &D_006A3924;
        *slot = env;
        func_00267658(p, 0x1000, w10[1], 1);
    } else if (idx == 1) {
        TtCfg *cfg = D_01B004F4;
        int *w10 = cfg->w10;
        register u8 *env __asm__("$3") = D_01B004F8;
        void **slot = &D_006A3924;
        *slot = env;
        func_00267658(p, 0x1000, w10[0], 1);
    }
    p->rot[3] = 1;
    p->pos[0] = 0.0f;
    p->pos[1] = 0.0f;
    p->pos[3] = 1.0f;
    p->pos[2] = 0.0f;
    p->rot[0] = 0;
    p->rot[1] = 0;
    p->rot[2] = 0;
    p->scale[3] = 1.0f;
    p->scale[0] = 0.13197001f;
    p->scale[1] = 0.13197001f;
    p->scale[2] = 0.13197001f;
    __asm__("" : "+m"(p->rot[3]));
}
