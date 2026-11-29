/* WIP for PAL overlay 09307 at 0x01B02F58. */
#include "common.h"
typedef union {
    void *ptr;
    s32 i;
    float f;
    s16 h[2];
    u8 b[4];
} Word;
typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1c[0xc];
    s32 frames, ticks;
} Work;
typedef struct {
    void *self;
    Work *work;
} Task;
#define FIELD(base, type, off) (*(type *)((u8 *)(base) + (off)))
extern u8 D_01B00690[];
extern u8 D_01B0069C[];
extern u8 D_01B007C0[];
extern u8 D_01B007E0[];
extern u8 D_01B007F0[];
extern u8 D_01B00820[];
extern u8 D_01B00850[];
extern u8 D_01B00A78[];
extern u8 D_01B00A98[];
extern u8 D_01B00AC0[];
extern u8 D_01B01000[];
extern u8 D_01B010A0[];
extern u8 D_01B01130[];
extern u8 D_01B01170[];
extern u8 D_01B012D0[];
extern u8 D_01B01320[];
extern u8 D_01B01360[];
extern u8 D_01B013A0[];
extern u8 D_01B013D0[];
extern u8 D_01B01400[];
extern u8 D_01B01430[];
extern u8 D_01B01490[];
extern u8 D_01B01520[];
extern u8 D_01B01580[];
extern u8 D_01B01820[];
extern u8 D_01B01970[];
extern u8 D_01B01C10[];
extern u8 D_01B01D10[];
extern u8 D_01B01E10[];
extern u8 D_01B02010[];
extern u8 D_01B02048[];
extern u8 D_01B02080[];
extern u8 D_01B10570[];
extern u8 D_01B1059C[];
extern void func_01B0CAB8(void *);
extern void func_01B0E1D8(void *);
extern void func_01B08360(void *);
extern void func_01B08830(void *);
extern void func_01B08DE0(void *);
extern void func_01B0A2C8(void *);
extern void func_01B05010(void *);
extern void func_01B04F68(void *);
extern void func_01B055C0(void *);
extern void func_01B02E58(void *);
extern void func_01B09A60(void *);
extern void func_01B0B200(void *);
extern void func_01B03EE0(void *);
extern void func_01B0F230(void *);
extern void func_01B0D930(void *);
extern void func_01B0D968(void *);
extern void func_01B08ED8(void *);
extern float func_00110AF0(void *);
extern void *MsGetChrHandle(s32);
extern s32 func_001CE050(s32, s32);
extern s32 MsEffectCheckMotion(s32);
extern void MsEffectEndMotion(s32, s32);
extern u8 D_01B01960[];
void func_01B02F58(Task *task)
{
    Word packet[22];
    Work *work = task->work;
    float scale;
    switch (work->state) {
    case 0:
        packet[2].i = *(s32 *)D_01B0069C;
        packet[0].ptr = D_01B01000;
        packet[1].ptr = D_01B00A78;
        packet[3].b[0] = 0;
        func_01B055C0(&packet[0]);
        packet[5].ptr = D_01B00A78;
        packet[6].ptr = D_01B007C0;
        packet[7].ptr = D_01B00820;
        packet[8].ptr = D_01B007F0;
        packet[4].ptr = D_01B01170;
        func_01B0CAB8(&packet[4]);
        FIELD(D_01B01170, s32, 0x154) = 0xC;
        FIELD(D_01B01170, void *, 0x150) = FIELD(D_01B01000, void *, 0x58);
        packet[0].ptr = D_01B01490;
        packet[1].ptr = D_01B00A78;
        func_01B08360(&packet[0]);
        packet[0].ptr = D_01B01320;
        FIELD(D_01B01490, float, 0x28) = 15.0f;
        packet[2].ptr = D_01B01490;
        FIELD(D_01B01490, s32, 0x20) = 0;
        FIELD(D_01B01490, s32, 0x24) = 0;
        FIELD(D_01B01490, float, 0x2C) = 1.0f;
        packet[1].ptr = D_01B00A78;
        packet[3].ptr = D_01B01170;
        func_01B08DE0(&packet[0]);
        packet[2].ptr = MsGetChrHandle(*(s32 *)D_01B0069C);
        packet[0].ptr = D_01B012D0;
        packet[3].i = 0xC;
        packet[1].ptr = D_01B00A78;
        func_01B08830(&packet[0]);
        packet[0].ptr = D_01B01130;
        packet[1].ptr = D_01B00A78;
        func_01B09A60(&packet[0]);
        packet[2].ptr = D_01B01130;
        FIELD(D_01B01130, u8, 0x34) = (u8) * (s32 *)D_01B0069C;
        packet[0].ptr = D_01B010A0;
        packet[1].ptr = D_01B00A78;
        func_01B0A2C8(&packet[0]);
        FIELD(D_01B010A0, s32, 0x38) = 0;
        FIELD(D_01B010A0, s32, 0x30) = 0x1555;
        FIELD(D_01B010A0, s32, 0x34) = 0;
        packet[0].ptr = D_01B01400;
        packet[1].ptr = D_01B00A78;
        func_01B08360(&packet[0]);
        FIELD(D_01B01400, s32, 0x20) = 0;
        FIELD(D_01B01400, s32, 0x24) = 0;
        scale = func_00110AF0(FIELD(D_01B01000, void *, 0x58));
        FIELD(D_01B01400, float, 0x2C) = 1.0f;
        packet[0].ptr = D_01B01360;
        packet[1].ptr = D_01B00A78;
        packet[2].ptr = D_01B01400;
        packet[3].ptr = D_01B01170;
        FIELD(D_01B01400, float, 0x28) = (float)(-15.0f / scale);
        func_01B08DE0(&packet[0]);
        func_01B02E58((void *)D_01B02080);
        work->state = 0xAU;
    /* fall through */
    case 10:
        func_001CE050(*(s32 *)D_01B0069C, 0xBA);
        packet[8].ptr = D_01B00AC0;
        packet[10].ptr = D_01B007E0;
        packet[9].ptr = &packet[4];
        func_01B03EE0(&packet[8]);
        packet[2].ptr = &packet[4];
        packet[0].ptr = D_01B01000;
        packet[3].i = -0x71C;
        func_01B05010(&packet[0]);
        packet[4].i = 0;
        packet[5].f = packet[1].f;
        packet[7].f = 0.0f;
        packet[6].f = 0.0f;
        packet[8].ptr = packet[0].ptr;
        packet[9].ptr = &packet[4];
        packet[10].f = 0.02f;
        func_01B04F68(&packet[8]);
        work->ticks = 0;
        work->state++;
    /* fall through */
    case 11:
        if (work->ticks >= 5) {
            packet[8].ptr = D_01B013A0;
            packet[9].ptr = D_01B00A78;
            func_01B08360(&packet[8]);
            packet[12].ptr = D_01B01580;
            FIELD(D_01B013A0, float, 0x28) = 1.0f;
            FIELD(D_01B013A0, float, 0x2C) = 0.05f;
            packet[14].ptr = D_01B00850;
            packet[15].ptr = D_01B012D0;
            packet[16].ptr = D_01B010A0;
            packet[17].ptr = D_01B013A0;
            FIELD(D_01B013A0, float, 0x20) = 1.0f;
            FIELD(D_01B013A0, float, 0x24) = 1.0f;
            packet[13].ptr = D_01B00A78;
            func_01B0B200(&packet[12]);
            FIELD(D_01B01580, s8, 0x14C) = 1;
            packet[8].ptr = D_01B01C10;
            packet[9].ptr = D_01B00A98;
            packet[11].i = *(s32 *)D_01B1059C;
            packet[12].ptr = D_01B10570;
            packet[13].i = 3;
            packet[10].ptr = D_01B01580;
            func_01B0E1D8(&packet[8]);
            packet[8].ptr = D_01B02010;
            packet[12].i = *(s32 *)D_01B00690;
            packet[9].ptr = D_01B00A78;
            packet[10].ptr = D_01B01580;
            packet[11].ptr = D_01B007C0;
            packet[13].i = 0;
            func_01B0D968(&packet[8]);
            packet[8].ptr = D_01B02010;
            packet[9].i = 0;
            func_01B0D930(&packet[8]);
            packet[9].ptr = D_01B00A78;
            packet[10].ptr = D_01B01580;
            packet[11].ptr = D_01B007C0;
            packet[12].i = *(s32 *)D_01B00690;
            packet[13].i = 1;
            packet[8].ptr = D_01B02048;
            func_01B0D968(&packet[8]);
            packet[8].ptr = D_01B02048;
            packet[9].i = 0;
            func_01B0D930(&packet[8]);
            work->ticks = 0;
            work->state++;
        }
        break;
    case 12:
        if (work->ticks >= 25) {
            work->state = 60;
            work->ticks = 0;
        }
        break;
    case 60:
        if (work->ticks >= 20) {
            packet[8].ptr = D_01B013D0;
            packet[9].ptr = D_01B00A78;
            func_01B08360(&packet[8]);
            packet[8].ptr = D_01B01820;
            FIELD(D_01B013D0, float, 0x2C) = 1.0f;
            packet[9].ptr = D_01B00A78;
            packet[10].ptr = D_01B00850;
            packet[11].ptr = D_01B01360;
            packet[12].ptr = D_01B00820;
            packet[13].ptr = D_01B013D0;
            FIELD(D_01B013D0, float, 0x20) = 1.0f;
            FIELD(D_01B013D0, float, 0x24) = 1.0f;
            FIELD(D_01B013D0, float, 0x28) = 1.0f;
            func_01B0B200(&packet[8]);
            packet[8].ptr = D_01B01D10;
            FIELD(D_01B01820, s8, 0x14C) = 1;
            packet[9].ptr = D_01B00A98;
            packet[10].ptr = D_01B01820;
            packet[11].i = *(s32 *)D_01B1059C;
            packet[12].ptr = D_01B10570;
            packet[13].i = 0;
            func_01B0E1D8(&packet[8]);
            work->ticks = 0;
            work->state++;
        }
        break;
    case 61:
        if (work->ticks >= 45) {
            packet[8].ptr = D_01B01430;
            packet[9].ptr = D_01B00A78;
            func_01B08360(&packet[8]);
            packet[8].ptr = D_01B01970;
            FIELD(D_01B01430, float, 0x28) = 1.0f;
            FIELD(D_01B01430, float, 0x2C) = 0.12f;
            packet[9].ptr = D_01B00A78;
            packet[10].ptr = D_01B00850;
            packet[11].ptr = D_01B012D0;
            packet[12].ptr = D_01B010A0;
            packet[13].ptr = D_01B01430;
            FIELD(D_01B01430, float, 0x20) = 1.0f;
            FIELD(D_01B01430, float, 0x24) = 1.0f;
            func_01B0B200(&packet[8]);
            FIELD(D_01B01970, s8, 0x14C) = 1;
            packet[8].ptr = D_01B01E10;
            packet[9].ptr = D_01B00A98;
            packet[11].i = *(s32 *)D_01B1059C;
            packet[12].ptr = D_01B10570;
            packet[13].i = 1;
            packet[10].ptr = D_01B01970;
            func_01B0E1D8(&packet[8]);
            *(void **)D_01B01960 = D_01B01520;
            packet[20].ptr = D_01B01360;
            func_01B08ED8(&packet[20]);
            work->ticks = 0;
            work->state++;
        }
        break;
    case 62:
        if (work->ticks >= 12)
            work->state = 63;
        break;
    case 63:
        if (MsEffectCheckMotion(*(s32 *)D_01B0069C)) {
            MsEffectEndMotion(*(s32 *)D_01B0069C, 0);
            work->state = 10000;
        }
        break;
    case 10000:
        packet[21].ptr = task->self;
        func_01B0F230(&packet[21]);
        break;
    }
    work->ticks++;
}
