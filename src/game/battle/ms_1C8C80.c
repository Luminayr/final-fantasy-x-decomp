/* tu_195 0x1c8c80-0x1ccc10: low; ~Ms (config/tu_map.tsv) */
#define func_001CB7A0 _hdr_func_001CB7A0
#define MsInsertBtlCommand _hdr_MsInsertBtlCommand
#define MsInsertInputCue _hdr_MsInsertInputCue
#define MsInsertCommandCue _hdr_MsInsertCommandCue
#define MsGetChrCursorFlag _hdr_MsGetChrCursorFlag
#define MsGetChrDist _hdr_MsGetChrDist
#include "common.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_fx_ext.h"
#undef MsInsertCommandCue
#undef MsInsertInputCue
#undef MsInsertBtlCommand
#undef func_001CB7A0
#undef MsGetChrCursorFlag
#undef MsGetChrDist

void func_001C9920(void);
void func_001CA480(void);
void func_001CA9D8(void);
void func_001CB8A8(int v);
void MsBattleProcess(void);

int MsInsertInputCue(int id, int a, int b, int c, int d, int e);
int MsInsertCommandCue(int id, BattleCommand *e, int n, int a, int b, int c, int d);
int MsGetChrCursorFlag(int id);
int MsGetChrDist(int id);

extern const s8 _d_00576479 __asm__("D_00576479");
extern void MsBtlReadManage(void);
extern int func_0020D540(void);
extern int MsSEP3Dprocess(void);
extern void MsMenuCloseTitleWindow(int);
extern int MsResetNormalCalc(void);
extern int MsSEPtransProcess(void);
extern int func_001E5FF8(void);
extern int MsCheckChrHitMotionAll(void);
extern void TOControlBtlWindow(void);
extern void MsLimitTypeProcess(void);
extern int MsMessageCueProcess(void);
extern void MsNumberCalcProcess(void);
extern void func_001D25E0(void);
extern void MsMotionPosCheckAll(void);
extern void MsEffectStart(void);
extern int TkCheckSoftWareReset(void);
extern void opd_exit_from_ovl(void);
extern void MsNowMusicStop(void);
extern void MsCameraInit(void);
extern void MsBattleAllFree(void);
extern void MsEtEffectFree(void);
extern void MsBattleMemInit(void);
extern void MsEnvInit(void);
extern void MsBattleInit(void);
extern void func_001AD9C0(void);
extern void MsBattleExe(int, int, int, int);
extern void func_001540C0(int);
extern void func_002D8778(int);
extern void func_0020AE58(void);
extern void MsBtlGetTerm(void);
extern void MsSetSaveData(void);
extern void MsBattleFree(void);
extern int func_00148390(int, int, int, int);
extern int func_204B198(void);
extern int MsBattleLabelExe(int, int, int);
extern void MsEventEffectProcess(void);

void func_001C8C80(void)
{
    int pad;
    int dbg;

    MsBtlReadManage();
    dbg = _d_00576479;
    if (dbg == 1) {
        func_001CB8A8((s8)D_003172F0.f2C);
    }
    if (MsBattleGetStatus() != 0) {
        if (func_0020D540() != 0) {
            MsBattleProcess();
        }
        pad = TkGetControlerHist(0, 0, 0);
        D_003172F0.padButtons = pad;
        D_003172F0.f2131 = MsSEP3Dprocess();
        D_003172F0.f2030++;
        D_003172F0.hasPreviewCommand = 0;
        D_003172F0.f2010 = 0;
        D_003172F0.w2014 = 0;
        if (D_003172F0.f2100 != 0) {
            D_003172F0.f2100--;
        }
        if (D_003172F0.f2101 > 0) {
            D_003172F0.f2101--;
            if (D_003172F0.f2101 <= 0) {
                MsMenuCloseTitleWindow(0);
            }
        }
        if (D_003172F0.ending.bytes.checkPartyPosition != 0) {
            D_003172F0.ending.bytes.partyMoving = MsCheckPlyBtlPosAll();
            if (D_003172F0.ending.bytes.partyMoving == 0) {
                D_003172F0.ending.bytes.checkPartyPosition = 0;
                MsResetNormalCalc();
            }
        }
        MsSEPtransProcess();
        if (func_001C90C0() != 0 && D_003172F0.battlePhase == 1) {
            func_001CA248();
        }
        func_001CA480();
        func_001CA998();
        func_001E5FF8();
        D_003172F0.f211A = MsCheckChrHitMotionAll();
        if (D_003172F0.phaseDelay != 0) {
            D_003172F0.phaseDelay--;
        }
        if (D_003172F0.endDelay != 0) {
            D_003172F0.endDelay--;
        }
        if (func_001C90C0() != 0) {
            if (D_003172F0.phaseDelay == 0) {
                func_001C9920();
            }
            if (D_003172F0.battlePhase == 1) {
                func_001CA9D8();
            }
        }
        TOControlBtlWindow();
        func_001CAD60();
        MsLimitTypeProcess();
        MsMessageCueProcess();
        MsNumberCalcProcess();
        func_001D25E0();
        MsMotionPosCheckAll();
        MsEffectStart();
        if (TkCheckSoftWareReset() != 0 && func_001C9138() != 0) {
            D_003172F0.battleResult = 6;
        }
        if (_d_00576479 == 1) {
            if ((pad & 0x800) && func_001C9138() != 0) {
                volatile GameState *gm = &D_003172F0;
                int v5 = 5;
                gm->battleResult = v5;
                gm->battlePhase = 1;
            }
            if (D_003172F0.battlePhase == 1 && (pad & 0x4F) == 0x4F) {
                opd_exit_from_ovl();
                MsNowMusicStop();
                MsCameraInit();
                if (pad & 0x20) {
                    MsBattleAllFree();
                    MsEtEffectFree();
                    MsBattleMemInit();
                    MsEnvInit();
                    MsBattleInit();
                    func_001AD9C0();
                }
                MsBattleExe(0, (s16)D_003172F0.h1986, D_003172F0.f1988, D_003172F0.f1989);
                return;
            }
        }
        if (D_003172F0.battlePhase == 0x21 || D_003172F0.battleResult == 5 || D_003172F0.battleResult == 6) {
            func_001540C0(2);
            func_002D8778(0);
            Sg_SetKeepFps(D_003172F0.savedKeepFps);
            func_0020AE58();
            func_0013A278();
            MsBtlGetTerm();
            if (D_003172F0.f4A == 0) {
                MsSetSaveData();
            }
            MsBattleFree();
            func_00148390(D_003172F0.f104, ((D_003172F0.currentField->id) << 16) | D_003172F0.currentMember->sceneId, D_003172F0.f1984, D_003172F0.battleResult);
            D_003172F0.f104 = 0;
        }
        D_003172F0.previousPadButtons = D_003172F0.padButtons;
    } else {
        if (dbg == 1 && FFXIsDebug() != 0 && (TkGetControlerHist(0, 0, 0) & 0x4F) == 0x4F) {
            func_0020AE58();
            MsBattleLabelExe(func_204B198(), 0, 0);
        }
        if (D_003172F0.f12 != 0) {
            MsBattleExe(0, (s16)D_003172F0.h1986, D_003172F0.f1988, D_003172F0.f1989);
        }
    }
    MsEventEffectProcess();
}

s32 func_001C90C0(void) {
    if ((D_003172F0.f2100 != 0) || (D_003172F0.f211A != 0) || (D_003172F0.f2114 >= 0) || (D_003172F0.messages.count != 0) || (D_003172F0.f14 != 0)) {
        return 0;
    }
    if (D_003172F0.pendingOverdriveUnlocks != 0) {
        return 0;
    }
    return (D_003172F0.effects.packed & BATTLE_STONE_BUSY_MASK) ? 0 : -1;
}

int func_001C9138(void) {
    int r = 0;
    if (MsBtlReadCueLevel() == 0 && MsSEPtransAmount() == 0 && msVoiceCheckStanby(1) == 0 && D_003172F0.battlePhase == 1 && MsEffectCheck() == 0 && D_003172F0.f1754 == 0 && D_003172F0.f2106 == 0) {
        if (MsStoneEffectCheck() == 0) {
            r = -1;
        }
    }
    return r;
}

int MsCheckPlyBtlPosAll(void) {
    int r = 1;
    int i;
    if (MsBtlReadCueLevel() == 0) {
        r = 0;
        for (i = 0; i < 18; i++) {
            if (MsGetChr(i)->f1C8 == 0) {
                continue;
            }
            D_003172F0.f2004 |= 1 << i;
            r = 1;
            break;
        }
    }
    return r;
}

int func_001C9278(void) {
    int r = 0;
    int i = 0;
    while (i < 0x1F) {
        if (MsGetChr(i)->f1C8 != 0) {
            D_003172F0.effects.bytes.actorId = i;
            r = 1;
            D_003172F0.effects.bytes.effectId = 0xFE;
            break;
        }
        i++;
    }
    return r;
}

int MsCheckChrMotionAll(int mode) {
    int r = 0;
    int i;
    for (i = 0; i < 18; i++) {
        BtlChr *c = MsGetChr(i);
        if (c->fF2 == 0 && (c->fF6 == 0 || mode != 2)) {
            continue;
        }
        if (mode != 0) {
            D_003172F0.f2004 |= 1 << i;
        }
        r = 1;
        break;
    }
    return r;
}

void MsSetBtlTarget(int a, int b) {
    GameState *g = &D_003172F0;
    g->f1FF8 = b;
    if (g->f1FFC != b) {
        if (g->commandQueue.count == 0 || g->f210E != 0) {
            MsSetTargetDir(a, b);
            MsSetHeadTarget(a, b);
            MsAtelRequestCamera(0, a, 0x19, 0xFFFF, 1, 1, 0, 0);
            g->f1FFC = g->f1FF8;
        }
    }
}

void MsResetBtlTarget(int a) {
    if (D_003172F0.commandQueue.count == 0) {
        MsSetHeadTarget(a, 0);
        MsAtelRequestCamera(0, a, 0x84, 0xFFFF, 0, 1, 0, 0);
    }
    *(u32 *)&D_003172F0.f1FFC = 0xFFFFFFFF;
}

void func_001C94C0(BattleCommand *e) {
    D_003172F0.hasPreviewCommand = 1;
    D_003172F0.previewCommand = *e;
}

int MsSetBtlCommand(BattleCommand *p, int a, int b) {
    int r = -1;
    D_003172F0.ending.bytes.f2127 = 0;
    if (p != 0) {
        int id = p->id;
        BtlChr *c = MsGetChr(id);
        D_003172F0.commandGil = a;
        if (MsBtlChrNumCheck(id) != 0 && (u32)b < 2) {
            if (MsRegistCommandCue(id, p, 0, 0, b) != 0) {
                return 0;
            }
            MsDeleteInputCue(id, c->fAA4, 0, 0);
        }
    }
    return r;
}

int MsInsertBtlCommand(BattleCommand *e, int a, int b, int c) {
    if (e != 0) {
        int id = e->id;
        BtlChr *chr = MsGetChr(id);
        if (MsBtlChrNumCheck(id) != 0 && (u32)b < 2) {
            if (MsInsertInputCue(id, a, 0, b, c, 1) != 0) {
                if (MsInsertCommandCue(id, e, 0, a, b, 0, c) != 0) {
                    return 0;
                }
                MsDeleteInputCue(id, chr->fAA4, 0, 0);
            }
        }
    }
    return -1;
}


int MsGetEndBattleStatus(int unused) {
    int status = 0;
    int alive = 0;
    int active = 0;
    int i;

    for (i = 0; i < 7; i++) {
        u8 id = D_003192B5[i];
        if (id != 0xFF) {
            BtlChr *c = MsGetChr(id);
            if (c->fA92 != 0 && c->fA93 != 0 && c->params.currentHp > 0 && (c->condition.packed & BATTLE_DEATH_OR_STONE_MASK) == 0) {
                alive++;
                if (c->participation.bytes.active != 0) {
                    active++;
                }
            }
        }
    }
    if (alive == 0) {
        status = 1;
    } else if (active == 0) {
        status = 3;
    } else {
        int allDead = 1;
        for (i = 0; i < 8; i++) {
            BtlChr *m = MsGetMon(i);
            if (m->participation.bytes.active != 0 && m->fA92 != 0 && (m->condition.packed & BATTLE_DEATH_OR_STONE_MASK) == 0) {
                allDead = 0;
            }
        }
        if (allDead != 0) {
            status = (D_003172F0.defeatedMonsters != 0) ? 2 : 4;
        }
    }
    if ((u8)D_003172F0.ending.bytes.result != 0) {
        status = (u8)D_003172F0.ending.bytes.result;
    }
    return status;
}

void func_001C98B8(void) {
    int i;
    for (i = 0; i < 31; i++) {
        msSetEndDir(MsGetChr(i));
    }
}

void msSetEndDir(BtlChr *c) {
    c->f15C = c->f1D4[(s8)c->f1D1] + 3.1415927f;
}

extern void MsSetPartyRelifeTime(void);
extern int MsDeathYoujinbou(int);
extern int MsInsertChrCommand(int, int, int);
extern void MsReturnSummon(int);
extern void MsCommandReturnChrStatusAll(int);
extern int func_002D6730(void);
extern int SndGetStreamState(void);
extern int SndIsReadShoutVoiceStatus(void);
extern int MsSystemMessageCheck(void);
extern s32 MsAtelRequestSystemCheckExe(int, int, Actor *, int *);
extern void TOAllCloseMessageWindow(void);
extern int AtelGetPlayStatusFanfare(void);
extern int AtelGetPlayStatusGameOver(void);
extern int SndGetNowPlayMusic(void);
extern void MsMusicReadStart(int);
extern int MsMusicSync(int);
extern void MsEffectSepClearAll(void);
extern int AtelGetStatusWinFadeOut(void);
extern s32 MsLimitTypeWinCheck(void);
extern int op_et_battle_genko_counter_get(void);
extern int MsSEP3DfadeOutAll(int);
extern int MsEventEffectRead(int);
extern int MsEventEffectStart(int);
extern void func_00117E18(int);
extern void func_00139E98(int, int);
extern void func_001CEAD8(int);

void func_001C9920(void)
{
    register int st __asm__("$17") = D_003172F0.battlePhase; /* DEBT(REG): dispatch the phase switch through s1. */
    switch (st) {
    case 1:
        if (MsGetEndBattleStatus(0) != 0) {
            D_003172F0.battlePhase = 2;
        }
        break;
    case 2:
        if (D_003172F0.commandQueue.count == 0 && D_003172F0.f2105 == 0) {
            int st2 = MsGetEndBattleStatus(0);
            int f2118 = D_003172F0.f2118;
            if (f2118 != 0 && D_003172F0.f2141 == 0 && (st2 == 1 || st2 == 3)) {
                register int m __asm__("$17") = MsCheckMegas(f2118); /* DEBT(REG): reuse s1 for the summon ID across the recovery calls. */
                BtlChr *c = MsGetChr(m);
                MsSetPartyRelifeTime();
                MsDeathYoujinbou(m);
                {
                    if (c->params.deathMode == 1) {
                        MsInsertChrCommand(m, c->deathSourceId, 2);
                    } else {
                        MsReturnSummon(0);
                        MsCommandReturnChrStatusAll(0);
                    }
                }
                D_003172F0.battlePhase = 1;
            } else if (st2 != 0) {
                D_003172F0.battlePhase = 0x17;
            } else {
                D_003172F0.battlePhase = 1;
            }
        }
        if (D_003172F0.battlePhase != 0x17) {
            break;
        }
    case 0x17:
        if (func_002D6730() != 0 || SndGetStreamState() != 0 || SndIsReadShoutVoiceStatus() != 0 || MsSystemMessageCheck() != 0) {
            break;
        }
        {
            int end_st = MsGetEndBattleStatus(0);
            D_003172F0.battlePhase = 0x18;
            D_003172F0.ending.bytes.result = end_st;
        }
        MsAtelRequestSystemCheckExe(4, 1, 0, 0);
    case 0x18: {
        GameState *g = &D_003172F0;
        if (g->f14 != 0 || func_002D6730() != 0 || SndGetStreamState() != 0 || SndIsReadShoutVoiceStatus() != 0 || MsSystemMessageCheck() != 0) {
            break;
        }
        TOAllCloseMessageWindow();
        {
            int wait = 0;
            register int next __asm__("$17") = 0x1B; /* DEBT(REG): keep the next battle phase in s1 across the status checks. */
            int fade;
            register int bgm __asm__("$3"); /* DEBT(REG): hold the selected music ID in v1 until the shared store. */
            switch (g->ending.bytes.result) {
            case 2: {
                int ff = AtelGetPlayStatusFanfare();
                if (ff == 1) {
                    fade = 0xC;
                    bgm = 0x8A;
                    __asm__("" : "+r"(fade), "+r"(bgm)); /* DEBT(ORDER): load both fanfare constants before setting the flag. */
                    g->ending.bytes.fanfare = ff;
                    __asm__("" : : "m"(g->ending.bytes.fanfare)); /* DEBT(ORDER): store the fanfare flag before loading the wait interval. */
                    wait = 0xA;
                    goto set_bgm; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                break;
            }
            case 1:
                if (AtelGetPlayStatusGameOver() != 0) {
                    fade = 0x14;
                    bgm = 0x8C;
                    __asm__("" : "+r"(fade), "+r"(bgm)); /* DEBT(ORDER): load both game over constants before setting the flag. */
                    g->ending.bytes.gameOver = 1;
                    wait = 0x1E;
                set_bgm:
                    g->musicFadeFrames = fade;
                    next = 0x19;
                    __asm__("" : "+r"(bgm) : "m"(g->musicFadeFrames), "r"(next)); /* DEBT(ORDER): set the fade duration and next phase before storing the music ID. */
                    g->endMusic = bgm;
                }
                break;
            case 4:
                wait = 0x1E;
                break;
            }
            D_003172F0.phaseDelay = wait;
            __asm__("" : : "m"(D_003172F0.phaseDelay)); /* DEBT(ORDER): store the delay before switching phases. */
            D_003172F0.battlePhase = next;
        }
        break;
    }
    case 0x19:
        D_003172F0.battlePhase = 0x1A;
        D_003172F0.phaseDelay = D_003172F0.musicFadeFrames;
        SndMusicVolumeFadeOut(SndGetNowPlayMusic(), D_003172F0.musicFadeFrames);
        return;
    case 0x1A: {
        int _z = 0;
        if (_z) {
            ((void (*)(int, int, int, int, int, int, int, int, int))0)(0, 0, 0, 0, 0, 0, 0, 0, 0);
        }
        D_003172F0.phaseDelay = 0xA;
        MsMusicReadStart(D_003172F0.endMusic);
        D_003172F0.battlePhase = 0x1B;
        break;
    }
    case 0x1C:
        if (MsMusicSync(D_003172F0.endMusic) != 0) {
            D_003172F0.battlePhase = 0x1D;
        }
        break;
    case 0x1B: {
        int busy = 0;
        int i;
        for (i = 0; i < 31; i++) {
            BtlChr *c = MsGetChr(i);
            if (func_001CA948(i, c) != 0) {
                MsSetMotion(i, 0, 0, 0, 1, 0, 0);
            }
            if (c->condition.bytes.stone == 0 && c->f15 != 0) {
                if (c->f1C8 != 0 || c->directionFramesLeft != 0 || c->fD5 != 0 || (c->fDC != 0 && c->fDD != 0)) {
                    D_003172F0.effects.bytes.actorId = i;
                    busy = 1;
                    D_003172F0.effects.bytes.effectId = 0xFD;
                    break;
                }
            }
        }
        if (busy != 0) {
            break;
        }
        if ((D_003172F0.ending.packed & BATTLE_END_MUSIC_MASK) != 0) {
            D_003172F0.battlePhase = 0x1C;
            break;
        }
        D_003172F0.battlePhase = 0x1D;
    }
    case 0x1D: {
        int sys = -1;
        int cam = -1;
        int wait1 = 0;
        int wait2 = 0xA;
        D_003172F0.battlePhase = 0x1E;
        D_003172F0.battleResult = D_003172F0.ending.bytes.result;
        func_001C98B8();
        MsEffectSepClearAll();
        switch ((s8)(D_003172F0.battleResult - 1)) {
        case 0:
            wait2 = 0x2D;
            wait1 = 0x3C;
            sys = 1;
            cam = 0x43;
            break;
        case 1:
            sys = 0;
            wait1 = 0x58;
            cam = 0x42;
            break;
        case 2:
        case 4:
            sys = 2;
            cam = 0x44;
            break;
        case 3:
            sys = 3;
            cam = 0x45;
            break;
        }
        if (sys >= 0) {
            MsAtelRequestSystemCheckExe(sys, 1, 0, 0);
        }
        if (AtelGetStatusWinFadeOut() == 0 && D_003172F0.ending.bytes.gameOver == 0) {
            D_003172F0.ending.bytes.waitForEffects = 1;
            if (D_003172F0.battleResult != 2 || D_003172F0.ending.bytes.fanfare == 0) {
                wait1 = 0;
            }
        } else {
            if (cam >= 0) {
                MsAtelRequestCamera(0, 0xFF, cam, 0xFFFF, 1, 1, 0, 0);
            }
        }
        D_003172F0.endDelay = wait1;
        D_003172F0.ending.bytes.fadeFrames = wait2;
        D_003172F0.phaseDelay = 0;
        MsLimitTypeWinCheck();
        {
            int f24 = D_003172F0.ending.bytes.gameOver;
            if (f24 != 0 && D_003172F0.f30 == 0) {
                int p1 = 1;
                int m1;
                m1 = -1;
                __asm__("" : "+r"(m1) : "r"(p1)); /* DEBT(ORDER): prepare the input mask and game over state together. */
                D_003172F0.previousPadButtons = m1;
                __asm__("" : : "m"(D_003172F0.previousPadButtons)); /* DEBT(ORDER): write the previous input mask before the game over state. */
                D_003172F0.gameOverPhase = p1;
            }
        }
    }
    case 0x1E:
        if (D_003172F0.ending.bytes.waitForEffects != 0) {
            int i;
            for (i = 0; i < 31; i++) {
                register BtlChr *c __asm__("$16") = MsGetChr(i); /* DEBT(REG): retain the effect owner in s0 across the scan. */
                __asm__("" : "+r"(c)); /* DEBT(ORDER): move the returned character before testing effect flags. */
                if (c->fF2 != 0 || c->fF6 != 0) {
                    break;
                }
            }
            if (i >= 31 && op_et_battle_genko_counter_get() == 0) {
                D_003172F0.ending.bytes.waitForEffects = 0;
            }
        }
        if (D_003172F0.battleResult == 2 && D_003172F0.ending.bytes.fanfare != 0) {
            int i;
            for (i = 0; i < 18; i++) {
                register BtlChr *c __asm__("$16") = MsGetChr(i); /* DEBT(REG): retain the character in s0 across the motion call. */
                __asm__("" : "+r"(c)); /* DEBT(ORDER): move the returned character before testing motion flags. */
                if (c->participation.bytes.active != 0 && c->fA92 != 0 && c->fFB != 0 && c->victoryMotionStarted == 0 && c->condition.bytes.stone == 0 && c->params.statusTurns[BTL_SLEEP] == 0 && c->condition.bytes.death == 0) {
                    c->victoryMotionStarted = 1;
                    MsSetMotion(i, 0x2D, 0, 0, 1, 0, 0);
                }
            }
        }
        if (D_003172F0.endDelay == 0) {
            D_003172F0.f2132 = 1;
            MsSEP3DfadeOutAll(0xA);
        }
        if (D_003172F0.gameOverPhase != 0) {
            switch (MsEventEffectGetStat()) {
            case 0:
                if (D_003172F0.f14 == 0 && SndGetStreamState() == 0 && MsStoneEffectCheck() == 0 && MsSystemMessageCheck() == 0) {
                    int id = D_003172F0.gameOverEffect;
                    if (D_003172F0.forceEffectZero != 0) {
                        id = 0;
                    }
                    MsEventEffectRead(id);
                }
                break;
            case 3: {
                int v;
                MsEventEffectStart(0);
                v = 0x3C;
                D_003172F0.endDelay = v;
                break;
            }
            case 5: {
                int pad = D_003172F0.padButtons;
                if (D_003172F0.endDelay != 0) {
                    return;
                }
                if (D_003172F0.previousPadButtons == 0 && (pad & 0xF0) != 0) {
                    D_003172F0.gameOverPhase = -1;
                }
                break;
            }
            }
        }
        if (D_003172F0.endDelay != 0 || D_003172F0.gameOverPhase > 0 || D_003172F0.ending.bytes.waitForEffects != 0 || D_003172F0.f14 != 0 || D_003172F0.pendingOverdriveUnlocks != 0 ||
            SndGetStreamState() != 0 || MsSystemMessageCheck() != 0 || MsStoneEffectCheck() != 0) {
            break;
        }
        if (AtelGetStatusWinFadeOut() != 0 || D_003172F0.ending.bytes.gameOver != 0) {
            D_003172F0.battlePhase = 0x1F;
            D_003172F0.endDelay = D_003172F0.ending.bytes.fadeFrames;
            func_00117E18(D_003172F0.ending.bytes.fadeFrames);
            if (D_003172F0.ending.bytes.gameOver != 0) {
                func_00139E98(D_003172F0.ending.bytes.fadeFrames, 0);
                SndMusicVolumeFadeOut(SndGetNowPlayMusic(), D_003172F0.ending.bytes.fadeFrames);
            }
        } else {
            D_003172F0.battlePhase = 0x1F;
        }
    case 0x1F:
        if (D_003172F0.endDelay != 0 || D_003172F0.f2131 != 0 || SndGetStreamState() != 0 || MsSystemMessageCheck() != 0) {
            break;
        }
        if (D_003172F0.gameOverPhase != 0) {
            func_001CEAD8(D_003172F0.gameOverEffect);
            D_003172F0.battlePhase = 0x20;
        } else {
            D_003172F0.battlePhase = 0x21;
        }
        break;
    case 0x20:
        if (MsEventEffectGetStat() == 0) {
            D_003172F0.battlePhase = 0x21;
        }
        break;
    }
}

u8 *MsOrderCalc(int *n);
int MsRegistInputCue(int id, int a, int b, int c);
int MsLimitTypeTurnCheck(int id, BtlChr *c);

int func_001CA248(void) {
    int count;
    u8 *order;
    int i;

    if ((s8)D_003172F0.pad11[0] != 0 || D_003172F0.commandQueue.inputCount != 0) {
        return 0;
    }
    MsOrderInit();
    for (i = 0; i < 31; i++) {
        register BtlChr *c __asm__("$4") = MsGetChr(i);
        __asm__ volatile("" : "+r"(c));
        if (c->fAA6 == 0 && c->participation.bytes.active != 0 && c->condition.bytes.death == 0 && !((c->params.statusFlags >> 2) & 1) && c->params.f31C == 0 && c->fA96 != 0) {
            MsOrderRegist(i);
        }
    }
    order = MsOrderCalc(&count);
    if (count > 0) {
        if (MsRegistInputCue(*order, 0, 1, 0) != 0) {
            BtlChr *c = MsGetChr(*order);
            MsLimitTypeTurnCheck(*order, c);
        }
    } else {
        D_003172F0.commandQueue.ctbTicks++;
        if ((s8)D_003172F0.commandQueue.ctbTicks >= (s8)D_003172F0.commandQueue.ctbInterval) {
            D_003172F0.commandQueue.ctbTicks = 0;
            for (i = 0; i < 31; i++) {
                BtlChr *c = MsGetChr(i);
                if (c->fAA6 == 0 && c->participation.bytes.active != 0 && c->condition.bytes.death == 0 && !((c->params.statusFlags >> 2) & 1)) {
                    int next_ctb;
                    if (c->params.f392 < 0xFF) {
                        c->params.f392++;
                    }
                    next_ctb = c->params.f31C;
                    next_ctb = next_ctb - 1;
                    if (next_ctb <= 0) {
                        next_ctb = 0;
                        c->fAA8 = 3;
                        if (c->fA96 == 0) {
                            next_ctb = c->params.f31D;
                        }
                    } else if (D_003172F0.forceCtbOne != 0) {
                        next_ctb = 1;
                    }
                    c->params.f31C = next_ctb;
                }
            }
        }
    }
    return -1;
}

int func_001CA438(BtlChr *c) {
    int r = 0;
    int v;
    if (D_003172F0.f2103 == 0 && c->fAD3 == 0 && D_003172F0.f2028 == 0) {
        v = 1;
        r = 1;
    } else {
        v = 5;
    }
    c->fAB0 = v;
    return r;
}

extern int func_001C5E90(int, int, int);
extern void MsPoisonProcess(int, BtlChr *);
extern void MsEffectFree(int);
extern void MsEffectCameraCall(int, int);
extern void MsEffectCameraEnd(int);
extern void MsScreenFocusResetAll(void);
extern void MsSetChrPosAfterSummon(int, int, int);
extern void MsReturnSummon(int);
extern void MsSetEscapeFlag(int, BtlChr *, int);
extern void MsSetEscapeFlagAll(int);
extern void MsBtlChrFree(int, int);
extern void MsMusicVolume(int, int);
extern int func_001CFBC8(int);
extern void MsCommandReturnChrStatusAll(int);
extern void MsBattleSpecialCameraFree(void);
extern void MsResetAfterImage(BtlChr *);
extern void func_001B7498(int, int);


void func_001CA480(void)
{
    int i;

    if (MsBtlReadCueLevel() != 0 || MsSEPtransAmount() != 0) {
        return;
    }
    for (i = 0; i < 31; i++) {
        BtlChr *c = MsGetChr(i);
        int done;
        int ret_sum;
        BattleCommand *cmd;

        if (c->fAB0 == 0 || c->fAB0 == 4) {
            continue;
        }
        if (c->fAB0 == 5) {
            func_001CA438(c);
        } else if ((s8)c->fAB2 == 0) {
            if (c->effectState == 0 || c->effectState == 6) {
                if (D_003172F0.f2101 > 0 && D_003172F0.f2102 - 0x14 < D_003172F0.f2101) {
                    continue;
                }
                if (D_003172F0.f2144 != 0) {
                    if (func_001CB808() != 0) {
                        continue;
                    }
                    D_003172F0.f2144 = 0;
                }
                if (i == D_003172F0.f2114 && ((c->fA80 >> i) & 1) && D_003172F0.f2103 != 0) {
                    continue;
                }
                while (func_001C5E90(i, -5, 0x400) != 0) {
                }
                cmd = MsGetChrCommand2(i);
                if (cmd->actionIndex + 1 >= cmd->actionCount) {
                    MsPoisonProcess(i, c);
                }
                func_001CA438(c);
            }
        }
        if (c->fAB0 != 1) {
            continue;
        }
        done = 1;
        ret_sum = 0;
        MsEffectFree(i);
        MsMenuCloseTitleWindow(0);
        MsStructClear(&c->f3EC, sizeof(c->f3EC));
        cmd = MsGetChrCommand2(i);
        if (cmd != 0) {
            cmd->actionIndex++;
            if (cmd->actionIndex < cmd->actionCount) {
                done = 0;
                c->fAB0 = 4;
                cmd->f4 = 0;
            }
        }
        MsEffectCameraCall(-1, 0);
        MsEffectCameraEnd(1);
        if (D_003172F0.f57 == 0) {
            MsScreenFocusResetAll();
        }
        switch ((s8)(c->fAAA - 1)) {
        case 0:
            D_003172F0.f2140 = 0;
            MsSetChrPosAfterSummon(D_003172F0.f2119, D_003172F0.f2118, 1);
            MsSetVoiceCheck(D_003172F0.f2118, 0xC, 1, 0, 0);
            break;
        case 1:
            ret_sum = 1;
            MsReturnSummon(0);
            break;
        case 2:
            MsReturnSummon(1);
            break;
        case 3:
            MsSetEscapeFlag(i, c, 1);
            break;
        case 4:
            MsSetEscapeFlagAll(1);
            break;
        case 5:
            MsBtlChrFree(i, 0xC);
            break;
        case 6:
            D_003172F0.ending.bytes.checkPartyPosition = 1;
            break;
        }
        if (D_003172F0.musicLowered != 0) {
            D_003172F0.musicLowered = 0;
            MsMusicVolume(0x7F, 0x1E);
        }
        D_003172F0.f200C = 0xFF;
        D_003172F0.f2004 = 0;
        D_003172F0.effects.bytes.f213F = 0;
        D_003172F0.f212A = 0;
        D_003172F0.f210E = 0;
        D_003172F0.suppressInputCue = 0;
        D_003172F0.effects.bytes.stoneEnabled = 1;
        D_003172F0.f197C = 0;
        D_003172F0.f1980 = 0;
        func_001CFBC8(i);
        MsCommandReturnChrStatusAll(-1);
        MsBattleSpecialCameraFree();
        MsResetAfterImage(c);
        c->fACF = 1;
        c->fADA = -1;
        c->fAAA = 0;
        c->fC1E = 0;
        c->fAA9 = 0;
        if (c->flags & 0x10000) {
            func_001B7498(i, 1);
        }
        if (done != 0) {
            c->fAB0 = 0;
            c->params.doublecast = 0;
            D_003172F0.doublecastActions = 0;
            c->f110 = 0;
            MsDeleteCommandCue(i, c->fAA5, 0);
            MsSetChrWeak(i, -1);
        }
        if (func_001CA948(i, c) != 0) {
            MsSetMotion(i, 0, 0, 0, 1, 0, 0);
        }
        Sg_Blur(0);
        {
            register int f1753 __asm__("$3") = D_003172F0.f1753;
            if (f1753 != 0 && (MsGetEndBattleStatus(0) == 0 || D_003172F0.commandQueue.inputCount != 0 || ret_sum != 0 || D_003172F0.f2143 != 0)) {
                D_003172F0.f2030 = 0;
                D_003172F0.f1753 = 0;
                if (D_003172F0.commandQueue.count == 0 || D_003172F0.f2143 != 0) {
                    MsAtelRequestCamera(0, i, 0x1C, 0xFFFF, 1, 1, 0, 0);
                } else {
                    D_003172F0.pendingCameraRequest = 1;
                }
            }
        }
        D_003172F0.f2143 = 0;
    }
}

int func_001CA948(int id, BtlChr *c) {
    if (c->fDC != 0 && c->fAA7 == 0 && c->f1C8 == 0 && c->fF2 == 0 && c->fDD != 0 && D_00319404 != id) {
        return 1;
    }
    return 0;
}

void func_001CA998(void) {
    int i;
    for (i = 0; i < 31; i++) {
        MsSetDeath(i, 1);
    }
}

extern char D_0056E780[];
extern int func_001DB3B8(BtlChr *);
extern int MsCheckStatusBeforeAction(int, BtlChr *);
extern int MsGetRamChrSummon(int);
extern void TOSetBtlActiveChr(int);


void func_001CA9D8(void)
{
    BattleCommand ent;

    if (D_003172F0.suppressInputCue != 0) {
        return;
    }
    while (1) {
        GsEnt8 *cue = MsGetInputCue();
        int id;
        BtlChr *c;
        int st;
        int need_menu;

        if (cue == 0 || cue->f3 != 0) {
            break;
        }
        id = cue->id;
        if (MsBtlChrNumCheck(id) != 0) {
            c = MsGetChr(id);
            st = func_001DB3B8(c);
            if (st == 2) {
                if (D_003172F0.commandQueue.count != 0) {
                    break;
                }
            } else if (st == 1) {
                if (D_003172F0.f2103 != 0) {
                    break;
                }
            }
            MsCheckStatusBeforeAction(id, c);
            cue = MsGetInputCue();
            if (cue == 0 || cue->f3 != 0) {
                break;
            }
            if (c->condition.bytes.death == 0 && MsGetEndBattleStatus(0) == 0) {
                D_003172F0.commandGil = 0;
                D_003172F0.f2020 = 0;
                D_003172F0.f1FFC = 0;
                D_003172F0.f210F = id;
                D_003172F0.h2078 = 0;
                if (D_003172F0.commandQueue.count == 0) {
                    MsAtelRequestCamera(0, id, 0x3E, 0xFFFF, 0, 1, 0, 0);
                }
                if (c->inputActionRequested == 0) {
                    c->inputActionRequested = 1;
                    MsActionRequest(id, 0xFF, 1, 0, 2, 0);
                    if (MsGetRamChrSummon(id) != 0) {
                        MsActionRequest(id, 0xFF, 0xC, 1, 2, 0);
                    }
                }
                if (D_003172F0.f14 != 0) {
                    break;
                }
                cue->f3 = 1;
                c->fAA4 = 0;
                c->inputActionRequested = 0;
                need_menu = 1;
                if (MsSetDeathSentence(id, c, &ent, cue->sub) != 0) {
                    need_menu = 0;
                } else if (c->params.statusTurns[BTL_SLEEP] != 0) {
                    ent.id = id;
                    ent.actionCount = 0;
                    MsSetBtlCommand(&ent, 0, cue->sub);
                    need_menu = 0;
                } else if ((c->params.statusFlags >> 10) & 1) {
                    if (MsSetProvokingCommand(id, c, &ent, cue->sub) != 0) {
                        need_menu = 0;
                    }
                } else if ((c->params.statusFlags >> 9) & 1) {
                    MsSetBerserkCommand(id, c, &ent, cue->sub, 0);
                    need_menu = 0;
                } else if ((c->params.statusFlags >> 8) & 1) {
                    MsSetBerserkCommand(id, c, &ent, cue->sub, 1);
                    need_menu = 0;
                }
                if (need_menu != 0) {
                    if (func_001CACF8(id, c) == 0 || D_003172F0.f2A != 0) {
                        TOSetBtlActiveChr(id);
                    } else {
                        ent.id = id;
                        ent.actionCount = 0;
                        MsSetBtlCommand(&ent, 0, cue->sub);
                    }
                }
                c->params.f3D6 = 0;
            } else {
                MsDeleteInputCue(id, 0, 0, 0);
            }
        } else {
            MsDeleteInputCue(id, 0, 0, 0);
            MsBattleError(D_0056E780);
        }
    }
}

int func_001CACF8(int kind, BtlChr *c) {
    s8 r = c->fAB3;
    int v;
    if (kind == 0xE) {
        v = MsGetYoujinbouCom() / 4;
        if ((u8)brnd(0x11) < v) {
            r = 1;
        }
    }
    return r;
}

extern char D_0056E790[];
extern int MsSystemMessageCheck(void);
extern int MsDefenseProcess(void);
extern int func_001DBB50(BtlChr *);
extern int MsSetRikkuLimit(int, BtlChr *, BattleCommand *);
extern int MsCheckRikkuLimit(int, BtlChr *, BattleCommand *);
extern void func_001D9E70(int);
extern void func_001B8728(void);
extern int MsCalcMagic(BattleCommand *, int);
extern int MsActionTarget(int mask, int v, int unused2, int unused3, int w, int mode);
extern void MsDefenseStartProcess(void);
extern int MsMessageCueRegist(int, int, int, int, int);
extern int func_001D9DF0(int);
extern int func_001D9D68(int, int);
extern void func_001DBB30(BtlChr *);
extern int MsParseCommand(BattleCommand *);
extern int func_001CB4E0(int);
extern int func_001CB560(int, BattleCommand *, int, int *);
extern int MsSetChrMimic(int, BtlChr *, BattleCommand *);
int func_001CB888(int id, BtlChr *chr, BattleCommand *command);
extern int SndGetStreamState(void);
extern int MsAutoCommandStatusCheck(BtlChr *, int, int, int);
extern s32 msResetHeadTarget(BtlChr *);

int func_001CAD60(void)
{
    int far_cnt;
    int ret = 0;
    int ok;

    if (D_003172F0.ending.bytes.checkPartyPosition != 0 || D_003172F0.f2104 != 0 || (D_003172F0.effects.packed & BATTLE_STONE_BUSY_MASK) || D_003172F0.messages.count != 0 || SndGetStreamState() != 0 || MsSystemMessageCheck() != 0) {
        return 0;
    }
    while (1) {
        BattleCommand *e = func_001D92A0();
        int id;
        BtlChr *c;
        int kind;

        if (e == 0 || e->f4 == 1) {
            break;
        }
        id = e->id;
        c = MsGetChr(id);
        if (c->fF3 != 0 || (s8)c->f1CE != 0) {
            break;
        }
        kind = e->sub;
        if (MsBtlChrNumCheck(id) != 0 && (u32)kind < 2) {
            ok = 1;
            switch (e->f4) {
            case 2:
                if (func_001CB4E0(D_003172F0.f1FF8) == 0) {
                    e->f4 = 1;
                    c->fAB0 = 3;
                }
                break;
            case 3:
                if (MsDefenseProcess() != 0) {
                    D_003172F0.f212B = 2;
                    e->f4 = 1;
                    c->fA80 = e->actions[e->actionIndex].targets;
                    c->fAB0 = 3;
                }
                break;
                case 6:
                    if (func_001DBB50(c) != 0) {
                        e->f4 = 1;
                        c->fAB0 = 3;
                        c->params.f3A0 = 0;
                    }
                    break;
                case 4:
                    if (c->f1C8 != 0 || c->fF6 != 0) {
                        break;
                    }
                    c->fA80 = 0;
                    c->fF5 = 1;
                    MsSetMotion(id, 0x1D, 1, 0, 1, 0, 0);
                    MsAtelRequestCamera(0, id, 0x46, 0xFFFF, 0, 1, 0, 0);
                    e->f4 = 5;
                    /* fallthrough */
                case 5:
                    if (MsSetRikkuLimit(id, c, e) != 0) {
                        break;
                    }
                    /* fallthrough */
                default:
                    if (MsCheckRikkuLimit(id, c, e) != 0) {
                        break;
                    }
                    if (id == 5 && func_001CB888(5, c, e) != 0) {
                        break;
                    }
                    if (D_003172F0.pendingCameraRequest != 0) {
                        MsAtelRequestCamera(0, id, 0x1C, 0xFFFF, 1, 1, 0, 0);
                        D_003172F0.pendingCameraRequest = 0;
                    }
                    ret = 1;
                    {
                        int sub = 0;
                        int targets = 0;
                        int mimic_fail = MsSetChrMimic(id, c, e);

                        e->f4 = ret;
                        e->reflectStep = 0;
                        c->fAA5 = 0;
                        c->fAB0 = 2;
                        c->fAA9 = ret;
                        c->fAB1 = kind;
                        {
                            volatile GameState *gp = &D_003172F0;
                            gp->effects.bytes.stoneEnabled = 0;
                            gp->effects.bytes.f213F = ret;
                            gp->f1753 = ret;
                            gp->f210F = id;
                            gp->f2110 = id;
                            gp->f2112 = id;
                        }
                        far_cnt = 0;
                        msResetHeadTarget(c);
                        func_001D9E70(id);
                        func_001B8728();
                        if (c->params.statusTurns[BTL_SLEEP] == 0) {
                            if (MsCheckSummon(id, c, kind, e) != 0) {
                                if (e->actionCount == 0) {
                                    c->fAB4 = ret;
                                    if (kind == 0) {
                                        MsActionRequest(id, 0xFF, 0, 1, 0, e);
                                    } else {
                                        MsActionRequest(id, 0xFF, 3, 1, kind, e);
                                    }
                                } else if (e->actionIndex == 0) {
                                    c->fAB4 = 0;
                                }
                            }
                            sub = e->actionIndex;
                            targets = e->actions[sub].targets;
                            D_003172F0.f1FF8 = targets;
                        }
                        if (e->f7 == 0x30 && MsAutoCommandStatusCheck(c, 1, 1, 1) == 0) {
                            targets = 0;
                            e->actions[sub].targets = 0;
                        }
                        ok = 0;
                        c->fAAA = e->f6;
                        if (mimic_fail == 0 && e->actionCount != 0 && MsCalcMagic(e, sub) != 0) {
                            c->fA80 = targets;
                            MsActionTarget(targets, id, (int)e, sub, 2, 1);
                            if (func_001CB560(id, e, sub, &far_cnt) != 0) {
                                c->fA84 = c->fA80;
                                MsCalcCommand(e, sub);
                                {
                                    int tgt = c->fA80;
                                    if (tgt == 0 || e->actions[sub].targets != 0) {
                                        c->fAB0 = 3;
                                        MsPayGIL(D_003172F0.commandGil);
                                        if (func_001CB4E0(targets) != 0) {
                                            c->fAB0 = 4;
                                            e->f4 = 2;
                                        }
                                        if (D_003172F0.f212B != 0) {
                                            MsDefenseStartProcess();
                                            c->fAB0 = 4;
                                            e->f4 = 3;
                                        }
                                        ok = 1;
                                    }
                                }
                            }
                        }
                        if (ok == 0) {
                            if (mimic_fail != 0) {
                                MsMessageCueRegist(BTL_MSG_COMMAND, id, 0x3016, 0x1B, 0x23);
                            } else {
                                int retry = 0;

                                MsUseItem(id, e, 1);
                                if (far_cnt != 0 && (s8)c->fAB4 == 0) {
                                    retry = 1;
                                    MsMessageCueRegist(BTL_MSG_COMMAND, id, 0x300E, 0x1B, 0x23);
                                } else if (c->params.mixResolved != 0) {
                                    retry = 0;
                                    MsMessageCueRegist(BTL_MSG_COMMAND, id, 0x3017, 0x1B, 0x23);
                                    MsSetMotion(id, 0x22, 1, 1, 1, 0, 0);
                                }
                                if (retry != 0 && func_001D9DF0(id) != 0) {
                                    D_003172F0.effects.bytes.f213F = 0;
                                    c->fAB0 = 0;
                                    c->params.f3D6 = 1;
                                    func_001D9D68(id, 0);
                                    MsDeleteCommandCue(id, c->fAA5, 0);
                                }
                            }
                            c->params.f38C = 0;
                            c->params.f38D = 0;
                            c->fAB2 = 0;
                        }
                        if (c->params.f3A0 != 0) {
                            func_001DBB30(c);
                            c->fAB0 = 4;
                            e->f4 = 6;
                        }
                    }
                    break;
                }
                if (e->f4 == 1 && ok != 0) {
                    c->f3EC = *e;
                    MsParseCommand(e);
                }
                break;
            } else {
                MsDeleteInputCue(id, c->fAA4, 0, 0);
                MsDeleteCommandCue(id, 0, 0);
                MsBattleError(D_0056E790);
            }
    }
    return ret;
}

int func_001CB4E0(int mask) {
    int i;
    int n = 0;
    for (i = 0; i < 0x1F; i++) {
        if ((mask >> i) & 1) {
            BtlChr *c = MsGetChr(i);
            if (c->fCB != 0) {
                if (c->fCA != 0) {
                    n++;
                }
            }
        }
    }
    return n;
}

extern int MsAutoCommandStatusCheck(BtlChr *, int, int, int);
extern s32 msResetHeadTarget(BtlChr *);

int func_001CB560(int id, BattleCommand *e, int idx, int *out_far)
{
    int ret = -1;
    int mask = 0;
    int far_cnt = 0;
    int targets;
    int allow_dead;
    int bit27;
    BattleActionData *cmd;

    targets = e->actions[idx].targets;
    cmd = MsGetCommand(id, 0, -1, &e->actions[idx], 0);

    if (cmd != 0) {
        int far;
        int i;

        bit27 = (cmd->flags >> 27) & 1;
        allow_dead = (cmd->targeting >> 6) & 1;
        far = MsGetCommandFar(id, cmd);

        for (i = 0; i < 31; i++) {
            BtlChr *c = MsGetChr(i);

            if ((targets >> i) & 1) {
                int skip = 0;

                if (far < c->f1BF && id != i) {
                    skip = 1;
                    far_cnt++;
                } else if (!allow_dead && c->condition.bytes.death != 0) {
                    skip = 2;
                }
                if (skip == 0) {
                    c->fAAD = id;
                    mask |= 1 << i;
                    MsSetMotion(c->fE2, 0x1C, 0, 0, 1, 0, 0);
                    if (id != i && c->condition.bytes.death == 0 && MsAutoCommandStatusCheck(c, 1, 1, 1) != 0) {
                        if (bit27 != 0) {
                            msResetHeadTarget(c);
                        } else {
                            MsSetHeadTarget(i, 1 << id);
                        }
                    }
                }
            }
        }
        if (cmd->b2B != 0 || ((cmd->flags >> 9) & 1) || ((cmd->flags20 >> 8) & 1)) {
            if (mask == 0) {
                ret = 0;
            }
        }
    }
    if (out_far != 0) {
        *out_far = far_cnt;
    }
    e->actions[idx].targets = mask;
    D_003172F0.f1FF8 = mask;
    return ret;
}

void func_001CB798(int a) {
}

s8 func_001CB7A0(int id) {
    s8 r = D_003172F0.effects.bytes.f213F;
    BtlChr *c;

    if (id != 0xFF) {
        c = MsGetChr(id);
        if (c->f15 == 0 || c->f40 == 0.0) {
            r = 0;
        }
    }
    return r;
}

int func_001CB808(void) {
    int r = 0;
    int i = 0;
    while (i < 3) {
        u8 id = D_003192B5[i];
        i++;
        if (id == 0xFF) continue;
        if (MsGetChr(id)->fF6 != 0) {
            r = -1;
            break;
        }
    }
    return r;
}

int func_001CB888(int id, BtlChr *chr, BattleCommand *command) {
    return chr->f176[0] != 0;
}

void MsDebugCameraSleepInit(void) {
    D_00662610 = -1;
}

void func_001CB8A8(int v) {
    int i;
    int j;
    if (D_00662610 != v) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 4; j++) {
                D_00314840[i].slot[j].b5 = v & 1;
            }
        }
        D_00662610 = v;
    }
}

extern char D_0056E7B8[];
extern char D_0056E7D8[];
extern char D_0056E7F0[];
extern char D_0056E800[];
extern char D_0056E818[];
extern char D_0056E830[];
extern char D_0056E848[];
extern char D_0056E858[];
extern char D_0056E870[];
extern char D_0056E890[];
int MsGetYoujinbouCom(void);
int MsGetSummonEnergy(int id);
int MsCheckStartEffect(int a, int b);
int func_002D6730(void);
int SndGetStreamState(void);
int func_002D87A0(void);
int func_002D87D8(void);

void TODapsString(char *s); /* r4.h */

void MsBattleProcess(void)
{
    char buf[0x40];
    int line = 0;

    func_002F0008(buf, D_0056E7B8, D_003172F0.battlePhase, MsBtlReadCueLevel(), GetCD()->f8(1), MsSEPtransCheckWave(), TkSndReportStatus(), MsGetEndBattleStatus(0));
    TODapsSetPos(0xBC, line * 13 + 8);
    TODapsString(buf);
    TODapsSetPos(0x188, line++ * 13 + 8);
    TODapsString(D_003172F0.encounterName);
    func_002F0008(buf, D_0056E7D8, func_002D87A0(), func_002D87D8(), D_003172F0.f2131);
    TODapsSetPos(0xEC, line++ * 13 + 8);
    TODapsString(buf);
    func_002F0008(buf, D_0056E7F0, D_003172F0.f197C, D_003172F0.f1980);
    TODapsSetPos(0x140, line++ * 13 + 8);
    TODapsString(buf);
    if (D_003172F0.f2117 != 0) {
        func_002F0008(buf, D_0056E800, MsGetYoujinbouCom(), MsGetSummonEnergy(0xF), MsGetSummonEnergy(0x10), MsGetSummonEnergy(0x11));
        TODapsSetPos(0x110, line++ * 13 + 8);
        TODapsString(buf);
    }
    if (D_003172F0.f200C != 0xFF) {
        u8 c = D_003172F0.f2110;
        func_002F0008(buf, D_0056E818, c, D_003172F0.f200C, MsGetMotionNum(c));
        TODapsSetPos(0xC8, line * 13 + 8);
        TODapsString(buf);
    }
    func_002F0008(buf, D_0056E830, D_003172F0.f14, D_003172F0.f15, D_003172F0.effects.bytes.actorId, D_003172F0.effects.bytes.effectId);
    TODapsSetPos(0x164, line++ * 13 + 8);
    TODapsString(buf);
    if (D_003172F0.f201C >= 0) {
        BtlChr *c = MsGetChr(D_003172F0.f2110);
        int y;

        func_002F0008(buf, D_0056E848, c->effectState, D_003172F0.f201C);
        y = line++ * 13 + 8;
        TODapsSetPos(0x104, y);
        TODapsString(buf);
        func_002F0008(buf, D_0056E858, MsCheckChrMotionAll(0), c->f1C8, c->fF6, c->fF2, c->fD2);
        TODapsSetPos(0x158, y);
        TODapsString(buf);
        func_002F0008(buf, D_0056E870, c->readPending, MsCheckStartEffect(c->f0C, c->fA80), D_003172F0.f2106, func_002D6730(), SndGetStreamState());
        TODapsSetPos(0x110, line++ * 13 + 8);
        TODapsString(buf);
    }
    if (D_003172F0.f202C >= 0) {
        D_003172F0.f202C++;
        func_002F0008(buf, D_0056E890, D_003172F0.f202C);
        TODapsSetPos(0x1C4, line * 13 + 8);
        TODapsString(buf);
    }
}

int MsSetBerserkCommand(int id, BtlChr *c, BattleCommand *e, int arg, int mode) {
    int r = 0;
    int k;
    int cmd;
    int t;
    if (e != 0) {
        k = c->params.f386;
        t = MsGetCommandTarget(id, k, mode, 1);
        if (k != 0 && t > 0) {
            cmd = k;
            r = -1;
        } else {
            r = -2;
            cmd = 0xFF;
            t = 0;
        }
        e->id = id;
        e->actionCount = 1;
        e->actions[0].commandIds[0] = cmd;
        e->actions[0].commandIds[1] = 0xFF;
        e->actions[0].targets = t;
        MsSetBtlCommand(e, 0, arg);
    }
    return r;
}

int MsSetProvokingCommand(int id, BtlChr *c, BattleCommand *e, int arg) {
    int r = 0;

    if (e != 0) {
        int prov_id = c->params.f284;
        int k = c->params.f386;
        int cmd;
        BtlChr *prov = MsGetChr(prov_id);
        if (prov->participation.bytes.active == 0 || (prov->condition.packed & BATTLE_DEATH_OR_STONE_MASK) != 0) {
            c->params.statusFlags &= 0xFBFF;
            return 0;
        }
        if (c->params.f28B != 0) {
            return 0;
        }
        {
            register int kind __asm__("$17") = -15;
            register BattleActionData *t __asm__("$16");
            int mask;
            if (MsGetRamChrMonster(prov_id) == 0) {
                kind = -14;
            }
            t = MsGetComData(k, 0);
            mask = MsGetCursorTarget(id, kind, t, k, 1);
            if ((mask >> prov_id) & 1) {
                switch ((t->targeting >> 2) & 3) {
                case 0:
                case 3:
                    mask = 1 << prov_id;
                    break;
                case 1:
                    {
                        int i;
                        int grp = MsGetChrGroup(prov_id);
                        for (i = 0; i < 31; i++) {
                            if ((mask >> i) & 1) {
                                if (MsGetChrGroup(i) != grp) {
                                    mask &= ~(1 << i);
                                }
                            }
                        }
                    }
                    break;
                case 2:
                    break;
                default:
                    mask = 0;
                    break;
                }
            } else {
                mask = 0;
            }
            if (k != 0 && mask > 0) {
                cmd = k;
                r = -1;
            } else {
                r = -2;
                cmd = 0xFF;
                mask = 0;
            }
            e->id = id;
            e->actions[0].targets = mask;
            e->actionCount = 1;
            e->actions[0].commandIds[0] = cmd;
            e->actions[0].commandIds[1] = 0xFF;
            MsSetBtlCommand(e, 0, arg);
        }
    }
    return r;
}

int MsGetCommandTarget(int id, int k, int mode, int arg) {
    BattleActionData *t = MsGetComData(k, 0);
    int r;
    int out;

    if (mode < 0) {
        mode = ((t->targeting >> 1) & 1) ^ 1;
    }
    if (MsGetRamChrMonster(id) == 0) {
        r = (u8)mode ? -14 : -15;
    } else {
        r = (u8)mode ? -15 : -14;
    }
    r = MsGetCursorTarget(id, r, t, k, arg);
    switch ((t->targeting >> 2) & 3) {
    case 0:
        if (r != 0) {
            MsActTargetSearch(id, r, 0x5C, 0, 4, 0, 1, &out);
            r = 1 << out;
        }
        break;
    case 1:
        r = func_001CC7E8(r);
        break;
    case 2:
        break;
    case 3:
        r = 1 << id;
        break;
    }
    return r;
}

int MsGetCursorTarget(int id, int kind, BattleActionData *t, int k, int arg) {
    int mask;
    int i;
    int fail;
    int far;

    mask = MsGetChrBit(id, kind, 0, 1);
    for (i = 0; i < 31; i++) {
        if ((mask >> i) & 1) {
            fail = 0;
            if (MsGetChrCursorFlag(i) == 0) {
                fail = 1;
            }
            switch (MsGetChrEventFlag(i, k)) {
            case 1:
                if (!((t->targeting >> 11) & 1)) {
                    fail = 1;
                }
                break;
            case 0:
                if (!((t->targeting >> 10) & 1)) {
                    fail = 1;
                }
                break;
            case 2:
                fail = 1;
                break;
            }
            far = MsGetCommandFar(id, t);
            if (far < MsGetChrDist(i)) {
                if (id != i) {
                    fail = 1;
                }
            }
            if (MsGetChrStatDeath(i) != 0) {
                if (!((t->targeting >> 6) & 1)) {
                    fail = 1;
                }
            }
            if (fail != 0) {
                mask &= ~(1 << i);
            }
        }
    }
    return mask;
}

int MsSetDeathSentence(int id, BtlChr *c, BattleCommand *e, int arg) {
    int r = 0;
    if ((c->params.statusFlags2 >> 14) & 1) {
        if (c->params.f3D6 == 0 && e != 0) {
            if (c->params.doomCount == 0 || --c->params.doomCount == 0) {
                r = 1;
                e->actions[0].commandIds[0] = 0x3120;
                e->actions[0].commandIds[1] = 0xFF;
                e->actions[0].targets = 1 << id;
                e->id = id;
                e->actionCount = 1;
                MsSetBtlCommand(e, 0, arg);
            }
        }
    }
    return r;
}

int func_001CC648(int mask, BattleActionData *command);
int func_001CC728(int a, int mask);

int MsSetChrMimic(int id, BtlChr *c, BattleCommand *ent) {
    int cmd_id;
    int ret = 0;
    int flag = 0;
    int idx = ent->actionIndex;
    int i;

    if (ent->sub == 0 && idx == 0 && id < 8) {
        for (i = 0; i < 2; i++) {
            cmd_id = ent->actions[idx].commandIds[i];
            if (cmd_id == 0x3028) {
                flag = -1;
                break;
            }
            if (cmd_id != 0xFF) {
                BattleActionData *cd = MsGetComData(cmd_id, 0);
                flag |= (cd->flags >> 28) & 1;
            }
        }
    }
    if (flag < 0) {
        *ent = D_003172F0.mimicCommand;
        {
            register int one __asm__("$16") = 1; /* DEBT(REG): keep the failure code in s0 across MsUseItem */
            register int a0_id __asm__("$4"); /* DEBT(REG): pass the caster in a0 before changing the command owner */
            register BattleCommand *a1_ent __asm__("$5"); /* DEBT(REG): retain the copied command in a1 for MsUseItem */
            int a2_m1;
            int actionCount;
            __asm__("" : "+r"(one) : "m"(*ent)); /* DEBT(ORDER): finish copying the command before setting the failure code */
            ret = one;
            __asm__("" : "+r"(ret) : : "memory"); /* DEBT(ORDER): initialize the return value before reading the copied count */
            actionCount = ent->actionCount;
            __asm__("" : "+r"(id) : "r"(actionCount)); /* DEBT(ORDER): read the action count before preparing the caster argument */
            a0_id = id;
            __asm__("" : : "r"(a0_id) : "memory"); /* DEBT(ORDER): prepare a0 before storing the new owner */
            ent->id = id;
            a1_ent = ent;
            __asm__("" : : "r"(a1_ent)); /* DEBT(ORDER): prepare a1 before testing the copied count */
            if (actionCount != 0) {
                ret = 0;
            }
            a2_m1 = -1;
            if (MsUseItem(a0_id, a1_ent, a2_m1) != 0) {
                ret = one;
            }
        }
        if (ret == 0) {
            for (i = 0; i < ent->actionCount; i++) {
                BattleAction *sub = &ent->actions[i];
                u32 targets = sub->targets;
                BattleActionData *cmd = MsGetCommand(id, 0, -1, sub, &cmd_id);
                if (((cmd->targeting >> 2) & 3) == 3) {
                    targets = 1 << id;
                }
                if (func_001CC648(targets, cmd) != 0) {
                    targets = MsGetCommandTarget(id, cmd_id, func_001CC728(id, targets), 1);
                }
                sub->targets = targets;
            }
            c->params.f39E = 1;
            {
                int w = D_003172F0.mimicGil;
                int g = MsGetGIL();
                if (g < w) {
                    w = g;
                }
                D_003172F0.commandGil = w;
            }
        }
    }
    if (flag != 0) {
        D_003172F0.mimicCommand = *ent;
        D_003172F0.mimicGil = D_003172F0.commandGil;
    }
    return ret;
}

int func_001CC648(int mask, BattleActionData *command)
{
    int result;
    int valid = 0;
    int selected = 0;
    int i = 0;
    int allow_dead = (command->targeting >> 6) & 1;

    result = 1;
    for (; i < 31; i++) {
        if ((mask >> i) & 1) {
            BtlChr *c;

            selected++;
            c = MsGetChr(i);
            if (c->participation.bytes.active && c->fA99) {
                if (!MsGetChrStatDeath(i) || allow_dead) {
                    valid++;
                }
            }
        }
    }
    if (selected > 0 && valid >= selected) {
        result = 0;
    }
    return result;
}

int func_001CC728(int a, int mask) {
    int r = 1;
    int i;
    for (i = 0; i < 31; i++) {
        if ((mask >> i) & 1) {
            if (MsGetRamChrMonster(a) != MsGetRamChrMonster(i)) {
                r = 0;
            }
            break;
        }
    }
    return r;
}

void func_001CC798(void) {
    MsStructClear(&D_00318858, sizeof(D_00318858));
}

int MsGetCommandFar(int a, BattleActionData *p) {
    int m = (p->targeting >> 7) & 3;
    if ((p->targeting >> 9) & 1) {
        if (a == 4 || a == 8 || a == 13) {
            m = 3;
        }
    }
    return m;
}

s32 func_001CC7E8(s32 r) {
    u8 sp[8];
    u8 *p;
    s32 i;
    s32 cnt;
    s32 rnd;
    s32 acc;
    s32 ret;

    p = &sp[7];
    for (i = 7; i >= 0; i--) {
        *p = 0;
        p--;
    }
    for (i = 0; i < 31; i++) {
        if ((r >> i) & 1) {
            sp[MsGetChrGroup(i)]++;
        }
    }
    cnt = 0;
    for (i = 0; i < 8; i++) {
        if (sp[i] != 0) {
            cnt++;
        }
    }
    ret = 0;
    if (cnt != 0) {
        rnd = brnd(5) % cnt;
        acc = 0;
        cnt = rnd;
        for (i = 0; i < 8; i++) {
            if (sp[i] != 0) {
                acc++;
                if (acc > rnd) {
                    cnt = i;
                    break;
                }
            }
        }
        for (i = 0; i < 31; i++) {
            if (((r >> i) & 1) && (MsGetChrGroup(i) == cnt)) {
                ret |= 1 << i;
            }
        }
    }
    return ret;
}

/* DEBT(GOTO) */
s32 MsGetCommandTarget2(s32 id, s32 a, s32 b, s32 c) {
    BattleActionData *temp_18;
    s32 var_16;
    /* DEBT(REG): Select the negative target code in v0. */
    register s32 var_2 __asm__("$2");
    /* DEBT(REG): Mask the cursor result in a1 before returning it. */
    register s32 var_5 __asm__("$5");
    s32 var_5_2;
    s32 var_5_3;
    s32 temp_ret;
    s32 cond;

    var_16 = b;
    temp_18 = MsGetComData(a, 0);
    if (var_16 >= 0) {
        var_5_2 = var_16 & 0xFF;
        if (var_16 & 0x200) {

        } else {
            goto block_4; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    } else {
        var_16 = (((u16) temp_18->targeting >> 1) & 1) ^ 1;
block_4:
        temp_ret = MsGetRamChrMonster(id);
        cond = var_16 & 0xFF;
        if (temp_ret == 0) {
            var_5_3 = -0xF;
            var_2 = -0xE;
        } else {
            var_5_3 = -0xE;
            var_2 = -0xF;
        }
        var_5_2 = cond ? var_2 : var_5_3;
    }
    var_5 = MsGetCursorTarget(id, var_5_2, temp_18, a, c);
    if ((var_16 >= 0) && (var_16 & 0x100)) {
        var_5 &= ~(1 << id);
    }
    return var_5;
}

int func_001CCA60(int a, int b, int mask, int k) {
    BattleActionData *t = MsGetComData(k, 0);
    int r;
    int v;
    int i;

    switch ((t->targeting >> 2) & 3) {
    case 0:
        break;
    case 2:
        mask = b;
        break;
    case 1:
        r = mask;
        v = -1;
        for (i = 0; i < 31; i++) {
            if ((mask >> i) & 1) {
                v = MsGetChrGroup(i);
                break;
            }
        }
        for (i = 0; i < 31; i++) {
            if ((b >> i) & 1) {
                if (v == MsGetChrGroup(i)) {
                    r |= 1 << i;
                }
            }
        }
        mask = r;
        break;
    case 3:
        mask = 1 << a;
        break;
    }
    return mask;
}

void MsStructClear(void *p, int size) {
    s8 *dst = p;

    if (size > 0) {
        do {
            *dst++ = 0;
        } while (--size != 0);
    }
}

void MsStructFill(u16 *p, int n, int v) {
    int i;
    for (i = 0; i < n / 2; i++) {
        *p++ = v;
    }
}

void MsBattleError(char *name) {
    while (1) {
    }
}
