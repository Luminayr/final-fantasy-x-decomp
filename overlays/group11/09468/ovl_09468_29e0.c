#include "ovl_09468_node.h"

void ovl_09468_29e0(MsgSet *m) {
    Ovl9468Node *o = m->obj;
    if (m->val != 0) { o->flags &= ~2U; } else { o->flags |= 2U; }
}
