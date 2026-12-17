#include "p8_types.h"

typedef struct {
    u8 pad00[0x6274];
    void *p6274;
    u8 pad6278[0x30];
    int w62A8;
} OvlState_09209_01b034a0;

extern OvlState_09209_01b034a0 *D_01B0BD58;

extern void func_01B02D20(void);
extern P8Task *func_01B072E8(P8TaskFn);
extern void func_01B07368(void *);
extern void func_01B074B0(P8Task *);

void func_01B034A0(P8Task *task)
{
    func_01B02D20();
}

void func_01B034A8(void)
{
    OvlState_09209_01b034a0 *s = D_01B0BD58;

    s->w62A8 = 20;
    s->p6274 = func_01B072E8(func_01B034A0);
    func_01B074B0(s->p6274);
}

void func_01B034E8(void)
{
    OvlState_09209_01b034a0 *s = D_01B0BD58;

    if (s->p6274 != 0) {
        func_01B07368(s->p6274);
        s->p6274 = 0;
    }
}
