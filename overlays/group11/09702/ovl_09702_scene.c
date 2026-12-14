#include "ffx/particle_step.h"
/* Overlay 09702: scene; byte-exact C. */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

extern int D_01B00620;
extern int D_01B00624;
extern int D_01B00628;
extern u8 *D_01B0062C;
extern u8 *D_01B00630;
extern int D_01B00634;
extern Oef2Hdr *D_01B00638;
extern HeapCfg *D_01B0063C;
extern HeapMgr D_01B00640;
extern char D_01B014A8[];
void func_002DCEC8(void *, void *);
extern int D_01B006F0;
extern TtRing D_01B006F8;
extern TtEnt D_01B00608[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01550[];
extern u8 D_01B38840[];
extern char D_01B014C0[];
extern char D_01B014D8[];
extern char D_01B014E8[];

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern int D_006A3BCC;

void op_oef2_set2(void *tbl);
int func_002D02E8(void *a, unsigned short b, unsigned short c, int d);
void func_002DCE38(void *a, void *b, void *c);
int func_0029B830(int a);
void MsEffectReady(int id, int flag);
int MsEffectMotionLevel(int id);
void MsEffectTerminate(int id);
void func_001AACA0(void *m);
void func_001A9EE0(void *m);
int func_0014AA50(int a);

int func_01B01110(char *fmt, ...);
void func_01B011C8(TtRing *r, TtEnt *tbl, int n);
int func_01B01278(TtRing *r);
int func_01B013D0(TtRing *r);

int func_01B00810(Slot80 *p)
{
    func_01B01110(D_01B014A8, D_01B006F0);
    D_006A3924 = &D_01B00640;
    _pppStartPart(p, 0x1000, *D_01B0063C->parts, 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = -2.0f;
    p->pose.position.z = -30.59998893737793f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.208064004778862f;
    p->pose.scale[1] = 0.208064004778862f;
    p->pose.scale[2] = 0.208064004778862f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int func_01B008D8(Slot80 *p)
{
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00640;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B00960(Slot80 *p)
{
    func_01B01110(D_01B014C0, D_01B006F0);
    D_006A3924 = &D_01B00640;
    _pppAllFreePObject(p);
    return 1;
}

int func_01B009B0(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B01110(D_01B014D8);
    base = D_01B38840;
    D_01B0062C = base;
    D_01B00630 = base + 0x80000;
    D_01B00634 = a;
    D_01B00638 = (Oef2Hdr *)D_01B01550;
    op_oef2_set2(D_01B00638);
    func_002D02E8(D_01B00638, 0, 1000, 0x2000);
    D_01B0063C = op_oef2_a_get(D_01B00638, 8, 0);
    _pppInitData(D_01B0063C, D_01B00040);
    pppInitEnv(&D_01B00640, D_01B0063C, D_01B0062C, 0x80000);
    c = D_01B0063C;
    BindParticleResources(&D_01B00640, c);
    func_01B011C8(&D_01B006F8, D_01B00608, 1);
    return 1;
}

int func_01B00AC8(void)
{
    return 1;
}

int func_01B00AD0(void)
{
    return 1;
}

int func_01B00AD8(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (D_01B00620 == 0) {
        if (func_0029B830(0x2000) != 0) {
            return 1;
        }
        D_01B00620 = D_01B00620 + 1;
    }
    if (D_01B00624 == 0) {
        D_01B00624 = 1;
        MsEffectReady(D_01B00634, 0);
    }
    if (D_01B00628 == 0) {
        if (MsEffectMotionLevel(D_01B00634) > 0) {
            D_01B00628 = D_01B00628 + 1;
            return D_01B00628;
        }
        return 1;
    }
    return D_01B00628;
}

int func_01B00B90(void)
{
    if (D_01B00628 == 0) return 0;
    D_006A3924 = &D_01B00640;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = (int)D_01B00630;
    if (func_0014AA50(0) != 0) {
        func_01B01278(&D_01B006F8);
    }
    if (func_0014AA50(1) != 0) {
        func_01B013D0(&D_01B006F8);
        func_01B01110(D_01B014E8, D_01B006F0);
        MsEffectTerminate(D_01B00634);
        return 1;
    }
    D_01B006F0 = D_01B006F0 + 1;
    return 1;
}

int func_01B00C58(void)
{
    return 1;
}

int func_01B00C60(void)
{
    return 1;
}

void func_01B00C68(float *m)
{
    func_002DCEC8(m, m);
    func_002DCEC8(m + 4, m + 4);
    func_002DCEC8(m + 8, m + 8);
}

void func_001072F8(void *, int, void *);
void func_01B00CA8(void *chr, int bone, float *m)
{
    func_001072F8(chr, bone, m);
    func_01B00C68(m);
}
