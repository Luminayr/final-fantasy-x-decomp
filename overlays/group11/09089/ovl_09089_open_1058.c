#include "particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01058..0x01B011E4 (2 functions).
 */
#include "particle_runtime.h"

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern HeapCfg *D_01B005F4;
extern HeapMgr D_01B005F8;
extern int D_01B008B0;
extern char D_01B02B90[];

extern void func_01B020A0(const char *, int);
extern void func_01B02430(float *, int, float *, int, float, float);
extern void func_002675B0(void *);
extern void func_002DCE38(void *, void *, void *);

int func_01B01058(Slot80 *o)
{
    func_01B020A0(D_01B02B90, D_01B008B0);
    D_006A3924 = &D_01B005F8;
    func_00267658(o, 0x1000, D_01B005F4->parts[2], 1);
    o->pose.position.x = -36.6400146f;
    o->pose.position.y = 0.300000012f;
    o->pose.position.z = -9.73992825f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = 0;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    o->pose.scale[0] = 0.00193999999f;
    o->pose.scale[1] = 0.00193999999f;
    o->pose.scale[2] = 0.00193999999f;
    o->pose.scale[3] = 1.0f;
    return 1;
}

int func_01B01130(Slot80 *o)
{
    func_01B02430(&o->pose.position.x, 0, &o->pose.scale[0], 1, 0.100000001f, 9.99999975e-06f);
    func_002675B0(o);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B005F8;
    return func_00267FA0(o, PARTICLE_STEP_CALLBACKS) == 0;
}
