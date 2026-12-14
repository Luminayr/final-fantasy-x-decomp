#ifndef OVL_09229_SCENE_H
#define OVL_09229_SCENE_H

#include "particle_runtime.h"

typedef float SceneVector[4] __attribute__((aligned(16)));
typedef SceneVector Mat4[4] __attribute__((aligned(16)));

typedef union {
    Mat4 matrix;
    u_long128 row[4];
} TargetTransform;

typedef struct {
    s32 id;
    struct Chr *chr;
    TargetTransform root;
    TargetTransform displaced;
} SceneTarget;

extern float D_004F4610[];
extern Mat4 D_006A3930;
extern Mat4 D_006A3970;
extern Mat4 D_006A39B0;
extern Mat4 D_006A3A70;
extern Mat4 D_006A3AB0;
extern void *D_006A3BCC;
extern T6_PrOps D_01B00040[];
extern s32 D_01B00450;
extern s32 D_01B00454;
extern s32 D_01B00458;
extern s32 D_01B01A30;
extern s32 D_01B01A34;
extern s32 D_01B01A38;
extern Slot80 D_01B01A40;
extern Slot80 D_01B01AC0;
extern Slot80 D_01B01B40;
extern HeapMgr D_01B01BC0;
extern u8 D_01B01BF0[];
extern u8 D_01C01C00[];
extern s32 D_01D01C00;
extern s32 D_01D01C04;
extern struct Chr *D_01D01C08;
extern s32 D_01D01C0C;
extern SceneTarget D_01D01C10[];
extern SceneVector D_01D01DC0;
extern Mat4 D_01D01DD0;
extern Mat4 D_01D01E10;
extern Mat4 D_01D01E50;
extern Mat4 D_01D01E90;
extern s32 D_01D01ED0;
extern HeapCfg D_01D02EF0;
extern u8 D_01D0E790[];

void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
struct Chr *MsGetChrHandle(int arg);
int MsGetEff2Chr(s32);
u8 *MsGetTargetList(s32, s32 *);
void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
float func_001102F8(struct Chr *chr);
void func_00110820(struct Chr *, s32);
void func_00110830(struct Chr *, void *);
void func_001A9EE0(void *);
void func_001AAC18(float, float);
void func_001AACA0(void *);
s32 func_001C5E90(s32, s32, s32);
s32 func_001CDAF8(s32);
void func_001CDC58(s32, s32);
void func_001CDDD8(s32);
s32 func_001CE050(s32, s32);
void func_001CE2F0(s32, s32);
s32 func_001DC7C0(s32);
s32 func_00267FA0(Slot80 *, s32);
void func_0026BE48(Mat4, s32);
s32 func_00294B70(s32, s32, s32);
s32 func_0029B830(s32);
void func_002DCE08(SceneVector, Mat4, SceneVector);
void func_002DCE38(Mat4, Mat4, Mat4);
void func_002DD020(SceneVector, SceneVector, SceneVector);
void func_002DD068(SceneVector, SceneVector, float);
void func_002DD0C0(void *, void *);
void func_01B00468(void *);
void func_01B00568(s32);
void func_01B00B30(void);
void func_01B00BA8(void);
void func_01B00D80(float *);

#endif
