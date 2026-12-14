#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09336
 * Load base: 0x01B00000, .text: 0x01B007D8..0x01B01154
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

extern int D_01B005D0;
extern int D_01B005D4;
extern int D_01B005D8;
extern u8 *D_01B005E8;
extern u8 *D_01B005EC;
extern int D_01B005DC;
extern Oef2Hdr *D_01B005E4;
extern HeapCfg *D_01B005F0;
extern HeapMgr D_01B005F8;
extern Slot80 D_01B00630;
extern float D_01B007C0[4];
extern char D_01B01160[];
s32 func_0014AE18(int idx);
void func_00174218(void *, void *);
void func_002DD0B0(void *, void *);
extern int D_01B005E0;
extern TtRing D_01B006B0;
extern TtEnt D_01B005B8[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B011F0[];
extern u8 D_01B233F0[];
extern char D_01B01170[];
extern char D_01B01188[];
extern char D_01B01198[];
extern char D_01B011A8[];
extern char D_01B011C0[];
extern char D_01B011D0[];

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

int func_01B00DF0(char *fmt, ...);
int func_01B00E48(char *fmt, ...);
void func_01B00E88(int a, int b);
void func_01B00E90(TtRing *r, TtEnt *tbl, int n);
int func_01B00F40(TtRing *r);
int func_01B01098(TtRing *r);

int func_01B007D8(void)
{
    float matrix[16];
    Slot80 *p;
    float one = 1.0f;
    int flag = 1;
    func_01B00DF0(D_01B01160, D_01B005E0);
    D_006A3924 = &D_01B005F8;
    p = &D_01B00630;
    _pppStartPart(p, 0x1000, *D_01B005F0->parts, 1);
    p->pose.position.x = 0; p->pose.position.y = 0; p->pose.position.z = 0; p->pose.position.w = one;
    p->pose.angles[0] = 0; p->pose.angles[1] = 0; p->pose.angles[2] = 0; p->pose.angles[3] = flag;
    p->pose.scale[0] = 0.25f; p->pose.scale[1] = 0.25f; p->pose.scale[2] = 0.25f; p->pose.scale[3] = one;
    func_00174218((void *)func_0014AE18(0), matrix);
    func_002DD0B0(D_01B007C0, matrix + 12);
    D_01B007C0[1] += 20.0f;
    p->pose.position.x = 840.8070068359375f; p->pose.position.y = -330.510986328125f; p->pose.position.z = 2760.027099609375f; p->pose.position.w = one;
    p->pose.angles[0] = 0; p->pose.angles[1] = 0; p->pose.angles[2] = 0; p->pose.angles[3] = flag;
    p->pose.scale[0] = 0.2619990110397339f; p->pose.scale[1] = 0.2619990110397339f; p->pose.scale[2] = 0.2619990110397339f; p->pose.scale[3] = one;
    return 1;
}

int func_01B00940(void)
{
    float matrix[16];
    pppSetMatrix(&D_01B00630);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B005F8;
    if (_pppRunPart(&D_01B00630, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = &D_01B005F8;
        _pppAllFreePObject(&D_01B00630);
        D_006A3924 = &D_01B005F8;
        _pppStartPart(&D_01B00630, 0x1000, *D_01B005F0->parts, 1);
    }
    return 1;
}

int func_01B00A10(void)
{
    D_006A3924 = &D_01B005F8;
    _pppAllFreePObject(&D_01B00630);
    func_01B00DF0(D_01B01170, D_01B005E0);
    return 1;
}

int func_01B00A58(void) { return 1; }

int func_01B00A60(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B00DF0(D_01B01188);
    D_01B005DC = a;
    base = D_01B233F0;
    D_01B005E8 = base;
    D_01B005EC = base + 0x80000;
    D_01B005E4 = (Oef2Hdr *)D_01B011F0;
    op_oef2_set2(D_01B005E4);
    func_002D02E8(D_01B005E4, 0, 1000, 0x2000);
    D_01B005F0 = op_oef2_a_get(D_01B005E4, 8, 0);
    _pppInitData(D_01B005F0, D_01B00040);
    pppInitEnv(&D_01B005F8, D_01B005F0, D_01B005E8, 0x80000);
    c = D_01B005F0;
    BindParticleResources(&D_01B005F8, c);
    func_01B00E90(&D_01B006B0, D_01B005B8, 1);
    return 1;
}

int func_01B00B70(void)
{
    return 1;
}

int func_01B00B78(void)
{
    return 1;
}

int func_01B00B80(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (D_01B005D0 == 0) {
        if (func_0029B830(0x2000) != 0) {
            return 1;
        }
        D_01B005D0 = D_01B005D0 + 1;
    }
    if (D_01B005D4 == 0) {
        D_01B005D4 = 1;
        MsEffectReady(D_01B005DC, 0);
    }
    if (D_01B005D8 == 0) {
        if (MsEffectMotionLevel(D_01B005DC) > 0) {
            D_01B005D8 = D_01B005D8 + 1;
            return D_01B005D8;
        }
        return 1;
    }
    return D_01B005D8;
}

int func_01B00C38(void)
{
    if (D_01B005D8 == 0) {
        return 0;
    }
    D_006A3924 = &D_01B005F8;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = (int)D_01B005EC;
    if (func_0014AA50(0) != 0) {
        func_01B00E88(0x20, 0x1A);
        func_01B00E48(D_01B01198, D_01B006B0.frame);
        func_01B00F40(&D_01B006B0);
    }
    if (func_0014AA50(1) != 0) {
        func_01B00DF0(D_01B011A8);
        func_01B01098(&D_01B006B0);
        MsEffectTerminate(D_01B005DC);
        return 1;
    }
    D_01B005E0 = D_01B005E0 + 1;
    return 1;
}

int func_01B00D20(void)
{
    return 1;
}

int func_01B00D28(void)
{
    return 1;
}

float func_01B00D30(float *v)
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

int func_01B00DF0(char *fmt, ...)
{
    return 0;
}

void func_01B00E20(char *fmt, ...)
{
}

int func_01B00E48(char *fmt, ...)
{
    return 0;
}

void func_01B00E78(void)
{
}

void func_01B00E80(void)
{
}

void func_01B00E88(int a, int b)
{
}

void func_01B00E90(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B00DF0(D_01B011C0);
    if (n > 32) {
        func_01B00E20(D_01B011C0);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B00F40(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B01098(TtRing *r)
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
        func_01B00E20(D_01B011D0);
    }
}
