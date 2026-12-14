#include "p8_character_path.h"
extern P8CharacterPath g_7100;

extern void func_01B019B0(int, void *);
extern void func_01B06580(P8CharacterPath *, s32, float *, int, float, float, float);

void ovl_09294_13a8(P8CharacterPath *path)
{
    float v[4];
    P8CharacterPath *obj;

    obj = &g_7100;
    func_01B019B0(-1, v);
    func_01B06580(obj, -1, v, 12, 0.25f, 0.5f, 0.75f);
    obj->delay = 19;
    obj->sequenceDone = 1;
}
