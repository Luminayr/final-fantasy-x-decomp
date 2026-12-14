#include "ovl_09468_node.h"

extern u8 g_ovl_dat_1650[];
extern void fn_ovl_2728(void *arg0, void *arg1);
extern void *D_006A3924;
extern void func_002DD0B0(void *, void *);
extern void func_00267658(Slot80 *, s32, PppPdt *, s32);

void ovl_09468_2ac8(Msg2AC8 *m) {
    Ovl9468Node *o = m->obj;
    Ovl9468Node *p = m->parent;
    o->vtbl = g_ovl_dat_1650;
    o->b1A = 0xFF;
    o->head = o;
    o->tail = o;
    o->parent = p;
    o->b1B = 0;
    if (p != 0) {
        o->prev = p;
        o->next = p->head;
        if (p->head == p) { p->tail = o; } else { p->head->prev = o; }
        p->head = o;
        p->child_cnt++;
    }
    /* DEBT(ORDER): Keep argument setup in the original order before _pppStartPart. */
    ((volatile Ovl9468Node *)o)->flags = 0;
    ((volatile Ovl9468Node *)o)->delay = 0;
    {
        Ovl9468Cfg *cfg = m->cfg;
        int idx = m->idx;
        /* DEBT(REG): Keep pdt in $3 to avoid a register copy during setup. */
        register PppPdt **pdt __asm__("$3") = cfg->pdt;
        void *mgr;
        /* DEBT(REG): Keep w08 in $9 to avoid a register copy during setup. */
        register void *w08 __asm__("$9");
        PppPdt **pdt_elem;
        PppPdt *part;
        /* DEBT(ORDER): Preserve the operand lifetimes during setup. */
        __asm__("" : "+r"(m) : "r"(pdt));
        mgr = m->mgr;
        /* DEBT(ORDER): Preserve the operand lifetimes during setup. */
        __asm__("" : "+r"(idx) : "r"(mgr));
        idx <<= 2;
        /* DEBT(ORDER): Preserve the operand lifetimes during setup. */
        __asm__("" : "+r"(m) : "r"(idx));
        w08 = m->w08;
        pdt_elem = (PppPdt **)(idx + (u32)pdt);
        *(void *volatile *)&o->mgr = mgr;
        part = *(PppPdt *volatile *)pdt_elem;
        *(void *volatile *)&o->owner = w08; /* DEBT(CAST): Keep the owner store ahead of the global manager update. */
        D_006A3924 = mgr;
        func_00267658(&o->particle, 0x1000, part, 1);
    }
    {
        /* DEBT(ORDER): Reload the message in index, node and configuration order after starting the particle. */
        volatile Msg2AC8 *msg = m;
        int idx = msg->idx;
        Ovl9468Node *node = msg->obj;
        Ovl9468Cfg *cfg = msg->cfg;
        func_002DD0B0(node->pos20, cfg->vecs[idx]);
    }
    o->wF8 = 0;
    o->partCallbacks = 0;
    o->callbackId = func_002B2E30(fn_ovl_2728, o, 0, 0);
}
