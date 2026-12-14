#include "particle_step.h"
#include "ovl_09468_node.h"

extern HeapMgr *D_006A3924;

void ovl_09468_2bd8(MsgSet *m) {
    Ovl9468Node *o = m->obj;
    if (!(o->flags & 4)) {
        D_006A3924 = o->mgr;
        func_00267530(&o->particle);
        /* DEBT(ORDER): prevent sibling-call tail optimization on func_00267530 */
        __asm__ volatile("");
    }
}
