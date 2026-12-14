#include "common.h"

typedef struct {
    void *task;
    u8 *work;
} TaskArgC0B8;

typedef struct {
    s32 v[3];
} Arr3;

typedef struct {
    u8 pad00[0x18];
    u32 state;          /* 0x0018 */
    u8 pad1C[4];
    s32 timer;          /* 0x0020 */
    u8 pad24[0x0C];
    u8 obj30[0x54];     /* 0x0030 */
    void *chr84;        /* 0x0084 */
    u8 pad88[0x48];
    u8 objD0[0xA0];     /* 0x00D0 */
    u8 obj170[0xA0];    /* 0x0170 */
    u8 obj210[0x20];    /* 0x0210 */
    float pos230[4];    /* 0x0230 */
    u8 obj240[0x20];    /* 0x0240 */
    float pos260[4];    /* 0x0260 */
    u8 obj270[0x20];    /* 0x0270 */
    float pos290[4];    /* 0x0290 */
    u8 obj2A0[0x20];    /* 0x02A0 */
    u8 obj2C0[0x10];    /* 0x02C0 */
    u8 obj2D0[0x20];    /* 0x02D0 */
    u8 obj2F0[0x10];    /* 0x02F0 */
    u8 obj300[0x150];   /* 0x0300 */
    u8 obj450[0x20];    /* 0x0450 */
    float col470[8];    /* 0x0470 */
    u8 pad490[0x20];
    u8 obj4B0[0x18];    /* 0x04B0 */
    u32 flag4C8;        /* 0x04C8 */
    u8 pad4CC[0x554];
    u8 objA20[0x18];    /* 0x0A20 */
    u32 flagA38;        /* 0x0A38 */
    u8 padA3C[0x554];
    u8 objF90[0x18];    /* 0x0F90 */
    u32 flagFA8;        /* 0x0FA8 */
    u8 padFAC[0x4574];
    u8 obj5520[0x18];   /* 0x5520 */
    u32 flag5538;       /* 0x5538 */
    u8 pad553C[0x4574];
    u8 obj9AB0[0x100];  /* 0x9AB0 */
    u16 ids[32];        /* 0x9BB0 */
    u16 id_count;       /* 0x9BF0 */
    u16 pad9BF2;
    u8 obj9BF4[0x10];   /* 0x9BF4 */
} WorkC0B8;

extern Arr3 D_01B18A20;
extern Arr3 D_01B18A30;
extern u8 D_01B00978[];
extern u8 D_01B00750[];
extern u8 D_01B006C0[];
extern void *D_01B004D8;
extern u8 D_01B00998[];
extern u8 D_01B18A70[];

extern s32 func_001B4E18(s32);
extern void func_01B0EF90(void *);
extern void func_01B11D30(void *);
extern void func_01B0EBD8(void *);
extern void func_01B12898(void *);
extern void func_01B0EF20(void *);
extern void func_01B0E698(void *);
extern void func_01B13550(void *);
extern void func_01B0B1F0(void *, void *, s32, void *);
extern void func_01B15CB8(void *);
extern void func_01B15C80(void *);
extern u8 *func_001E4F58(s32, s32 *);
extern s32 func_001B5D38(s32, s32, float);
extern void func_01B0CB60(void *);
extern void func_01B0CDB8(void *);
extern s32 func_001D3A70(void *);
extern int func_001CE050(int id, int b);
extern void func_01B0B880(void *, void *, void *, s32, void *);
extern void func_01B0BF88(void *, void *, void *, void *, s32);
extern s32 func_001CE1A8(void *);
extern void func_001CE2F0(void *, s32);
extern void func_001B5810(s32, s32);
extern void func_01B0F138(void *);
extern void func_01B0F030(void *);
extern void func_01B17580(void *);

static inline void call_01B0F138(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B0F138(m);
}

static inline void call_01B0F030(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B0F030(m);
}

static inline void call_01B17580(void *p)
{
    void *m[1];
    m[0] = p;
    func_01B17580(m);
}

void func_01B0C0B8(TaskArgC0B8 *arg)
{
    u8 pad00[16];
    s32 k;
    WorkC0B8 *w = (WorkC0B8 *)arg->work;

loop:
    switch (w->state) {
    case 0:
    {
        Arr3 a1 = D_01B18A20;
        Arr3 a2 = D_01B18A30;
        void *ptrs[3] = { w->obj30, w->objD0, w->obj170 };
        void *m40[4];
        void *m50[6];
        s32 cnt70;
        s32 i, j;
        u8 *p;
        void **mp = m40;

        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                if (func_001B4E18(a1.v[j]) == a2.v[i]) {
                    void **mp0 = m40;
                    m40[0] = ptrs[i];
                    *(volatile void **)&mp0[1] = D_01B00978;
                    m40[2] = (void *)a1.v[j];
                    *(u8 *)&m40[3] = 0;
                    func_01B0EF90(mp0);
                    break;
                }
            }
        }

        m40[0] = w->obj270;
        *(volatile void **)&mp[1] = D_01B00978;
        func_01B11D30(mp);

        m40[0] = w->obj30;
        m40[1] = w->pos290;
        func_01B0EBD8(mp);
        w->pos290[3] = 1.0f;

        m40[0] = w->obj2D0;
        *(volatile void **)&mp[1] = D_01B00978;
        func_01B12898(mp);

        m40[0] = w->obj30;
        m40[1] = w->obj2F0;
        func_01B0EF20(mp);

        m40[0] = w->obj2A0;
        *(volatile void **)&mp[1] = D_01B00978;
        func_01B11D30(mp);

        m40[0] = w->obj30;
        m40[1] = w->obj2C0;
        func_01B0E698(mp);

        {
            void **p5 = m50;
            *(volatile void **)&m50[0] = w->obj300;
            *(volatile void **)&p5[2] = D_01B00750;
            *(volatile void **)&p5[1] = D_01B00978;
            m50[3] = w->obj270;
            m50[4] = w->obj2D0;
            m50[5] = w->obj2A0;
            func_01B13550(p5);
        }

        m40[0] = w->obj210;
        *(volatile void **)&mp[1] = D_01B00978;
        func_01B11D30(mp);

        m40[0] = w->objD0;
        m40[1] = w->pos230;
        func_01B0EBD8(mp);
        w->pos230[0] -= -12.0f;
        w->pos230[1] -= 5.0f;
        w->pos230[2] -= 0.0f;
        w->pos230[3] = 1.0f;

        m40[0] = w->obj240;
        *(volatile void **)&mp[1] = D_01B00978;
        func_01B11D30(mp);

        m40[0] = w->obj170;
        m40[1] = w->pos260;
        func_01B0EBD8(mp);
        w->pos260[0] -= 12.0f;
        w->pos260[1] -= 5.0f;
        w->pos260[2] -= 0.0f;
        w->pos260[3] = 1.0f;

        func_01B0B1F0(w->obj4B0, w->objD0, 0, w->obj210);
        func_01B0B1F0(w->objA20, w->obj170, 1, w->obj240);

        m40[0] = w->obj9BF4;
        *(volatile void **)&mp[1] = D_01B00978;
        m40[2] = w->obj300;
        *(volatile void **)&mp[3] = D_01B006C0;
        m50[0] = D_01B004D8;
        m50[1] = 0;
        func_01B15CB8(mp);

        m40[0] = w->obj9BF4;
        m40[1] = 0;
        func_01B15C80(mp);

        w->id_count = 0;
        p = func_001E4F58(0x10, &cnt70);
        for (k = 0; k < cnt70; k++, p++) {
            if (*p == 20 || *p == 21 || *p == 22) {
                continue;
            }
            func_001B5D38(*p, 10, 0.0f);
            w->ids[w->id_count] = *p;
            w->id_count++;
        }

        w->timer = 15;
        w->state++;
        break;
    }
    case 1:
        if (w->timer <= 0) {
            void *m10[3];
            void **mp = m10;
            m10[0] = w->obj450;
            *(volatile void **)&mp[1] = D_01B00998;
            func_01B0CB60(mp);
            w->col470[0] = w->col470[1] = w->col470[2] = 255.0f;
            w->col470[3] = 64.0f;
            w->col470[7] = w->col470[4] = w->col470[5] = w->col470[6] = 0.0f;
            m10[0] = w->obj450;
            *(volatile float *)&mp[1] = 0.05f;
            *(volatile void **)&mp[2] = (void *)1;
            func_01B0CDB8(mp);
            w->state = 10;
            goto loop;
        }
        break;
    case 10:
        w->state = 11;
        w->timer = 38;
        break;
    case 11:
        if (w->timer <= 0) {
            if (func_001D3A70(w->chr84) == 16) {
                func_001CE050((int)w->chr84, 176);
            } else {
                func_001CE050((int)w->chr84, 184);
            }
            func_01B0B880(w->objF90, w->obj30, w->objD0, 0, w->obj210);
            func_01B0B880(w->obj5520, w->obj30, w->obj170, 1, w->obj240);
            w->timer = 40;
            w->state++;
        }
        break;
    case 12:
        if (w->timer <= 0) {
            func_01B0BF88(w->obj9AB0, w->obj30, w->obj300, D_01B18A70, 0x60000);
            w->state++;
        }
        break;
    case 13:
        if (func_001CE1A8(w->chr84) != 0) {
            s32 i;
            func_001CE2F0(w->chr84, 0);
            for (i = 0; i < w->id_count; i++) {
                func_001B5810(w->ids[i], 1);
                func_001B5D38(w->ids[i], 15, 1.0f);
            }
            w->state = 10000;
            goto loop;
        }
        break;
    case 10000:
    {
        u32 ok = 20000;
        ok &= w->flag4C8 & 20000;
        ok &= w->flagA38 & 20000;
        ok &= w->flagFA8 & 20000;
        ok &= w->flag5538 & 20000;
        if (ok != 0) {
            call_01B0F138(w->objD0);
            call_01B0F030(w->objD0);
            call_01B0F138(w->obj170);
            call_01B0F030(w->obj170);
            call_01B17580(arg->task);
        }
        break;
    }
    }

    w->timer--;
}
