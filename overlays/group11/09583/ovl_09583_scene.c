/* EE Battle-Effect Overlay: group 0x11, file 09337
 * Load base: 0x01B00000, .text: 0x01B00618..0x01B00EB4
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "timed_effect.h"
#include "particle_runtime.h"

extern int D_01B00BA0;
extern int D_01B00BA4;
extern int D_01B00BA8;
extern u8 *D_01B00BAC;
extern u8 *D_01B00BB0;
extern int D_01B00BB4;
extern int *D_01B00BB8;
extern HeapCfg *D_01B00BBC;
extern HeapMgr D_01B00BC8;
extern TtRing D_01B00D88;
extern TtEnt D_01B00B58[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01BF0[];
extern u8 D_01BAC320[];
extern char D_01B01B88[];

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

int func_01B017B8(char *fmt, ...);
void func_01B01858(TtRing *r, TtEnt *tbl, int n);

extern TtRing D_01B00E98;
extern TtEnt D_01B00B88[];

int func_01B013B0(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B017B8(D_01B01B88);
    base = D_01BAC320;
    D_01B00BAC = base;
    D_01B00BB0 = base + 0x80000;
    D_01B00BB4 = a;
    D_01B00BB8 = (int *)D_01B01BF0;
    op_oef2_set2(D_01B00BB8);
    func_002D02E8(D_01B00BB8, 0, 1000, 0x2000);
    D_01B00BBC = (HeapCfg *)op_oef2_a_get(D_01B00BB8, 8, 0);
    _pppInitData(D_01B00BBC, D_01B00040);
    pppInitEnv(&D_01B00BC8, D_01B00BBC, D_01B00BAC, 0x80000);
    c = D_01B00BBC;
    BindParticleResources(&D_01B00BC8, c);
    func_01B01858(&D_01B00D88, D_01B00B58, 2);
    func_01B01858(&D_01B00E98, D_01B00B88, 1);
    return 1;
}

int func_01B014E0(void)
{
    return 1;
}

int func_01B014E8(void)
{
    return 1;
}

int func_01B014F0(void)
{
    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }
    if (D_01B00BA0 == 0) {
        if (func_0029B830(0x2000) != 0) {
            return 1;
        }
        D_01B00BA0 = D_01B00BA0 + 1;
    }
    if (D_01B00BA4 == 0) {
        D_01B00BA4 = 1;
        MsEffectReady(D_01B00BB4, 0);
    }
    if (D_01B00BA8 == 0) {
        if (MsEffectMotionLevel(D_01B00BB4) > 0) {
            D_01B00BA8 = D_01B00BA8 + 1;
            return D_01B00BA8;
        }
        return 1;
    }
    return D_01B00BA8;
}

extern int D_01B00D84;
extern char D_01B01B98[];
extern char D_01B01BA0[];
int func_01B01810(char *fmt, ...);
void func_01B01850(int, int);
int func_01B01908(TtRing *r);
int func_01B01A60(TtRing *r);

int func_01B015A8(void)
{
    if (D_01B00BA8 == 0) {
        return 0;
    }
    D_006A3924 = &D_01B00BC8;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = (int)D_01B00BB0;
    if (func_0014AA50(0) != 0) {
        func_01B01850(0x20, 0x1A);
        func_01B01850(0x20, 0);
        func_01B01810(D_01B01B98, D_01B00D88.frame);
        func_01B01908(&D_01B00D88);
    }
    if (func_0014AA50(1) != 0) {
        func_01B01850(0x20, 1);
        func_01B01810(D_01B01B98, D_01B00E98.frame);
        func_01B01908(&D_01B00E98);
    }
    if (func_0014AA50(2) != 0) {
        func_01B01A60(&D_01B00D88);
        func_01B01A60(&D_01B00E98);
        func_01B017B8(D_01B01BA0, D_01B00D84);
        MsEffectTerminate(D_01B00BB4);
        return 1;
    }
    D_01B00D84++;
    return 1;
}
