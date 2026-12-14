#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09567
 * Load base: 0x01B00000, .text: 0x01B01148..0x01B01D04
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "timed_effect.h"
#include "particle_runtime.h"

extern HeapCfg *D_01B007A8;
extern HeapMgr D_01B007B0;
extern Slot80 D_01B00860[];
extern void *D_01B00DE4;
extern void *D_01B00DE0;
extern char D_01B01D10[];
struct Chr;
void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern int D_01B00760[];
int func_002EFD78(void);
void Sg_PLightAllocate(int);
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);
void func_0010DC38(void *, int);
extern int D_01B00DE8;

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];

void func_002DCE38(void *a, void *b, void *c);

int func_01B019A0(char *fmt, ...);

extern float D_01B00F00[][4];

int func_01B00FB8(void)
{
    return 1;
}

void func_01B00FC0(Slot80 *p)
{
    int index = p - D_01B00860;
    int i;
    D_006A3924 = &D_01B007B0;
    _pppStartPart(p, 0x1000, D_01B007A8->parts[0], 1);
    func_00107428(D_01B00DE4, D_01B00760[index], 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.013197f;
    p->pose.scale[1] = 0.013197f;
    p->pose.scale[2] = 0.013197f;
    p->pose.scale[3] = 1.0f;
    for (i = 0; i < 11; i++) {
        D_01B00F00[i][0] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 1000.0f;
        D_01B00F00[i][1] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 1000.0f;
        D_01B00F00[i][2] = ((float)(func_002EFD78() & 0x7FFF) / 32767.0f) * 1000.0f;
        D_01B00F00[i][3] = 1.0f;
    }
}

int func_01B01148(Slot80 *p)
{
    int index = p - D_01B00860;
    func_00107428(D_01B00DE4, D_01B00760[index], 0, (struct Vec4 *)&p->pose.position.x);
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B007B0;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
int func_01B01208(Slot80 *p)
{
    func_01B019A0(D_01B01D10, D_01B00DE8);
    D_006A3924 = &D_01B007B0;
    _pppAllFreePObject(p);
    return 1;
}

void func_01B01258(Slot80 *p)
{
    float s;
    D_006A3924 = &D_01B007B0;
    _pppStartPart(p, 0x1000, D_01B007A8->parts[1], 1);
    p->pose.position.x = 19.899818f;
    p->pose.position.y = -12.19992f;
    p->pose.position.z = 49.39981f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    s = (float)((double)((((float)(func_002EFD78() & 0x7FFF) / 32767.0f) - 0.5f) * 2.0f) * 0.037697 + 0.037697);
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    p->pose.scale[3] = 1.0f;
    Sg_PLightAllocate(1);
    Sg_PLightDefine(0, 19.899818f, -12.19992f, 49.39981f, 1000.0f, 0xFF, 0, 0, 0);
    func_0010DC38(D_01B00DE0, 1);
}
