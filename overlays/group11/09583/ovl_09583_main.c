/* EE Battle-Effect Overlay: group 0x11, file 09583
 * .text: 0x01B00FB8..0x01B013B0 (6 functions: two ppp part init/run/free triples).
 */
#include "particle_runtime.h"

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];

extern T6_PrOps D_01B004A0[];
extern void *D_01B00BAC;
extern void *D_01B00BB8;
extern HeapCfg *D_01B00BBC;
extern HeapCfg *D_01B00BC0;
extern HeapMgr D_01B00BC8;
extern Slot80 D_01B00D00;
extern int D_01B00D84;
extern int D_01B00E98;
extern char D_01B01B28[];
extern char D_01B01B40[];
extern char D_01B01B58[];
extern char D_01B01B70[];
extern u8 D_01B30E00[];

extern int func_01B017B8(char *, ...);
extern void func_00267530(void *);
extern void func_002675B0(void *);
extern int func_00267FA0(void *, int);
extern void func_002B4980(void *);
extern HeapCfg *func_002B49A0(void *, int, int);
extern int func_002D02E8(void *, unsigned short, unsigned short, int);
extern void func_002D05F0(int);
extern void func_002DCE38(void *, void *, void *);

int func_01B00FB0(void)
{
    return 1;
}

void func_01B00FB8(Slot80 *o)
{
    func_01B017B8(D_01B01B28, D_01B00D84);
    D_006A3924 = &D_01B00BC8;
    func_00267658(o, 0x1000, D_01B00BBC->parts[0], 1);
    o->pose.position.x = 977.0f;
    o->pose.position.y = -31.0f;
    o->pose.position.z = -1463.5f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = 0x8400;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    o->pose.scale[0] = 0.0625f;
    o->pose.scale[1] = 0.0625f;
    o->pose.scale[2] = 0.0625f;
    o->pose.scale[3] = 1.0f;
}

int func_01B01088(Slot80 *o)
{
    func_002675B0(o);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00BC8;
    if (func_00267FA0(o, 0x30) != 0) {
        return 0;
    }
    return D_01B00E98 != 0x1F;
}

int func_01B01120(Slot80 *o)
{
    func_01B017B8(D_01B01B40, D_01B00D84);
    D_006A3924 = &D_01B00BC8;
    func_00267530(o);
    return 1;
}

void func_01B01170(void)
{
    HeapCfg *c;

    func_01B017B8(D_01B01B58, D_01B00D84);
    D_01B00BB8 = D_01B30E00;
    func_002B4980(D_01B30E00);
    func_002D02E8(D_01B00BB8, 0, 0x3E8, 0x2000);
    func_002D05F0(0x2000);
    D_01B00BC0 = func_002B49A0(D_01B00BB8, 8, 0);
    func_002678E0(D_01B00BC0, D_01B004A0);
    func_00267A68(&D_01B00BC8, D_01B00BC0, D_01B00BAC, 0x80000);
    c = D_01B00BC0;
    BindParticleResources(&D_01B00BC8, c);
    D_006A3924 = &D_01B00BC8;
    func_00267658(&D_01B00D00, 0x1000, c->parts[0], 1);
    D_01B00D00.pose.position.x = 1153.0f;
    D_01B00D00.pose.position.y = -30.0f;
    D_01B00D00.pose.position.z = -1444.0f;
    D_01B00D00.pose.position.w = 1.0f;
    D_01B00D00.pose.angles[0] = 0;
    D_01B00D00.pose.angles[1] = 0;
    D_01B00D00.pose.angles[2] = 0;
    D_01B00D00.pose.angles[3] = 1;
    D_01B00D00.pose.scale[0] = 0.1f;
    D_01B00D00.pose.scale[1] = 0.1f;
    D_01B00D00.pose.scale[2] = 0.1f;
    D_01B00D00.pose.scale[3] = 1.0f;
}

int func_01B012D8(void)
{
    func_002675B0(&D_01B00D00);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00BC8;
    return func_00267FA0(&D_01B00D00, 0x30) == 0;
}

int func_01B01368(void)
{
    func_01B017B8(D_01B01B70, D_01B00D84);
    D_006A3924 = &D_01B00BC8;
    func_00267530(&D_01B00D00);
    return 1;
}
