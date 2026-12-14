#include "scene.h"

extern int D_01B0062C;
extern void func_00110220(struct Chr *, float *, float *, float *);
extern void func_00108910(struct Chr *, int, float *);
extern float func_001109B0(struct Chr *);
extern float func_00110180(struct Chr *);
extern int func_001B6BB0(int, float *);
extern s8 func_00110818(struct Chr *chr);
extern void func_001101D0(struct Chr *, float, float, float);
extern void func_00110188(struct Chr *, float, float);

void func_01B00CF0(int a0, float *out, int mode)
{
    float tmp[4];
    struct Chr *chr = func_01B00C08(a0);

    func_00110220(chr, &out[0], &out[1], &out[2]);
    switch (mode) {
    case 0:
        break;
    case 1:
        func_00108910(chr, 6, tmp);
        out[1] = tmp[1];
        break;
    case 2:
        {
            float h = func_001109B0(chr);
            func_00108910(chr, 6, tmp);
            out[1] = tmp[1] - h * 0.5f;
        }
        break;
    case 3:
        out[1] = func_00110180(chr);
        break;
    }
    out[3] = 1.0f;
}

void func_01B00DD8(int a0, float *v)
{
    if (D_01B0062C == 0) {
        func_001B6BB0(func_01B00BE0(a0), v);
    } else {
        struct Chr *chr = func_01B00C08(a0);
        if (func_00110818(chr) == 0) {
            func_001101D0(chr, v[0], v[1], v[2]);
        } else {
            func_00110188(chr, v[0], v[2]);
        }
    }
}
