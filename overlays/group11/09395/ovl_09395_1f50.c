#include "particle_runtime.h"

extern Slot80 D_01B00C90[];
extern s32 D_01B00F58;
extern s32 D_01B00F60[];

extern u8 D_01B009D8[];
extern u8 *D_01B00F54;
extern void *MsGetChrHandle(int);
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
    HeapCfg *config;
} EffectResources;

/* DEBT(FAKE): Hard-coded PAL page bases reproduce the original shared address loads. */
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
    /* DEBT(ORDER): Keep point_count, point_count live across this instruction boundary. */
    __asm__("" : "+r"(point_count) : "r"(point_count));
    /* DEBT(ORDER): Keep start_position, endpoint live across this instruction boundary. */
    __asm__("" : : "r"(start_position), "r"(endpoint));
    func_01B015D0(start_position, endpoint, control_points, point_count);
}

int func_01B01F50(Slot80 *obj)
{
    int index = obj - D_01B00C90;
    register int scalar_offset = index * 4;

    if (D_01B00F58 - 1 < index)
        return 1;
    if (!*(s32 *)((u8 *)D_01B00F60 + scalar_offset))
        return 1;
    {
        /* DEBT(REG): Keep vector_offset in $20 to avoid an extra move. */
        register int vector_offset __asm__("$20");
        /* DEBT(REG): Keep matrix_offset in $18 to avoid an extra move. */
        register int matrix_offset __asm__("$18");
        float *actor_position;
        /* DEBT(REG): Keep positions in $17 to avoid an extra move. */
        register float *positions __asm__("$17");
        /* DEBT(REG): Keep points in $19 to avoid an extra move. */
        register void *points __asm__("$19");
        /* DEBT(REG): Keep curve in $18 to avoid an extra move. */
        register void *curve __asm__("$18");
        int target;
        u8 *list;
        void *actor;
        /* DEBT(REG): Keep position in $16 to avoid an extra move. */
        register float *position __asm__("$16");
        /* DEBT(REG): Keep sound_position in $20 to avoid an extra move. */
        register float *sound_position __asm__("$20");
        float one;
        float scale;
        vector_offset = index * 16;
        list = D_01B00F54;
        /* DEBT(ORDER): Keep list, vector_offset live across this instruction boundary. */
        __asm__("" : : "r"(list), "r"(vector_offset));
        matrix_offset = index * 64;
        actor_position = &obj->pose.position.x;
        one = 1.0f;
        /* DEBT(ORDER): Keep actor_position, list live across this instruction boundary. */
        __asm__("" : : "r"(actor_position), "r"(list), "f"(one));
        target = list[index];
        positions = D_01B01020[0];
        points = (u8 *)D_01B01110 + matrix_offset;
        curve = (u8 *)D_01B01050 + matrix_offset;
        {
            /* DEBT(REG): Keep handle in $2 to avoid an extra move. */
            register void *handle __asm__("$2");
            ParticleGlobals *globals;
            EffectResources *page;
            /* DEBT(REG): Keep cfg in $5 to avoid an extra move. */
            register HeapCfg *cfg __asm__("$5");
            void *environment;
            PppPdt **args;
            handle = MsGetChrHandle(target);
            globals = PARTICLE_GLOBALS;
            page = EFFECT_RESOURCES;
            /* DEBT(ORDER): Keep handle, actor_position live across this instruction boundary. */
            __asm__("" : : "r"(handle), "r"(actor_position));
            actor = handle;
            /* DEBT(ORDER): Keep curve live across this instruction boundary. */
            __asm__ volatile("" : "+r"(curve));
            cfg = page->config;
            environment = D_01B009D8;
            args = cfg->parts;
            globals->environment = environment;
            _pppStartPart(obj, 0x1000, args[3], 1);
        }
        Ch_OptposGet(actor, 16, actor_position);
        {
            /* DEBT(REG): Keep page in $2 to avoid an extra move. */
            register EffectResources *page __asm__("$2");
            /* DEBT(REG): Keep unit in $2 to avoid an extra move. */
            register int unit __asm__("$2");
            /* DEBT(ORDER): Keep vector_offset, obj->pose.angles[0] live across the preceding stores. */
            __asm__("" : "+r"(vector_offset) : "m"(obj->pose.angles[0]));
            /* DEBT(ORDER): Preserve the original memory access order during initialization. */
            ((volatile Slot80 *)obj)->pose.angles[0] = 0;
            page = EFFECT_RESOURCES;
            /* DEBT(ORDER): Preserve the original memory access order during initialization. */
            scale = ((volatile EffectResources *)page)->scale;
            unit = 1;
            position = (float *)(vector_offset + (int)positions);
            /* DEBT(ORDER): Keep position live across this instruction boundary. */
            __asm__("" : "+r"(position));
            obj->pose.angles[3] = unit;
            /* DEBT(ORDER): Preserve the original memory access order during initialization. */
            *(volatile float *)&obj->pose.scale[2] = scale;
            *(volatile float *)&obj->pose.scale[0] = scale;
            *(volatile float *)&obj->pose.scale[1] = scale;
            *(volatile float *)&obj->pose.scale[3] = one;
            *(int *)&obj->pose.angles[1] = 0;
            /* DEBT(ORDER): Preserve the original memory access order during initialization. */
            *(volatile int *)&obj->pose.angles[2] = 0;
            sound_position = position;
            /* DEBT(ORDER): Keep sound_position live across this instruction boundary. */
            __asm__("" : "+r"(sound_position));
        }
        func_002DD0B0(position, actor_position);
        build_control_points(4, position, points);
        op_spline_xyz_table(curve, points, 4);
        {
            /* DEBT(REG): Keep timer in $3 to avoid an extra move. */
            register float *timer __asm__("$3");
            float value;
            /* DEBT(REG): Keep speed in $f0 to avoid an extra move. */
            register float speed __asm__("$f0");
            /* DEBT(REG): Keep step in $f0 to avoid an extra move. */
            register float step __asm__("$f0");
            void *output;
            /* DEBT(REG): Keep point_data in $5 to avoid an extra move. */
            register void *point_data __asm__("$5");
            void *coefficients;
            timer = (float *)((u8 *)D_01B011D0 + scalar_offset);
            /* DEBT(ORDER): Keep timer live across this instruction boundary. */
            __asm__("" : "+r"(timer));
            *(float *)timer = 0.0f;
            speed = D_01B00964;
            /* DEBT(ORDER): Keep points, speed live across this instruction boundary. */
            __asm__("" : "+r"(points) : "f"(speed));
            point_data = points;
            value = *timer;
            /* DEBT(ORDER): Keep point_data live across this instruction boundary. */
            __asm__("" : "+r"(point_data));
            /* DEBT(ORDER): Keep value live across this instruction boundary. */
            __asm__("" : : "f"(value));
            step = one / speed;
            /* DEBT(ORDER): Keep step live across this instruction boundary. */
            __asm__("" : "+f"(step));
            output = position;
            coefficients = curve;
            *(float *)((u8 *)D_01B011E0 + scalar_offset) = step;
            /* DEBT(ORDER): Keep output live across this instruction boundary. */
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
            /* DEBT(ORDER): Keep sound, sound_position[3] live across the preceding stores. */
            __asm__("" : "+r"(sound) : "m"(sound_position[3]));
            /* DEBT(ORDER): Keep page live across this instruction boundary. */
            __asm__("" : : "r"(page));

            op_oef2_se_3d_on(sound, (int)pos, 0x100);
        }
    }
    return 1;
}
