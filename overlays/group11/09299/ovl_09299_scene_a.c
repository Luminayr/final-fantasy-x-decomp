#include "ffx/particle_step.h"
/* EE battle-effect overlay 09299: byte-exact C.
 * .text 0x01B00A20..0x01B00F58 (9 functions).
 */
#include "particle_runtime.h"

extern HeapCfg *D_01B00744;
extern HeapMgr D_01B00748;
extern int D_01B00900;
extern void *D_01B00904;
extern char D_01B01A70[];
extern char D_01B01A88[];
extern char D_01B01AA0[];
extern char D_01B01AB8[];
extern char D_01B01AD0[];
extern char D_01B01AE0[];

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];

void func_002DCE38(void *a, void *b, void *c);
int func_0014AA50(int a);
struct Chr;
void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int func_01B016D8(char *fmt, ...);

int func_01B00A20(Slot80 *p)
{
    func_01B016D8(D_01B01A70, D_01B00900);
    D_006A3924 = &D_01B00748;
    _pppStartPart(p, 0x1000, D_01B00744->parts[0], 1);
    p->pose.position.x = -2.0f;
    p->pose.position.y = -1.0f;
    p->pose.position.z = -67.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0x71C;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.105997f;
    p->pose.scale[1] = 0.105997f;
    p->pose.scale[2] = 0.105997f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int func_01B00AF0(Slot80 *p)
{
    if (func_0014AA50(2) != 0) {
        p->pose.position.x = 7.0f;
        p->pose.position.y = 3.0f;
        p->pose.position.z = -61.0f;
        p->pose.position.w = 1.0f;
    }
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00748;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B00BB8(Slot80 *p)
{
    func_01B016D8(D_01B01A88, D_01B00900);
    D_006A3924 = &D_01B00748;
    _pppAllFreePObject(p);
    return 1;
}

int func_01B00C08(Slot80 *p)
{
    func_01B016D8(D_01B01AA0, D_01B00900);
    D_006A3924 = &D_01B00748;
    _pppStartPart(p, 0x1000, D_01B00744->parts[0], 1);
    p->pose.position.x = 7.0f;
    p->pose.position.y = 3.0f;
    p->pose.position.z = -61.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0x71C;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.105997f;
    p->pose.scale[1] = 0.105997f;
    p->pose.scale[2] = 0.105997f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int func_01B00CD8(Slot80 *p)
{
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00748;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B00D60(Slot80 *p)
{
    func_01B016D8(D_01B01AB8, D_01B00900);
    D_006A3924 = &D_01B00748;
    _pppAllFreePObject(p);
    return 1;
}

int func_01B00DB0(Slot80 *p)
{
    func_01B016D8(D_01B01AD0, D_01B00900);
    D_006A3924 = &D_01B00748;
    _pppStartPart(p, 0x1000, D_01B00744->parts[1], 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0x1554;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.0134f;
    p->pose.scale[1] = 0.0134f;
    p->pose.scale[2] = 0.0134f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int func_01B00E68(Slot80 *p)
{
    func_00107428(D_01B00904, 0x20, 0, (struct Vec4 *)&p->pose.position.x);
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00748;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B00F08(Slot80 *p)
{
    func_01B016D8(D_01B01AE0, D_01B00900);
    D_006A3924 = &D_01B00748;
    _pppAllFreePObject(p);
    return 1;
}
