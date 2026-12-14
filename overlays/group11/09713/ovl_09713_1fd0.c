#include "p8_particle_setup.h"
#include "particle_runtime.h"

extern T6_PrOps D_01B00040;
extern u8 D_01B007A0[];
extern u8 *D_01B00884;
extern u8 *D_01B00888;
extern u8 *D_01B0088C;
extern u8 *D_01B00894;
extern void *D_01B00898;
extern void *D_01B0089C;
extern HeapCfg *D_01B008A0;
extern HeapMgr D_01B008A8;
extern u8 *D_01B00AA0;
extern u8 D_01B00BB0[];
extern char D_01B04AD8[];
extern char D_01B04AE8[];
extern char D_01B04AF8[];
extern char D_01B04B10[];
extern char D_01B04B28[];
extern char D_01B04B40[];
extern u8 D_01B05E30[];
extern u8 D_01B75560[];

extern void func_01B027D8(char *, ...);
extern void func_002B4980(void *);
extern int func_002D02E8(void *, unsigned short, unsigned short, int);
extern void func_01B03110(void *, void *, int);

int func_01B01FD0(void *a0)
{
    func_01B027D8(D_01B04AD8);
    D_01B00884 = D_01B75560;
    D_01B00888 = D_01B00884 + 0x100000;
    D_01B0088C = D_01B00888 + 0x100000;
    D_01B00894 = D_01B0088C + 0x100000;
    D_01B00AA0 = D_01B00894;
    func_01B027D8(D_01B04AE8, D_01B00884);
    func_01B027D8(D_01B04AF8, D_01B00888);
    func_01B027D8(D_01B04B10, D_01B0088C);
    func_01B027D8(D_01B04B28, D_01B00894);
    {
        /* DEBT(REG): stage the allocation base in v1 for the end address calculation. */
        register u8 *aa0 __asm__("$3") = D_01B00AA0;
        func_01B027D8(D_01B04B40, aa0 + 0x17700);
    }
    D_01B00898 = a0;
    {
        /* DEBT(REG): hold the resource pointer in v1 before passing it in a0. */
        register u8 *p __asm__("$3") = D_01B05E30;
        D_01B0089C = p;
        func_002B4980(p);
    }
    func_002D02E8(D_01B0089C, 0, 1000, 0x2000);
    D_01B008A0 = P8ParticleConfig(D_01B0089C, 0);
    func_002678E0(D_01B008A0, &D_01B00040);
    func_00267A68(&D_01B008A8, D_01B008A0, D_01B00884, 0x100000);
    BindParticleResources(&D_01B008A8, D_01B008A0);
    func_01B03110(D_01B00BB0, D_01B007A0, 5);
    return 1;
}
