/* EE Battle-Effect Overlay: group 0x11, file 09337
 * Load base: 0x01B00000, .text: 0x01B00618..0x01B00EB4
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "timed_effect.h"
#include "particle_runtime.h"

extern int D_01B00520;
extern int D_01B00524;
extern int D_01B00528;
extern u8 *D_01B0052C;
extern u8 *D_01B00530;
extern int D_01B00534;
extern int *D_01B00538;
extern HeapCfg *D_01B0053C;
extern HeapMgr D_01B00540;
extern TtRing D_01B00698;
extern TtEnt D_01B004D0[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01390[];
extern u8 D_01B2D720[];
extern char D_01B01328[];

extern u8 D_006A3970[];
extern u8 D_006A3A70[];
extern int D_006A3BCC;

void op_oef2_set2(void *tbl);
int func_002D02E8(void *a, unsigned short b, unsigned short c, int d);
int *op_oef2_a_get(void *tbl, int a, int b);
int func_0029B830(int a);
void MsEffectReady(int id, int flag);
int MsEffectMotionLevel(int id);
void MsEffectTerminate(int id);
void func_001AACA0(void *m);
void func_001A9EE0(void *m);
int func_0014AA50(int a);

int func_01B00F88(char *fmt, ...);
void func_01B01028(TtRing *r, TtEnt *tbl, int n);

void func_01B007B8(void);

int func_01B00BD8(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B007B8();
    func_01B00F88(D_01B01328);
    base = D_01B2D720;
    D_01B0052C = base;
    D_01B00530 = base + 0x80000;
    D_01B00534 = a;
    D_01B00538 = (int *)D_01B01390;
    op_oef2_set2(D_01B00538);
    func_002D02E8(D_01B00538, 0, 1000, 0x2000);
    D_01B0053C = (HeapCfg *)op_oef2_a_get(D_01B00538, 8, 0);
    _pppInitData(D_01B0053C, D_01B00040);
    pppInitEnv(&D_01B00540, D_01B0053C, D_01B0052C, 0x80000);
    c = D_01B0053C;
    BindParticleResources(&D_01B00540, c);
    func_01B01028(&D_01B00698, D_01B004D0, 2);
    return 1;
}

int func_01B00CF0(void)
{
    return 1;
}

int func_01B00CF8(void)
{
    return 1;
}

int func_01B00D00(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (D_01B00520 == 0) {
        if (func_0029B830(0x2000) != 0) {
            return 1;
        }
        D_01B00520 = D_01B00520 + 1;
    }
    if (D_01B00524 == 0) {
        D_01B00524 = 1;
        MsEffectReady(D_01B00534, 0);
    }
    if (D_01B00528 == 0) {
        if (MsEffectMotionLevel(D_01B00534) > 0) {
            D_01B00528 = D_01B00528 + 1;
            return D_01B00528;
        }
        return 1;
    }
    return D_01B00528;
}

extern int D_01B00694;
extern char D_01B01338[];
extern char D_01B01340[];
int func_01B00FE0(char *fmt, ...);
void func_01B01020(int, int);
int func_01B010D8(TtRing *r);
int func_01B01230(TtRing *r);

int func_01B00DB8(void)
{
    /* DEBT(PADDING): unused local matching original 0x30 stack frame. */
    int pad[4];
    (void)pad;
    if (Sg_GetCurExecFrames() == 0 || D_01B00528 == 0) {
        return 0;
    }
    D_006A3924 = &D_01B00540;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = (int)D_01B00530;
    if (func_0014AA50(0) != 0) {
        func_01B01020(0x820, 0x80E);
        func_01B00FE0(D_01B01338, D_01B00698.frame);
        func_01B010D8(&D_01B00698);
    }
    if (func_0014AA50(1) != 0) {
        func_01B01230(&D_01B00698);
        func_01B00F88(D_01B01340, D_01B00694);
        MsEffectTerminate(D_01B00534);
        return 1;
    }
    D_01B00694++;
    return 1;
}
