#include "common.h"

typedef struct {
    u8 pad00[0x40];
    float pos[4];
    s32 rot[4];
    float scale[4];
    u8 pad70[0x10];
} PppObj;

extern PppObj D_01B00C90[];
extern s32 D_01B00F58;
extern s32 D_01B00F60[];

typedef struct {
    u8 pad[0x10];
    u32 **params;
} Config;
extern u8 D_01B009D8[];
extern u8 *D_01B00F54;
extern void *MsGetChrHandle(int);
extern void _pppStartPart(PppObj *, int, u32 *, int);
struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);

extern float D_01B00964;
extern float D_01B01020[][4], D_01B01010[4], D_01B01110[][4][4], D_01B01050[][4][4];
extern float D_01B011D0[], D_01B011E0[];
extern void func_002DD0B0(void *, void *);
extern void func_01B015D0(float *, float *, float *, int);
extern void op_spline_xyz_table(float *, float *, int);
extern void op_spline_xyz(float *, float, float *, float *, int);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *ent, int a, int b);

typedef struct {
    u8 pad[0x3924];
    void *environment;
} ParticleGlobals;
typedef struct {
    u8 pad00[0x958];
    float scale;
    u8 pad95C[0x6C];
    void *sound;
    u8 pad9CC[4];
    Config *config;
} EffectResources;

#define EFFECT_RESOURCES ((EffectResources *)0x01B00000)
#define PARTICLE_GLOBALS ((ParticleGlobals *)0x006A0000)

/* DEBT(ORDER): Keep the PAL compiler's argument and load scheduling. */
static __inline__ void build_control_points(int count, float *output, void *point_data)
{
    float *endpoint;
    int point_count;
    float *start_position;
    void *control_points;
    endpoint = D_01B01010;
    point_count = count;
    start_position = output;
    control_points = point_data;
    __asm__("" : "+r"(point_count) : "r"(point_count));
    __asm__("" : : "r"(start_position), "r"(endpoint));
    func_01B015D0(start_position, endpoint, control_points, point_count);
}

int func_01B01F50(PppObj *obj)
{
    int index = obj - D_01B00C90;
    register int scalar_offset = index * 4;

    if (D_01B00F58 - 1 < index)
        return 1;
    if (!*(s32 *)((u8 *)D_01B00F60 + scalar_offset))
        return 1;
    {
        register int vector_offset __asm__("$20");
        register int matrix_offset __asm__("$18");
        float *actor_position;
        register float *positions __asm__("$17");
        register void *points __asm__("$19");
        register void *curve __asm__("$18");
        int target;
        u8 *list;
        void *actor;
        register float *position __asm__("$16");
        register float *sound_position __asm__("$20");
        float one;
        float scale;
        vector_offset = index * 16;
        list = D_01B00F54;
        __asm__("" : : "r"(list), "r"(vector_offset));
        matrix_offset = index * 64;
        actor_position = obj->pos;
        one = 1.0f;
        __asm__("" : : "r"(actor_position), "r"(list), "f"(one));
        target = list[index];
        positions = D_01B01020[0];
        points = (u8 *)D_01B01110 + matrix_offset;
        curve = (u8 *)D_01B01050 + matrix_offset;
        {
            register void *handle __asm__("$2");
            ParticleGlobals *globals;
            EffectResources *page;
            register Config *cfg __asm__("$5");
            void *environment;
            u32 **args;
            handle = MsGetChrHandle(target);
            globals = PARTICLE_GLOBALS;
            page = EFFECT_RESOURCES;
            __asm__("" : : "r"(handle), "r"(actor_position));
            actor = handle;
            __asm__ volatile("" : "+r"(points), "+f"(one), "+r"(actor_position), "+r"(curve));
            cfg = page->config;
            environment = D_01B009D8;
            args = cfg->params;
            globals->environment = environment;
            _pppStartPart(obj, 0x1000, args[3], 1);
        }
        Ch_OptposGet(actor, 16, actor_position);
        {
            register EffectResources *page __asm__("$2");
            register int unit __asm__("$2");
            __asm__("" : "+r"(positions), "+r"(vector_offset) : "m"(obj->rot[0]));
            ((volatile PppObj *)obj)->rot[0] = 0;
            __asm__("" : "+r"(positions) : "m"(obj->rot[0]));
            page = EFFECT_RESOURCES;
            scale = ((volatile EffectResources *)page)->scale;
            __asm__("" : "+f"(scale));
            unit = 1;
            position = (float *)(vector_offset + (int)positions);
            __asm__("" : "+r"(position));
            *(volatile int *)&obj->rot[3] = unit;
            *(volatile float *)&obj->scale[2] = scale;
            *(volatile float *)&obj->scale[0] = scale;
            *(volatile float *)&obj->scale[1] = scale;
            *(volatile float *)&obj->scale[3] = one;
            *(int *)&obj->rot[1] = 0;
            *(volatile int *)&obj->rot[2] = 0;
            sound_position = position;
            __asm__("" : "+r"(sound_position));
        }
        func_002DD0B0(position, actor_position);
        build_control_points(4, position, points);
        op_spline_xyz_table(curve, points, 4);
        {
            register float *timer __asm__("$3");
            float value;
            register float speed __asm__("$f0");
            register float step __asm__("$f0");
            void *output;
            register void *point_data __asm__("$5");
            void *coefficients;
            timer = (float *)((u8 *)D_01B011D0 + scalar_offset);
            __asm__("" : "+r"(timer));
            *(float *)timer = 0.0f;
            speed = D_01B00964;
            __asm__("" : "+r"(points) : "f"(speed));
            point_data = points;
            value = *timer;
            __asm__("" : "+r"(point_data));
            __asm__("" : : "f"(value));
            step = one / speed;
            __asm__("" : "+f"(step));
            output = position;
            coefficients = curve;
            *(float *)((u8 *)D_01B011E0 + scalar_offset) = step;
            __asm__("" : "+r"(output));
            op_spline_xyz(output, value, point_data, coefficients, 4);
        }
        {
            EffectResources *page;
            void *sound;
            void *pos;
            sound_position[3] = one;
            page = (EffectResources *)0x1b00000;
            pos = position;
            sound = ((EffectResources *)page)->sound;
            __asm__("" : "+r"(sound) : "m"(sound_position[3]));
            __asm__("" : : "r"(page));

            op_oef2_se_3d_on(sound, (int)pos, 0x100);
        }
    }
    return 1;
}
