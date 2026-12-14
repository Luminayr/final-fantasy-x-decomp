#include "scene.h"

extern int D_01B004A0[];
extern int D_01B004B0[];

extern void func_01B02A30(int, void *, int);
extern float func_01B02908(int);
extern int func_001AF358(void);
extern int func_01B02EA8(int);
extern void func_01B00EE0(int);

void func_01B00D88(void)
{
    TargetScene *s2 = D_01B09098;
    TargetMotion *s1 = &s2->motion;
    /* DEBT(REG): Keep the lookup key in a2 for both preset searches. */
    register int id __asm__("$6");
    /* DEBT(REG): Keep the lookup key in a2 for both preset searches. */
    /* DEBT(REG): Advance the preset index in a1. */
    register int idx __asm__("$5");
    int res;

    func_01B02A30(-1, s2->origin, 0);
    s2->yaw = func_01B02908(-1);
    id = func_001AF358();
    /* DEBT(ORDER): Finish the key lookup before scanning the preset table. */
    __asm__("" : "+r"(id) : : "memory");

    res = -1;
    idx = 0;
    {
        int *p0;
        int v = D_01B004A0[0];
        p0 = D_01B004A0;
        while (v != -1) {
            if (v == id) {
                res = idx;
                break;
            }
            p0++;
            v = *p0;
            idx++;
        }
    }
    s1->preset = res;
    if (res == -1) {
        id = func_01B02EA8(0);
        /* DEBT(ORDER): Finish the key lookup before scanning the preset table. */
        __asm__("" : "+r"(id) : : "memory");
        idx = 0;
        {
            int *p0;
            int v = D_01B004B0[0];
            p0 = D_01B004B0;
            while (v != -1) {
                if (v == id) {
                    res = idx;
                    break;
                }
                p0++;
                v = *p0;
                idx++;
            }
        }
        if (res != -1) {
            s1->alternate = res;
            s1->preset = -2;
        }
    }

    s1->limitRadius = 0;
    s1->alternateSide = 0;
    func_01B00EE0(-1);
    s2->character = -1;
    s2->done = 0;
    D_01B09078.f14 = 1;
}
