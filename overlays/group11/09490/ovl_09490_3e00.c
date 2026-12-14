#include "common.h"

struct Chr;
struct Vec4;
extern void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern void func_00110718(s32, s32);
extern s32 func_01B03CD8(void);

void func_01B03E00(float *arg0) {
    func_00107428((struct Chr *)func_01B03CD8(), 0, 0, (struct Vec4 *)arg0);
    arg0[3] = 1.0f;
}

void func_01B03E48(void) {
    func_00110718(func_01B03CD8(), 1);
}

void func_01B03E70(void) {
    func_00110718(func_01B03CD8(), 0);
}
