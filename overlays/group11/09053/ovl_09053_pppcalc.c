#include "ffx/particle_step.h"
/* Shared 09053-family ppp object update loop (TU rank 17, 912 B, 211 containers).
 * Pure-C u_long128 (TI-mode) vector copies emit native lq/sq with zero inline asm instructions. */

#include "p8_overlay.h"

extern void fn_ovl_2510(P8Mtx *, P8Mtx *);
extern void fn_ovl_2f40(void *);
extern void fn_ovl_30e0(void *, P8Vec *);
extern void fn_ovl_3fa0(P8List *, P8PObj *);
extern void fn_ovl_40d0(P8List *);
extern P8PObj *fn_ovl_4130(P8List *);

extern int func_00267FA0(P8PObj *, int);
extern void func_00267530(P8PObj *);

static __inline__ void copy_vec(P8Vec *dst, const P8Vec *src)
{
    const u_long128 *sp = &src->q;
    u_long128 *dp = &dst->q;
    /* DEBT(REG): Keep t in $7 to match the original register allocation. */
    register u_long128 t __asm__("$7");
    /* DEBT(ORDER): preserve the SDK vector copy boundary. */
    __asm__ volatile("" : "+r"(sp) : "r"(dp) : "memory");
    t = *sp;
    *dp = t;
    /* DEBT(ORDER): preserve the SDK vector copy boundary. */
    __asm__ volatile("" : : : "memory");
}

int ovl_09053_pppcalc(P8PppMgr *manager, void *arg1)
{
    /* DEBT(REG): keep the manager in s5 across particle callbacks */
    register P8PppMgr *mgr __asm__("$21") = manager;
    P8Mtx m;
    P8Mtx unit;
    P8Vec v;
    int count;
    /* DEBT(REG): preserve the list head in s4 across traversal calls. */
    register P8List *list __asm__("$20") = &mgr->list;
    P8PObj *node;
    /* DEBT(REG): reserve s6 for the unit matrix so &m.r[1] spills to 148(sp). */
    register P8Mtx *punit __asm__("$22");
    P8Vec *m1, *m2, *m3;

    {
        P8Node *t0 = mgr->list.links.iter.head;
        count = 0;
        /* DEBT(ORDER): Keep the count reset between loading the head and storing the cursor. */
        __asm__("" : : "r"(t0));
        list->links.iter.cur = t0;
    }
    D_006A3924 = mgr;
    if (arg1 != 0) {
        D_006A3BCC = arg1;
    }
    fn_ovl_2510(&D_006A3A70, &D_006A3970);
    punit = &unit;
    func_002DD128(punit);
    m1 = &m.r[1];
    m2 = &m.r[2];
    /* DEBT(ORDER): Hoist row pointers across the loop and fill the branch delay slot with m3. */
    __asm__ volatile("" : "+r"(m2) : "r"(mgr), "r"(list));
    m3 = &m.r[3];

    while ((node = fn_ovl_4130(list)) != 0) {
        if (node->flags & 0x8000) {
            if (!(node->flags & 1)) {
                if (node->delay == 0) {
                    int ret;
                    P8Vec *rm1;
                    /* DEBT(REG): Keep rm2 in $17 to avoid a register copy during setup. */
                    register P8Vec *rm2 __asm__("$17");
                    P8Vec *rm3;
                    if (node->on_tick != 0) {
                        node->on_tick(node);
                    }
                    if (node->on_frame != 0 && node->trigger == node->frame) {
                        node->on_frame(node);
                    }
                    switch (node->mode) {
                    case 1:
                        func_002DD3C0(&m, punit, &node->rot);
                    set_m23:
                        rm1 = &m.r[1];
                        rm2 = &m.r[2];
                        rm3 = &m.r[3];
                        break;
                    case 2:
                        copy_vec(&m.r[0], &node->basis.mtx[0]);
                        rm1 = m1;
                        {
                            const u_long128 *_sp = &node->basis.mtx[1].q;
                            /* DEBT(REG): Keep _t in $7 to match the original register allocation. */
                            register u_long128 _t __asm__("$7");
                            /* DEBT(ORDER): preserve the SDK vector copy boundary. */
                            __asm__ volatile("" : "+r"(_sp), "+r"(rm1) : : "memory");
                            _t = *_sp;
                            rm1->q = _t;
                            /* DEBT(ORDER): preserve the SDK vector copy boundary. */
                            __asm__ volatile("" : : : "memory");
                        }
                        /* DEBT(ORDER): Keep row moves before lq/sq and distinct from set_m23. */
                        rm2 = m2;
                        copy_vec(m2, &node->basis.mtx[2]);
                        rm3 = m3;
                        /* DEBT(ORDER): Keep rm3 live at this point to preserve instruction scheduling. */
                        __asm__("" : "+r"(rm3));
                        copy_vec(m3, &unit.r[3]);
                        /* DEBT(ORDER): Keep m3 live at this point to preserve instruction scheduling. */
                        __asm__("" : "+g"(m1), "+r"(m3));
                        break;
                    default:
                        func_002DD1C8(&m, punit, node->rot.f[2]);
                        func_002DD270(&m, &m, node->rot.f[0]);
                        func_002DD318(&m, &m, node->rot.f[1]);
                        /* DEBT(GOTO): cross-jump to shared m[1..3] setup tail with case 1 */
                        goto set_m23;
                    }
                    func_002DCE08(&v, &m, &node->offset);
                    func_002DD998(&m.r[0], &m.r[0], node->scale.v.x);
                    func_002DD998(rm1, rm1, node->scale.v.y);
                    func_002DD998(rm2, rm2, node->scale.v.z);
                    m.r[3].f[0] = node->trans.v.x + v.f[0];
                    m.r[3].f[1] = node->trans.v.y + v.f[1];
                    m.r[3].f[2] = node->trans.v.z + v.f[2];
                    func_002DD948(&node->position, rm3);
                    func_002DD0C0(&D_006A3930, &m);
                    if (node->slotCallbacks != 0) {
                        D_006A3BC8 = node->slotCallbacks;
                    }
                    copy_vec(&D_006A3BB0, &node->color);
                    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
                    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
                    if (!(node->flags & 0x4000)) {
                        D_006A3924 = mgr;
                        ret = func_00267FA0(node, PARTICLE_STEP_CALLBACKS);
                    } else {
                        node->flags &= 0xBFFF;
                        ret = 1;
                    }
                    if (ret == 1) {
                        D_006A3924 = mgr;
                        func_00267530(node);
                        node->flags &= 0x7FFF;
                        fn_ovl_3fa0(list, node);
                    } else if (node->partCallbacks != 0) {
                        func_00268610((struct PppMngFull *)node, node->partCallbacks, node);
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
