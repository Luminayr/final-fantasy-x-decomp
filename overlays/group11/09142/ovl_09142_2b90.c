#include "common.h"

extern void *D_006A3924;
extern u8 D_006A3970[];
extern u8 D_006A3A70[];
extern s32 D_006A3BC4;
extern void *D_006A3BCC;
extern s32 D_01B00848;
extern void *D_01B00850;
extern void *D_01B0085C;
extern void *D_01B00864;
extern u8 D_01B00878[];
extern s32 D_01B00AB0;
extern s32 D_01B00AB4;
extern u8 D_01B00AC0[];
extern s32 D_01B00C48[];
extern s32 D_01B00D58[];

extern s32 func_00116068(void);
extern void func_001AACA0(void *);
extern void func_001A9EE0(void *);
extern s32 func_01B03380(void *);
extern void func_01B034E0(void *);
extern void func_001CDDD8(void *);
extern void func_00294968(void *, void *, s32);

s32 func_01B02B90(void) {
    s32 ret;

    if (D_01B00848 == 0) {
        return 0;
    }
    D_006A3BC4 = 0;
    if (func_00116068() == 0) {
        D_006A3BC4 = 1;
    }
    {
        void *h = D_01B00878;
        *(volatile void **)&D_006A3924 = h;
    }
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = D_01B00850;
    if (D_01B00AB4 != 0) {
        ret = func_01B03380(D_01B00C48);
    } else {
        ret = func_01B03380(D_01B00D58);
    }
    if (ret == 0) {
        if (D_01B00AB4 != 0) {
            func_01B034E0(D_01B00C48);
        } else {
            func_01B034E0(D_01B00D58);
        }
        func_001CDDD8(D_01B0085C);
        return 1;
    }
    if (D_01B00AB4 != 0) {
        if (D_01B00C48[0] == 5) {
            func_00294968(D_01B00864, D_01B00AC0, 0x100);
        }
    } else {
        if (D_01B00D58[0] == 5) {
            func_00294968(D_01B00864, D_01B00AC0, 0x100);
        }
    }
    D_01B00AB0++;
    return 1;
}
