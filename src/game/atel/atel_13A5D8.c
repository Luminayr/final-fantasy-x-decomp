/* tu_070 0x13a5d8-0x13a7e0: low; ~Atel (config/tu_map.tsv) */
#include "common.h"
#include "ffx/q1.h"
#include "ffx/r0.h"
#include "ffx/u0.h"

int AtelGetActorBufferSize(ScrBlobQ *bin)
{
    int actors = AtelGetActorNumber(bin);
    int lines = AtelGetLineNumber(bin);
    int event_lines = AtelGetELineNumber(bin);
    int backgrounds = AtelGetBgNumber(bin);
    int namespaces = AtelGetNamespaceNumber(bin);
    namespaces -= actors;
    actors -= event_lines + lines + backgrounds;
    actors *= (int)(sizeof(Actor));
    lines *= (int)(offsetof(Actor, slot));
    event_lines *= (int)(offsetof(Actor, work.compact.extraPool) + sizeof(ObjExtraPool *));
    backgrounds *= (int)(offsetof(Actor, st558));
    namespaces *= (int)(offsetof(Actor, h30));
    actors += lines;
    actors += event_lines;
    actors += backgrounds;
    return actors + namespaces;
}

ActorState *AtelGetPosWorkAdrs(Actor *a) {
    switch (a->hdr->type) {
    case 5:
    case 6:
        return &a->work.compact.position;
    case 4:
        return 0;
    default:
        return &a->st558;
    }
}

void func_0013A6D8(int id) {
    AtelMessageWindow *e = AtelGetMesWinWork(id);
    int kind = e->kind;

    e->b1E = -1;
    e->b1F = -1;
    if (kind != 0) {
        if (kind != 3) {
            e->kind = 3;
            TOCloseMessageWindow(id);
        }
    }
}

int AtelSetUpMesWin(AtelMessageWindow *q, int flags) {
    int lo;
    int hi;

    if (flags & 2) {
        lo = q->options & 0xF;
        hi = q->options >> 8;
        if (lo == 0) {
            q->b22 = 0;
            flags &= ~0x40;
            q->b23 = 0;
        } else {
            if (q->b22 >= lo) {
                q->b22 = lo - 1;
            }
            if (q->b23 >= lo) {
                q->b23 = lo - 1;
            }
        }
        if (hi == 0) {
            q->b1E = 0;
            flags &= ~2;
            q->b1F = 0;
        } else {
            if (q->b1E >= hi) {
                q->b1E = hi - 1;
            }
            if (q->b1F >= hi) {
                q->b1F = hi - 1;
            }
        }
    }
    return flags;
}
