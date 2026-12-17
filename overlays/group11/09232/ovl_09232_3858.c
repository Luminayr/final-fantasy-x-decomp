#include "common.h"

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern u16 D_01B00BF0;
extern u16 D_01B00BF4;
extern u8 D_01B00BF6;
extern s32 D_01B00BFC;
extern u_long128 D_01B00C00;
extern u8 D_01B03C10[];
extern u8 D_006A3970[];
extern u8 D_006A3A70[];

extern void func_01B02D18(void *, void *, void *);
extern void func_01B03658(void);
extern void func_01B03788(void *, int);
extern void func_002DCE38(void *, void *, void *);
extern void func_002B5C18(void *, void *, int);
extern void func_002B33F8(void *, void *, int, void *, void *);

void func_01B03858(void *a0, Vec4 *pts, int count)
{
    float mtx[16];
    Vec4 *p;

    p = &pts[D_01B00BFC];
    D_01B00C00 = *(u_long128 *)p;
    func_01B02D18(&D_01B00C00, 0, 0);
    if (D_01B00BF0 != 0) {
        if (D_01B00BF4 & 0x100) {
            func_01B03788(pts, count);
        } else if (D_01B00BF6 < 2) {
            if (D_01B00BF4 & 2) {
                D_01B00BFC++;
                if (D_01B00BFC >= count) {
                    D_01B00BFC = 0;
                }
reload:
                p = &pts[D_01B00BFC];
                D_01B00C00 = *(u_long128 *)p;
            } else if ((u16)(D_01B00BF4 & 1)) {
                D_01B00BFC--;
                if (D_01B00BFC < 0) {
                    D_01B00BFC = count - 1;
                }
                goto reload; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        *(u_long128 *)p = D_01B00C00;
        func_002B5C18(a0, pts, count);
    }
    func_01B03658();
    func_002DCE38(mtx, D_006A3A70, D_006A3970);
    func_002B33F8(pts, a0, count, mtx, D_01B03C10);
}
