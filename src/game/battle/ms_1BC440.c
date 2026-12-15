/* tu_190 0x1bc440-0x1bf978: low; ~Ms (config/tu_map.tsv) */
#define MsExchangeSaveParty _hdr_MsExchangeSaveParty
#define func_001BE258 _hdr_func_001BE258
#define MsGetMon _hdr_MsGetMon
#include "common.h"
#include "ffx/q4.h"
#include "ffx/r3.h"
#include "ffx/u2.h"
#include "ffx/v3.h"
#include "ffx/g2.h"
#undef MsGetMon
#undef func_001BE258
#undef MsExchangeSaveParty

BtlChr *MsGetMon(int id);
int func_001BE258(int id);
u8 *MsGetSaveInParty(int *n);

extern u8 D_0056E500[];
extern u8 D_0056E508[];
extern u8 D_0056E518[];
extern u8 D_0056E528[];
extern u8 D_0056E538[];
extern u8 D_0031B6BC[];
extern void func_001ACE18(s32);
extern void *func_001BFEB8(void);
extern void MsInitSaveWeaponEquipFlag(void);
extern void TkInitSaveWork(void);
extern void func_00265B58(void *);

typedef struct { u32 d[7]; } Blk1C;
typedef struct { u32 d[0x21]; } Blk84;
typedef struct { u32 d[0x25]; } Blk94;
typedef struct { u32 d[8]; } Blk20;

typedef struct {
    u8 pad00[0x3D0C];
    Blk1C b3D0C;
    Blk20 b3D28;
    Blk84 b3D48;
} SaveDataStart1;

typedef struct {
    u8 pad00[0x3D4C];
    s32 w3D4C;
    u8 pad3D50[0x3D8C - 0x3D50];
    u16 h3D8C[8];
    u8 b3D9C[8];
    u8 pad3DA4[0x3ECC - 0x3DA4];
    u16 h3ECC[0x100];
    u8 b40CC[0x100];
    u8 pad41CC[0x55CC - 0x41CC];
    Blk94 slot[18];
    u8 pad6034[0x634C - 0x6034];
    u8 name[18][0x14];
} SaveDataStart2;

#define SAVE1 ((SaveDataStart1 *)&D_003194D0)
#define SAVE2 ((SaveDataStart2 *)&D_003194D0)

void MsSetSaveStartGame(void)
{
    void *buf;
    int sz;
    int i, j;
    u8 *str_tbl;

    MsStructClear(&D_003194D0, sizeof(SaveData));
    GetCD()->f10(0xD);

    sz = GetCD()->f14(3);
    func_0011C348(0x40);
    buf = user_malloc(sz, 5, D_0056E500, -1);
    GetCD()->readFile(3, buf, 0, 0);
    GetCD()->f8(0);
    SAVE1->b3D0C = *(Blk1C *)MsGetExcelData(0, buf, 0);
    func_0011D590(buf, 5);

    sz = GetCD()->f14(4);
    func_0011C348(0x40);
    buf = user_malloc(sz, 5, D_0056E508, -1);
    GetCD()->readFile(4, buf, 0, 0);
    GetCD()->f8(0);
    SAVE1->b3D48 = *(Blk84 *)MsGetExcelData(0, buf, 0);
    func_0011D590(buf, 5);

    sz = GetCD()->f14(5);
    func_0011C348(0x40);
    buf = user_malloc(sz, 5, D_0056E518, -1);
    GetCD()->readFile(5, buf, 0, 0);
    GetCD()->f8(0);
    {
        void *first = 0;
        for (i = 0; i < 0xC8; i++) {
            SaveEquipment *dst = &D_0031D96C[i];
            /* DEBT(REG): keep the source in a0 across the equipment copy and name lookup. */
            register SaveEquipment *p __asm__("$4") = MsGetExcelData(i, buf, (s32 *)&str_tbl);
            if (first == 0) {
                first = p;
            } else if (first == p) {
                break;
            }
            if (i >= 0x23 && ((struct { u8 pad[0x50]; s8 f50; } *)&D_003172F0)->f50 == 0) {
                break;
            }
            *dst = *p;
            if (dst->owner < 7) {
                dst->nameId = ((int (*)(void))MsWeaponNameNum)();
                MsWeaponName(dst->nameId, dst->owner, 0, &dst->fC);
            }
        }
    }
    func_0011D590(buf, 5);

    sz = GetCD()->f14(1);
    func_0011C348(0x40);
    buf = user_malloc(sz, 5, D_0056E528, -1);
    GetCD()->readFile(1, buf, 0, 0);
    GetCD()->f8(0);
    for (i = 0; i < 0x12; i++) {
        u8 *p = MsGetExcelData(i, buf, (s32 *)&str_tbl);
        u8 *name_dst;
        u8 *name_src;
        SAVE2->slot[i] = *(Blk94 *)p;
        name_dst = SAVE2->name[i];
        name_src = str_tbl + *(u16 *)p;
        for (j = 0; j < 0x14; j++) {
            *name_dst++ = name_src[j];
        }
    }
    func_0011D590(buf, 5);

    sz = GetCD()->f14(0x1F);
    func_0011C348(0x40);
    buf = user_malloc(sz, 5, D_0056E538, -1);
    GetCD()->readFile(0x1F, buf, 0, 0);
    GetCD()->f8(0);
    SAVE1->b3D28 = *(Blk20 *)MsGetExcelData(0, buf, 0);
    func_0011D590(buf, 5);

    func_001ACE18(SAVE2->w3D4C + (s32)func_002D4138());

    j = 0;
    for (i = 0; i < 8; i++) {
        if (SAVE2->h3D8C[i] != 0xFFFF && SAVE2->b3D9C[i] != 0) {
            D_003194D0.h3ECC[j] = SAVE2->h3D8C[i];
            D_003194D0.b40CC[j] = SAVE2->b3D9C[i];
            j++;
            MsSetItemCheck(SAVE2->h3D8C[i], func_001BFEB8());
        }
    }
    for (; j < 0x100; j++) {
        D_003194D0.h3ECC[j] = 0xFF;
        D_003194D0.b40CC[j] = 0;
    }

    MsSetSaveConfigEnglish(0);
    MsInitSaveWeaponEquipFlag();
    TkInitSaveWork();
    func_00265B58(D_0031B6BC);
}

void func_001BCBA8(void) {
    int i;
    for (i = 0; i < 18; i++) {
        MsSetSavePlyJoin(i, 1);
    }
    MsSaveEncountCheck();
}

void func_001BCBE8(void) {
    int i;
    for (i = 0; i < 18; i++) {
        PartySlot *s = &D_0031EA9C[i];
        s->f04 = 99999;
        s->v1C = 99999;
        s->f08 = 9999;
        s->v20 = 9999;
        s->f0C[0] = 0xFF;
        s->f0C[1] = 0xFF;
        s->f0C[2] = 0xFF;
        s->f0C[3] = 0xFF;
        s->f0C[4] = 0xFF;
        s->f0C[5] = 0xFF;
        s->f0C[6] = 0xFF;
        s->f0C[7] = 0xFF;
    }
}

void func_001BCC50(void) {
    int i;
    for (i = 8; i < 18; i++) {
        MsSetSavePlyJoin(i, 1);
    }
}

extern u8 D_0056E528[];

void MsDebugFullCommand(void) {
    int i, j;
    int sz;
    void *buf;

    GetCD()->f10(0xD);
    sz = GetCD()->f14(1);
    func_0011C348(0x40);
    buf = user_malloc(sz, 5, D_0056E528, -1);
    GetCD()->readFile(1, buf, 0, 0);
    GetCD()->f8(0);
    for (i = 0; i < 0x12; i++) {
        PartySlot *p = &D_0031EA9C[i];
        u16 *src = (u16 *)((u8 *)MsGetExcelData((i <= 7) ? 0x12 : 0x13, buf, 0) + 0x3E);
        u16 *dst = p->h3E;
        for (j = 0; j < 6; j++) {
            *dst |= *src++;
            dst++;
        }
    }
    func_0011D590(buf, 5);
    for (i = 0; i < 0x83; i++) {
        D_003194D0.h3D6C[i / 16] |= (1 << (i & 15));
    }
}

void func_001BCE30(void) {
    register int dummy_a1 __asm__("$5");
    int i = 0;
    SaveData *s = &D_003194D0;
    register int c99 __asm__("$11") = 99;
    u8 *b_arr = s->b40CC;
    register u16 *h_arr __asm__("$24") = s->h3ECC;
    register SaveData *s2 __asm__("$15") = s;
    register int j __asm__("$6");
    register int next_i __asm__("$10");

    __asm__("" : "+r"(i), "+r"(s), "+r"(c99) : "r"(dummy_a1));
    do {
        u32 h0 = s->h3ECC[0];
        register int id __asm__("$8") = 0x2000 + i;
        if (h0 == (u32)id) {
            s->b40CC[0] = c99;
            next_i = i + 1;
        } else {
            u16 *h_arr2;
            j = 0;
            next_i = i + 1;
            __asm__("" : "+r"(next_i), "+r"(j));
            j++;
            __asm__("" : "+r"(j), "+r"(s2));
            h_arr2 = s2->h3ECC;
            __asm__("" : "+r"(h_arr2));
            {
inner_loop:
                {
                    register int tmp __asm__("$2") = j << 1;
                    register int off __asm__("$7");
                    register int cond __asm__("$2");
                    register u16 *p __asm__("$3");
                    u32 val;
                    __asm__("" : "+r"(tmp));
                    off = tmp;
                    __asm__("" : "+r"(off));
                    cond = (j < 0x70);
                    if (!cond) {
                        goto after_inner;
                    }
                    p = (u16 *)((u8 *)off + (u32)h_arr2);
                    __asm__("" : "+r"(p));
                    val = *p;
                    if (val != (u32)id) {
                        goto inner_cont;
                    }
                }
                {
                    register u8 *q __asm__("$2") = (u8 *)j + (u32)b_arr;
                    __asm__("" : "+r"(q));
                    *q = c99;
                    goto after_inner;
                }
inner_cont:
                j++;
                goto inner_loop;
            }
        }
after_inner:
        if (i >= 0) {
            u8 *bp = (u8 *)i + (u32)b_arr;
            u16 *hp = (u16 *)((u8 *)(i << 1) + (u32)h_arr);
            *hp = id;
            *bp = c99;
        }
        i = next_i;
    } while (i < 0x70);
}

void func_001BCED0(void) {
    int i;
    for (i = 0; i < 0x70; i++) {
        D_003194D0.h3ECC[i] = 0x2000 + i;
        D_003194D0.b40CC[i] = 1;
    }
}

void func_001BCF10(void) {
    int i;
    for (i = 0; i < 0x70; i++) {
        D_003194D0.h3ECC[i] = 0xFF;
        D_003194D0.b40CC[i] = 0;
    }
}

void func_001BCF50(int d) {
    SaveData *s = &D_003194D0;
    int i;
    for (i = 0; i < 0x70; i++) {
        s->h3ECC[i] = 0x2000 + i;
        s->b40CC[i] = MsCheckRange(s->b40CC[i] + d, 0, 99);
    }
}

void func_001BCFD0(void) {
    int i;
    for (i = 0; i < 18; i++) {
        D_003194D0.slot[i].f3B = 0x62;
    }
}

void MsDebugFullGill(void) {
    D_0031D218 = 999999899;
}

void func_001BD028(void) {
    int i;
    if (MsGetChrTop() != 0) {
        for (i = 0; i < 0x1F; i++) {
            MsGetChr(i)->f290 = 1;
            MsSetChrWeak(i, -1);
        }
    }
}

void func_001BD088(int flag) {
    int i;
    if (MsGetChrTop() != 0) {
        for (i = 0; i < 0x12; i++) {
            BtlChr *c = MsGetChr(i);
            if (flag != 0) {
                c->f290 = 1;
            } else {
                c->f290 = c->f254;
            }
            MsSetChrWeak(i, -1);
        }
    }
}

void func_001BD108(int flag) {
    int i;
    if (MsGetChrTop() != 0) {
        for (i = 0x14; i < 0x1C; i++) {
            BtlChr *c = MsGetChr(i);
            if (flag != 0) {
                c->f290 = 1;
            } else {
                c->f290 = c->f254;
            }
            MsSetChrWeak(i, -1);
        }
    }
}

void func_001BD188(void) {
    int i;
    int j;
    PartySlot *s;
    for (i = 0; i < 7; i++) {
        s = &D_0031EA9C[i];
        for (j = 0; j < 20; j++) {
            if (s->h60[j] != 0) {
                s->h60[j] = 1;
            }
        }
    }
}

int func_001BD1E0(void) {
    return D_0031D1DC & 1;
}

void func_001BD1F0(int on) {
    D_0031D1DC = (D_0031D1DC & ~1U) | (on & 1);
}

int MsGetSaveConfigCursorSave(void) {
    return (D_0031D1DC >> 1) & 1;
}

void func_001BD230(int on) {
    D_0031D1DC = (D_0031D1DC & ~2U) | ((on & 1) << 1);
}

int func_001BD258(void) {
    return (D_0031D1DC >> 2) & 1;
}

void func_001BD270(int on) {
    D_0031D1DC = (D_0031D1DC & ~4U) | ((on & 1) << 2);
}

int MsGetSaveConfigHiragana(void) {
    return (D_0031D1DC >> 3) & 1;
}

void func_001BD2B0(int on) {
    D_0031D1DC = (D_0031D1DC & ~8U) | ((on & 1) << 3);
}

int MsGetCheckEnglish(void) {
    return (FFXGetLang() == 1) ? 0 : -1;
}

void func_001BD300(void) {
    D_003172F0.f2147 = (D_003172F0.f2147 + 1) & 1;
}

int func_001BD320(void) {
    int r = 0;
    if (MsGetCheckEnglish() != 0) {
        r = -1;
        if (D_00319437 != 0) {
            r = 0;
        }
    }
    return r;
}

int func_001BD360(void) {
    int a = FFXGetLang();
    s16 v;
    if (MsGetCheckEnglish() != 0 && a != 6) {
        v = D_0031D1DE;
        return v & 1;
    }
    return 0;
}

int MsSetSaveConfigEnglish(int a) {
    int mode = FFXGetLang();
    if (MsGetCheckEnglish() != 0 && mode != 6) {
        D_0031D1DC = (D_0031D1DC & 0xFFFEFFFF) | ((a & 1) << 16);
    } else {
        D_0031D1DC &= 0xFFFEFFFF;
    }
}

int func_001BD430(void) {
    return (D_0031D1DC >> 4) & 1;
}

void func_001BD448(int on) {
    D_0031D1DC = (D_0031D1DC & ~0x10U) | ((on & 1) << 4);
}

int MsGetSaveConfigCreditName(void) {
    return (D_0031D1DC >> 5) & 1;
}

void func_001BD488(int on) {
    D_0031D1DC = (D_0031D1DC & ~0x20U) | ((on & 1) << 5);
}

int func_001BD4B0(void) {
    return (D_0031D1DC >> 9) & 1;
}

void func_001BD4C8(int on) {
    D_0031D1DC = (D_0031D1DC & ~0x200U) | ((on & 1) << 9);
}

int func_001BD4F0(void) {
    return (D_0031D1DC >> 6) & 1;
}

void func_001BD508(int on) {
    D_0031D1DC = (D_0031D1DC & ~0x40U) | ((on & 1) << 6);
}

void *MsGetSaveWindow(int id, int kind, int *out_cnt) {
    u16 *res;
    int cnt = 0x14;
    int n, k;

    id &= 0xFF;
    if (!MsBtlChrNumCheck(id)) {
        id = 0;
    }
    MsGetChr(id);
    res = btl_ply_win[id].commands;

    switch (kind) {
    case 1:
        res = btl_ply_win[id].f78;
        cnt = 0x18;
        break;
    case 2:
        res = btl_ply_win[id].f48;
        cnt = 0x18;
        break;
    case 3:
        res = btl_ply_win[id].fA8;
        cnt = 0x20;
        break;
    case 14:
        res = btl_ply_win[id].fE8;
        cnt = 0x20;
        break;
    case 4:
        res = btl_ply_win[id].f128;
        cnt = 0x18;
        break;
    case 12:
        res = btl_ply_win[id].left;
        cnt = 8;
        break;
    case 13:
        res = btl_ply_win[id].f38;
        cnt = 8;
        break;
    case 5:
        res = (u16 *)((u8 *)&D_003172F0 + 0x1998);
        cnt = 10;
        k = -1;
        for (id = 0, n = 0; id < 0x12; id++) {
            u8 *c = (u8 *)MsGetChr(id);
            if (((s8 *)c)[0x10] != 0 && MsGetRamChrSummon(id) != 0) {
                if (MsGetRamChrMegas(id) != 0) {
                    if (k == 0) {
                        continue;
                    }
                    k = 0;
                    id = 0x30FF;
                }
                res[n++] = id;
            }
        }
        for (; n < 0x1F; n++) {
            res[n] = 0xFF;
        }
        break;
    case 8:
        res = (u16 *)((u8 *)&D_003172F0 + 0x19AC);
        cnt = 0x1F;
        for (id = 0, n = 0; id < 0x12; id++) {
            u8 *c = (u8 *)MsGetChr(id);
            if (((s8 *)c)[0x10] != 0) {
                res[n++] = id;
            }
        }
        for (; n < 0x1F; n++) {
            res[n] = 0xFF;
        }
        break;
    case 9:
        res = (u16 *)((u8 *)&D_003172F0 + 0x19EA);
        cnt = 0x1F;
        n = 0;
        for (id = 0; id < 7; id++) {
            BtlChr *c;
            k = D_003172F0.activeParty[id];
            c = MsGetChr(k);
            if (k != 0xFF && c->f10 != 0 && c->fA8D == 0 && (*(u32 *)&c->fA88 & 0xFF00FF) != 0) {
                res[n++] = k;
            }
        }
        for (id = 0; id < 0x12; id++) {
            u8 *c = (u8 *)MsGetChr(id);
            if (((s8 *)c)[0x10] != 0 && ((s8 *)c)[0xA8D] == 0 && (*(u32 *)(c + 0xA88) & 0xFF00FF) != 0) {
                int add = 1;
                for (k = 0; k < n; k++) {
                    if (res[k] == id) {
                        add = 0;
                        break;
                    }
                }
                if (add != 0) {
                    res[n++] = id;
                }
            }
        }
        for (; n < 0x1F; n++) {
            res[n] = 0xFF;
        }
        break;
    case 18:
        res = (u16 *)((u8 *)&D_003172F0 + 0x1A28);
        cnt = 0x1F;
        n = 0;
        for (id = 0; id < 7; id++) {
            BtlChr *c;
            k = D_003172F0.activeParty[id];
            c = MsGetChr(k);
            if (k != 0xFF && c->fA98 != 0 && c->f10 != 0 && c->fA8D == 0 && (*(u32 *)&c->fA88 & 0xFF00FF) != 0) {
                res[n++] = k;
            }
        }
        for (id = 0; id < 0x12; id++) {
            u8 *c = (u8 *)MsGetChr(id);
            if (((s8 *)c)[0xA98] != 0 && ((s8 *)c)[0x10] != 0 && ((s8 *)c)[0xA8D] == 0 && (*(u32 *)(c + 0xA88) & 0xFF00FF) != 0) {
                int add = 1;
                for (k = 0; k < n; k++) {
                    if (res[k] == id) {
                        add = 0;
                        break;
                    }
                }
                if (add != 0) {
                    res[n++] = id;
                }
            }
        }
        for (; n < 0x1F; n++) {
            res[n] = 0xFF;
        }
        break;
    case 10:
        res = (u16 *)((u8 *)&D_003172F0 + 0x1A66);
        cnt = 0x1F;
        n = 0;
        for (id = 0; id < 0x11; id++) {
            BtlChr *c;
            k = D_003172F0.reserves[id];
            c = MsGetChr(k);
            if (k != 0xFF && c->f10 != 0 && c->fA88 == 0 && c->fA8D == 0) {
                res[n++] = k;
            }
        }
        for (id = 0; id < 8; id++) {
            u8 *c = (u8 *)MsGetChr(id);
            if (((s8 *)c)[0x10] != 0 && ((s8 *)c)[0xA88] == 0 && ((s8 *)c)[0xA8D] == 0) {
                int add = 1;
                for (k = 0; k < n; k++) {
                    if (res[k] == id) {
                        add = 0;
                        break;
                    }
                }
                if (add != 0) {
                    res[n++] = id;
                }
            }
        }
        for (; n < 0x1F; n++) {
            res[n] = 0xFF;
        }
        break;
    case 11: {
        /* DEBT(FAKE): register pin steers 0xFF00FF mask to $s4 instead of $s0. */
        register u32 mask __asm__("$20");
        res = (u16 *)((u8 *)&D_003172F0 + 0x1AA6);
        cnt = 8;
        id = 0;
        n = 0;
        mask = 0xFF00FF;
        for (; id < 8; id++) {
            u8 *c = (u8 *)MsGetMon(id);
            if (((s8 *)c)[0x10] == 0) continue;
            if (((s8 *)c)[0xA8D] != 0) continue;
            if ((*(u32 *)(c + 0xA88) & mask) == 0) continue;
            res[n++] = id + 0x14;
        }
        for (; n < 8; n++) {
            struct { u8 pad[0x1AA6]; u16 h[8]; } *q = (void *)&D_003172F0;
            q->h[n] = 0xFF;
        }
        break;
    }
    case 6:
        res = (u16 *)((u8 *)&D_003172F0 + 0x1DE6);
        cnt = 0x14;
        break;
    case 17:
        res = (u16 *)((u8 *)&D_003172F0 + 0x1EC6);
        cnt = 0x32;
        break;
    case 20:
        res = D_003194D0.h3ECC;
        cnt = 0x70;
        break;
    case 7:
        res = btl_ply_win[id].weapons;
        cnt = 0xC8;
        break;
    case 15:
        res = btl_ply_win[id].armor;
        cnt = 0xC8;
        break;
    case 21:
        res = (u16 *)((u8 *)&D_003172F0 + 0x1AA4);
        *res = 0x3121;
        cnt = 1;
        break;
    case 22:
        res = (u16 *)((u8 *)&D_003172F0 + 0x1AA4);
        *res = 0x3122;
        cnt = 1;
        break;
    }

    if (out_cnt != 0) {
        *out_cnt = cnt;
    }
    return res;
}

char *MsGetSaveChrName(int id) {
    if (MsBtlChrNumCheck(id)) {
        return D_0031F81C[id];
    }
    return 0;
}

int func_001BDDC8(int v) {
    return 0x14;
}

int MsGetSavePlyJoin(int id) {
    return D_0031EA9C[(u8)id].flags2C & 1;
}

int MsGetSavePlyJoined(int id) {
    return (D_0031EA9C[(u8)id].flags2C >> 4) & 1;
}

void func_001BDE20(u8 id, int on) {
    D_0031EA9C[id].flags2C = (D_0031EA9C[id].flags2C & ~0x10) | ((on & 1) << 4);
}

u8 *MsGetSaveOutParty(int *n);

void MsSetSavePlyJoin(int id, int join)
{
    int i;
    u8 *p;

    id &= 0xFF;
    if (join != 0) {
        MsChangeWeaponInvisible(id, 0);
        D_0031EA9C[id].flags2C = (D_0031EA9C[id].flags2C & ~1) | (join & 1);
        D_0031EA9C[id].flags2C = (D_0031EA9C[id].flags2C & ~0x10) | ((join & 1) << 4);
        if (id < 8) {
            int not_in;
            p = MsGetSaveInParty(0);
            not_in = 1;
            {
                register int c __asm__("$3") = p[0];
                i = 0;
                goto chk_in;
                do {
                    if (++i >= 0x14) {
                        goto not_found;
                    }
                    c = p[i];
chk_in:;
                } while (c != id);
            }
            not_in = 0;
not_found:;
            if (not_in != 0) {
                int cnt;
                p = MsGetSaveOutParty(&cnt);
                for (i = 0; i < cnt; i++) {
                    register int v __asm__("$3") = p[i];
                    if (v == 0xFF) {
                        p[i] = id;
                        break;
                    }
                }
            }
        }
    } else {
        if (func_001BE1F8(id) == 0) {
            D_0031EA9C[id].flags2C &= ~1;
            p = MsGetSaveInParty(0);
            for (i = 0; i < 0x14; i++) {
                u8 *q = &p[i];
                register int v __asm__("$3") = *q;
                if (v == id) {
                    *q = 0xFF;
                    break;
                }
            }
        }
    }
    MsSaveEncountCheck();
}

int MsExchangeSaveParty(int a, int b) {
    int idx = -1;
    u8 *p = MsGetSaveInParty(0);
    int i;

    if (a < 0) {
        a = 0xFF;
    }
    for (i = 0; i < 17; i++) {
        if (p[i + 3] != 0xFF && p[i + 3] >= 8) {
            p[i + 3] = 0xFF;
        }
    }
    for (i = 0; i < 17; i++) {
        if (p[i + 3] == a) {
            idx = i + 3;
            break;
        }
    }
    if (idx < 0) {
        for (i = 0; i < 3; i++) {
            if (p[i] == a) {
                idx = i;
                break;
            }
        }
    }
    if (idx < 0 && MsGetSavePlyJoin(a) != 0) {
        for (i = 0; i < 17; i++) {
            if (p[i + 3] == 0xFF) {
                idx = i + 3;
                break;
            }
        }
        if (idx < 0) {
            for (i = 0; i < 3; i++) {
                if (p[i] == 0xFF) {
                    idx = i;
                    break;
                }
            }
        }
    }
    if (idx >= 0 && b >= 0) {
        u8 *dst = &p[b];
        int prev = *dst;
        if (prev >= 8) {
            prev = 0xFF;
        }
        if ((a == 0xFF || func_001BE258(a) == 0) && (prev == 0xFF || func_001BE258(prev) == 0)) {
            p[idx] = prev;
            *dst = a;
            return -1;
        }
    }
    return 0;
}

int func_001BE1F8(u8 id) {
    return (D_0031EA9C[id].flags2C >> 1) & 1;
}

void func_001BE220(u8 id, int on) {
    D_0031EA9C[id].flags2C = (D_0031EA9C[id].flags2C & ~2) | ((on & 1) << 1);
}

int func_001BE258(int id) {
    return (D_0031EA9C[(u8)id].flags2C >> 2) & 1;
}

void func_001BE280(u8 id, int on) {
    D_0031EA9C[id].flags2C = (D_0031EA9C[id].flags2C & ~4) | ((on & 1) << 2);
}

void MsGetSavePartyMember(int *a, int *b, int *c) {
    if (a != 0) {
        *a = D_0031D228[0];
    }
    if (b != 0) {
        *b = D_0031D228[1];
    }
    if (c != 0) {
        *c = D_0031D228[2];
    }
}

void MsSetSavePartyMember(int a, int b, int c) {
    MsExchangeSaveParty(a, 0);
    MsExchangeSaveParty(b, 1);
    MsExchangeSaveParty(c, 2);
}

SaveData *func_001BE338(void) {
    return &D_003194D0;
}

void func_001BE348(void) {
    int i;
    for (i = 0; i < 3; i++) {
        D_0031D228[i] = D_003192B5[i];
    }
}

void func_001BE388(void) {
    SaveData *s = &D_003194D0;
    u8 *d = s->b3D5B;
    int i;

    for (i = 0; i < 17; i++) {
        *d++ = D_003192C3[i];
    }
}

typedef struct {
    u8 pad0[0x52];
    u8 item52[2];
    u8 pad54[0x7B - 0x54];
    u8 f7B;
    u8 f7C;
    u8 f7D;
    u8 pad7E[0x90 - 0x7E];
    s32 f90;
    s32 f94;
    u8 pad98[0x198 - 0x98];
    u8 f198;
} BtlChrSub200;

void MsSetSaveData(void) {
    int i;
    PartySlot *s;

    MsReturnParty();
    func_001BE348();
    func_001BE388();
    s = D_0031EA9C;
    for (i = 0; i < 18; i++, s++) {
        BtlChrSub200 *c = (BtlChrSub200 *)((u8 *)MsGetChr(i) + 0x200);
        int cnt;
        s->f2D = c->item52[0];
        s->f2E = c->item52[1];
        cnt = c->f198;
        if (c->f90 > 0 || cnt != 0) {
            s->v1C = c->f90;
        } else {
            s->v1C = 1;
        }
        s->v20 = c->f94;
        if (cnt != 0) {
            if (--cnt <= 0) {
                cnt = 0;
                s->v1C = s->v24;
                s->v20 = s->v28;
            }
        }
        s->b3D = cnt;
        s->v1C = MsCheckRange(s->v1C, 0, s->v24);
        s->v20 = MsCheckRange(s->v20, 0, s->v28);
        s->b38 = c->f7B;
        s->b39 = c->f7C;
        s->b3A = c->f7D;
    }
    for (i = 8; i < 18; i++) {
        MsSetSaveParam(i);
    }
}

s32 MsGetSaveBattleCount(void) {
    return D_0031D1E4;
}

void *MsGetSaveAbilityMap(void) {
    return D_0031B6BC;
}

void *func_001BE510(void) {
    return D_0031C9DC;
}

s32 MsGetGIL(void) {
    return D_0031D218;
}

void MsSetGIL(s32 gil) {
    if (gil < 0) {
        gil = 0;
    }
    if (gil > 999999999) {
        gil = 999999999;
    }
    D_0031D218 = gil;
}

int MsPayGIL(int cost) {
    int r = -1;
    int left = D_003194D0.f3D48 - cost;
    if (left >= 0) {
        D_003194D0.f3D48 = left;
        r = 0;
    }
    MsSetGIL(D_003194D0.f3D48);
    return r;
}

s32 func_001BE5A0(u8 id) {
    return D_003194D0.slot[id].f14;
}

s32 func_001BE5C0(int id) {
    return D_003194D0.slot[(u8)id].f18;
}

int MsGetNextAP(int a0) {
    u8 *a3 = MsGetExcelData(a0, D_00317358, 0);
    int lvl = D_003194D0.slot[a0].f3B + D_003194D0.slot[a0].b3C;
    if (lvl < 0x65) {
        int lvl2 = lvl * lvl;
        return ((lvl * a3[0x11] * lvl2) / 100) + ((lvl2 * a3[0x12]) / 10) + ((lvl + 1) * a3[0x13]);
    }
    return *(s32 *)(a3 + 0x14);
}

u32 func_001BE690(int a, int b) {
    u8 i = a;
    int add = MsCheckRange(b, 0, 999999999);
    u32 next;
    D_003194D0.slot[i].f14 = MsCheckRange(D_003194D0.slot[i].f14 + add, 0, 999999999);
    D_003194D0.slot[i].f18 = MsCheckRange(D_003194D0.slot[i].f18 + add, 0, 999999999);
    while (1) {
        next = MsGetNextAP(i);
        if ((u32)D_003194D0.slot[i].f18 >= next && (s32)next > 0 && D_003194D0.slot[i].f3B < 99) {
            D_003194D0.slot[i].f18 -= next;
            D_003194D0.slot[i].f3B = MsCheckRange(D_003194D0.slot[i].f3B + 1, 0, 99);
            continue;
        }
        break;
    }
    return next;
}

int func_001BE7B8(int id) {
    return D_003194D0.slot[(u8)id].f3B;
}

int func_001BE7D8(int a, int n) {
    u8 i = a;
    int v = D_003194D0.slot[i].f3B - n;

    if (v >= 0) {
        D_003194D0.slot[i].f3B = v;
        D_003194D0.slot[i].b3C = MsCheckRange(D_003194D0.slot[i].b3C + n, 0, 101);
        return 0;
    }
    return -1;
}

PartySlot *MsGetSavePlayerPtr(int id) {
    if ((u8)id < 0x12) {
        return &D_0031EA9C[(u8)id];
    }
    return 0;
}

void func_001BE878(void) {
    int i;
    D_003173F7 = 1;
    for (i = 0; i < 18; i++) {
        MsSetSaveParam(i);
    }
}

/* DEBT(NAME): views of the tables read by MsSetSaveParam, members named by offset */
typedef struct { u8 pad0[0x18]; u8 b18[0x12]; } SspRate; /* D_003172F0.p68 entry: growth rates (multiplier/divisor pairs) */
typedef struct { u16 h0; u16 h2; u8 b4[7]; } SspMin;     /* D_003172F0.p78 entry: minimum stats per battle-count rank */
typedef struct { u8 pad0[0x55]; u8 b55; u16 h56; u8 pad58[0xA]; u16 h62[3]; } SspAbil; /* D_003172F0.p74 entry (auto ability) */
typedef struct { s32 w0; s32 w4; s32 count; } SspMenu;   /* D_0031D1DC; count is D_0031D1E4 (MsGetSaveBattleCount) */

SphereGridBonuses *MsGetChrAbilityMap(int i, PartyStatBlock *out);

/* DEBT(FAKE): MsGetSaveMenu() is defined after MsSetSaveParam in this unit, so it cannot be inlined from there; the
 * original read the battle count through an inlined accessor of this shape (the %hi part of the address is kept in
 * a spilled register instead of being rematerialised). */
static inline void *MsGetSaveMenuInl(void) { return &D_0031D1DC; }

void MsSetSaveParam(int id)
{
    PartyStatBlock a;
    PartyStatBlock pct;
    PartyStatBlock st;
    PartySlot *p = &D_0031EA9C[id];
    int i = 0, j = 0, k = 0; /* DEBT(FAKE): dead initialisers; they only size the gcse hash table (spill slot order) */
    int max;

    for (i = 0; i < 14; i++) {
        a.values[i] = 0;
        pct.values[i] = 0;
    }
    if (id >= 8) {
        SspRate *e = MsGetExcelData(id, D_003172F0.p68, 0);
        int sum;
        int n;

        MsGetChrAbilityMap(1, &st);
        st.fields.maxHp = MsCheckRange(st.fields.maxHp, 0, 9999);
        st.fields.maxMp = MsCheckRange(st.fields.maxMp, 0, 999);
        st.fields.stats[0] = MsCheckRange(st.fields.stats[0], 1, 255);
        st.fields.stats[1] = MsCheckRange(st.fields.stats[1], 1, 255);
        st.fields.stats[2] = MsCheckRange(st.fields.stats[2], 1, 255);
        st.fields.stats[3] = MsCheckRange(st.fields.stats[3], 1, 255);
        st.fields.stats[4] = MsCheckRange(st.fields.stats[4], 1, 255);
        st.fields.stats[5] = MsCheckRange(st.fields.stats[5], 1, 255);
        st.fields.stats[6] = MsCheckRange(st.fields.stats[6], 0, 255);
        st.fields.stats[7] = MsCheckRange(st.fields.stats[7], 1, 255);
        sum = st.fields.stats[0] + st.fields.stats[1] + st.fields.stats[2] + st.fields.stats[3] + st.fields.stats[4] + st.fields.stats[6] + st.fields.stats[7] + st.fields.maxHp / 100 + st.fields.maxMp / 10;
        a.fields.maxHp = sum * e->b18[0] + st.fields.maxHp * e->b18[1] / 100;
        a.fields.maxMp = sum * e->b18[2] / 10 + st.fields.maxMp * e->b18[3] / 100;
        a.fields.stats[0] = sum / e->b18[4] + st.fields.stats[0] * e->b18[5] / 10;
        a.fields.stats[1] = sum / e->b18[6] + st.fields.stats[1] * e->b18[7] / 10;
        a.fields.stats[2] = sum / e->b18[8] + st.fields.stats[2] * e->b18[9] / 10;
        a.fields.stats[3] = sum / e->b18[10] + st.fields.stats[3] * e->b18[11] / 10;
        a.fields.stats[4] = sum / e->b18[12] + st.fields.stats[4] * e->b18[13] / 10;
        a.fields.stats[5] = st.fields.stats[5];
        a.fields.stats[6] = sum / e->b18[14] + st.fields.stats[6] * e->b18[15] / 10;
        a.fields.stats[7] = sum / e->b18[16] + st.fields.stats[7] * e->b18[17] / 10;
        n = (u32)((SspMenu *)MsGetSaveMenuInl())->count / 30;
        if (n > 0) {
            SspMin *q;

            if (n > 20) {
                n = 20;
            }
            q = MsGetExcelData((n - 1) * 10 + id - 8, D_003172F0.p78, 0);
            if (a.fields.maxHp < q->h0) a.fields.maxHp = q->h0;
            if (a.fields.maxMp < q->h2) a.fields.maxMp = q->h2;
            if (a.fields.stats[0] < q->b4[0]) a.fields.stats[0] = q->b4[0];
            if (a.fields.stats[1] < q->b4[1]) a.fields.stats[1] = q->b4[1];
            if (a.fields.stats[2] < q->b4[2]) a.fields.stats[2] = q->b4[2];
            if (a.fields.stats[3] < q->b4[3]) a.fields.stats[3] = q->b4[3];
            if (a.fields.stats[7] < q->b4[4]) a.fields.stats[7] = q->b4[4];
            if (a.fields.stats[6] < q->b4[5]) a.fields.stats[6] = q->b4[5];
            if (a.fields.stats[4] < q->b4[6]) a.fields.stats[4] = q->b4[6];
        }
        a.fields.maxHp += p->f04;
        a.fields.maxMp += p->f08;
        a.fields.stats[0] += p->f0C[0];
        a.fields.stats[1] += p->f0C[1];
        a.fields.stats[2] += p->f0C[2];
        a.fields.stats[3] += p->f0C[3];
        a.fields.stats[4] += p->f0C[4];
        a.fields.stats[5] += p->f0C[5];
        a.fields.stats[6] += p->f0C[6];
        a.fields.stats[7] += p->f0C[7];
    } else {
        SphereGridBonuses *w = MsGetChrAbilityMap(id, &a);

        if (w != 0) {
            for (i = 0; i < 6; i++) {
                p->h3E[i] |= w->commandBits[i];
            }
        }
    }
    if (id == 5) {
        for (i = 0x3041; i < 0x3054; i++) {
            if (MsGetSaveCommand(id, i) != 0) {
                MsSetSaveCommand(id, i + 0x37, 1);
            }
        }
    }
    {
        u16 *d = &p->h4A;

        for (k = 2; k >= 0; k--) {
            d[k] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        SaveEquipment *w = MsGetSaveWeapon(i == 0 ? p->f2D : p->f2E, 0);

        if (w != 0) {
            for (j = 0; j < 4; j++) {
                int ab = w->abilities[j];

                if (ab != 0 && ab != 0xFF) {
                    SspAbil *g = MsGetExcelData(ab & 0xFFF, D_003172F0.p74, 0);
                    int bits, v;

                    {
                        u16 *d = &p->h4A;

                        for (k = 0; k < 3; k++) {
                            d[k] |= g->h62[k];
                        }
                    }
                    bits = g->h56;
                    v = g->b55;
                    for (k = 0; k < 14; k++) {
                        if ((bits >> k) & 1) {
                            pct.values[k] += v;
                        }
                    }
                }
            }
        }
    }
    for (k = 0; k < 14; k++) {
        if (pct.values[k] != 0) {
            a.values[k] += a.values[k] * pct.values[k] / 100;
        }
    }
    ((BattleDamagePercent *)D_0031F988)[id].physicalBoost = pct.fields.physicalBoost;
    ((BattleDamagePercent *)D_0031F988)[id].magicBoost = pct.fields.magicBoost;
    ((BattleDamagePercent *)D_0031F988)[id].physicalReduction = pct.fields.physicalReduction;
    ((BattleDamagePercent *)D_0031F988)[id].magicReduction = pct.fields.magicReduction;
    max = 9999;
    if ((p->h4C >> 9) & 1) {
        max = 99999;
    }
    p->v24 = MsCheckRange(a.fields.maxHp, 0, max);
    max = 999;
    if ((p->h4C >> 10) & 1) {
        max = 9999;
    }
    p->v28 = MsCheckRange(a.fields.maxMp, 0, max);
    p->stats[0] = MsCheckRange(a.fields.stats[0], 1, 255);
    p->stats[1] = MsCheckRange(a.fields.stats[1], 1, 255);
    p->stats[2] = MsCheckRange(a.fields.stats[2], 1, 255);
    p->stats[3] = MsCheckRange(a.fields.stats[3], 1, 255);
    p->stats[4] = MsCheckRange(a.fields.stats[4], 1, 255);
    p->stats[5] = MsCheckRange(a.fields.stats[5], 1, 255);
    p->stats[6] = MsCheckRange(a.fields.stats[6], 0, 255);
    p->stats[7] = MsCheckRange(a.fields.stats[7], 1, 255);
    p->v1C = MsCheckRange(p->v1C, 0, p->v24);
    p->v20 = MsCheckRange(p->v20, 0, p->v28);
    if (MsGetSavePlyJoin(id) != 0 && ((p->h4E >> 1) & 1)) {
        D_003173F7 = 0;
    }
}


SphereGridBonuses *MsGetChrAbilityMap(int i, PartyStatBlock *out) {
    PartySlot *p = &D_0031EA9C[i];
    SphereGridBonuses *e = func_001E0378(i);
    s32 w20 = p->f04;
    s32 w24;
    u8 b0, b1, b2, b3, b4, b5, b6, b7;

    out->fields.maxHp = w20;
    w24 = p->f08;
    out->fields.maxMp = w24;
    b0 = p->f0C[0];
    out->fields.stats[0] = b0;
    b1 = p->f0C[1];
    out->fields.stats[1] = b1;
    b2 = p->f0C[2];
    out->fields.stats[2] = b2;
    b3 = p->f0C[3];
    out->fields.stats[3] = b3;
    b4 = p->f0C[4];
    out->fields.stats[4] = b4;
    b5 = p->f0C[5];
    out->fields.stats[5] = b5;
    b6 = p->f0C[6];
    out->fields.stats[6] = b6;
    b7 = p->f0C[7];
    out->fields.stats[7] = b7;
    if (e != 0) {
        out->fields.maxHp = e->hpUnits * 50 + w20;
        out->fields.maxMp = w24 + e->mpUnits * 5;
        out->fields.stats[0] = b0 + e->stats[0];
        out->fields.stats[1] = b1 + e->stats[1];
        out->fields.stats[2] = b2 + e->stats[2];
        out->fields.stats[3] = b3 + e->stats[3];
        out->fields.stats[4] = b4 + e->stats[4];
        out->fields.stats[5] = b5 + e->stats[5];
        out->fields.stats[6] = b6 + e->stats[6];
        out->fields.stats[7] = b7 + e->stats[7];
    }
    return e;
}

u8 MsSaveEncountCheck(void) {
    int i;
    D_003172F0.f107 = 1;
    for (i = 0; i < 0x12; i++) {
        if (MsGetSavePlyJoin(i) != 0 && ((D_0031EA9C[i].h4E >> 1) & 1)) {
            D_003172F0.f107 = 0;
        }
    }
    return D_003172F0.f107;
}

void MsInitParamData(void) {
    MsStructClear(D_0031F988, sizeof(D_0031F988));
}

int func_001BF360(int a) {
    TblEnt *e = MsGetExcelData(a, D_00317358, 0);

    return e->flags10 & 1;
}

int func_001BF390(int a) {
    TblEnt *e = MsGetExcelData(a, D_00317358, 0);

    return (e->flags10 >> 1) & 1;
}

int MsGetSaveChrSummon(int a) {
    TblEnt *e = MsGetExcelData(a, D_00317358, 0);

    return (e->flags10 >> 2) & 1;
}

void *MsGetSaveMenu(void) {
    return &D_0031D1DC;
}

void *func_001BF400(void) {
    return D_0031D1F8;
}

void *MsGetSaveEventFlag(void) {
    return D_0031D29C;
}

void *func_001BF420(void) {
    return D_0031D31C;
}

u8 *MsGetSaveInParty(int *n) {
    if (n != 0) {
        *n = 3;
    }
    return D_0031D228;
}

u8 *MsGetSaveOutParty(int *n) {
    if (n != 0) {
        *n = 0x11;
    }
    return D_0031D22B;
}

void func_001BF470(int id, int add) {
    PartySlot *p = MsGetSavePlayerPtr(id);
    p->v1C += add;
    p->v1C = MsCheckRange(p->v1C, 0, p->v24);
}

void func_001BF4C0(int id, int add) {
    PartySlot *p = MsGetSavePlayerPtr(id);
    p->v20 += add;
    p->v20 = MsCheckRange(p->v20, 0, p->v28);
}

int MsSetSaveCommand(int id, int cmd, int on) {
    if ((cmd >> 12) == 3) {
        int i;
        int inv;
        int m;
        if (cmd < 0x3060) {
            PartySlot *p;
            cmd &= 0xFFF;
            p = &D_0031EA9C[id];
            i = cmd / 16;
            cmd &= 15;
            inv = (1 << cmd) ^ 0xFFFF;
            m = 1 << cmd;
            if (!on) {
                m = 0;
            }
            p->h3E[i] = (p->h3E[i] & inv) | m;
        } else {
            SaveData *p;
            cmd -= 0x3060;
            cmd &= 0xFFF;
            p = &D_003194D0;
            i = cmd / 16;
            cmd &= 15;
            inv = (1 << cmd) ^ 0xFFFF;
            m = 1 << cmd;
            if (!on) {
                m = 0;
            }
            p->h3D6C[i] = (p->h3D6C[i] & inv) | m;
        }
        if (MsGetChrTop() != 0) {
            MsSetRamChrAbility(id, MsGetChr(id));
        }
        return 1;
    }
    return 0;
}

int MsGetSaveCommand(int id, int cmd) {
    int r = 0;
    if ((cmd >> 12) == 3) {
        int i;
        int m;
        if (cmd < 0x3060) {
            PartySlot *p;
            cmd &= 0xFFF;
            p = &D_0031EA9C[id];
            i = cmd / 16;
            cmd &= 15;
            m = 1 << cmd;
            if (p->h3E[i] & m) {
                r = 1;
            }
        } else {
            SaveData *p;
            cmd -= 0x3060;
            cmd &= 0xFFF;
            p = &D_003194D0;
            i = cmd / 16;
            cmd &= 15;
            m = 1 << cmd;
            if (p->h3D6C[i] & m) {
                r = 1;
            }
        }
    }
    return r;
}

typedef struct {
    u8 pad0[0x50];
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    u8 pad60[0x34];
} PartySlotInfo;

typedef struct {
    u8 pad0[0x55CC];
    PartySlotInfo slot[18];
} SaveDataInfoView;

extern SaveDataInfoView _sd_info_view __asm__("D_003194D0");

int MsSaveAddInfoData(int id, int kind) {
    register int ret __asm__("$4") = 0;

    if (id < 0x12 && (u8)D_00319405 != 2) {
        switch (kind) {
        case 0:
            ret = MsCheckRange(_sd_info_view.slot[id].f50 + 1, 0, 999999999);
            _sd_info_view.slot[id].f50 = ret;
            break;
        case 1:
            ret = MsCheckRange(_sd_info_view.slot[id].f54 + 1, 0, 999999999);
            _sd_info_view.slot[id].f54 = ret;
            break;
        case 2:
            ret = MsCheckRange(_sd_info_view.slot[id].f58 + 1, 0, 999999999);
            _sd_info_view.slot[id].f58 = ret;
            break;
        case 3:
            ret = MsCheckRange(_sd_info_view.slot[id].f5C + 1, 0, 999999999);
            _sd_info_view.slot[id].f5C = ret;
            break;
        }
    }
    return ret;
}

typedef struct {
    u16 a[6];
    u16 b[10];
} CmdMenuPanel;

int MsGetSaveCommandMenuPanel(int cmd) {
    int r = 0;
    if ((cmd >> 12) == 3) {
        CmdMenuPanel *p = func_001BF400();
        int i;
        int m;
        if (cmd < 0x3060) {
            cmd &= 0xFFF;
            i = cmd / 16;
            cmd &= 15;
            m = 1 << cmd;
            if (p->a[i] & m) {
                r = 1;
            }
        } else {
            cmd -= 0x3060;
            cmd &= 0xFFF;
            i = cmd / 16;
            cmd &= 15;
            m = 1 << cmd;
            if (i < 10) {
                if (p->b[i] & m) {
                    r = 1;
                }
            }
        }
    }
    return r;
}

int func_001BF888(int cmd, int enabled)
{
    int result = 0;
    if ((cmd >> 12) == 3) {
        CmdMenuPanel *p = func_001BF400();
        int i, clear;
        int mask;
        if (cmd < 0x3060) {
            cmd &= 0xfff;
            i = cmd / 16;
            cmd &= 15;
            mask = 1 << cmd;
            clear = mask ^ 0xffff;
            result = 0;
            if (enabled) result = mask;
            p->a[i] = (p->a[i] & clear) | result;
        } else {
            /* DEBT(FAKE): register pin plus empty asm barrier below keep mask and result in separate registers. */
            register int m2 __asm__("$4");
            cmd -= 0x3060;
            cmd &= 0xfff;
            i = cmd / 16;
            cmd &= 15;
            m2 = 1 << cmd;
            result = m2;
            /* DEBT(FAKE): empty asm barrier prevents folding the conditional zero into movn. */
            __asm__("" : "+r"(result));
            if (!enabled) result = 0;
            clear = m2 ^ 0xffff;
            if (i < 10) p->b[i] = (p->b[i] & clear) | result;
        }
    }
    return result;
}

