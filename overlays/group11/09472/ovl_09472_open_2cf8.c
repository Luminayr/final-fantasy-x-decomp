/* EE Battle-Effect Overlay: group 0x11, file 09472
 * .text: 0x01B02CF8..0x01B030E4 (1 function).
 */
#include "p6_character_group.h"

extern void *D_01B00500;
extern int D_01B00504;
extern u8 D_01B00630[];
extern P6RotNode30 D_01B00690;
extern P6Obj150 D_01B006C0;
extern P6Node D_01B008E8;
extern P6Node D_01B00908;
extern P6ChrGroup D_01B00930;
extern P6GroupNodes D_01B00E70;
extern P6Obj150 D_01B01170[8];
extern P6PartObj D_01B01BF0[8];
extern P6MotionSlot D_01B023F0[8];
extern P6FadeObj D_01B025B0;
extern struct HeapMgr D_01B0DB00;
extern void *D_01B0DB2C;

extern void func_01B03470(P6ChrGroupArg *);
extern void func_01B04748(void *);
extern void func_01B077C0(void *);
extern void func_01B078F0(void *);
extern void func_01B079D0(void *);
extern void func_01B08478(void *);
extern void func_01B09600(P6LinkArg *);
extern void func_01B0AEB8(void *);
extern void func_01B0AEF0(P6GroupMotion *);
extern void func_01B0B760(P6PartArg *);
extern void func_01B0C7B8(void *);

void func_01B02CF8(P6GroupCallback *arg)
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
    P6FadeObj *fade = &D_01B025B0;

    eff->elapsed += 1.0f / 30.0f;
    eff->elapsed20 += 1.0f / 30.0f;
    eff->frame++;

    switch (eff->state) {
    case 0:
        msg.grp.group = &D_01B00930;
        msg.grp.parent = &D_01B008E8;
        msg.grp.sourceId = D_01B00504;
        msg.grp.context = 0;
        msg.grp.flags = 0;
        func_01B03470(&msg.grp);

        msg.p[0] = fade;
        msg.p[1] = &D_01B00908;
        func_01B077C0(&msg);
        fade->f6C = 0.5f;
        fade->f68 = 0.5f;
        fade->f64 = 0.5f;
        fade->f60 = 0.5f;
        fade->f38 = 0.5f;
        fade->f34 = 0.5f;
        fade->f30 = 0.5f;
        msg.fade.obj = fade;
        msg.fade.mode = 0;
        msg.fade.step = 0.1f;
        func_01B078F0(&msg);

        eff->state = 10;
        /* fallthrough */
    case 10:
        eff->frame = 100;
        eff->state++;
        eff->index = 0;
        /* fallthrough */
    case 11:
        if (eff->frame > 15) {
            int i = eff->index;
            P6ChrGroup *grp = &D_01B00930;
            P6Node30 *pos = &D_01B00E70.pos[i];
            P6Node30 *scl = &D_01B00E70.scl[i];
            P6Obj150 *xf = &D_01B01170[i];
            P6PartObj *ppp = &D_01B01BF0[i];

            msg.p[0] = pos;
            msg.p[1] = &D_01B008E8;
            func_01B08478(&msg);

            msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
            msg.p[1] = &pos->v;
            func_01B04748(&msg);
            pos->v.w = 1.0f;

            msg.p[0] = scl;
            msg.p[1] = &D_01B008E8;
            func_01B08478(&msg);
            scl->v.x = 1.0f;
            scl->v.y = 1.0f;
            scl->v.z = 1.0f;
            scl->v.w = 0.2f;

            msg.link.obj = xf;
            msg.link.ringParent = &D_01B008E8;
            msg.link.parent = &D_01B006C0;
            msg.link.n0 = pos;
            msg.link.n1 = &D_01B00690;
            msg.link.n2 = scl;
            func_01B09600(&msg.link);
            xf->order = 1;

            msg.part.obj = ppp;
            msg.part.parent = &D_01B00908;
            msg.part.transform = xf;
            msg.part.res = D_01B0DB2C;
            msg.part.heap = &D_01B0DB00;
            msg.part.idx = 0;
            func_01B0B760(&msg.part);

            msg.mot.obj = &D_01B023F0[eff->index];
            msg.mot.parent = &D_01B008E8;
            msg.mot.transform = xf;
            msg.mot.data = D_01B00630;
            msg.mot.resource = D_01B00500;
            msg.mot.mode = 0;
            func_01B0AEF0(&msg.mot);

            msg.p[0] = &D_01B023F0[eff->index];
            msg.p[1] = 0;
            func_01B0AEB8(&msg);

            eff->index++;
            if (eff->index >= grp->count) {
                eff->state++;
            }
            eff->frame = 0;
        }
        break;
    case 12:
        if (eff->frame > 80) {
            fade->f6C = 1.0f;
            fade->f68 = 1.0f;
            fade->f64 = 1.0f;
            fade->f60 = 1.0f;
            fade->f38 = 1.0f;
            fade->f34 = 1.0f;
            fade->f30 = 1.0f;
            msg.fade.obj = fade;
            msg.fade.mode = 0;
            msg.fade.step = 0.025f;
            msg.fade.value = 1.0f;
            func_01B079D0(&msg);
            eff->state = 10000;
        }
        break;
    case 10000:
        {
            void *end_msg[1];
            end_msg[0] = arg->task;
            func_01B0C7B8(end_msg);
        }
        break;
    }
    eff->frame++;
}
