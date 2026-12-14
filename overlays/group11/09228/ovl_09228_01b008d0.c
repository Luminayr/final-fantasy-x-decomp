#include "common.h"

typedef float Vec4[4] __attribute__((aligned(16)));
typedef Vec4 Mat4[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad00[0x1E];
    s16 h1E;
} Ovl09228Part;

typedef struct {
    u8 pad00[0x10];
    u32 *p10;
} Ovl09228PppData;

extern u8 D_01B00040[];
extern char D_01B018F8[];
extern char D_01B01908[];
extern double D_01B01910;
extern s32 D_01B01940;
extern Ovl09228Part D_01B01960;
extern Ovl09228Part D_01B019E0;
extern Ovl09228Part D_01B01A60;
extern Ovl09228Part D_01B01AE0;
extern u8 D_01B01B60[];
extern u8 D_01B01B90[];
extern s32 D_01D023C0;
extern s32 D_01D023C4;
extern s32 D_01D023C8;
extern struct Chr *D_01D023CC;
extern struct Chr *D_01D023D0;
extern s32 D_01D023D4;
extern s32 D_01D023D8;
extern s16 D_01D023DC;
extern Vec4 D_01D023F0;
extern Vec4 D_01D02420;
extern Mat4 D_01D024C0;
extern Mat4 D_01D02580;
extern Mat4 D_01D025C0;
extern float D_01D02600;
extern Ovl09228PppData D_01D02620;
extern u8 D_01D0C970[];
extern void *D_006A3924;

unsigned char MsGetEff2Chr(s32);
u8 *MsGetTargetList(s32, s32 *);
struct Chr;
struct Chr *MsGetChrHandle(int arg);
int func_001B6790(s32, Vec4);
float MsGetChrHeight(s32);
struct Chr;
void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
struct Vec4;
void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
void func_002DD128(Mat4);
void func_0026BDE0(Mat4, s32);
void func_002DCE38(Mat4, Mat4, Mat4);
void func_002DCE08(Vec4, Mat4, Vec4);
void Ch_SetOrgMatrix(struct Chr *chr, s32 v);
void func_01B00800(void *);
void func_0029B810(s32, s32, s32);
void _pppInitData(void *, void *);
void pppInitEnv(void *, void *, void *, s32);
void _pppStartPart(void *, s32, void *, s32);
void func_01B00468(void);
int func_002EF240(char *fmt, ...);

s32 ovl_09228_01b008d0(s32 arg0) {
    Mat4 m00;
    Vec4 v40;
    Vec4 v50;
    Vec4 v60;
    s32 sp70;

    D_01B01940 = arg0;
    D_01D023C4 = MsGetEff2Chr(arg0);
    D_01D023C8 = MsGetTargetList(D_01B01940, &sp70)[0];
    D_01D023CC = MsGetChrHandle(D_01D023C4);
    D_01D023D0 = MsGetChrHandle(D_01D023C8);
    func_001B6790(D_01D023C8, D_01D023F0);
    D_01D02600 = (double)MsGetChrHeight(D_01D023C8) * 0.3;
    D_01D023D4 = -1;
    D_01D023DC = 0;
    Ch_GetRootGlobalMatrix(D_01D023D0, D_01D025C0);
    *(u_long128 *)D_01D025C0[3] = 0;
    D_01D025C0[3][3] = 1.0f;
    func_00107428(D_01D023CC, 0xA8, 0, (struct Vec4 *)v50);
    func_00107428(D_01D023CC, 0xEB, 0, (struct Vec4 *)v60);
    D_01D02420[0] = (v50[0] + v60[0]) * 0.5;
    D_01D02420[1] = (v50[1] + v60[1]) * 0.5;
    D_01D02420[2] = (v50[2] + v60[2]) * 0.5;
    D_01D02420[3] = 1.0f;
    func_002DD128(D_01D024C0);
    *(u_long128 *)D_01D024C0[3] = *(u_long128 *)D_01D02420;
    D_01D024C0[3][3] = 1.0f;
    func_0026BDE0(m00, 0);
    func_002DCE38(D_01D02580, D_01D025C0, m00);
    v40[0] = v40[2] = 0.0f;
    v40[1] = D_01D02600 * 100.0f;
    v40[3] = 1.0f;
    func_002DCE08(v40, D_01D02580, v40);
    v40[1] -= D_01D02600;
    D_01D02580[3][0] = D_01D024C0[3][0] + v40[0];
    D_01D02580[3][1] = D_01D024C0[3][1] + v40[1] + D_01D02600;
    D_01D02580[3][2] = D_01D024C0[3][2] + v40[2];
    D_01D02580[3][3] = 1.0f;
    Ch_SetOrgMatrix(D_01D023D0, (s32)D_01D02580);
    D_01D023D8 = 0;
    D_01D023C0 = 0x47;
    func_01B00800(D_01D0C970);
    func_0029B810(0, 0, -1);
    _pppInitData(&D_01D02620, D_01B00040);
    pppInitEnv(D_01B01B60, &D_01D02620, D_01B01B90, 0x100000);
    D_006A3924 = D_01B01B60;
    _pppStartPart(&D_01B01960, 0x1000, (void *)D_01D02620.p10[0], 1);
    D_006A3924 = D_01B01B60;
    _pppStartPart(&D_01B019E0, 0x1000, (void *)D_01D02620.p10[1], 1);
    D_006A3924 = D_01B01B60;
    _pppStartPart(&D_01B01A60, 0x1000, (void *)D_01D02620.p10[2], 1);
    D_006A3924 = D_01B01B60;
    _pppStartPart(&D_01B01AE0, 0x1000, (void *)D_01D02620.p10[3], 1);
    D_01B01AE0.h1E = 1;
    D_01B01A60.h1E = 1;
    D_01B019E0.h1E = 1;
    D_01B01960.h1E = 1;
    func_01B00468();
    func_002EF240(D_01B018F8, D_01B01908, 0x142);
    return 0;
}
