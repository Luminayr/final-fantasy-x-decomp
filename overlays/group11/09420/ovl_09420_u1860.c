#include "particle_step.h"
#include "particle_runtime.h"

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];

extern float D_01B00790[2][2][4];
extern HeapCfg *D_01B00878;
extern HeapMgr D_01B00880;
extern Slot80 D_01B01030[];
extern int D_01B01258;
extern int D_01B01590;
extern char D_01B04478[];

int func_01B03858(char *, ...);
void func_002675B0(void *);
void func_002DCE38(void *, void *, void *);
void func_002DD020(float *, float *, float *);
void func_002DD038(float *, float *, float *);
void func_002DD998(float *, float *, float);

int func_01B01860(Slot80 *p)
{
    func_01B03858(D_01B04478, D_01B01258);
    if (p - D_01B01030 == 0) {
        D_006A3924 = &D_01B00880;
        func_00267658(p, 0x1000, D_01B00878->parts[15], 1);
        p->pose.position.x = -155.0405579f;
        p->pose.position.y = -121.0739441f;
        p->pose.position.z = 146.0440063f;
        p->pose.position.w = 0.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0x7183;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1104919985f;
        p->pose.scale[3] = 1.0f;
    } else {
        D_006A3924 = &D_01B00880;
        func_00267658(p, 0x1000, D_01B00878->parts[16], 1);
        p->pose.position.x = -159.4998474f;
        p->pose.position.y = -121.0054626f;
        p->pose.position.z = 137.3176575f;
        p->pose.position.w = 0.0f;
        p->pose.angles[0] = 0;
        p->pose.angles[1] = 0x6A24;
        p->pose.angles[2] = 0;
        p->pose.angles[3] = 1;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.1003910005f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}

int func_01B019B8(Slot80 *p)
{
    float diff[4];
    float scaled[4];
    float t = (float)(D_01B01590 - 0x10A) / 51.0f;

    if (p - D_01B01030 == 0) {
        func_002DD038(diff, D_01B00790[0][1], D_01B00790[0][0]);
        func_002DD998(scaled, diff, t);
        func_002DD020(&p->pose.position.x, D_01B00790[0][0], scaled);
    } else {
        func_002DD038(diff, D_01B00790[1][1], D_01B00790[1][0]);
        func_002DD998(scaled, diff, t);
        func_002DD020(&p->pose.position.x, D_01B00790[1][0], scaled);
    }
    func_002675B0(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00880;
    return func_00267FA0(p, PARTICLE_STEP_CALLBACKS) == 0;
}
