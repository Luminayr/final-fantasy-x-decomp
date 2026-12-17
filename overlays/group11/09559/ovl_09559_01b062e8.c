#include "common.h"

#include "ovl_resident.h"
#include "../../types/ChrMin.h"

#include "../../types/PartEnt.h"

unsigned short func_0010B948(void *);
struct Chr;
struct Vec4;
void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
PartEnt *func_01B062B0(void);
void func_01B05F18(void);

void func_01B062E8(ChrMin *c, int a1, int n, float scale)
{
    int nbones;
    PartEnt *p;
    float r;

    nbones = func_0010B948(c->hnd);
    while (--n != -1) {
        p = func_01B062B0();
        if (p == 0) {
            break;
        }
        p->a2c = 0;
        p->cb = func_01B05F18;
        p->a28 = a1;
        p->col = 0x40808080;
        r = func_001ACED8() - 1.0f;
        p->s4a = 0;
        p->s48 = 0;
        p->f34 = scale * r;
        p->s40 = func_001ACEA0();
        r = func_001ACED8() - 1.0f;
        func_00107428(c->hnd, (int)(r * (float)nbones), 0, (struct Vec4 *)p);
        p->pos[3] = 1.0f;
    }
}
