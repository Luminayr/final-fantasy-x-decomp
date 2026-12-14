#include "particle_runtime.h"

typedef struct {
    int unk00;
} TtArg;

typedef struct {
    int unk00;
} TtMem;

typedef struct {
    int unk00;
} PartBuf;

extern T6_PrOps D_01B00040;
extern u8 D_01B003B0;
extern u8 D_01B003C8;
extern u8 D_01B00410;
extern TtArg *D_01B0044C;
extern struct Chr *D_01B00450;
extern struct Chr *D_01B00454;
extern TtMem *D_01B0045C;
extern u8 *D_01B00460;
extern u8 *D_01B00464;
extern u8 *D_01B00468;
extern u8 *D_01B00470;
extern HeapCfg *D_01B00474;
extern HeapMgr D_01B00478;
extern u8 D_01B00730;
extern u8 D_01B00840;
extern u8 D_01B00950;
extern PartBuf *D_01B00AD0[2];
extern char D_01B02B90[];
extern char D_01B02BA0[];
extern char D_01B02BB0[];
extern TtMem D_01B02D50;
extern u8 D_01B41C80;

extern int func_01B01EB0(char *, ...);
extern void func_01B01EE0(char *, ...);
extern void func_01B027D0(void *, void *, int);
struct Chr;
extern struct Chr *func_0013B150(int id);
extern void func_002B4980(void *);
extern HeapCfg *func_002B49A0(void *, int, int);
extern int func_002D02E8(void *, unsigned short, unsigned short, int);

int func_01B018F0(TtArg *a0)
{
    func_01B01EB0(D_01B02B90);
    D_01B0044C = a0;
    D_01B00460 = &D_01B41C80;
    D_01B00464 = D_01B00460 + 0x80000;
    D_01B00468 = D_01B00464 + 0x80000;
    D_01B00470 = D_01B00468 + 0x80000;
    D_01B00AD0[0] = (PartBuf *)D_01B00470;
    D_01B00AD0[1] = (PartBuf *)(D_01B00470 + 0x17700);
    D_01B0045C = &D_01B02D50;
    func_002B4980(D_01B0045C);
    func_002D02E8(D_01B0045C, 0, 1000, 0x2000);
    D_01B00474 = func_002B49A0(D_01B0045C, 8, 0);
    func_002678E0(D_01B00474, &D_01B00040);
    func_00267A68(&D_01B00478, D_01B00474, D_01B00460, 0x80000);
    BindParticleResources(&D_01B00478, D_01B00474);
    func_01B027D0(&D_01B00730, &D_01B003B0, 1);
    func_01B027D0(&D_01B00840, &D_01B003C8, 3);
    func_01B027D0(&D_01B00950, &D_01B00410, 2);
    D_01B00450 = func_0013B150(0x17);
    if (D_01B00450 == 0) {
        func_01B01EE0(D_01B02BA0);
    }
    D_01B00454 = func_0013B150(0x14);
    if (D_01B00454 == 0) {
        func_01B01EE0(D_01B02BB0);
    }
    return 1;
}
