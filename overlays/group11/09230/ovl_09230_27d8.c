#include "common.h"

typedef struct 
{
  u8 pad00[0x18];
  u32 state;
  u8 pad1C[0x10];
  s32 timer;
} State27D8;
typedef struct 
{
  void *w00;
  State27D8 *st;
} Ctx27D8;
typedef struct 
{
  u8 pad00[0x20];
  float v[4];
} VecNode27D8;
typedef struct 
{
  u8 pad00[0x20];
  s32 a0;
  s32 a1;
  s32 a2;
  s32 pad2C;
  s32 w30;
  s32 pad34;
  s32 w38;
  s32 w3C;
  u8 pad40[0x10];
} RotNode27D8;
typedef struct 
{
  u8 pad00[0x14C];
  u8 enabled;
  u8 pad14D[3];
  s32 w150;
  s32 w154;
  u8 pad158[0x9C];
  s32 w1F4;
} Trans27D8;
typedef struct 
{
  u8 pad00[0x50];
  void *p50;
  u8 pad54[0x94];
  u32 flags;
  u8 padEC[0x14];
} Inst27D8;
typedef struct 
{
  u8 pad00[0x30];
  float v30[4];
  u8 pad40[4];
  u8 b44;
} Node1050;
typedef struct 
{
  u8 pad00[0x38];
  s32 w38;
  u8 pad3C[8];
  float f44;
  float f48;
  float f4C;
} Node1330;
typedef union 
{
  void *p;
  s32 i;
  float f;
  u8 b[4];
} Word27D8;
typedef struct 
{
  Word27D8 w[8];
} Pkt27D8;
extern s32 D_01B005F0;
extern s32 D_01B005F4;
extern s32 D_01B005F8;
#define OVL_HI  ((u8 *) 0x01B00000)
#define OVL_HI1 ((u8 *) 0x01B10000)
extern u8 D_01B00720[];
extern u8 D_01B00750[];
extern u8 D_01B00780[];
extern u8 D_01B007B0[];
extern u8 D_01B009D8[];
extern u8 D_01B009F8[];
extern u8 D_01B00A18[];
extern u8 D_01B00A50[];
extern u8 D_01B00A88[];
extern u8 D_01B00AC0[];
extern u8 D_01B01000[];
extern Node1050 D_01B01050;
extern VecNode27D8 D_01B010A0[2];
extern VecNode27D8 D_01B01100;
extern VecNode27D8 D_01B01130;
extern VecNode27D8 D_01B01160[2];
extern u8 D_01B011C0[];
extern u8 D_01B01221;
extern RotNode27D8 D_01B01230;
extern u8 D_01B01260[];
extern RotNode27D8 D_01B01290[2];
extern Node1330 D_01B01330;
extern Trans27D8 D_01B01390;
extern Trans27D8 D_01B014E0;
extern Trans27D8 D_01B01630;
extern Trans27D8 D_01B01780;
extern u8 D_01B018E0[];
extern Trans27D8 D_01B01A30;
extern Inst27D8 D_01B01C40[2];
extern Inst27D8 D_01B01E40;
extern Inst27D8 D_01B01F40;
extern u8 D_01B106A0[];
extern void *D_01B106CC;
extern void func_00108290(s32);
extern s32 func_001B4E58(s32);
extern void func_001C5E90(s32, s32, s32);
extern void func_001CE050(s32, s32);
extern s32 func_001CE1A8(s32);
extern void func_001CE2F0(s32, s32);
extern void func_002DD0B0(void *, void *);
extern void func_01B03580(Pkt27D8 *);
extern void func_01B03AE0(Pkt27D8 *);
extern void func_01B03BA8(Pkt27D8 *);
extern void func_01B04178(Pkt27D8 *);
extern void func_01B042B8(void **);
extern void func_01B04688(void **);
extern void func_01B047A0(Pkt27D8 *);
extern void func_01B04AE0(Pkt27D8 *);
extern void func_01B04E38(Pkt27D8 *);
extern void func_01B09188(Pkt27D8 *);
extern void func_01B09658(Pkt27D8 *);
extern void func_01B0A0C8(Pkt27D8 *);
extern void func_01B0A678(Pkt27D8 *);
extern void func_01B0B330(Pkt27D8 *);
extern void func_01B0B380(void **);
extern void func_01B0B428(void **);
extern void func_01B0CBE8(Pkt27D8 *);
extern void func_01B0DA60(Pkt27D8 *);
extern void func_01B0DA98(Pkt27D8 *);
extern void func_01B0E308(Pkt27D8 *);
extern void func_01B0E358(void **);
extern void func_01B0E460(void **);
extern void func_01B0F360(void **);
void func_01B027D8(Ctx27D8 *ctx)
{
  Pkt27D8 p;
  void *d0;
  void *d1;
  void *d2;
  void *d3;
  void *d4;
  void *d5;
  void *d6;
  void *d7;
  void *d8;
  void *d9;
  State27D8 *st = ctx->st;
  again:
  switch (st->state)
  {
    case 0:
      p.w[0].p = D_01B00AC0;
      p.w[1].p = D_01B009D8;
      p.w[2].i = D_01B005F4;
      p.w[3].i = 0;
      p.w[4].b[0] = 1;
      func_01B04E38(&p);
      st->state = 10;

    case 10:
    {
      register u8 *p_9d8 asm("$20") = D_01B009D8;
      register VecNode27D8 *p_10a0 asm("$16") = &D_01B010A0[0];
      register VecNode27D8 *p_10d0 asm("$18");
      register Trans27D8 *p_1780 asm("$19");
      register RotNode27D8 *p_1230 asm("$17");
      register Inst27D8 *p_1c40 asm("$21");
      p_10d0 = p_10a0 + 1;
      p_1780 = &D_01B01780;
      asm("" : "+r"(p_9d8), "+r"(p_10a0), "+r"(p_10d0));
      p_1230 = &D_01B01230;
      p_1c40 = &D_01B01C40[0];
      *((void * volatile *) (&p.w[0].p)) = p_10d0;
      {
        register Pkt27D8 *a0r asm("$4");
        asm __volatile__("" : : "m"(p.w[0].p));
        a0r = &p;
        asm("" : "+r"(a0r) : : "memory");
        p.w[1].p = p_9d8;
        func_01B09188(a0r);
        asm("" : "+r"(p_1230), "+r"(p_1c40), "+r"(p_1780));
      }
      {
        register float f20_1 asm("$f20");
        asm __volatile__("");
        f20_1 = 1.0f;
        asm __volatile__("" : "+f"(f20_1));
        p_10d0->v[2] = 0.0f;
        p_10d0->v[0] = 1500.0f;
        p_10d0->v[1] = 0.0f;
        p_10d0->v[3] = f20_1;
        p.w[0].p = p_10a0;
        p.w[1].p = p_9d8;
        func_01B09188(&p);
        p_10a0->v[0] = f20_1;
        p_10a0->v[1] = f20_1;
        p_10a0->v[2] = f20_1;
        p_10a0->v[3] = 0.03f;
      }
      p.w[0].p = p_1230;
      p.w[1].p = p_9d8;
      func_01B0A678(&p);
      p.w[2].p = p_10d0;
      p_1230->a1 = -0x4000;
      p.w[4].p = p_10a0;
      p.w[3].p = p_1230;
      *((volatile s32 *) (&p_1230->a0)) = 0;
      *((volatile s32 *) (&p_1230->a2)) = 0;
      *((void * volatile *) (&p.w[0].p)) = p_1780;
      p.w[1].p = p_9d8;
      func_01B0CBE8(&p);
      {
        s32 id = D_01B005F8;
        register s32 r;
        register void *a3_cc asm("$7");
        register void *a1_9f8 asm("$5");
        register void *a2_6a0 asm("$6");
        register s32 v1_99 asm("$3");
        p_1780->enabled = 1;
        r = func_001B4E58(id);
        a3_cc = D_01B106CC;
        a1_9f8 = OVL_HI;
        asm("" : "+r"(a1_9f8));
        asm("" : "+r"(a3_cc) : "r"(a1_9f8));
        a2_6a0 = OVL_HI1;
        asm("" : "+r"(a2_6a0) : "r"(a3_cc));
        v1_99 = 0x63;
        asm("" : "+r"(v1_99) : "r"(a2_6a0));
        *((volatile s32 *) (&p_1780->w150)) = r;
        *((volatile s32 *) (&p_1780->w154)) = v1_99;
        asm __volatile__("" : : "m"(p_1780->w154));
        a1_9f8 = ((u8 *) a1_9f8) + 0x9F8;
        asm("" : "+r"(a1_9f8));
        a2_6a0 = ((u8 *) a2_6a0) + 0x6A0;
        asm("" : "+r"(a2_6a0) : "r"(a1_9f8));
        {
          register Pkt27D8 *a0r asm("$4") = &p;
          asm("" : "+r"(a0r) : "r"(a2_6a0) : "memory");
          *((void * volatile *) (&p.w[0].p)) = p_1c40;
          *((void * volatile *) (&p.w[1].p)) = a1_9f8;
          *((void * volatile *) (&p.w[3].p)) = a3_cc;
          p.w[2].p = p_1780;
          p.w[4].p = a2_6a0;
          p.w[5].i = 0;
          func_01B0E308(a0r);
        }
      }
      p.w[0].p = D_01B00A50;
      p.w[1].p = p_9d8;
      p.w[2].p = p_1780;
      p.w[3].p = D_01B00720;
      p.w[4].i = D_01B005F0;
      p.w[5].i = 0;
      func_01B0DA98(&p);
      p.w[0].p = D_01B00A50;
      p.w[1].i = 0;
      func_01B0DA60(&p);
      st->timer = 0;
      st->state++;
      break;
    }

    case 11:
    {
      register u8 *p_11c0 asm("$22");
      register Trans27D8 *p_1780 asm("$18");
      register u8 *p_9d8 asm("$19");
      register VecNode27D8 *p_1100 asm("$16");
      register RotNode27D8 *p_12e0 asm("$17");
      register Trans27D8 *p_1a30 asm("$21");
      register Trans27D8 *p_1390 asm("$23");
      register Inst27D8 *p_1c40 asm("$20");
      register void *s2_720 asm("$18");
      if (st->timer < 24)
      {
        break;
      }
      {
        register u8 *v1_hi asm("$3") = OVL_HI;
        register s32 id asm("$4");
        asm("" : "+r"(v1_hi));
        p_11c0 = OVL_HI;
        asm("" : "+r"(p_11c0) : "r"(v1_hi));
        p_1780 = (Trans27D8 *) OVL_HI;
        asm("" : "+r"(p_1780) : "r"(p_11c0));
        id = *(s32 *) (v1_hi + 0x5F8);
        asm("" : "+r"(id) : "r"(p_1780));
        p_11c0 = p_11c0 + 0x11C0;
        asm("" : "+r"(p_11c0) : "r"(id));
        p_1780 = (Trans27D8 *) (((u8 *) p_1780) + 0x1780);
        asm __volatile__("" : "+r"(p_1780) : "r"(p_11c0));
        func_001CE050(id, 0xBA);
      }
      asm __volatile__("");
      {
        register u32 d17 asm("$17");
        register u32 d21 asm("$21");
        register u32 d23 asm("$23");
        asm("" : "=r"(d17), "=r"(d21), "=r"(d23));
        p_9d8 = OVL_HI;
        {
          register u8 *v0_18e0 asm("$2") = OVL_HI;
          register Inst27D8 *p_1d40 asm("$16");
          asm("" : "+r"(p_9d8));
          asm("" : "+r"(v0_18e0) : "r"(p_9d8));
          p_9d8 = p_9d8 + 0x9D8;
          asm("" : "+r"(p_9d8) : "r"(v0_18e0));
          v0_18e0 = v0_18e0 + 0x18E0;
          asm __volatile__("" : "+r"(v0_18e0) : "r"(p_9d8));
          p_1d40 = (Inst27D8 *) OVL_HI;
          asm("" : "+r"(p_1d40) : "r"(v0_18e0));
          *((void * volatile *) (&p.w[2].p)) = p_1780;
          asm __volatile__("" : : "m"(p.w[2].p));
          p_1d40 = (Inst27D8 *) (((u8 *) p_1d40) + 0x1D40);
          asm("" : "+r"(p_1d40));
          *((void * volatile *) (&p.w[0].p)) = v0_18e0;
          {
            register Pkt27D8 *a0r asm("$4");
            asm __volatile__("" : : "m"(p.w[0].p));
            a0r = &p;
            do
            {
              asm("" : "+r"(a0r) : : "memory");
              p.w[1].p = p_9d8;
              func_01B03AE0(a0r);
            }
            while (0);
          }
          p_1c40 = p_1d40 - 1;
          asm __volatile__("" : "+r"(p_1c40));
          {
            register void *v1_cc asm("$3") = D_01B106CC;
            register Pkt27D8 *a0r asm("$4") = &p;
            *((void * volatile *) (&p.w[0].p)) = p_1d40;
            asm("" : "+r"(v1_cc), "+r"(a0r) : : "memory");
            {
              register s32 v0_3 asm("$2") = 3;
              register u8 *v1_9f8 asm("$3");
              register u8 *v0_18e0b asm("$2");
              register u8 *v1_6a0 asm("$3");
              asm("" : "+r"(v0_3));
              *((void * volatile *) (&p.w[3].p)) = v1_cc;
              v1_9f8 = OVL_HI;
              asm("" : "+r"(v1_9f8) : "m"(p.w[3].p));
              *((volatile s32 *) (&p.w[5].i)) = v0_3;
              asm __volatile__("" : : "m"(p.w[5].i));
              v1_9f8 = v1_9f8 + 0x9F8;
              asm("" : "+r"(v1_9f8));
              v0_18e0b = OVL_HI;
              asm("" : "+r"(v0_18e0b) : "r"(v1_9f8));
              *((void * volatile *) (&p.w[1].p)) = v1_9f8;
              asm __volatile__("" : : "m"(p.w[1].p));
              v0_18e0b = v0_18e0b + 0x18E0;
              asm("" : "+r"(v0_18e0b));
              v1_6a0 = OVL_HI1;
              asm("" : "+r"(v1_6a0) : "r"(v0_18e0b));
              *((void * volatile *) (&p.w[2].p)) = v0_18e0b;
              asm __volatile__("" : : "m"(p.w[2].p));
              v1_6a0 = v1_6a0 + 0x6A0;
              asm("" : "+r"(v1_6a0));
              p.w[4].p = v1_6a0;
            }
            func_01B0E308(a0r);
          }
        }
        {
          register u8 *v0_ac0 asm("$2") = OVL_HI;
          register u8 *v1_18e0c asm("$3") = OVL_HI;
          register float f0_10 asm("$f0");
          register float f1_05 asm("$f1");
          asm("" : "+r"(v0_ac0));
          asm("" : "+r"(v1_18e0c) : "r"(v0_ac0));
          f0_10 = 10.0f;
          asm("" : "+f"(f0_10) : "r"(v1_18e0c));
          v0_ac0 = v0_ac0 + 0xAC0;
          asm("" : "+r"(v0_ac0) : "f"(f0_10));
          do {
            f1_05 = 0.5f;
            asm("" : "+f"(f1_05) : "r"(v0_ac0));
            v1_18e0c = v1_18e0c + 0x18E0;
            asm("" : "+r"(v1_18e0c) : "f"(f1_05), "r"(d17), "r"(d21), "r"(d23));
            *((u8 * volatile *) (&p_1c40->p50)) = v1_18e0c;
            asm __volatile__("" : : "m"(p_1c40->p50));
            v0_ac0 = v0_ac0 + 0x20;
            asm __volatile__("" : "+r"(v0_ac0));
            p_1100 = (VecNode27D8 *) OVL_HI;
            p_12e0 = (RotNode27D8 *) OVL_HI;
            p_1390 = (Trans27D8 *) OVL_HI;
            p_1a30 = (Trans27D8 *) OVL_HI;
            asm("" : "+r"(p_1100), "+r"(p_12e0), "+r"(p_1390), "+r"(p_1a30));
            p_1100 = (VecNode27D8 *) (((u8 *) p_1100) + 0x1100);
            p_12e0 = (RotNode27D8 *) (((u8 *) p_12e0) + 0x12E0);
            p_1a30 = (Trans27D8 *) (((u8 *) p_1a30) + 0x1A30);
            p_1390 = (Trans27D8 *) (((u8 *) p_1390) + 0x1390);
          } while (0);
          asm("" : "+r"(p_1100), "+r"(p_12e0), "+r"(p_1a30), "+r"(p_1390));
          {
            register RotNode27D8 *p_1290 asm("$20");
            *((void * volatile *) (&p.w[2].p)) = v0_ac0;
            {
              register Pkt27D8 *a0r asm("$4") = &p;
              asm __volatile__("" : "+r"(a0r) : "m"(p.w[2].p));
              *((volatile float *) (&p.w[3].f)) = f0_10;
              p_1290 = p_12e0 - 1;
              asm("" : "+r"(p_1290) : "m"(p.w[3].f));
              *((volatile float *) (&p.w[4].f)) = f1_05;
              asm __volatile__("" : : "m"(p.w[4].f));
              *((void * volatile *) (&p.w[0].p)) = p_11c0;
              p.w[1].p = p_9d8;
              func_01B04AE0(a0r);
            }
            func_002DD0B0(p_11c0 + 0x30, ((u8 *) p_1780) + 0xD0);
            p.w[0].p = p_1290;
            p.w[1].p = p_9d8;
            func_01B03580(&p);
            {
              register s32 id asm("$4") = D_01B005F8;
              register s32 v0_1555 asm("$2");
              s32 r;
              asm __volatile__("" : "+r"(id));
              v0_1555 = 0x1555;
              asm("" : "+r"(v0_1555));
              p_1290->w30 = v0_1555;
              r = func_001B4E58(id);
              p.w[0].p = p_1a30;
              p.w[1].p = p_9d8;
              p.w[2].p = p_11c0;
              p.w[4].p = D_01B00750;
              *((volatile s32 *) (&p.w[5].i)) = r;
              p.w[3].p = p_1290;
              p.w[6].i = 0x63;
              p.w[7].i = 0;
              func_01B04178(&p);
            }
            p.w[0].p = p_1100;
            p_1a30->enabled = 1;
            p.w[1].p = p_9d8;
            func_01B09188(&p);
            p_1100->v[0] = 1.0f;
            p_1100->v[1] = 1.0f;
            p_1100->v[2] = 1.0f;
            p_1100->v[3] = 0.05f;
            p.w[0].p = p_12e0;
            p.w[1].p = p_9d8;
            func_01B03580(&p);
            {
              register s32 v1_w30 asm("$3") = p_1290->w30;
              register s32 v0_m4000 asm("$2") = -0x4000;
              asm __volatile__("" : "+r"(v1_w30), "+r"(v0_m4000));
              s2_720 = OVL_HI;
              asm __volatile__("" : "+r"(s2_720) : "r"(v0_m4000));
              *((volatile s32 *) (&p_12e0->a1)) = v0_m4000;
              *((volatile s32 *) (&p_12e0->w38)) = v1_w30;
              asm __volatile__("" : : "m"(p_12e0->w38));
              s2_720 = ((u8 *) s2_720) + 0x720;
              {
                register Pkt27D8 *a0r asm("$4");
                asm("" : "+r"(s2_720));
                *((void * volatile *) (&p.w[5].p)) = p_1100;
                asm __volatile__("" : : "m"(p.w[5].p));
                a0r = &p;
                asm __volatile__("" : "+r"(a0r));
                p.w[2].p = p_1a30;
                p.w[4].p = p_12e0;
                p.w[0].p = p_1390;
                p.w[1].p = p_9d8;
                p.w[3].p = s2_720;
                func_01B0B330(a0r);
              }
            }
          }
        }
      }
      {
        register void *v0_cc asm("$2") = D_01B106CC;
        register Pkt27D8 *a0r asm("$4") = &p;
        register void *v1_1e40 asm("$3");
        asm("" : "+r"(v0_cc), "+r"(a0r));
        v1_1e40 = &D_01B01E40;
        *((void * volatile *) (&p.w[2].p)) = p_1390;
        *(&p.w[3].p) = v0_cc;
        *((void * volatile *) (&p.w[0].p)) = v1_1e40;
        asm __volatile__("" : : "m"(p.w[0].p));
        asm("" : "+r"(a0r) : "m"(p.w[5].p));
        {
          register u32 d5 asm("$5");
          asm("" : "=r"(d5));
          p.w[4].p = D_01B106A0;
          p.w[1].p = D_01B009F8;
          asm("" : : "r"(d5));
        }
        asm __volatile__("" : : "m"(p.w[1].p));
        {
          register s32 v1_2 asm("$3") = 2;
          asm("" : "+r"(v1_2));
          p.w[5].i = v1_2;
        }
        func_01B0E308(a0r);
      }
      {
        register u8 *s0_a18 asm("$16") = D_01B00A18;
        register s32 v1_5f0 asm("$3") = D_01B005F0;
        register u8 *v0_18e0 asm("$2");
        asm("" : "+r"(v1_5f0), "+r"(s0_a18));
        v0_18e0 = OVL_HI;
        asm __volatile__("" : "+r"(v0_18e0) : "r"(s0_a18));
        *((void * volatile *) (&p.w[1].p)) = p_9d8;
        *((volatile s32 *) (&p.w[4].i)) = v1_5f0;
        asm __volatile__("" : : "m"(p.w[4].i));
        v0_18e0 = v0_18e0 + 0x18E0;
        asm("" : "+r"(v0_18e0));
        {
          register s32 v1_2 asm("$3") = 2;
          register Pkt27D8 *a0r asm("$4");
          asm("" : "+r"(v1_2) : "r"(v0_18e0));
          a0r = &p;
          asm("" : "+r"(a0r) : "r"(v1_2) : "memory");
          *((void * volatile *) (&p.w[2].p)) = v0_18e0;
          *((void * volatile *) (&p.w[3].p)) = s2_720;
          *((volatile s32 *) (&p.w[5].i)) = v1_2;
          p.w[0].p = s0_a18;
          func_01B0DA98(a0r);
        }
        p.w[0].p = s0_a18;
        p.w[1].i = 0;
        func_01B0DA60(&p);
      }
      st->state = 20;
      break;
    }

    case 20:
    {
      register u8 *p_ac0 asm("$19");
      register Node1330 *p_1330 asm("$17");
      register u8 *p_1260 asm("$22");
      register Trans27D8 *p_14e0 asm("$23");
      register VecNode27D8 *p_1130 asm("$18");
      register Node1050 *p_1050 asm("$21");
      register u8 *p_1000 asm("$20");
      register u8 *p_9d8 asm("$16");
      if (!D_01B01221)
      {
        break;
      }
      {
        register float f20_1 asm("$f20");
        register u8 *v1_hi asm("$3") = OVL_HI;
        register s32 id;
        s32 r;
        asm("" : "+r"(v1_hi));
        p_ac0 = OVL_HI;
        asm("" : "+r"(p_ac0) : "r"(v1_hi));
        p_1330 = (Node1330 *) OVL_HI;
        asm("" : "+r"(p_1330) : "r"(p_ac0));
        p_1260 = OVL_HI;
        asm("" : "+r"(p_1260) : "r"(p_1330));
        p_14e0 = (Trans27D8 *) OVL_HI;
        asm("" : "+r"(p_14e0) : "r"(p_1260));
        p_1130 = (VecNode27D8 *) OVL_HI;
        asm("" : "+r"(p_1130) : "r"(p_14e0));
        p_1050 = (Node1050 *) OVL_HI;
        asm("" : "+r"(p_1050) : "r"(p_1130));
        p_1000 = OVL_HI;
        asm("" : "+r"(p_1000) : "r"(p_1050));
        id = *(s32 *) (v1_hi + 0x5F8);
        asm("" : "+r"(id) : "r"(p_1000));
        p_1130 = (VecNode27D8 *) (((u8 *) p_1130) + 0x1130);
        asm("" : "+r"(p_1130) : "r"(id));
        p_1330 = (Node1330 *) (((u8 *) p_1330) + 0x1330);
        asm("" : "+r"(p_1330) : "r"(p_1130));
        p_1050 = (Node1050 *) (((u8 *) p_1050) + 0x1050);
        asm("" : "+r"(p_1050) : "r"(p_1330));
        p_1260 = p_1260 + 0x1260;
        asm("" : "+r"(p_1260) : "r"(p_1050));
        p_14e0 = (Trans27D8 *) (((u8 *) p_14e0) + 0x14E0);
        asm("" : "+r"(p_14e0) : "r"(p_1260));
        p_1000 = p_1000 + 0x1000;
        asm("" : "+r"(p_1000) : "r"(p_14e0));
        p_ac0 = p_ac0 + 0xAC0;
        r = func_001B4E58(id);
        f20_1 = 1.0f;
        asm __volatile__("" : "+f"(f20_1));
        {
          register s32 v1_99 asm("$3");
          p_9d8 = D_01B009D8;
          v1_99 = 0x63;
          asm __volatile__("" : "+r"(p_9d8), "+r"(v1_99));
          *((volatile s32 *) (&p.w[2].i)) = r;
          {
            register Pkt27D8 *a0r asm("$4") = &p;
            asm("" : "+r"(a0r) : "m"(p.w[2].i));
            *((volatile s32 *) (&p.w[3].i)) = v1_99;
            *((void * volatile *) (&p.w[0].p)) = p_1000;
            asm("" : "+r"(a0r) : : "memory");
            p.w[1].p = p_9d8;
            func_01B0A0C8(a0r);
          }
        }
        p.w[0].p = p_1050;
        p.w[2].p = p_ac0 + 0x20;
        p.w[1].p = p_9d8;
        func_01B09658(&p);
        {
          register u8 v0_3 asm("$2") = 3;
          register Pkt27D8 *a0r asm("$4");
          asm("" : "+r"(v0_3));
          *((void * volatile *) (&p.w[0].p)) = p_1260;
          *((volatile u8 *) (&p_1050->b44)) = v0_3;
          asm __volatile__("" : : "m"(p_1050->b44));
          a0r = &p;
          asm("" : "+r"(a0r) : : "memory");
          p.w[1].p = p_9d8;
          func_01B0A678(a0r);
        }
        p.w[0].p = p_1330;
        p.w[1].p = p_1260;
        p.w[2].p = p_1050;
        p.w[3].p = p_1000;
        func_01B047A0(&p);
        {
          register s32 v0_4000 asm("$2") = -0x4000;
          register Pkt27D8 *a0r asm("$4");
          asm("" : "+r"(v0_4000));
          *((volatile float *) (&p_1330->f44)) = f20_1;
          *((volatile s32 *) (&p_1330->w38)) = v0_4000;
          asm __volatile__("" : : "m"(p_1330->w38));
          a0r = &p;
          asm __volatile__("" : "+r"(a0r));
          *((volatile float *) (&p_1330->f48)) = f20_1;
          *((volatile float *) (&p_1330->f4C)) = f20_1;
          p.w[0].p = p_1130;
          asm("" : "+r"(a0r) : : "memory");
          p.w[1].p = p_9d8;
          func_01B09188(a0r);
        }
        p_1130->v[2] = f20_1;
        p_1130->v[3] = 0.05f;
        p.w[1].p = p_9d8;
        p.w[2].p = D_01B007B0;
        p.w[3].p = p_1050;
        p.w[4].p = p_1260;
        p.w[5].p = p_1130;
        *((volatile float *) (&p_1130->v[0])) = f20_1;
        *((volatile float *) (&p_1130->v[1])) = f20_1;
        p.w[0].p = p_14e0;
        func_01B0B330(&p);
        {
          register void *a3_cc asm("$7") = D_01B106CC;
          register void *v1_9f8 asm("$3") = OVL_HI;
          register void *a1_6a0 asm("$5");
          register void *v0_1f40 asm("$2");
          register s32 a2_1 asm("$6");
          asm("" : "+r"(v1_9f8));
          asm __volatile__("" : "+r"(a3_cc) : "r"(v1_9f8));
          a1_6a0 = OVL_HI1;
          asm("" : "+r"(a1_6a0) : "r"(a3_cc));
          {
            register u8 v0_1 asm("$2") = 1;
            asm("" : "+r"(v0_1) : "r"(a1_6a0));
            v1_9f8 = ((u8 *) v1_9f8) + 0x9F8;
            asm("" : "+r"(v1_9f8) : "r"(v0_1));
            *((volatile u8 *) (&p_14e0->enabled)) = v0_1;
            asm __volatile__("" : : "m"(p_14e0->enabled));
          }
          a1_6a0 = ((u8 *) a1_6a0) + 0x6A0;
          asm __volatile__("" : "+r"(a1_6a0));
          v0_1f40 = &D_01B01F40;
          a2_1 = 1;
          asm __volatile__("" : "+r"(v0_1f40), "+r"(a2_1));
          {
            register Pkt27D8 *a0r asm("$4") = &p;
            asm("" : "+r"(a0r) : : "memory");
            *((void * volatile *) (&p.w[0].p)) = v0_1f40;
            *((void * volatile *) (&p.w[1].p)) = v1_9f8;
            *((void * volatile *) (&p.w[2].p)) = p_14e0;
            p.w[3].p = a3_cc;
            p.w[4].p = a1_6a0;
            p.w[5].i = a2_1;
            func_01B0E308(a0r);
          }
        }
      }
      {
        register u32 d2 asm("$2");
        s32 id;
        asm __volatile__("" : "=r"(d2));
        id = D_01B005F8;
        {
          register s32 a1_m5 asm("$5") = -5;
          asm("" : "+r"(a1_m5) : "r"(d2));
          func_001C5E90(id, a1_m5, 0);
        }
      }
      {
        register u32 s asm("$3") = st->state;
        asm("" : "+r"(s));
        st->timer = 0;
        st->state = s + 1;
      }
      break;
    }

    case 21:
      if (func_001CE1A8(D_01B005F8))
    {
      st->state = 30;
      goto again;
    }
      break;

    case 30:
    {
      register Trans27D8 *p_1390 asm("$16") = &D_01B01390;
      Inst27D8 *p_1e40 = &D_01B01E40;
      register Trans27D8 *p_1a30 asm("$16");
      d0 = p_1390;
      func_01B0B428(&d0);
      d1 = p_1390;
      func_01B0B380(&d1);
      p_1a30 = &D_01B01A30;
      if (!(p_1e40->flags & 4))
      {
        d2 = p_1e40;
        func_01B0E460(&d2);
      }
      d3 = p_1e40;
      func_01B0E358(&d3);
      d4 = p_1a30;
      func_01B04688(&d4);
      d5 = p_1a30;
      func_01B042B8(&d5);
      func_001CE2F0(D_01B005F8, 0);
      st->timer = 0;
      st->state++;
    }

    case 31:
    {
      register VecNode27D8 *p_1160 asm("$16") = &D_01B01160[0];
      register u8 *p_9d8 asm("$17") = D_01B009D8;
      register RotNode27D8 *p_1290 asm("$18");
      register Trans27D8 *p_1a30 asm("$19");
      asm("" : "+r"(p_1160), "+r"(p_9d8));
      *((void * volatile *) (&p.w[0].p)) = p_1160;
      p_1290 = &D_01B01290[0];
      *((void * volatile *) (&p.w[1].p)) = p_9d8;
      {
        register Pkt27D8 *a0r asm("$4") = &p;
        asm __volatile__("" : "+r"(a0r) : "m"(p.w[1].p));
        p_1a30 = &D_01B01A30;
        func_01B09188(a0r);
      }
      {
        register float f0 asm("$f0") = 0.05f;
        register float f1 asm("$f1") = 0.012f;
        register float f2 asm("$f2") = 1.0f;
        register s32 id;
        asm("" : "+f"(f0), "+f"(f1), "+f"(f2));
        id = D_01B005F8;
        *((volatile float *) (&p_1160->v[0])) = f0;
        *((volatile float *) (&p_1160->v[2])) = f1;
        *((volatile float *) (&p_1160->v[3])) = f2;
        asm("" : "+r"(id) : "m"(p_1160->v[3]) : "memory");
        p_1160->v[1] = 0.0f;
        func_00108290(func_001B4E58(id));
      }
      {
        s32 r = func_001B4E58(D_01B005F8);
        p.w[0].p = p_1a30;
        p.w[1].p = p_9d8;
        p.w[2].p = p_1160;
        p.w[4].p = D_01B00750;
        *((volatile s32 *) (&p.w[5].i)) = r;
        p.w[3].p = p_1290;
        p.w[6].i = 0x63;
        p.w[7].i = 0;
        func_01B04178(&p);
      }
      {
        register s32 v1_1 asm("$3") = 1;
        register s32 v0_b6 asm("$2") = -0xB6;
        register u8 one_a2 asm("$6");
        register s32 a0_aaab asm("$4");
        register s32 a1_ccc asm("$5");
        asm("" : "+r"(v1_1), "+r"(v0_b6));
        *((volatile s32 *) (&p_1a30->w1F4)) = v1_1;
        asm __volatile__("" : : "m"(p_1a30->w1F4));
        one_a2 = 1;
        asm("" : "+r"(one_a2));
        *((volatile s32 *) (&p_1290->w3C)) = v0_b6;
        asm __volatile__("" : : "m"(p_1290->w3C));
        a0_aaab = 0xAAAB;
        asm("" : "+r"(a0_aaab));
        *((volatile u8 *) (&p_1a30->enabled)) = one_a2;
        asm __volatile__("" : : "m"(p_1a30->enabled));
        a1_ccc = 0xCCC;
        asm("" : "+r"(a1_ccc));
        *((volatile s32 *) (&p_1290->a0)) = a0_aaab;
        p_1290->w30 = a1_ccc;
        st->timer = 0;
        {
          s32 s = st->state;
          asm("" : "+r"(s) : "r"(a0_aaab), "r"(a1_ccc), "r"(one_a2));
          st->state = s + 1;
        }
      }
      break;
    }

    case 32:
    {
      VecNode27D8 *p_1160 = &D_01B01160[0];
      if (p_1160->v[0] <= 0.0f)
      {
        register void *v0_1780 asm("$2") = OVL_HI;
        register u8 *p_18e0 asm("$17") = OVL_HI;
        register Trans27D8 *p_1a30 asm("$22");
        register Inst27D8 *p_1d40 asm("$18");
        register Trans27D8 *p_1630 asm("$21");
        register u8 *p_9d8 asm("$19");
        register u8 *p_720 asm("$20");
        asm("" : "+r"(v0_1780), "+r"(p_18e0));
        p_18e0 = p_18e0 + 0x18E0;
        asm("" : "+r"(p_18e0));
        v0_1780 = ((u8 *) v0_1780) + 0x1780;
        asm __volatile__("" : "+r"(v0_1780) : "r"(p_18e0));
        p_1a30 = (Trans27D8 *) OVL_HI;
        asm("" : "+r"(p_1a30) : "r"(v0_1780));
        p_1d40 = (Inst27D8 *) OVL_HI;
        asm("" : "+r"(p_1d40) : "r"(p_1a30));
        p_1630 = (Trans27D8 *) OVL_HI;
        asm("" : "+r"(p_1630) : "r"(p_1d40));
        p_1160 = p_1160 + 1;
        asm __volatile__("" : "+r"(p_1160) : "r"(p_1630));
        p_1630 = (Trans27D8 *) (((u8 *) p_1630) + 0x1630);
        asm __volatile__("" : "+r"(p_1630) : "r"(p_1160));
        p_1a30 = (Trans27D8 *) (((u8 *) p_1a30) + 0x1A30);
        asm __volatile__("" : "+r"(p_1a30) : "r"(p_1630));
        p_1d40 = (Inst27D8 *) (((u8 *) p_1d40) + 0x1D40);
        asm __volatile__("" : "+r"(p_1d40) : "r"(p_1a30));
        *(&p.w[1].p) = v0_1780;
        *((void * volatile *) (&p.w[0].p)) = p_18e0;
        asm __volatile__("" : : "m"(p.w[0].p));
        func_01B03BA8(&p);
        p.w[0].p = p_1160;
        p_9d8 = D_01B009D8;
        asm("" : "+r"(p_9d8));
        p.w[1].p = p_9d8;
        func_01B09188(&p);
        {
          register float f0_1 asm("$f0") = 1.0f;
          register float f1_5 asm("$f1");
          register void *v0_780 asm("$2");
          asm __volatile__("" : "+f"(f0_1));
          f1_5 = 5.0f;
          v0_780 = D_01B00780;
          asm("" : "+f"(f1_5), "+r"(v0_780));
          *((volatile float *) (&p_1160->v[2])) = f0_1;
          asm __volatile__("" : : "m"(p_1160->v[2]));
          p_720 = D_01B00720;
          *((volatile float *) (&p_1160->v[3])) = f1_5;
          asm("" : "+r"(p_720));
          *((void * volatile *) (&p.w[5].p)) = p_1160;
          {
            register Pkt27D8 *a0r asm("$4");
            asm __volatile__("" : : "m"(p.w[5].p));
            a0r = &p;
            asm("" : "+r"(a0r) : : "memory");
            p.w[2].p = p_18e0;
            p.w[4].p = v0_780;
            *((volatile float *) (&p_1160->v[0])) = f0_1;
            *((volatile float *) (&p_1160->v[1])) = f0_1;
            p.w[0].p = p_1630;
            p.w[1].p = p_9d8;
            p.w[3].p = p_720;
            func_01B0B330(a0r);
          }
        }
        d6 = p_1d40;
        func_01B0E358(&d6);
        p.w[0].p = p_1d40;
        p.w[1].p = D_01B009F8;
        p.w[2].p = p_1630;
        p.w[3].p = D_01B106CC;
        p.w[4].p = D_01B106A0;
        p.w[5].i = 4;
        func_01B0E308(&p);
        d7 = p_1a30;
        func_01B04688(&d7);
        d8 = p_1a30;
        func_01B042B8(&d8);
        p.w[0].p = D_01B00A88;
        p.w[1].p = p_9d8;
        p.w[2].p = p_1630;
        p.w[3].p = p_720;
        p.w[4].i = D_01B005F0;
        p.w[5].i = 1;
        func_01B0DA98(&p);
        p.w[0].p = D_01B00A88;
        p.w[1].i = 0;
        func_01B0DA60(&p);
        st->state = 10000;
        goto again;
      }
      p_1160->v[0] -= 0.005f;
      break;
    }

    case 10000:
      if (st->timer < 60)
    {
      break;
    }
      d9 = ctx->w00;
      func_01B0F360(&d9);
      break;

  }


  st->timer++;
}
