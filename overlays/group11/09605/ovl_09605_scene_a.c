#include "ffx/particle_step.h"
/* EE battle-effect overlay 09605: byte-exact C.
 * .text 0x01B006F0..0x01B00A70.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

extern T6_PrOps D_01B00040[];
extern TtEnt D_01B00450[];
extern float D_01B00468[4];
extern u8 *D_01B00484;
extern u8 *D_01B00488;
extern int D_01B0048C;
extern void *D_01B00490;
extern HeapCfg *D_01B00494;
extern HeapMgr D_01B00498;
extern int D_01B005D4;
extern TtRing D_01B005D8;
extern char D_01B01400[];
extern char D_01B01418[];
extern char D_01B01420[];
extern char D_01B01438[];
extern u8 D_01B014C0[];
extern u8 D_01B0E610[];

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];

void op_oef2_set2(void *tbl);
int func_002D02E8(void *a, unsigned short b, unsigned short c, int d);
void func_002DCE38(void *a, void *b, void *c);

int func_01B01078(char *fmt, ...);
void func_01B01120(TtRing *r, TtEnt *tbl, int n);

void func_01B006F0(Slot80 *p)
{
    func_01B01078(D_01B01400, D_01B005D4);
    D_006A3924 = &D_01B00498;
    _pppStartPart(p, 0x1000, D_01B00494->parts[0], 1);
    p->pose.position.x = -1561.0f;
    p->pose.position.y = -4210.1997f;
    p->pose.position.z = -171.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 4.949391f;
    p->pose.scale[1] = 4.949391f;
    p->pose.scale[2] = 4.949391f;
    p->pose.scale[3] = 1.0f;
    func_01B01078(D_01B01418, p->scale[0]);
    func_01B01078(D_01B01418, p->scale[1]);
    func_01B01078(D_01B01418, p->scale[2]);
    func_01B01078(D_01B01418, p->scale[3]);
}

int func_01B007F8(Slot80 *p)
{
    p->scale[0] = (int)D_01B00468[0];
    p->scale[1] = (int)D_01B00468[1];
    p->scale[2] = (int)D_01B00468[2];
    p->scale[3] = (int)D_01B00468[3];
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00498;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = &D_01B00498;
        _pppAllFreePObject(p);
        D_006A3924 = &D_01B00498;
        _pppStartPart(p, 0x1000, D_01B00494->parts[0], 1);
    }
    return 1;
}

int func_01B00908(Slot80 *p)
{
    func_01B01078(D_01B01420, D_01B005D4);
    D_006A3924 = &D_01B00498;
    _pppAllFreePObject(p);
    return 1;
}

int func_01B00958(int a0)
{
    func_01B01078(D_01B01438);
    D_01B00484 = D_01B0E610;
    D_01B00488 = D_01B00484 + 0x80000;
    D_01B0048C = a0;
    D_01B00490 = D_01B014C0;
    op_oef2_set2(D_01B014C0);
    func_002D02E8(D_01B00490, 0, 0x3E8, 0x2000);
    D_01B00494 = op_oef2_a_get(D_01B00490, 8, 0);
    _pppInitData(D_01B00494, D_01B00040);
    pppInitEnv(&D_01B00498, D_01B00494, D_01B00484, 0x80000);
    BindParticleResources(&D_01B00498, D_01B00494);
    func_01B01120(&D_01B005D8, D_01B00450, 1);
    return 1;
}
