#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09534
 * Load base: 0x01B00000, .text: 0x01B00598..0x01B00E4C
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

extern int D_01B003A0;
extern int D_01B003A4;
extern int D_01B003A8;
extern u8 *D_01B003AC;
extern u8 *D_01B003B0;
extern int D_01B003B4;
extern Oef2Hdr *D_01B003B8;
extern HeapCfg *D_01B003BC;
extern HeapMgr D_01B003C0;
extern Slot80 D_01B003F0;
extern void *D_01B00470;
extern char D_01B00E80[];
void *func_0013B150(int);
extern int D_01B00474;
extern TtRing D_01B00478;
extern TtEnt D_01B00388[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B00EF0[];
extern u8 D_01B35A40[];
extern char D_01B00E58[];
extern char D_01B00E70[];
extern char D_01B00E90[];
extern char D_01B00EA0[];
extern char D_01B00EC0[];
extern char D_01B00ED0[];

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

int func_01B00AE8(char *fmt, ...);
void func_01B00B18(char *fmt, ...);
int func_01B00B40(char *fmt, ...);
void func_01B00B80(int a, int b);
void func_01B00B88(TtRing *r, TtEnt *tbl, int n);
int func_01B00C38(TtRing *r);
int func_01B00D90(TtRing *r);

int func_01B00590(void)
{
    return 1;
}

int func_01B00598(void)
{
    Slot80 *p = &D_01B003F0;

    D_006A3924 = &D_01B003C0;
    _pppStartPart(p, 0x1000, *D_01B003BC->parts, 1);
    p->pose.position.x = 76.98818969726562f;
    p->pose.position.y = 1.8793909549713135f;
    p->pose.position.z = 289.6595764160156f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = -0x4E00;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.12100200355052948f;
    p->pose.scale[1] = 0.12100200355052948f;
    p->pose.scale[2] = 0.12100200355052948f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int func_01B00660(void)
{
    pppSetMatrix(&D_01B003F0);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B003C0;
    return _pppRunPart(&D_01B003F0, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B006F0(void)
{
    func_01B00AE8(D_01B00E58, D_01B00474);
    D_006A3924 = &D_01B003C0;
    _pppAllFreePObject(&D_01B003F0);
    return 1;
}

int func_01B00738(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B00AE8(D_01B00E70);
    base = D_01B35A40;
    D_01B003AC = base;
    D_01B003B0 = base + 0x80000;
    D_01B003B4 = a;
    D_01B003B8 = (Oef2Hdr *)D_01B00EF0;
    op_oef2_set2(D_01B003B8);
    func_002D02E8(D_01B003B8, 0, 1000, 0x2000);
    D_01B003BC = op_oef2_a_get(D_01B003B8, 8, 0);
    _pppInitData(D_01B003BC, D_01B00040);
    pppInitEnv(&D_01B003C0, D_01B003BC, D_01B003AC, 0x80000);
    c = D_01B003BC;
    BindParticleResources(&D_01B003C0, c);
    func_01B00B88(&D_01B00478, D_01B00388, 1);
    D_01B00470 = func_0013B150(4);
    if (D_01B00470 == 0) {
        func_01B00B18(D_01B00E80);
    }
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
    if (D_01B003A0 == 0) {
        if (func_0029B830(0x2000) != 0) {
            return 1;
        }
        D_01B003A0 = D_01B003A0 + 1;
    }
    if (D_01B003A4 == 0) {
        D_01B003A4 = 1;
        MsEffectReady(D_01B003B4, 0);
    }
    if (D_01B003A8 == 0) {
        if (MsEffectMotionLevel(D_01B003B4) > 0) {
            D_01B003A8 = D_01B003A8 + 1;
            return D_01B003A8;
        }
        return 1;
    }
    return D_01B003A8;
}

int func_01B00928(void)
{
    if (D_01B003A8 == 0) {
        return 0;
    }
    D_006A3924 = &D_01B003C0;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = (int)D_01B003B0;
    if (func_0014AA50(0) != 0) {
        func_01B00B80(0x20, 0x1A);
        func_01B00B40(D_01B00E90, D_01B00478.frame);
        func_01B00C38(&D_01B00478);
    }
    if (func_0014AA50(1) != 0) {
        func_01B00D90(&D_01B00478);
        func_01B00AE8(D_01B00EA0, D_01B00474);
        MsEffectTerminate(D_01B003B4);
        return 1;
    }
    D_01B00474 = D_01B00474 + 1;
    return 1;
}

int func_01B00A18(void)
{
    return 1;
}

int func_01B00A20(void)
{
    return 1;
}

float func_01B00A28(float *v)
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

int func_01B00AE8(char *fmt, ...)
{
    return 0;
}

void func_01B00B18(char *fmt, ...)
{
}

int func_01B00B40(char *fmt, ...)
{
    return 0;
}

void func_01B00B70(void)
{
}

void func_01B00B78(void)
{
}

void func_01B00B80(int a, int b)
{
}

void func_01B00B88(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B00AE8(D_01B00EC0);
    if (n > 32) {
        func_01B00B18(D_01B00EC0);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B00C38(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B00D90(TtRing *r)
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
        func_01B00B18(D_01B00ED0);
    }
}
