#include "particle_step.h"
#include "particle_runtime.h"

typedef struct SceneVector {
    float x, y, z, w;
} __attribute__((aligned(8))) SceneVector;

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];

extern HeapCfg *D_01B0050C;
extern HeapMgr D_01B00510;
extern Slot80 D_01B00840;
extern Slot80 D_01B00940;
extern void *D_01B009C0;

extern u8 D_01B18100[];
extern int D_01B181E0;
extern float D_01B187A0[4];

extern char D_01B1B060[];
extern char D_01B1B078[];
extern char D_01B1B090[];
extern SceneVector D_01B1B0B0;
extern char D_01B1B0C0[];

void func_01B187C0(void *, void *, float *);
int func_01B1A348(char *, ...);
void func_002675B0(void *);
struct Chr;
void func_00107428(struct Chr *chr, int bone, struct SceneVector *in, struct SceneVector *out);
void func_00108910(int, int, float *);
void func_001AACA0(void *);
void func_001A9EE0(void *);
void func_002DCE38(void *, void *, void *);

int func_01B197F8(void)
{
    float v[4];
    int i;

    func_00108910(D_01B181E0, 6, v);
    for (i = 0; i < 5; i++) {
        func_01B187C0(D_01B18100, D_01B009C0, v);
    }
    return 1;
}

int func_01B19868(void)
{
    func_01B1A348(D_01B1B060);
    D_006A3924 = &D_01B00510;
    func_00267658(&D_01B00840, 0x1000, D_01B0050C->parts[3], 1);
    D_01B00840.pose.position.x = 0.0f;
    D_01B00840.pose.position.y = 0.0f;
    D_01B00840.pose.position.z = 0.0f;
    D_01B00840.pose.position.w = 1.0f;
    D_01B00840.pose.angles[0] = 0;
    D_01B00840.pose.angles[1] = 0;
    D_01B00840.pose.angles[2] = 0;
    D_01B00840.pose.angles[3] = 1;
    D_01B00840.pose.scale[2] = D_01B00840.pose.scale[1] = D_01B00840.pose.scale[0] = 0.0625f;
    D_01B00840.pose.scale[3] = 1.0f;
    func_00107428((struct Chr *)D_01B181E0, 0x55, 0, (struct SceneVector *)D_01B187A0);
    return 1;
}

int func_01B19930(void)
{
    D_006A3924 = &D_01B00510;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_01B00840.pose.position.x = D_01B187A0[0];
    D_01B00840.pose.position.y = D_01B187A0[1];
    D_01B00840.pose.position.z = D_01B187A0[2];
    func_002675B0(&D_01B00840);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00510;
    func_00267FA0(&D_01B00840, PARTICLE_STEP_CALLBACKS);
    return 1;
}

int func_01B19A18(void)
{
    D_006A3924 = &D_01B00510;
    func_00267530(&D_01B00840);
    func_01B1A348(D_01B1B078);
    return 1;
}

int func_01B19A58(void)
{
    func_01B1A348(D_01B1B090);
    D_006A3924 = &D_01B00510;
    func_00267658(&D_01B00940, 0x1000, D_01B0050C->parts[2], 1);
    D_01B00940.pose.position.x = 0.0f;
    D_01B00940.pose.position.y = 0.0f;
    D_01B00940.pose.position.z = 0.0f;
    D_01B00940.pose.position.w = 1.0f;
    D_01B00940.pose.angles[0] = 0;
    D_01B00940.pose.angles[1] = 0;
    D_01B00940.pose.angles[2] = 0;
    D_01B00940.pose.angles[3] = 1;
    D_01B00940.pose.scale[2] = D_01B00940.pose.scale[1] = D_01B00940.pose.scale[0] = 0.05f;
    D_01B00940.pose.scale[3] = 1.0f;
    return 1;
}

int func_01B19B08(void)
{
    SceneVector v = D_01B1B0B0;

    D_006A3924 = &D_01B00510;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_01B00940.pose.position.x = v.x;
    D_01B00940.pose.position.y = v.y + 5.0f;
    D_01B00940.pose.position.z = v.z;
    func_002675B0(&D_01B00940);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00510;
    func_00267FA0(&D_01B00940, PARTICLE_STEP_CALLBACKS);
    return 1;
}

int func_01B19C10(void)
{
    D_006A3924 = &D_01B00510;
    func_00267530(&D_01B00940);
    func_01B1A348(D_01B1B0C0);
    return 1;
}
