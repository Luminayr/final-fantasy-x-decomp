/* tu_350 0x2dc580-0x2dce38: medium; ~FFXVu0ApplyMatrix (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"

int func_002DC7D8(void)
{
    return func_002DC5F0(0x43A).h[0];
}

typedef struct Vu0State {
    u_long128 vf[32];
    u32 w200;
    u32 w204;
    u32 w208;
    u32 w20C;
    u32 w210;
    u32 w214;
    u32 w218;
    u16 vi[16];
} Vu0State;

typedef union VuQ128 {
    u_long128 q;
    u64 d[2];
    u16 h[8];
} VuQ128;

void func_002DC5B0(u16 addr, void *q);

int func_002DC800(Vu0State *st)
{
    u32 i;

    if (func_002DC580() != 0) {
        return 0;
    }
    for (i = 0; i < 32; i++) {
        st->vf[i] = ((VuQ128 (*)(u16))func_002DC5F0)(i + 0x400).q; /* DEBT(CAST): 128-bit qword return view */
    }
    st->w200 = (u32)func_002DC5F0(0x430).d[0];
    st->w204 = (u32)func_002DC5F0(0x431).d[0];
    st->w208 = (u32)func_002DC5F0(0x432).d[0];
    st->w20C = (u32)func_002DC5F0(0x434).d[0];
    st->w210 = (u32)func_002DC5F0(0x435).d[0];
    st->w214 = (u32)func_002DC5F0(0x436).d[0];
    st->w218 = (u32)func_002DC5F0(0x437).d[0];
    for (i = 0; i < 16; i++) {
        st->vi[i] = func_002DC5F0(i + 0x420).h[0];
    }
    return 1;
}

int func_002DC990(Vu0State *st)
{
    u32 i;
    Qword q;

    if (func_002DC580() != 0) {
        return 0;
    }
    for (i = 0; i < 32; i++) {
        q.ul128 = st->vf[i];
        func_002DC5B0(i + 0x400, &q);
    }
    q.ul128 = 0;
    q.ul64[0] = st->w200;
    func_002DC5B0(0x430, &q);
    q.ul64[0] = st->w204;
    func_002DC5B0(0x431, &q);
    q.ul64[0] = st->w208;
    func_002DC5B0(0x432, &q);
    q.ul64[0] = st->w20C;
    func_002DC5B0(0x434, &q);
    q.ul64[0] = st->w210;
    func_002DC5B0(0x435, &q);
    q.ul64[0] = st->w214;
    func_002DC5B0(0x436, &q);
    q.ul64[0] = st->w218;
    func_002DC5B0(0x437, &q);
    for (i = 0; i < 16; i++) {
        q.ul64[0] = st->vi[i];
        func_002DC5B0(i + 0x420, &q);
    }
    return 1;
}

void func_002DCAD8(void)
{
    /* VIF1 FBRST and ERR hardware registers. */
    *(volatile u32 *)0x10003810 = 1; /* volatile: VIF0_FBRST (HW MMIO) */
    *(volatile u32 *)0x10003820 = 6; /* volatile: VIF0_ERR (HW MMIO) */
}

int func_002DCB00(int a)
{
    int s = func_002DCBD8();

    if (s == 0) {
        return 0;
    }
    if (s == 1) {
        return 0;
    }
    if (a == 0) {
        *(volatile u32 *)0x10003810 = 2; /* volatile: VIF0_FBRST (HW MMIO) */
    } else if (a == 1) {
        *(volatile u32 *)0x10003810 = 4; /* volatile: VIF0_FBRST (HW MMIO) */
    }
    return 1;
}

int func_002DCB68(void)
{
    if (func_002DCBD8() != 1) {
        return 0;
    }
    *(volatile u32 *)0x10003810 = 8; /* volatile: VIF0_FBRST (HW MMIO) */
    return 1;
}

u32 func_002DCBA8(u32 a, u32 b, u32 c)
{
    /* VIF1 ERR mask: MII, ME0 and ME1. */
    u32 value = a | (b << 1) | (c << 2);

    *(volatile u32 *)0x10003820 = value; /* volatile: VIF0_ERR (HW MMIO) */
    return value;
}

u32 func_002DCBC8(void)
{
    return *(volatile u32 *)0x10003820; /* volatile: VIF0_ERR (HW MMIO) */
}

int func_002DCBD8(void)
{
    u32 s = *(volatile u32 *)0x10003800; /* volatile: VIF0_STAT (HW MMIO) */

    if ((s & 3) == 0) {
        return 0;
    }
    if (s & 0x700) {
        return 1;
    }
    if (s & 0xC) {
        return 2;
    }
    return (s & 0x3000) ? 3 : 4;
}

typedef struct Vif1RegisterState {
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 c0;
    u32 c1;
    u32 c2;
    u32 c3;
    u32 code;
    u32 itops;
    u32 stat;
    u16 itop;
    u16 tops;
    u16 mark;
    u16 num;
    u8 err;
    u8 cl;
    u8 wl;
    u8 mode;
} Vif1RegisterState;

int func_002DCC28(Vif1RegisterState *state)
{
    u32 cycle = *(volatile u32 *)0x10003840; /* volatile: VIF0_CYCLE (HW MMIO) */

    if ((u32)func_002DCBD8() >= 2) {
        return 0;
    }
    state->r0 = *(volatile u32 *)0x10003900; /* volatile: VIF0_R0 (HW MMIO) */
    state->r1 = *(volatile u32 *)0x10003910; /* volatile: VIF0_R1 (HW MMIO) */
    state->r2 = *(volatile u32 *)0x10003920; /* volatile: VIF0_R2 (HW MMIO) */
    state->r3 = *(volatile u32 *)0x10003930; /* volatile: VIF0_R3 (HW MMIO) */
    state->c0 = *(volatile u32 *)0x10003940; /* volatile: VIF0_C0 (HW MMIO) */
    state->c1 = *(volatile u32 *)0x10003950; /* volatile: VIF0_C1 (HW MMIO) */
    state->c2 = *(volatile u32 *)0x10003960; /* volatile: VIF0_C2 (HW MMIO) */
    state->c3 = *(volatile u32 *)0x10003970; /* volatile: VIF0_C3 (HW MMIO) */
    state->code = *(volatile u32 *)0x10003870; /* volatile: VIF0_MASK (HW MMIO) */
    state->itops = *(volatile u32 *)0x10003880; /* volatile: VIF0_CODE (HW MMIO) */
    state->stat = *(volatile u32 *)0x10003800; /* volatile: VIF0_STAT (HW MMIO) */
    state->itop = *(volatile u32 *)0x100038D0; /* volatile: VIF0_ITOP (HW MMIO) */
    state->tops = *(volatile u32 *)0x10003890; /* volatile: VIF0_ITOPS (HW MMIO) */
    state->mark = *(volatile u32 *)0x10003830; /* volatile: VIF0_MARK (HW MMIO) */
    state->num = *(volatile u32 *)0x10003860; /* volatile: VIF0_NUM (HW MMIO) */
    state->err = *(volatile u32 *)0x10003820; /* volatile: VIF0_ERR (HW MMIO) */
    state->cl = cycle;
    state->wl = cycle >> 8;
    state->mode = *(volatile u32 *)0x10003850; /* volatile: VIF0_MODE (HW MMIO) */
    return 1;
}

int func_002DCDA8(u_long128 *src, int n)
{
    int i = 0;

    while (n-- != 0) {
        if (*(volatile u32 *)0x10003800 & 0x10000000) { /* volatile: VIF0_STAT (HW MMIO) */
            return i;
        }
        *(volatile u_long128 *)0x10004000 = *src++; /* volatile: VIF0_FIFO (HW MMIO) */
        i++;
    }
    return i;
}

void func_002DCE08(void *dst, const void *matrix, const void *src)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf7, 0x30(%0)\n"
                     "lqc2     $vf8, 0(%1)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
                     "sqc2     $vf9, 0(%2)"
                     :
                     : "r"(matrix), "r"(src), "r"(dst)
                     : "memory");
}
