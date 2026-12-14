#include "scene.h"

extern int func_001CE048(int);
extern u8 *func_001E53D0(int, int *);
extern int func_001BB3F0(int, int, int *, int *, int *);

void func_01B00A30(int a0_in)
{
    /* DEBT(REG): pin a0 to $s7 to match $s6/$s7 tie with sum */
    register int a0 __asm__("$23") = a0_in;
    int i;
    int sum;
    u8 *p;
    SceneTargets *ctx = &D_01B00620;

    ctx->mode = 0;
    i = 0;
    while (1) {
        ctx->ids[i] = 0xFF;
        ctx->byId.handles[i] = -1;
        if (++i >= 32) {
            break;
        }
    }

    i = 0;
    sum = 0;
    ctx->caster = func_001CE048(a0);
    ctx->casterObj = func_01B01BF0(ctx->caster);
    p = func_001E53D0(a0, &ctx->count);
    if (ctx->count > 0) {
        /* DEBT(ORDER): EE GCC keeps one pointer per damage output. A single
         * record cursor changes the saved registers and loop schedule. */
        int *pc = &ctx->damage[0].c;
        int *pb = &ctx->damage[0].b;
        int *pa = &ctx->damage[0].a;
        do {
            u8 id = p[i];
            int n;
            ctx->ids[i] = id;
            ctx->byId.objects[id] = func_01B01BF0(id);
            n = func_001BB3F0(a0, id, pa, pb, pc);
            pc[1] = n; /* hits follows the third damage output. */
            sum += n;
            pb += 4;
            pa += 4;
            pc += 4;
            i++;
        } while (i < ctx->count);
    }
    ctx->totalHits = sum;
    ctx->order = ctx->ids;
}
