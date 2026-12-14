#include "p8_character_path.h"
/* EE Battle-Effect Overlay: group 0x11, file 09244 (0x01B00AF8..0x01B00C20)
 * Load base: 0x01B00000, .text: 0x01B00AF8..0x01B00C20 (1 function)
 */
#include "task_transition.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

extern u8 D_01B05128[];
extern P8CharacterPath D_01B05610[2];
extern int D_01B057F0;
extern u8 D_01B057F8[];
extern void *D_01B0583C;

extern void func_01B00800(P8Task *);

int func_01B00D90(int);
void func_001B72F0(int, void *);
void func_01B04C88(P8CharacterPath *, int, void *, int, float, float, float);
int func_01B02A80(void *);
int func_01B039E0(void *, void *);

void func_01B00AF8(P8Task *t)
{
    Vec4 v;
    int done = 0;
    int r1;
    int r2;

    if (D_01B057F0 == 0) {
        if (D_01B05610[0].flags & P8_PATH_COMPLETE) {
            P8CharacterPath *s = &D_01B05610[1];
            func_001B72F0(func_01B00D90(-1), &v);
            func_01B04C88(s, -1, &v, 0x18, 0.5f, 0.75f, 0.99f);
            s->delay = 0x28;
            /* DEBT(ORDER): Commit the start delay before marking the sequence complete. */
            __asm__("" : "+m"(s->delay));
            s->sequenceDone = 1;
            D_01B057F0 = 1;
        }
    } else {
        int flg = D_01B05610[1].flags & P8_PATH_COMPLETE;
        done = flg != 0;
    }

    r1 = func_01B02A80(D_01B05128);
    r2 = func_01B039E0(D_01B057F8, D_01B0583C);
    if (r2 == 1 && r1 == 1 && done == 1) {
        SetTaskCountdown(t, 3, func_01B00800);
    }
}
