#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09567
 * Load base: 0x01B00000, .text: 0x01B01148..0x01B01D04
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

extern int D_01B0078C;
extern int D_01B00790;
extern int D_01B00794;
extern u8 *D_01B00798;
extern u8 *D_01B0079C;
extern int D_01B007A0;
extern Oef2Hdr *D_01B007A4;
extern HeapCfg *D_01B007A8;
extern HeapMgr D_01B007B0;
extern void *D_01B00DE4;
extern void *D_01B00DE0;
extern char D_01B01D68[];
extern float D_01B00478[];
extern char D_01B01D28[];
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);
void func_0010DC38(void *, int);
void func_0010D720(void);
extern char D_01B01D58[];
void *func_0013B150(int);
extern int D_01B00DE8;
extern TtRing D_01B00DF0;
extern TtEnt D_01B00610[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01DD0[];
extern u8 D_01B240D0[];
extern char D_01B01D30[];
extern char D_01B01D48[];
extern char D_01B01D78[];
extern char D_01B01D80[];
extern char D_01B01DA0[];
extern char D_01B01DB0[];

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

int func_01B019A0(char *fmt, ...);
void func_01B019D0(char *fmt, ...);
int func_01B019F8(char *fmt, ...);
void func_01B01A38(int a, int b);
void func_01B01A40(TtRing *r, TtEnt *tbl, int n);
int func_01B01AF0(TtRing *r);
int func_01B01C48(TtRing *r);

int func_01B013D0(Slot80 *p)
{
    float k = 0.1f;
    Sg_PLightDefine(0, 19.899818420410156f, -12.199919700622559f, 49.399810791015625f, (float)(int)(D_01B00478[D_01B00DF0.frame] * k), 200, 128, 128, 0);
    func_0010DC38(D_01B00DE0, 1);
    func_01B01A38(32, 27);
    func_01B019F8(D_01B01D28, (int)(D_01B00478[D_01B00DF0.frame] * k));
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B007B0;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = &D_01B007B0;
        _pppAllFreePObject(p);
        D_006A3924 = &D_01B007B0;
        _pppStartPart(p, 0x1000, D_01B007A8->parts[1], 1);
    }
    return 1;
}
int func_01B01568(Slot80 *p)
{
    func_01B019A0(D_01B01D30, D_01B00DE8);
    func_0010D720();
    D_006A3924 = &D_01B007B0;
    _pppAllFreePObject(p);
    return 1;
}

int func_01B015C0(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B019A0(D_01B01D48);
    base = D_01B240D0;
    D_01B00798 = base;
    D_01B0079C = base + 0x80000;
    D_01B007A0 = a;
    D_01B007A4 = (Oef2Hdr *)D_01B01DD0;
    op_oef2_set2(D_01B007A4);
    func_002D02E8(D_01B007A4, 0, 1000, 0x2000);
    D_01B007A8 = op_oef2_a_get(D_01B007A4, 8, 0);
    _pppInitData(D_01B007A8, D_01B00040);
    pppInitEnv(&D_01B007B0, D_01B007A8, D_01B00798, 0x80000);
    c = D_01B007A8;
    BindParticleResources(&D_01B007B0, c);
    func_01B01A40(&D_01B00DF0, D_01B00610, 12);
    D_01B00DE4 = func_0013B150(20);
    if (D_01B00DE4 == 0) {
        func_01B019D0(D_01B01D58);
    }
    D_01B00DE0 = func_0013B150(21);
    if (D_01B00DE0 == 0) {
        func_01B019D0(D_01B01D68);
    }
    return 1;
}

int func_01B01718(void)
{
    return 1;
}

int func_01B01720(void)
{
    return 1;
}

int func_01B01728(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (D_01B0078C == 0) {
        if (func_0029B830(0x2000) != 0) {
            return 1;
        }
        D_01B0078C = D_01B0078C + 1;
    }
    if (D_01B00790 == 0) {
        D_01B00790 = 1;
        MsEffectReady(D_01B007A0, 0);
    }
    if (D_01B00794 == 0) {
        if (MsEffectMotionLevel(D_01B007A0) > 0) {
            D_01B00794 = D_01B00794 + 1;
            return D_01B00794;
        }
        return 1;
    }
    return D_01B00794;
}

int func_01B017E0(void)
{
    if (D_01B00794 == 0) {
        return 0;
    }
    D_006A3924 = &D_01B007B0;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = (int)D_01B0079C;
    if (func_0014AA50(0) != 0) {
        func_01B01A38(0x20, 0x1A);
        func_01B019F8(D_01B01D78, D_01B00DF0.frame);
        func_01B01AF0(&D_01B00DF0);
    }
    if (func_0014AA50(1) != 0) {
        func_01B01C48(&D_01B00DF0);
        func_01B019A0(D_01B01D80, D_01B00DE8);
        MsEffectTerminate(D_01B007A0);
        return 1;
    }
    D_01B00DE8 = D_01B00DE8 + 1;
    return 1;
}

int func_01B018D0(void)
{
    return 1;
}

int func_01B018D8(void)
{
    return 1;
}

float func_01B018E0(float *v)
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

int func_01B019A0(char *fmt, ...)
{
    return 0;
}

void func_01B019D0(char *fmt, ...)
{
}

int func_01B019F8(char *fmt, ...)
{
    return 0;
}

void func_01B01A28(void)
{
}

void func_01B01A30(void)
{
}

void func_01B01A38(int a, int b)
{
}

void func_01B01A40(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_01B019A0(D_01B01DA0);
    if (n > 32) {
        func_01B019D0(D_01B01DA0);
    }
    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B01AF0(TtRing *r)
{
#include "timed_effect_update.inc"
}

int func_01B01C48(TtRing *r)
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
        func_01B019D0(D_01B01DB0);
    }
}
