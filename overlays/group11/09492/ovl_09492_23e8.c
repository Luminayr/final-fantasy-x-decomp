#include "scene.h"

extern u8 D_01B0EA20[];

extern void func_01B01B70(TargetMotion *);
extern int func_01B01C88(TargetMotion *);
extern int func_01B01CE0(TargetMotion *);
extern int func_01B01E18(TargetMotion *);
extern int func_01B02078(TargetMotion *);
extern void func_01B021B0(TargetMotion *);
extern void func_01B02358(TargetMotion *);
extern void func_01B029C0(int, float);
extern void func_01B02A30(int, void *, int);
extern void func_01B04770(State9078 *, int);
extern void func_01B04A40(void *, int, void *, int);
extern float func_01B06358(float, float);

void func_01B023E8(P9Vm *a0)
{
    float pos[4];
    TargetMotion *s = &D_01B09098->motion;

    switch (s->phase) {
    case 0:
        func_01B01B70(s);
        s->phase = 1;
        s->next++;
        break;
    case 1:
        {
            int r1 = func_01B01E18(s);
            int r2 = func_01B01C88(s);
            if (r2 == 1 || r1 == 1) {
                func_01B021B0(s);
                s->phase = 2;
            }
        }
        break;
    case 2:
        {
            int r1 = func_01B02078(s);
            if (r1 == 1) {
                if (s->next < s->count) {
                    s->phase = 0;
                } else {
                    func_01B04770(&D_01B09078, 0);
                    a0->state = r1;
                }
            } else if (s->remaining == 0x17) {
                func_01B02A30(-1, pos, 0);
                func_01B04A40(D_01B0EA20, 2, pos, 0x100);
                {
                    /* DEBT(REG): Use a0 for the vector destination before the copy. */
                    register void *d __asm__("$4") = s->turnRotation;
                    /* DEBT(ORDER): Materialize the destination address before copying the vector. */
                    __asm__("" : "+r"(d));
                    copy_vec4_a3(d, s->targetRotation);
                }
                {
                    /* DEBT(REG): Keep the countdown constant in v1 across the reset stores. */
                    register int ten __asm__("$3") = 10;
                    s->turnFrames = ten;
                }
            }
        }
        break;
    case 3:
        func_01B01B70(s);
        s->phase = 4;
        break;
    case 4:
        {
            int r1 = func_01B01E18(s);
            int r2 = func_01B01CE0(s);
            if (r2 == 1 || r1 == 1) {
                func_01B02358(s);
                s->phase = 2;
            }
        }
        break;
    }

    if (s->turnFrames > 0) {
        float ang;
        float t;
        s->turnFrames--;
        ang = func_01B06358(s->initialRotation[1], s->turnRotation[1]);
        t = (float)s->turnFrames / 10.0f;
        ang = ang * (1.0f - t) + s->initialRotation[1] * t;
        if (ang > 3.14159274f) {
            ang -= 6.28318548f;
        } else if (ang < -3.14159274f) {
            ang += 6.28318548f;
        }
        func_01B029C0(-1, ang);
    }
}
