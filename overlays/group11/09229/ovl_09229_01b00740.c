#include "common.h"

typedef float Vec4[4] __attribute__((aligned(16)));
typedef Vec4 Mat4[4] __attribute__((aligned(16)));

typedef struct {
    u_long128 q[4];
} Mat4Box;

typedef struct {
    s32 w00;
    s32 w04;
    u8 pad08[8];
    Mat4Box m10;
    Mat4Box m50;
} Ovl09229Target;

typedef struct {
    u8 pad00[0x1E];
    s16 h1E;
} Ovl09229Part;

typedef struct {
    u8 pad00[0x10];
    u32 *p10;
} Ovl09229PppData;

extern u8 D_01B00040[];
extern s32 D_01B01A30;
extern Ovl09229Part D_01B01A40;
extern Ovl09229Part D_01B01AC0;
extern Ovl09229Part D_01B01B40;
extern u8 D_01B01BC0[];
extern u8 D_01B01BF0[];
extern s32 D_01D01C00;
extern s32 D_01D01C04;
extern struct Chr *D_01D01C08;
extern s32 D_01D01C0C;
extern Ovl09229Target D_01D01C10[];
extern Vec4 D_01D01DC0;
extern Mat4 D_01D01DD0;
extern Mat4 D_01D01E10;
extern Mat4 D_01D01E50;
extern Mat4 D_01D01E90;
extern s32 D_01D01ED0;
extern Ovl09229PppData D_01D02EF0;
extern u8 D_01D0E790[];
extern void *D_006A3924;

unsigned char MsGetEff2Chr(s32);
u8 *MsGetTargetList(s32, s32 *);
struct Chr;
struct Chr *MsGetChrHandle(int arg);
float func_001102F8(struct Chr *chr);
struct Chr;
void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
void func_002DD068(Vec4, Vec4, float);
void func_0026BE48(Mat4, s32);
void func_002DCE38(Mat4, Mat4, Mat4);
void func_002DCE08(Vec4, Mat4, Vec4);
void func_002DD020(Vec4, Vec4, Vec4);
void func_01B00468(void *);
void _pppInitData(void *, void *);
void pppInitEnv(void *, void *, void *, s32);
void _pppStartPart(void *, s32, void *, s32);
void func_01B00B30(void);

s32 ovl_09229_01b00740(s32 arg0) {
    Mat4 m00;
    Vec4 v40;
    Vec4 v50;
    u8 *targets;
    s32 i;

    D_01B01A30 = arg0;
    D_01D01C04 = MsGetEff2Chr(arg0);
    targets = MsGetTargetList(D_01B01A30, &D_01D01C0C);
    D_01D01C08 = MsGetChrHandle(D_01D01C04);
    D_01D01ED0 = (s32)((func_001102F8(D_01D01C08) * 32768.0f) / 3.14159274f);

    for (i = 0; i < D_01D01C0C; i++) {
        Ovl09229Target *t = &D_01D01C10[i];
        s32 id = targets[i];
        t->w00 = id;
        t->w04 = (int)MsGetChrHandle(id);
        Ch_GetRootGlobalMatrix((struct Chr *)t->w04, (Vec4 *)t->m10.q);
        t->m50.q[0] = t->m10.q[0];
        t->m50.q[1] = t->m10.q[1];
        t->m50.q[2] = t->m10.q[2];
        t->m50.q[3] = t->m10.q[3];
    }

    Ch_GetRootGlobalMatrix(D_01D01C08, D_01D01DD0);
    *(u_long128 *)D_01D01DC0 = *(u_long128 *)D_01D01DD0[3];
    *(u_long128 *)D_01D01DD0[3] = 0;
    D_01D01DC0[3] = 1.0f;
    D_01D01DD0[3][3] = 1.0f;
    func_002DD068(D_01D01DD0[0], D_01D01DD0[0], 100.0f);
    func_002DD068(D_01D01DD0[1], D_01D01DD0[1], 100.0f);
    func_002DD068(D_01D01DD0[2], D_01D01DD0[2], 100.0f);

    func_0026BE48(m00, 0);
    func_002DCE38(D_01D01E10, D_01D01DD0, m00);
    *(u_long128 *)D_01D01E10[3] = *(u_long128 *)D_01D01DC0;
    D_01D01E10[3][1] -= 25.0f;

    func_0026BE48(m00, 0);
    func_002DCE38(D_01D01E50, D_01D01DD0, m00);
    v40[0] = 50.0f;
    v40[1] = 0.0f;
    v40[2] = -50.0f;
    v40[3] = 1.0f;
    func_002DCE08(v50, D_01D01DD0, v40);
    func_002DD020(D_01D01E50[3], D_01D01DC0, v50);
    D_01D01E50[3][3] = 1.0f;

    func_0026BE48(m00, 0);
    func_002DCE38(D_01D01E90, D_01D01DD0, m00);
    v40[0] = -50.0f;
    v40[1] = 0.0f;
    v40[2] = -50.0f;
    v40[3] = 1.0f;
    func_002DCE08(v50, D_01D01DD0, v40);
    func_002DD020(D_01D01E90[3], D_01D01DC0, v50);
    D_01D01E90[3][3] = 1.0f;

    D_01D01C00 = 0;
    func_01B00468(D_01D0E790);
    _pppInitData(&D_01D02EF0, D_01B00040);
    pppInitEnv(D_01B01BC0, &D_01D02EF0, D_01B01BF0, 0x100000);
    D_006A3924 = D_01B01BC0;
    _pppStartPart(&D_01B01A40, 0x1000, (void *)D_01D02EF0.p10[0], 1);
    D_006A3924 = D_01B01BC0;
    _pppStartPart(&D_01B01AC0, 0x1000, (void *)D_01D02EF0.p10[1], 1);
    D_006A3924 = D_01B01BC0;
    _pppStartPart(&D_01B01B40, 0x1000, (void *)D_01D02EF0.p10[2], 1);
    D_01B01B40.h1E = 1;
    D_01B01AC0.h1E = 1;
    D_01B01A40.h1E = 1;
    func_01B00B30();
    return 0;
}
