#include "common.h"

typedef int int128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x1E];
    u16 h1E;
    u8 pad20[0x40];
    float f60;
    float f64;
    float f68;
    float f6C;
    u8 pad70[0x10];
} Model10A0;

typedef struct {
    s32 w00;
    s32 w04;
    u8 pad08[0x3C];
    float f44;
    u8 pad48[0x8];
    u8 v50[0x34];
    float f84;
    u8 pad88[0x8];
} Actor10A0;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
} Light1BC0;

typedef struct {
    u8 pad00[0x14];
    s32 w14;
    s32 w18;
    s32 w1C;
} Cam2EF0;

extern s32 D_01B00458;
extern s32 D_01B01A30;
extern s32 D_01B01A34;
extern s32 D_01B01A38;
extern Model10A0 D_01B01A40;
extern Model10A0 D_01B01AC0;
extern Model10A0 D_01B01B40;
extern Light1BC0 D_01B01BC0;

extern s32 D_01D01C00;
extern s32 D_01D01C04;
extern s32 D_01D01C0C;
extern Actor10A0 D_01D01C10[];
extern u8 D_01D01E10[];
extern u8 D_01D01E50[];
extern u8 D_01D01E90[];
extern Cam2EF0 D_01D02EF0;
extern u8 D_01C01C00[];

extern void *D_006A3924;
extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern void *D_006A3BCC;
extern float D_004F4610[][0x200];

extern s32 func_00294B70(s32, s32, s32);
extern void func_001AACA0(void *);
extern void func_001A9EE0(void *);
extern void func_002DD0C0(void *, void *);
extern void func_01B00BA8(void);
extern void func_002DD068(void *, void *, float);
extern void func_002DCE38(void *, void *, void *);
extern s32 func_00267FA0(void *, s32);
extern s32 func_001CE050(s32, s32);
extern void func_00110820(s32, s32);
extern s32 func_001DC7C0(s32);
extern void func_001CE2F0(s32, s32);
extern void func_001AAC18(float, float);
extern void func_00110830(s32, void *);
extern s32 func_001C5E90(s32, s32, s32);
extern void func_01B00568(s32);
extern void func_001CDDD8(s32);

s32 func_01B010A0(void) {
    u8 pad[16];
    s32 t0;
    register s32 t1 __asm__("$21");
    s32 t2;
    s32 i;
    (void)pad;

    if (D_01B00458 == 0) {
        return 0;
    }

    if (D_01D01C00 == 0) {
        register s32 r __asm__("$2") = func_00294B70(D_01B01A34, 0x40, 0x100);
        register s32 a1 __asm__("$5") = 0x40;
        __asm__("" : "+r"(a1) : "r"(r));
        func_00294B70(D_01B01A38, a1, 0x100);
    }

    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);

    {
        s32 f = D_01D01C00;
        register u8 *p __asm__("$2") = D_01C01C00;
        register u32 d __asm__("$6") = (u32)(f - 0x28);
        register s32 ok __asm__("$3");
        __asm__("" : "+r"(d) : "r"(p));
        ok = (d < 0x43);
        __asm__("" : "+r"(p) : "r"(ok), "r"(d));
        D_006A3BCC = p;
        if (ok) {
            func_002DD0C0(D_006A39B0, D_006A3970);
            func_01B00BA8();
            f = D_01D01C00;
        }
        t0 = f - 0x65;
        t1 = f - 0x6F;
    }
    if (t0 >= 0 || t1 >= 0) {
        D_01B01BC0.w20 = D_01D02EF0.w14;
        D_01B01BC0.w24 = D_01D02EF0.w18;
        D_01B01BC0.w28 = D_01D02EF0.w1C;
        D_006A3924 = &D_01B01BC0;

        if (D_01B01A40.h1E != 0 && t0 >= 0) {
            D_01B01A40.f6C = 0.12f;
            D_01B01A40.f68 = 0.12f;
            D_01B01A40.f64 = 0.12f;
            D_01B01A40.f60 = 0.12f;
            func_002DD068(D_006A3930 + 0x00, D_01D01E10 + 0x00, D_01B01A40.f60);
            func_002DD068(D_006A3930 + 0x10, D_01D01E10 + 0x10, D_01B01A40.f64);
            func_002DD068(D_006A3930 + 0x20, D_01D01E10 + 0x20, D_01B01A40.f68);
            *(int128 *)(D_006A3930 + 0x30) = *(int128 *)(D_01D01E10 + 0x30);
            func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
            func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
            D_006A3924 = &D_01B01BC0;
            if (func_00267FA0(&D_01B01A40, 0x30) != 0) {
                D_01B01A40.h1E = 0;
            }
        }

        if (D_01B01AC0.h1E != 0 && t1 >= 0) {
            D_01B01AC0.f6C = 0.2f;
            D_01B01AC0.f68 = 0.2f;
            D_01B01AC0.f64 = 0.2f;
            D_01B01AC0.f60 = 0.2f;
            func_002DD068(D_006A3930 + 0x00, D_01D01E50 + 0x00, D_01B01AC0.f60);
            func_002DD068(D_006A3930 + 0x10, D_01D01E50 + 0x10, D_01B01AC0.f64);
            func_002DD068(D_006A3930 + 0x20, D_01D01E50 + 0x20, D_01B01AC0.f68);
            *(int128 *)(D_006A3930 + 0x30) = *(int128 *)(D_01D01E50 + 0x30);
            func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
            func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
            D_006A3924 = &D_01B01BC0;
            if (func_00267FA0(&D_01B01AC0, 0x30) != 0) {
                D_01B01AC0.h1E = 0;
            }
        }

        if (D_01B01B40.h1E != 0 && t1 >= 0) {
            D_01B01B40.f6C = 0.2f;
            D_01B01B40.f68 = 0.2f;
            D_01B01B40.f64 = 0.2f;
            D_01B01B40.f60 = 0.2f;
            func_002DD068(D_006A3930 + 0x00, D_01D01E90 + 0x00, D_01B01B40.f60);
            func_002DD068(D_006A3930 + 0x10, D_01D01E90 + 0x10, D_01B01B40.f64);
            func_002DD068(D_006A3930 + 0x20, D_01D01E90 + 0x20, D_01B01B40.f68);
            *(int128 *)(D_006A3930 + 0x30) = *(int128 *)(D_01D01E90 + 0x30);
            func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
            func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
            D_006A3924 = &D_01B01BC0;
            if (func_00267FA0(&D_01B01B40, 0x30) != 0) {
                D_01B01B40.h1E = 0;
            }
        }

        {
            s32 v = t1;
            __asm__("" : "+r"(v));
            if (v >= 0) {
                if (v == 0) {
                    s32 i1;
                    for (i1 = 0; i1 < D_01D01C0C; i1++) {
                        func_001CE050(D_01D01C10[i1].w00, 0x40);
                    }
                }
                if ((u32)(v - 10) < 10) {
                    s32 i2;
                    for (i2 = 0; i2 < D_01D01C0C; i2++) {
                        Actor10A0 *a = &D_01D01C10[i2];
                        func_00110820(a->w04, 0);
                    }
                }
                if (v >= 20) {
                    s32 i34;
                    if (t1 == 20) {
                        for (i34 = 0; i34 < D_01D01C0C; i34++) {
                            Actor10A0 *a = &D_01D01C10[i34];
                            func_00110820(a->w04, 0x100);
                        }
                    }
                    for (i34 = 0; i34 < D_01D01C0C; i34++) {
                        if (func_001DC7C0(D_01D01C10[i34].w00) != 0) {
                            func_001CE2F0(D_01D01C10[i34].w00, 0);
                        }
                    }
                }
                if (v < 50) {
                    float f = (float)(1.0 - (double)((float)t1 / 50.0f));
                    float tbl = *(float *)((u8 *)D_004F4610 + ((t1 << 11) & 0x3800));
                    func_001AAC18(0.0f, tbl * f * f * 16.0f);
                } else if (t1 == 50) {
                    func_001AAC18(0.0f, 0.0f);
                }
                if (v < 20) {
                    s32 i5;
                    float f = (float)(1.0 - (double)((float)t1 / 40.0f));
                    for (i5 = 0; i5 < D_01D01C0C; i5++) {
                        float tbl = *(float *)((u8 *)D_004F4610 + (((t1 + i5) << 11) & 0x3800));
                        float r = (float)((double)tbl + 1.0) * f * 10.0f;
                        Actor10A0 *a = &D_01D01C10[i5];
                        a->f84 = a->f44 - r;
                        func_00110830(a->w04, a->v50);
                    }
                } else if (t1 == 20) {
                    s32 i6;
                    for (i6 = 0; i6 < D_01D01C0C; i6++) {
                        Actor10A0 *a = &D_01D01C10[i6];
                        func_00110830(a->w04, 0);
                        func_001C5E90(D_01B01A30, -5, 0);
                    }
                }
            }

            t2 = v - 10;
        }
        if (t2 >= 0) {
            if (t2 < 20) {
                func_01B00568(0x60);
            } else if (t2 < 50) {
                func_01B00568((50 - t2) * 0x60 / 30);
            }
        }
    }

    if (D_01D01C00 == 0xDE) {
        func_001CE2F0(D_01D01C04, 0);
        func_001CDDD8(D_01B01A30);
    }
    D_01D01C00++;
    return 0;
}
