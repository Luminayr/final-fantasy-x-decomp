#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09412
 * Load base: 0x01B00000, .text: 0x01B005C0..0x01B00E5C
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

extern int D_01B003C8;
extern int D_01B003CC;
extern int D_01B003D0;
extern u8 *D_01B003D4;
extern u8 *D_01B003D8;
extern int D_01B003DC;
extern Oef2Hdr *D_01B003E0;
extern HeapCfg *D_01B003E4;
extern HeapMgr D_01B003E8;
extern Slot80 D_01B00420;
extern int D_01B004A4;
extern TtRing D_01B004A8;
extern TtEnt D_01B003B0[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B00EF0[];
extern u8 D_01B2B0B0[];
extern char D_01B00E68[];
extern char D_01B00E80[];
extern char D_01B00E90[];
extern char D_01B00E98[];
extern char D_01B00EB8[];
extern char D_01B00EC8[];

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
void *func_002EF0D0(void *p, int v, int n);
double func_002ED038(float f);
double func_002E9290(double d);
float func_002EC440(double d);

int func_01B00AF8(char *fmt, ...);
int func_01B00B50(char *fmt, ...);
void func_01B00B90(int a, int b);
void func_01B00B98(TtRing *r, TtEnt *tbl, int n);
int func_01B00C48(TtRing *r);
int func_01B00DA0(TtRing *r);

int func_01B005C0(void)
{
    return 1;
}

int func_01B005C8(void)
{
    Slot80 *p = &D_01B00420;

    D_006A3924 = &D_01B003E8;
    _pppStartPart(p, 0x1000, *D_01B003E4->parts, 1);
    p->pose.position.x = 13.0f;
    p->pose.position.y = 70.0f;
    p->pose.position.z = -57.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = -0x1600;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.2804970145f;
    p->pose.scale[1] = 0.2804970145f;
    p->pose.scale[2] = 0.2804970145f;
    p->pose.scale[3] = 1.0f;
}

int func_01B00680(void)
{
    pppSetMatrix(&D_01B00420);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B003E8;
    return _pppRunPart(&D_01B00420, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B00710(void)
{
    func_01B00AF8(D_01B00E68, D_01B004A4);
    D_006A3924 = &D_01B003E8;
    _pppAllFreePObject(&D_01B00420);
    return 1;
}

int func_01B00758(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B00AF8(D_01B00E80);
    base = D_01B2B0B0;
    D_01B003D4 = base;
    D_01B003D8 = base + 0x80000;
    D_01B003DC = a;
    D_01B003E0 = (Oef2Hdr *)D_01B00EF0;
    op_oef2_set2(D_01B003E0);
    func_002D02E8(D_01B003E0, 0, 1000, 0x2000);
    D_01B003E4 = op_oef2_a_get(D_01B003E0, 8, 0);
    _pppInitData(D_01B003E4, D_01B00040);
    pppInitEnv(&D_01B003E8, D_01B003E4, D_01B003D4, 0x80000);
    c = D_01B003E4;
    BindParticleResources(&D_01B003E8, c);
    func_01B00B98(&D_01B004A8, D_01B003B0, 1);
    return 1;
}

int func_01B00870(void)
{
    return 1;
}

int func_01B00878(void)
{
    return 1;
}

int func_01B00880(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (D_01B003C8 == 0) {
        if (func_0029B830(0x2000) != 0) {
            return 1;
        }
        D_01B003C8 = D_01B003C8 + 1;
    }
    if (D_01B003CC == 0) {
        D_01B003CC = 1;
        MsEffectReady(D_01B003DC, 0);
    }
    if (D_01B003D0 == 0) {
        if (MsEffectMotionLevel(D_01B003DC) > 0) {
            D_01B003D0 = D_01B003D0 + 1;
            return D_01B003D0;
        }
        return 1;
    }
    return D_01B003D0;
}

int func_01B00938(void)
{
    if (D_01B003D0 == 0) {
        return 0;
    }
    D_006A3924 = &D_01B003E8;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = (int)D_01B003D8;
    if (func_0014AA50(0) != 0) {
        func_01B00B90(0x20, 0x1A);
        func_01B00B50(D_01B00E90, D_01B004A8.frame);
        func_01B00C48(&D_01B004A8);
    }
    if (func_0014AA50(1) != 0) {
        func_01B00DA0(&D_01B004A8);
        func_01B00AF8(D_01B00E98, D_01B004A4);
        MsEffectTerminate(D_01B003DC);
        return 1;
    }
    D_01B004A4 = D_01B004A4 + 1;
    return 1;
}

int func_01B00A28(void)
{
    return 1;
}

int func_01B00A30(void)
{
    return 1;
}

float func_01B00A38(float *v)
{
    float len;
    float inv;

    len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    func_002ED038(len);
    len = func_002EC440(func_002E9290(func_002ED038(len)));
    if (len != 0.0f) {
        inv = 1.0f / len;
        v[0] = v[0] * inv;
        v[1] = v[1] * inv;
        v[2] = v[2] * inv;
    }
    return len;
}

int func_01B00AF8(char *fmt, ...)
{
    return 0;
}

void func_01B00B28(char *fmt, ...)
{
}

int func_01B00B50(char *fmt, ...)
{
    return 0;
}

void func_01B00B80(void)
{
}

void func_01B00B88(void)
{
}

void func_01B00B90(int a, int b)
{
}

void func_01B00B98(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B00AF8(D_01B00EB8);
    if (n > 32) {
        func_01B00B28(D_01B00EB8);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B00C48(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B00DA0(TtRing *r)
{
    int i;
    TtEnt *e;
    TtSlot *sl;

    if (r->active == 0) {
        return 0;
    }
    sl = r->slot;
    e = r->entries;
    for (i = 0; i < r->count; i++, sl++, e++) {
        if (sl->enabled != 0) {
            if (e->on_end != 0) {
                e->on_end(e->arg);
            }
            sl->enabled = 0;
            r->active = r->active - 1;
        }
    }
    if (r->active != 0) {
        func_01B00B28(D_01B00EC8);
    }
}
