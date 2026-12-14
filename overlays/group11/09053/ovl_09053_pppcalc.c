/* Shared 09053-family ppp object update loop (TU rank 17, 912 B, 211 containers).
 * Pure-C u_long128 (TI-mode) vector copies emit native lq/sq with zero inline asm instructions. */

#include "p8_types.h"

extern P8PppMgr *D_006A3924;
extern float D_006A3930[4][4];
extern float D_006A3970[4][4];
extern float D_006A39B0[4][4];
extern float D_006A3A70[4][4];
extern float D_006A3AB0[4][4];
extern float D_006A3BB0[4];
extern void *D_006A3BCC;

extern void fn_ovl_2510(void *, void *);
extern void fn_ovl_2f40(void *);
extern void fn_ovl_30e0(void *, void *);
extern void fn_ovl_3fa0(P8List *, P8PObj *);
extern void fn_ovl_40d0(P8List *);
extern P8PObj *fn_ovl_4130(P8List *);

extern void func_002DD128(void *);
extern void func_002DD1C8(void *, void *, float);
extern void func_002DD270(void *, void *, float);
extern void func_002DD318(void *, void *, float);
extern void func_002DD3C0(void *, void *, void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DD998(void *, void *, float);
extern void func_002DD948(void *, void *);
extern void func_002DD0C0(void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern int func_00267FA0(void *, int);
extern void func_00267530(void *);
extern void func_00268610(void *, void *, void *);

static __inline__ void copy_vec(void *dst, const void *src)
{
    /* DEBT(REG): keep the vector copy in a3 for the SDK lq/sq pair */
    const u_long128 *sp = (const u_long128 *)src;
    u_long128 *dp = (u_long128 *)dst;
    /* DEBT(REG): Keep t in $7 to match the original register allocation. */
    register u_long128 t __asm__("$7");
    /* DEBT(ORDER): preserve the SDK vector copy boundary. */
    __asm__ volatile("" : "+r"(sp) : "r"(dp) : "memory");
    t = *(const u_long128 *)sp;
    *(u_long128 *)dp = t;
    /* DEBT(ORDER): preserve the SDK vector copy boundary. */
    __asm__ volatile("" : : : "memory");
}

int ovl_09053_pppcalc(P8PppMgr *arg0_in, void *arg1)
{
    /* DEBT(REG): keep the manager in s5 across particle callbacks */
    register P8PppMgr *arg0 __asm__("$21") = arg0_in;
    float m[4][4];
    float unit[4][4];
    float v[4];
    int count;
    /* DEBT(REG): preserve the list head in s4 across traversal calls. */
    register P8List *list __asm__("$20") = &arg0->list;
    P8PObj *node;
    /* DEBT(REG): reserve s6 for the unit matrix so m[1] spills to 148(sp). */
    register float (*punit)[4] __asm__("$22");
    float *m1, *m2, *m3;

    /* DEBT(ORDER): empty asm barrier keeps sw zero,144(sp) between lw v0,48(s5) and sw v0,8(s4) */
    {
        P8Node *t0 = arg0->list.head;
        count = 0;
        /* DEBT(ORDER): Keep t0 live at this point to preserve instruction scheduling. */
        __asm__("" : : "r"(t0));
        list->cur = t0;
    }
    D_006A3924 = arg0;
    if (arg1 != 0) {
        D_006A3BCC = arg1;
    }
    fn_ovl_2510(D_006A3A70, D_006A3970);
    punit = unit;
    func_002DD128(punit);
    /* DEBT(ORDER): keep m[1..3] base pointers hoisted across loop and fill branch delay slot with m3 */
    m1 = m[1];
    m2 = m[2];
    /* DEBT(ORDER): Keep m2, arg0 live at this point to preserve instruction scheduling. */
    __asm__ volatile("" : "+r"(m2) : "r"(arg0), "r"(list));
    m3 = m[3];

    while ((node = fn_ovl_4130(list)) != 0) {
        if (node->flags & 0x8000) {
            if (!(node->flags & 1)) {
                if (node->delay == 0) {
                    int ret;
                    float *rm1;
                    /* DEBT(REG): Keep rm2 in $17 to avoid a register copy during setup. */
                    register float *rm2 __asm__("$17");
                    float *rm3;
                    if (node->on_tick != 0) {
                        node->on_tick(node);
                    }
                    if (node->on_frame != 0 && node->trigger == node->frame) {
                        node->on_frame(node);
                    }
                    switch (node->mode) {
                    case 1:
                        func_002DD3C0(m, punit, node->rot.f);
                    set_m23:
                        rm1 = m[1];
                        rm2 = m[2];
                        rm3 = m[3];
                        break;
                    case 2:
                        copy_vec(m[0], node->basis.matrix[0]);
                        rm1 = m1;
                        {
                            /* DEBT(REG): keep the copied vector in a3 to avoid a reload before sq */
                            const u_long128 *_sp = (const u_long128 *)node->basis.matrix[1];
                            /* DEBT(REG): Keep _t in $7 to match the original register allocation. */
                            register u_long128 _t __asm__("$7");
                            /* DEBT(ORDER): preserve the SDK vector copy boundary. */
                            __asm__ volatile("" : "+r"(_sp), "+r"(rm1) : : "memory");
                            _t = *(const u_long128 *)_sp;
                            *(u_long128 *)rm1 = _t;
                            /* DEBT(ORDER): preserve the SDK vector copy boundary. */
                            __asm__ volatile("" : : : "memory");
                        }
                        /* DEBT(ORDER): empty asm barriers keep move s1,s8 / move s3,s7 before lq/sq and stop CSE into set_m23 */
                        rm2 = m2;
                        copy_vec(m2, node->basis.matrix[2]);
                        rm3 = m3;
                        /* DEBT(ORDER): Keep rm3 live at this point to preserve instruction scheduling. */
                        __asm__("" : "+r"(rm3));
                        copy_vec(m3, unit[3]);
                        /* DEBT(ORDER): Keep m3 live at this point to preserve instruction scheduling. */
                        __asm__("" : "+g"(m1), "+r"(m3));
                        break;
                    default:
                        func_002DD1C8(m, punit, node->rot.f[2]);
                        func_002DD270(m, m, node->rot.f[0]);
                        func_002DD318(m, m, node->rot.f[1]);
                        /* DEBT(GOTO): cross-jump to shared m[1..3] setup tail with case 1 */
                        goto set_m23;
                    }
                    func_002DCE08(v, m, node->offset.f);
                    func_002DD998(m[0], m[0], node->scale.v.x);
                    func_002DD998(rm1, rm1, node->scale.v.y);
                    func_002DD998(rm2, rm2, node->scale.v.z);
                    m[3][0] = node->trans.v.x + v[0];
                    m[3][1] = node->trans.v.y + v[1];
                    m[3][2] = node->trans.v.z + v[2];
                    func_002DD948(node->position.f, rm3);
                    func_002DD0C0(D_006A3930, m);
                    if (node->slotCallbacks != 0) {
                        D_006A3BC8 = node->slotCallbacks;
                    }
                    copy_vec(D_006A3BB0, node->color.f);
                    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
                    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
                    if (!(node->flags & 0x4000)) {
                        D_006A3924 = arg0;
                        ret = func_00267FA0(node, 48);
                    } else {
                        node->flags &= 0xBFFF;
                        ret = 1;
                    }
                    if (ret == 1) {
                        D_006A3924 = arg0;
                        func_00267530(node);
                        node->flags &= 0x7FFF;
                        fn_ovl_3fa0(list, node);
                    } else if (node->partCallbacks != 0) {
                        func_00268610(node, node->partCallbacks, node);
                    }
                    if (node->attachment != 0) {
                        fn_ovl_30e0(node->attachment, rm3);
                        fn_ovl_2f40(node->attachment);
                    }
                    node->frame++;
                } else {
                    node->delay--;
                }
            }
            count++;
        }
        if (node == fn_ovl_4130(list)) {
            fn_ovl_40d0(list);
        }
    }
    return count == 0;
}
