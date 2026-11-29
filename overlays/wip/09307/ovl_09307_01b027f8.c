/* WIP for PAL overlay 09307 at 0x01B027F8. */
#include "common.h"
#define F32(p, i) (*(float *)((u8 *)(p) + (i)))
#define S32(p, i) (*(s32 *)((u8 *)(p) + (i)))
#define VF32(p, i) (*(volatile float *)((u8 *)(p) + (i)))
#define PTR(p, i) (*(void **)((u8 *)(p) + (i)))
typedef struct {
    u8 pad[0x18];
    u32 state;
    u8 pad1c[0x10];
    s32 ticks;
} State;
typedef struct {
    void *self;
    State *work;
} Task;
extern void *D_01B00694;
extern s32 D_01B0069C;
extern u8 D_01B007C0[];
extern u8 D_01B00820[];
extern u8 D_01B00850[];
extern u8 D_01B00A78[];
extern u8 D_01B00A98[];
extern u8 D_01B00AC0[];
extern u8 D_01B01000[];
extern u8 D_01B010E0[];
extern u8 D_01B01130[];
extern u8 D_01B012D0[];
extern u8 D_01B01320[];
extern u8 D_01B01360[];
extern u8 D_01B013D0[];
extern u8 D_01B01460[];
extern u8 D_01B014C0[];
extern u8 D_01B01520[];
extern u8 D_01B016D0[];
extern u8 D_01B01AC0[];
extern u8 D_01B01F10[];
extern u8 D_01B10570[];
extern void *D_01B1059C;
extern s32 func_001ACEA0(void);
extern void func_001B6D20(s32, s32, s32);
extern s32 func_001C5E90(s32, s32, s32);
extern void func_002DD0B0(void *, void *);
extern void func_01B03A10(void *);
extern void func_01B03C38(void *);
extern void func_01B03C60(void *);
extern void func_01B03EE0(void *);
extern void func_01B04120(void *);
extern void func_01B04EC0(void *);
extern void func_01B05128(void *);
extern void func_01B05198(void *);
extern void func_01B05278(void *);
extern void func_01B05660(void *);
extern void func_01B05768(void *);
extern void func_01B08360(void *);
extern void func_01B0B200(void *);
extern void func_01B0E1D8(void *);
extern void func_01B0F230(void *);

void func_01B027F8(Task *task)
{
    union {
        void *word[10];
        struct {
            void *pad[4];
            void *word[6];
        } high;
    } p;
    void *m30, *m34, *m38, *m3c, *m40;
    State *work = task->work;
    switch (work->state) {
    case 0:
        work->ticks = 0;
        work->state = 1;
        break;
    case 1:
        if (work->ticks >= 30)
            work->state = 10;
        break;
    case 10:
        if (work->ticks >= 45) {
            {
                register u8 *obj1520 __asm__("$18") = D_01B01520;
                register u8 *first __asm__("$2") = D_01B01320;
                register u8 *obj0A78 __asm__("$19") = D_01B00A78;
                register u8 *obj16D0 __asm__("$20") = D_01B016D0;
                register u8 *obj1460 __asm__("$16") = D_01B01460;
                register u8 *obj1130 __asm__("$21") = D_01B01130;
                register u8 *obj1000 __asm__("$17") = D_01B01000;
                p.word[2] = first;
                p.word[0] = obj1520;
                p.word[1] = obj0A78;
                func_01B03C60(p.word);
                p.word[0] = obj1000;
                p.word[1] = (void *)0xF;
                p.word[2] = (obj1520 + 0x30);
                func_01B05278(p.word);
                p.word[0] = obj1460;
                F32(obj1520, 0x4C) = 0.02f;
                p.word[1] = obj0A78;
                func_01B08360(p.word);
                {
                    register void **args __asm__("$2") = p.high.word;
                    p.word[4] = obj16D0;
                    VF32(obj1460, 0x28) = 0.001f;
                    F32(obj1460, 0x2C) = 1.0f;
                    args[1] = obj0A78;
                    args[2] = D_01B00850;
                    p.word[7] = obj1520;
                    p.word[8] = obj1130;
                    p.word[9] = obj1460;
                    F32(obj1460, 0x24) = 0.001f;
                    *(volatile float *)(obj1460 + 0x20) = 0.001f;
                    func_01B0B200(args);
                }
                {
                    register void *chr __asm__("$3") = D_01B00694;
                    obj16D0[0x14c] = 1;
                    func_001B6D20(S32(chr, 0x54), -1, 0xF);
                }
                p.word[1] = obj16D0;
                p.word[0] = D_01B00694;
                func_01B04EC0(p.word);
            }
            work->state++;
            work->ticks = 0;
        }
        break;
    case 11: {
        register u8 *obj __asm__("$2") = D_01B01460;
        F32(obj, 0x2c) -= 1.0f / 15.0f;
        if (work->ticks >= 15)
            work->state = 20;
    } break;
    case 20: {
        int temp_a0_2, temp_s3;
        {
            register u8 *obj1520 __asm__("$16") = D_01B01520;

            register u8 *source __asm__("$5") = D_01B012D0;
            register u8 *obj1360 __asm__("$17") = D_01B01360;
            register u8 *obj16D0 __asm__("$21") = D_01B016D0;
            register u8 *obj10E0 __asm__("$18") = D_01B010E0;
            register u8 *obj1130 __asm__("$20") = D_01B01130;
            {
                register u8 *arg __asm__("$4");
                __asm__("" : "+r"(source) : "r"(obj1520));
                arg = obj1520 + 0x30;
                func_002DD0B0(arg, source + 0x20);
            }
            p.word[1] = obj1360;
            p.word[0] = obj1520;
            func_01B03C38(p.word);
            {
                register float zero __asm__("$f2") = 0.0f;
                register u8 *data __asm__("$2") = D_01B00A78;
                register float scale __asm__("$f1") = 0.95f;
                register float fade __asm__("$f0") = 0.4f;
                F32(obj1520, 0x4C) = zero;
                F32(obj1520, 0x48) = fade;
                p.word[1] = data;
                F32(p.word, 8) = scale;
                F32(obj1520, 0x50) = zero;
                p.word[0] = obj10E0;
            }
            func_01B03A10(p.word);
            {
                register s32 z __asm__("$4") = *(volatile s32 *)(obj1130 + 0x28);
                register s32 x __asm__("$2") = *(volatile s32 *)(obj1130 + 0x20);
                register s32 y __asm__("$3") = *(volatile s32 *)(obj1130 + 0x24);
                S32(obj10E0, 0x30) = x;
                S32(obj10E0, 0x34) = y;
                S32(obj10E0, 0x38) = z;
            }
            S32(obj10E0, 0x3C) = (s32)((1 - (func_001ACEA0() & 2)) * 0x40000);
            S32(obj10E0, 0x40) = (s32) - ((1 - (func_001ACEA0() & 2)) * 0x20000);
            temp_s3 = (1 - (func_001ACEA0() & 2)) * 0x10000;
            {
                register void *event __asm__("$5") = D_01B00694;
                register int num __asm__("$2") = 16;
                PTR(obj16D0, 0x148) = obj10E0;
                S32(obj10E0, 0x44) = temp_s3;
                p.word[0] = event;
                p.word[1] = (void *)num;
            }
            func_01B05198(p.word);
            __asm__("" : : "r"(temp_s3));
        }
        work->state++;
        work->ticks = 0;
        break;
    }
    case 21: {
        register u8 *obj __asm__("$2") = D_01B01460;
        F32(obj, 0x2c) += 0.1f;
        if (F32(obj, 0x2c) >= 1.0f)
            F32(obj, 0x2c) = 1.0f;
        if (work->ticks >= 10) {
            work->ticks = 0;
            work->state = 22;
        }
    } break;
    case 22:
        if (work->ticks >= 25) {
            work->ticks = 0;
            work->state = 30;
        }
        break;
    case 30: {
        register u8 *obj14C0 __asm__("$18") = D_01B014C0;
        register u8 *obj0AC0 __asm__("$17") = D_01B00AC0;
        register u8 *obj1520 __asm__("$16") = D_01B01520;
        p.word[1] = D_01B00A78;
        p.word[0] = obj14C0;
        func_01B08360(p.word);
        p.word[0] = obj0AC0;
        p.word[1] = (obj14C0 + 0x20);
        p.word[2] = D_01B007C0;
        func_01B03EE0(p.word);
        func_002DD0B0((obj1520 + 0x30), (obj1520 + 0x20));
        p.word[1] = obj14C0;
        p.word[0] = obj1520;
        func_01B03C38(p.word);

        *(volatile float *)(obj1520 + 0x48) = 0.4f;
        *(volatile float *)(obj1520 + 0x4c) = -0.001f;
        *(volatile int *)(obj1520 + 0x50) = 0;
        work->state = 50;
        work->ticks = 0;
    } break;
    case 50:
        if (work->ticks >= 6) {
            {
                register u8 *obj14C0 __asm__("$18");
                register u8 *obj0A78 __asm__("$17");
                register u8 *obj14F0 __asm__("$16");
                register u8 *obj1F10 __asm__("$20");
                register u8 *obj1AC0 __asm__("$19");
                obj14C0 = D_01B014C0;
                __asm__("" : "+r"(obj14C0));
                obj0A78 = D_01B00A78;
                obj14F0 = obj14C0 + 0x30;
                __asm__ volatile("");
                __asm__("" : "+r"(obj14F0));
                obj1F10 = D_01B01F10;
                obj1AC0 = D_01B01AC0;
                __asm__("" : "+r"(obj1F10), "+r"(obj1AC0));
                p.word[0] = obj14F0;
                p.word[1] = obj0A78;
                func_01B08360(p.word);
                F32(obj14F0, 0x28) = 1.0f;
                F32(obj14F0, 0x2C) = 0.28f;
                p.word[1] = obj0A78;
                p.word[2] = D_01B00850;
                p.word[3] = obj14C0;
                p.word[4] = D_01B00820;
                p.word[5] = obj14F0;
                F32(obj14F0, 0x24) = 1.0f;
                *(volatile float *)(obj14F0 + 0x20) = 1.0f;
                p.word[0] = obj1AC0;
                func_01B0B200(p.word);
                p.word[0] = obj1F10;
                p.word[1] = D_01B00A98;
                p.word[2] = obj1AC0;
                p.word[3] = D_01B1059C;
                p.word[4] = D_01B10570;
                p.word[5] = (void *)2;
                func_01B0E1D8(p.word);
                m30 = D_01B00694;
                func_01B05128(&m30);
            }
            work->state++;
            work->ticks = 0;
        }
        break;
    case 51:
        if (work->ticks >= 5) {
            register u32 next __asm__("$3");
            func_001C5E90(D_01B0069C, -5, 0);
            next = work->state + 1;
            __asm__("" : "+r"(next));
            work->ticks = 0;
            work->state = next;
        }
        break;
    case 52: {
        register u8 *obj __asm__("$2") = D_01B013D0;
        F32(obj, 0x2c) *= 0.5f;
        if (work->ticks >= 30)
            work->state = 10000;
    } break;
    case 10000:
        m34 = D_01B00694;
        func_01B05768(&m34);
        m38 = D_01B00694;
        func_01B05660(&m38);
        m3c = D_01B00AC0;
        func_01B04120(&m3c);
        m40 = task->self;
        func_01B0F230(&m40);

        break;
    }
    work->ticks++;
}
