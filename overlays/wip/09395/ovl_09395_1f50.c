/* PAL 0x01B01F50, WIP. Particle initialization. Instruction scheduling still differs around calls. */
#include "common.h"

typedef struct {
    u8 pad00[0x40];
    float pos[4];
    s32 rot[4];
    float scale[4];
    u8 pad70[0x10];
} PppObj;

extern float D_01B00958;

extern PppObj D_01B00C90[];
extern s32 D_01B00F58;
extern s32 D_01B00F60[];

typedef struct {
    u8 pad[0x10];
    int *params;
} Config;
extern Config *D_01B009D0;
extern void *D_01B009BC, *D_006A3924;
extern u8 D_01B009D8[];
extern u8 *D_01B00F54;
extern int MsGetChrHandle(int);
extern void func_001C5E90(void *, int, int);
extern void _pppStartPart(void *, int, int, int);
extern void Ch_OptposGet(int, int, float *);

extern float D_01B00964;
extern float D_01B01020[][4], D_01B01010[4], D_01B01110[][4][4], D_01B01050[][4][4];
extern float D_01B011D0[], D_01B011E0[];
extern void *D_01B009C8;
extern void func_002DD0B0(void *, void *);
extern void func_01B015D0(void *, void *, void *, int);
extern void op_spline_xyz_table(void *, void *, int);
extern void op_spline_xyz(void *, void *, void *, int, float);
extern void op_oef2_se_3d_on(void *, void *, int);

typedef struct {
    u8 pad[0x3924];
    void *env;
} Globals;
static __inline__ void apply_4(void *src, float *dst, float *org)
{
    {
        register void *tmp __asm__("$6") = src;
        __asm__("" : "+r"(tmp));
        func_01B015D0(dst, org, tmp, 4);
    }
}
static __inline__ void apply_7(void *sound, int volume, float one, float *dst, float *pos)
{
    dst[3] = one;
    {
        register void *tmp __asm__("$4") = sound;
        __asm__("" : : "r"(tmp));
        op_oef2_se_3d_on(tmp, pos, volume);
    }
}
int func_01B01F50(PppObj *p)
{
    PppObj *obj = p;
    int i = obj - D_01B00C90;
    register int word __asm__("$23") = i * 4;
    int ret;
    int limit;
    limit = D_01B00F58 - 1;
    ret = 1;
    if (limit < i)
        return ret;
    if (!*(s32 *)((u8 *)D_01B00F60 + word))
        return ret;
    {
        register int row __asm__("$20");
        register int mat __asm__("$18");
        register float *ownPos __asm__("$21");
        register float *base __asm__("$17");
        register void *source __asm__("$19");
        register void *curve __asm__("$18");
        register int target __asm__("$4");
        register u8 *list __asm__("$2");
        register int actor __asm__("$16");
        register float *position __asm__("$16");
        register float *copy __asm__("$20");
        register float one __asm__("$f20");
        Config *cfg;
        int *args;
        void **slot;
        float scale;
        row = i * 16;
        list = D_01B00F54;
        __asm__("" : : "r"(list), "r"(row));
        mat = i * 64;
        ownPos = obj->pos;
        one = 1.0f;
        __asm__("" : : "r"(ownPos), "r"(list), "f"(one));
        target = list[i];
        base = D_01B01020[0];
        source = (u8 *)D_01B01110 + mat;
        curve = (u8 *)D_01B01050 + mat;
        actor = MsGetChrHandle(target);
        {
            Globals *g;
            register Config *c __asm__("$5");
            register int *pms __asm__("$3");
            register void *environment __asm__("$2");
            __asm__("" : "+r"(actor));
            __asm__ volatile("" : "+r"(source), "+f"(one), "+r"(ownPos), "+r"(curve));
            g = (Globals *)0x006A0000;
            c = D_01B009D0;
            environment = D_01B009D8;
            __asm__("" : : "r"(c));
            pms = c->params;
            g->env = environment;
            _pppStartPart(obj, 0x1000, pms[3], 1);
        }
        Ch_OptposGet(actor, 16, ownPos);
        __asm__("" : "+r"(base), "+r"(row) : "m"(obj->rot[0]));
        obj->rot[0] = 0;
        scale = D_01B00958;
        position = (float *)(row + (int)base);
        __asm__("" : "+r"(position));
        *(volatile int *)&obj->rot[3] = 1;
        *(volatile float *)&obj->scale[2] = scale;
        *(volatile float *)&obj->scale[0] = scale;
        *(volatile float *)&obj->scale[1] = scale;
        *(volatile float *)&obj->scale[3] = one;
        *(volatile int *)&obj->rot[1] = 0;
        *(volatile int *)&obj->rot[2] = 0;
        copy = position;
        __asm__("" : "+r"(copy));
        func_002DD0B0(position, ownPos);
        apply_4(source, position, D_01B01010);
        op_spline_xyz_table(curve, source, 4);
        {
            register float *timer __asm__("$3");
            register float value __asm__("$f12");
            register float speed __asm__("$f0");
            register float step __asm__("$f0");
            register void *dst __asm__("$4");
            register void *src __asm__("$5");
            register void *crv __asm__("$6");
            timer = (float *)((u8 *)D_01B011D0 + word);
            __asm__("" : "+r"(timer));
            *(volatile float *)timer = 0.0f;
            speed = D_01B00964;
            value = *timer;
            src = source;
            step = one / speed;
            __asm__("" : "+r"(src));
            __asm__("" : "+f"(step));
            __asm__("" : : "f"(speed));
            __asm__("" : : "f"(value));
            *(float *)((u8 *)D_01B011E0 + word) = step;
            dst = position;
            crv = curve;
            __asm__("" : "+r"(dst));
            __asm__("" : "+r"(crv));
            op_spline_xyz(dst, src, crv, 4, value);
        }
        apply_7(D_01B009C8, 0x100, one, copy, position);
    }
    return 1;
}
