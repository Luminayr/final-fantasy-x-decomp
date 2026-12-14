/* EE Battle-Effect Overlay: group 0x11, file 09446
 * .text: 0x01B02D18..0x01B0315C (1 function).
 */
#include "p6_character_group.h"

extern void *D_01B00528;
extern int D_01B0052C;
extern int D_01B00530;
extern u8 D_01B00650[];
extern P6RotNode30 D_01B006B0;
extern P6Obj150 D_01B006E0;
extern P6Node D_01B00908;
extern P6Node D_01B00928;
extern P6ChrGroup D_01B00950;
extern P6GroupNodes D_01B00E90;
extern P6Obj150 D_01B01190[8];
extern P6PartObj D_01B01C10[8];
extern P6MotionSlot D_01B02410[8];
extern P6FadeObj D_01B025D0;
extern struct HeapMgr D_01B0DB70;
extern void *D_01B0DB9C;

extern int func_001C5E90(int, int, int);
extern void func_01B034E8(P6ChrGroupArg *);
extern void func_01B047C0(void *);
extern void func_01B07838(void *);
extern void func_01B07968(void *);
extern void func_01B07A48(void *);
extern void func_01B084F0(void *);
extern void func_01B09678(P6LinkArg *);
extern void func_01B0AF30(void *);
extern void func_01B0AF68(P6GroupMotion *);
extern void func_01B0B7D8(P6PartArg *);
extern void func_01B0C830(void *);

void func_01B02D18(P6GroupCallback *arg)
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
    P6FadeObj *fade = &D_01B025D0;

    eff->elapsed += 1.0f / 30.0f;
    eff->elapsed20 += 1.0f / 30.0f;
    eff->frame++;

    switch (eff->state) {
    case 0:
        msg.grp.group = &D_01B00950;
        msg.grp.parent = &D_01B00908;
        msg.grp.sourceId = D_01B0052C;
        msg.grp.context = 0;
        msg.grp.flags = 0;
        func_01B034E8(&msg.grp);

        msg.p[0] = fade;
        msg.p[1] = &D_01B00928;
        func_01B07838(&msg);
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
        func_01B07968(&msg);

        eff->state = 10;
        /* fallthrough */
    case 10:
        eff->frame = 100;
        eff->state++;
        eff->index = 0;
        /* fallthrough */
    case 11:
        if (eff->frame > 25) {
            int i = eff->index;
            P6ChrGroup *grp = &D_01B00950;
            P6Node30 *pos = &D_01B00E90.pos[i];
            P6Node30 *scl = &D_01B00E90.scl[i];
            P6Obj150 *xf = &D_01B01190[i];
            P6PartObj *ppp = &D_01B01C10[i];

            msg.p[0] = pos;
            msg.p[1] = &D_01B00908;
            func_01B084F0(&msg);

            msg.p[0] = P6_GROUP_SLOT(grp, eff->index);
            msg.p[1] = &pos->v;
            func_01B047C0(&msg);
            pos->v.w = 1.0f;

            msg.p[0] = scl;
            msg.p[1] = &D_01B00908;
            func_01B084F0(&msg);
            scl->v.x = 1.0f;
            scl->v.y = 1.0f;
            scl->v.z = 1.0f;
            scl->v.w = 0.17f;

            msg.link.obj = xf;
            msg.link.ringParent = &D_01B00908;
            msg.link.parent = &D_01B006E0;
            msg.link.n0 = pos;
            msg.link.n1 = &D_01B006B0;
            msg.link.n2 = scl;
            func_01B09678(&msg.link);
            xf->order = 1;

            msg.part.obj = ppp;
            msg.part.parent = &D_01B00928;
            msg.part.transform = xf;
            msg.part.res = D_01B0DB9C;
            msg.part.heap = &D_01B0DB70;
            msg.part.idx = 0;
            func_01B0B7D8(&msg.part);

            msg.mot.obj = &D_01B02410[eff->index];
            msg.mot.parent = &D_01B00908;
            msg.mot.transform = xf;
            msg.mot.data = D_01B00650;
            msg.mot.resource = D_01B00528;
            msg.mot.mode = 0;
            func_01B0AF68(&msg.mot);

            msg.p[0] = &D_01B02410[eff->index];
            msg.p[1] = 0;
            func_01B0AF30(&msg);

            eff->state++;
            eff->frame = 0;
        }
        break;
    case 12:
        if (eff->frame > 20) {
            P6ChrGroup *grp = &D_01B00950;
            func_001C5E90(D_01B00530, P6_GROUP_SLOT(grp, eff->index)->character.id, 0);
            eff->index++;
            if (eff->index >= grp->count) {
                eff->state++;
            } else {
                eff->state--;
            }
        }
        break;
    case 13:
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
            func_01B07A48(&msg);
            eff->state = 10000;
        }
        break;
    case 10000:
        {
            void *end_msg[1];
            end_msg[0] = arg->task;
            func_01B0C830(end_msg);
        }
        break;
    }
    eff->frame++;
}
