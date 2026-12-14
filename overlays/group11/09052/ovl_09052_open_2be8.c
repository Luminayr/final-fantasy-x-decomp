/* EE Battle-Effect Overlay: group 0x11, file 09052
 * .text: 0x01B02BE8..0x01B030BC (1 function).
 */
#include "p6_character_group.h"

typedef struct {
    void *w00;
    void *w04;
    float f08;
    float f0C;
} ArgRotF;

extern void *D_01B004D8;
extern int D_01B004DC;
extern u8 D_01B00600[];
extern P6RotNode30 D_01B00660;
extern P6Obj150 D_01B00690;
extern P6Node D_01B008B8;
extern P6Node D_01B008D8;
extern P6ChrGroup D_01B00900;
extern P6GroupNodes D_01B00E40;
extern P6Obj150 D_01B01140[8];
extern P6PartObj D_01B01BC0[8];
extern P6MotionSlot D_01B023C0[8];
extern struct HeapMgr D_01B0CE20;
extern void *D_01B0CE4C;

extern int func_001B4E18(int);
extern void func_01B03448(P6ChrGroupArg *);
extern void func_01B04138(void *);
extern void func_01B04720(void *);
extern void func_01B04790(void *);
extern void func_01B07798(void *);
extern void func_01B08920(P6LinkArg *);
extern void func_01B0A1D8(void *);
extern void func_01B0A210(P6GroupMotion *);
extern void func_01B0AA80(P6PartArg *);
extern void func_01B0BAD8(void *);

void func_01B02BE8(P6GroupCallback *arg)
{
    union {
        void *p[6];
        P6ChrGroupArg grp;
        ArgRotF rot;
        P6LinkArg link;
        P6PartArg part;
        P6GroupMotion mot;
    } msg;
    P6GroupEffect *eff = arg->effect;

    eff->elapsed += 1.0f / 30.0f;
    eff->elapsed20 += 1.0f / 30.0f;
    eff->frame++;

    switch (eff->state) {
    case 0:
        msg.grp.group = &D_01B00900;
        msg.grp.parent = &D_01B008B8;
        msg.grp.sourceId = D_01B004DC;
        msg.grp.context = 0;
        msg.grp.flags = 0;
        func_01B03448(&msg.grp);
        eff->state = 10;
        /* fallthrough */
    case 10:
        eff->frame = 100;
        eff->state++;
        eff->index = 0;
        /* fallthrough */
    case 11:
        if (eff->frame > 30) {
            P6Node30 *pos = &D_01B00E40.pos[eff->index];
            P6Obj150 *xf = &D_01B01140[eff->index];
            P6Node30 *scl = &D_01B00E40.scl[eff->index];
            P6PartObj *ppp = &D_01B01BC0[eff->index];
            P6ChrGroup *grp = &D_01B00900;

            msg.p[0] = pos;
            msg.p[1] = &D_01B008B8;
            func_01B07798(&msg);

            msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
            msg.p[1] = &pos->v;
            func_01B04790(&msg);

            msg.p[0] = scl;
            msg.p[1] = &D_01B008B8;
            func_01B07798(&msg);

            msg.rot.w00 = P6_GROUP_SLOT(grp, eff->index);
            msg.rot.w04 = &scl->v;
            msg.rot.f08 = 1.0f;
            msg.rot.f0C = 18.0f;
            func_01B04138(&msg);

            switch (func_001B4E18(P6_GROUP_SLOT(grp, eff->index)->character.id)) {
            case 0x3003:
                pos->v.y -= 3.0f;
                scl->v.w *= 0.0098f;
                break;
            case 0x3002:
                pos->v.y += 4.0f;
                scl->v.w *= 0.014f;
                break;
            case 0x3006:
                pos->v.y += 5.0f;
                scl->v.w *= 0.014f;
                break;
            case 0x3007:
                pos->v.y += 2.5f;
                scl->v.w *= 0.014f;
                break;
            case 0x108C:
                msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
                msg.p[1] = &pos->v;
                func_01B04720(&msg);
                pos->v.y += 2.5f;
                scl->v.w *= 0.014f;
                break;
            default:
                scl->v.w *= 0.014f;
                break;
            }

            if (scl->v.w < 0.1f) {
                scl->v.w = 0.1f;
            } else if (scl->v.w > 0.5f) {
                scl->v.w = 0.5f;
            }

            msg.link.obj = xf;
            msg.link.ringParent = &D_01B008B8;
            msg.link.parent = &D_01B00690;
            msg.link.n0 = pos;
            msg.link.n1 = &D_01B00660;
            msg.link.n2 = scl;
            func_01B08920(&msg.link);
            xf->order = 1;

            msg.part.obj = ppp;
            msg.part.parent = &D_01B008D8;
            msg.part.transform = xf;
            msg.part.res = D_01B0CE4C;
            msg.part.heap = &D_01B0CE20;
            msg.part.idx = 0;
            func_01B0AA80(&msg.part);

            msg.mot.obj = &D_01B023C0[eff->index];
            msg.mot.parent = &D_01B008B8;
            msg.mot.transform = xf;
            msg.mot.data = D_01B00600;
            msg.mot.resource = D_01B004D8;
            msg.mot.mode = 0;
            func_01B0A210(&msg.mot);

            msg.p[0] = &D_01B023C0[eff->index];
            msg.p[1] = 0;
            func_01B0A1D8(&msg);

            eff->index++;
            if (eff->index >= grp->count) {
                eff->state = 10000;
            }
            eff->frame = 0;
        }
        break;
    case 10000:
        {
            void *end_msg[1];
            end_msg[0] = arg->task;
            func_01B0BAD8(end_msg);
        }
        break;
    }
    eff->frame++;
}
