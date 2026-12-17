/* EE Battle-Effect Overlay: group 0x11, file 09188
 * .text: 0x01B020F8..0x01B02818 (1 function).
 */
#include "p6_character_group.h"

typedef struct {
    u8 pad00[0x20];
    float f20;              /* 0x20 */
    float f24;              /* 0x24 */
    float f28;              /* 0x28 */
    float f2C;              /* 0x2C */
    float f30;              /* 0x30 */
    float f34;              /* 0x34 */
    float f38;              /* 0x38 */
    float f3C;              /* 0x3C */
} P6Fade9188;

extern void *D_01B00500;
extern int D_01B00504;
extern u8 D_01B00630[];
extern P6RotNode30 D_01B00690;
extern P6Obj150 D_01B006C0;
extern P6Node D_01B008E8;
extern P6Node D_01B00908;
extern P6ChrGroup D_01B00930;
extern P6Node30 D_01B00E70;
extern P6Node30 D_01B00EA0;
extern P6Node30 D_01B00ED0;
extern P6Node30 D_01B00F00;
extern P6PosNode50 D_01B00F30;
extern P6PosNode50 D_01B00F80;
extern P6PosNode50 D_01B00FD0;
extern P6Obj150 D_01B01020;
extern P6Obj150 D_01B01170;
extern P6Obj150 D_01B012C0;
extern P6Obj150 D_01B01410;
extern P6PartObj D_01B01560;
extern P6PartObj D_01B01660;
extern P6PartObj D_01B01760;
extern P6PartObj D_01B01860;
extern P6Fade9188 D_01B01960;
extern P6MotionSlot D_01B01A20;
extern float D_01B0DCA0;
extern struct HeapMgr D_01B0DCA8;
extern void *D_01B0DCD4;

extern void func_01B02BA0(P6ChrGroupArg *);
extern void func_01B06EF0(void *);
extern void func_01B07020(void *);
extern void func_01B07100(void *);
extern void func_01B07BA8(void *);
extern void func_01B08078(void *);
extern void func_01B097A0(P6LinkArg *);
extern void func_01B0B058(void *);
extern void func_01B0B090(P6GroupMotion *);
extern void func_01B0B900(P6PartArg *);
extern void func_01B0C958(void *);

void func_01B020F8(P6GroupCallback *arg)
{
    union {
        void *p[6];
        P6ChrGroupArg grp;
        P6GroupFade fade;
        P6LinkArg link;
        P6PartArg part;
        P6GroupMotion mot;
    } msg;
    P6GroupEffect *eff = arg->effect;

    eff->elapsed += 1.0f / 30.0f;
    eff->elapsed20 += 1.0f / 30.0f;
    eff->frame++;

retry:
    switch (eff->state) {
        case 0:
            {
                int one;
            msg.grp.group = &D_01B00930;
            msg.grp.parent = &D_01B008E8;
            msg.grp.sourceId = D_01B00504;
            msg.grp.context = 0;
            one = 1;
            msg.grp.flags = one;
            func_01B02BA0(&msg.grp);

            msg.p[0] = &D_01B01960;
            msg.p[1] = &D_01B008E8;
            func_01B06EF0(&msg);
            D_01B01960.f20 = 1.0f;
            D_01B01960.f24 = 1.0f;
            D_01B01960.f28 = 1.0f;
            D_01B01960.f2C = 1.0f;
            D_01B01960.f3C = 1.0f / 3.0f;
            D_01B01960.f38 = 1.0f / 3.0f;
            D_01B01960.f34 = 1.0f / 3.0f;
            D_01B01960.f30 = 1.0f / 3.0f;
            msg.fade.obj = &D_01B01960;
            msg.fade.mode = one;
            msg.fade.step = 0.03f;
            func_01B07020(&msg);

            eff->state = 10;
            }
            /* fallthrough */
        case 10:
            {
                P6ChrGroup *grp = &D_01B00930;
                P6PosNode50 *pos = &D_01B00F30;
                P6Obj150 *xf = &D_01B01020;
                P6Node30 *scl = &D_01B00E70;
                P6PartObj *ppp = &D_01B01560;

                void *slot = P6_GROUP_SLOT(grp, eff->index);

                msg.p[0] = pos;
                msg.p[1] = &D_01B008E8;
                msg.p[2] = slot;
                func_01B08078(&msg);
                pos->mode = 0;
                pos->off_y = -26.0f;

                msg.p[0] = scl;
                msg.p[1] = &D_01B008E8;
                func_01B07BA8(&msg);
                scl->v.x = 1.0f;
                scl->v.y = 1.0f;
                scl->v.z = 1.0f;
                scl->v.w = 1.5f;

                msg.link.obj = xf;
                msg.link.ringParent = &D_01B008E8;
                msg.link.parent = &D_01B006C0;
                msg.link.n0 = &pos->position;
                msg.link.n1 = &D_01B00690;
                msg.link.n2 = scl;
                func_01B097A0(&msg.link);
                xf->order = 1;

                msg.part.obj = ppp;
                msg.part.parent = &D_01B00908;
                msg.part.transform = xf;
                msg.part.res = D_01B0DCD4;
                msg.part.heap = &D_01B0DCA8;
                msg.part.idx = 3;
                func_01B0B900(&msg.part);

                msg.mot.obj = &D_01B01A20;
                msg.mot.parent = &D_01B008E8;
                msg.mot.transform = xf;
                msg.mot.data = D_01B00630;
                msg.mot.resource = D_01B00500;
                msg.mot.mode = 0;
                func_01B0B090(&msg.mot);

                msg.p[0] = &D_01B01A20;
                msg.p[1] = 0;
                func_01B0B058(&msg);

                eff->frame = 0;
                eff->state++;
            }
            /* fallthrough */
        case 11:
            if (eff->frame > 19) {
                eff->state = 20;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 20:
            {
                P6ChrGroup *grp = &D_01B00930;
                P6PosNode50 *pos = &D_01B00F80;
                P6Obj150 *xf = &D_01B01170;
                P6Node30 *scl = &D_01B00EA0;
                P6PartObj *ppp = &D_01B01660;

                void *slot = P6_GROUP_SLOT(grp, eff->index);

                msg.p[0] = pos;
                msg.p[1] = &D_01B008E8;
                msg.p[2] = slot;
                func_01B08078(&msg);
                pos->mode = 4;
                pos->off_y = D_01B0DCA0;

                msg.p[0] = scl;
                msg.p[1] = &D_01B008E8;
                func_01B07BA8(&msg);
                scl->v.x = 1.0f;
                scl->v.y = 1.0f;
                scl->v.z = 1.0f;
                scl->v.w = 1.0f;

                msg.link.obj = xf;
                msg.link.ringParent = &D_01B008E8;
                msg.link.parent = &D_01B006C0;
                msg.link.n0 = &pos->position;
                msg.link.n1 = &D_01B00690;
                msg.link.n2 = scl;
                func_01B097A0(&msg.link);
                xf->order = 1;

                msg.part.obj = ppp;
                msg.part.parent = &D_01B00908;
                msg.part.transform = xf;
                msg.part.res = D_01B0DCD4;
                msg.part.heap = &D_01B0DCA8;
                msg.part.idx = 0;
                func_01B0B900(&msg.part);

                eff->frame = 0;
                eff->state++;
            }
            /* fallthrough */
        case 21:
            if (eff->frame > 24) {
                eff->state = 30;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 30:
            {
                P6ChrGroup *grp = &D_01B00930;
                P6PosNode50 *pos = &D_01B00FD0;
                P6Obj150 *xf = &D_01B012C0;
                P6Node30 *scl = &D_01B00ED0;
                P6PartObj *ppp = &D_01B01760;

                void *slot = P6_GROUP_SLOT(grp, eff->index);

                msg.p[0] = pos;
                msg.p[1] = &D_01B008E8;
                msg.p[2] = slot;
                func_01B08078(&msg);
                pos->mode = 3;
                pos->off_y = -1.5f;

                msg.p[0] = scl;
                msg.p[1] = &D_01B008E8;
                func_01B07BA8(&msg);
                scl->v.x = 1.0f;
                scl->v.y = 1.0f;
                scl->v.z = 1.0f;
                scl->v.w = 1.2f;

                msg.link.obj = xf;
                msg.link.ringParent = &D_01B008E8;
                msg.link.parent = &D_01B006C0;
                msg.link.n0 = &pos->position;
                msg.link.n1 = &D_01B00690;
                msg.link.n2 = scl;
                func_01B097A0(&msg.link);
                xf->order = 1;

                msg.part.obj = ppp;
                msg.part.parent = &D_01B00908;
                msg.part.transform = xf;
                msg.part.res = D_01B0DCD4;
                msg.part.heap = &D_01B0DCA8;
                msg.part.idx = 1;
                func_01B0B900(&msg.part);

                eff->frame = 0;
                eff->state++;
            }
            /* fallthrough */
        case 31:
            if (eff->frame > 29) {
                eff->state = 40;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 40:
            {
                P6Node30 *scl = &D_01B00F00;
                P6Obj150 *xf = &D_01B01410;
                P6PosNode50 *pos = &D_01B00F80;
                P6PartObj *ppp = &D_01B01860;

                msg.p[0] = scl;
                msg.p[1] = &D_01B008E8;
                func_01B07BA8(&msg);
                scl->v.x = 1.0f;
                scl->v.y = 1.0f;
                scl->v.z = 1.0f;
                scl->v.w = 1.0f;

                msg.link.obj = xf;
                msg.link.ringParent = &D_01B008E8;
                msg.link.parent = &D_01B006C0;
                msg.link.n0 = &pos->position;
                msg.link.n1 = &D_01B00690;
                msg.link.n2 = scl;
                func_01B097A0(&msg.link);
                xf->order = 1;

                msg.part.obj = ppp;
                msg.part.parent = &D_01B00908;
                msg.part.transform = xf;
                msg.part.res = D_01B0DCD4;
                msg.part.heap = &D_01B0DCA8;
                msg.part.idx = 2;
                func_01B0B900(&msg.part);

                eff->frame = 0;
                eff->state++;
            }
            /* fallthrough */
        case 41:
            if (eff->frame > 24) {
                D_01B01960.f30 = 1.0f;
                D_01B01960.f34 = 1.0f;
                D_01B01960.f38 = 1.0f;
                D_01B01960.f3C = 1.0f;
                msg.fade.obj = &D_01B01960;
                msg.fade.mode = 0;
                msg.fade.step = 0.025f;
                msg.fade.value = 1.0f;
                func_01B07100(&msg);
                eff->state = 10000;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 42:
            if (eff->frame > 64) {
                eff->state = 10000;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 10000:
            {
                void *end_msg[1];
                end_msg[0] = arg->task;
                func_01B0C958(end_msg);
            }
            break;
    }
    eff->frame++;
}
