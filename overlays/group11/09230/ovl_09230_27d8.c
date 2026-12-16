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
extern void *func_001B4E58(s32);
extern int func_001C5E90(s32, s32, s32);
extern int func_001CE050(s32, s32);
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
      u8 *p_9d8 = D_01B009D8;
      VecNode27D8 *p_10a0 = &D_01B010A0[0];
      VecNode27D8 *p_10d0;
      Trans27D8 *p_1780;
      RotNode27D8 *p_1230;
      register Inst27D8 *p_1c40 asm("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
      p_10d0 = p_10a0 + 1;
      p_1780 = &D_01B01780;
      asm("" : "+r"(p_9d8), "+r"(p_10a0), "+r"(p_10d0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
      p_1230 = &D_01B01230;
      p_1c40 = &D_01B01C40[0];
      *((void * volatile *) (&p.w[0].p)) = p_10d0;
      {
        Pkt27D8 *a0r;
        asm __volatile__("" : : "m"(p.w[0].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        a0r = &p;
        asm("" : "+r"(a0r), "+r"(p_1230), "+r"(p_1c40), "+r"(p_1780) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p.w[1].p = p_9d8;
        func_01B09188(a0r);
      }
      {
        float f20_1;
        asm __volatile__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        f20_1 = 1.0f;
        asm __volatile__("" : "+f"(f20_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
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
        void *a3_cc;
        void *a1_9f8;
        register void *a2_6a0 asm("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
        s32 v1_99;
        p_1780->enabled = 1;
        r = func_001B4E58(id);
        a3_cc = D_01B106CC;
        a1_9f8 = OVL_HI;
        a2_6a0 = OVL_HI1;
        v1_99 = 0x63;
        asm("" : "+r"(a1_9f8), "+r"(a3_cc), "+r"(a2_6a0), "+r"(v1_99)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *((volatile s32 *) (&p_1780->w150)) = r;
        *((volatile s32 *) (&p_1780->w154)) = v1_99;
        asm __volatile__("" : : "m"(p_1780->w154)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        a1_9f8 = ((u8 *) a1_9f8) + 0x9F8;
        a2_6a0 = ((u8 *) a2_6a0) + 0x6A0;
        asm("" : "+r"(a2_6a0) : "r"(a1_9f8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
          Pkt27D8 *a0r = &p;
          asm("" : "+r"(a0r) : "r"(a2_6a0) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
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
      u8 *p_11c0;
      register Trans27D8 *p_1780 asm("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
      u8 *p_9d8;
      VecNode27D8 *p_1100;
      register RotNode27D8 *p_12e0 asm("$17"); /* DEBT(REG): pin to match ee-gcc register allocation */
      register Trans27D8 *p_1a30 asm("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
      register Trans27D8 *p_1390 asm("$23"); /* DEBT(REG): pin to match ee-gcc register allocation */
      Inst27D8 *p_1c40;
      void *s2_720;
      if (st->timer < 24)
      {
        break;
      }
      {
        register u8 *v1_hi asm("$3") = OVL_HI; /* DEBT(REG): pin to match ee-gcc register allocation */
        s32 id;
        p_11c0 = OVL_HI;
        p_1780 = (Trans27D8 *) OVL_HI;
        asm("" : "+r"(p_11c0), "+r"(p_1780) : "r"(v1_hi)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        id = *(s32 *) (v1_hi + 0x5F8);
        p_11c0 = p_11c0 + 0x11C0;
        p_1780 = (Trans27D8 *) (((u8 *) p_1780) + 0x1780);
        asm __volatile__("" : "+r"(p_1780) : "r"(p_11c0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        func_001CE050(id, 0xBA);
      }
      asm __volatile__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
      {
        register u32 d17 asm("$17"); /* DEBT(REG): pin to match ee-gcc register allocation */
        u32 d21;
        u32 d23;
        p_9d8 = OVL_HI;
        {
          u8 *v0_18e0 = OVL_HI;
          Inst27D8 *p_1d40;
          asm("" : "=r"(d17), "=r"(d21), "=r"(d23), "+r"(p_9d8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          p_9d8 = p_9d8 + 0x9D8;
          asm("" : "+r"(v0_18e0), "+r"(p_9d8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          v0_18e0 = v0_18e0 + 0x18E0;
          asm __volatile__("" : "+r"(v0_18e0) : "r"(p_9d8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          p_1d40 = (Inst27D8 *) OVL_HI;
          asm("" : "+r"(p_1d40) : "r"(v0_18e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          *((void * volatile *) (&p.w[2].p)) = p_1780;
          asm __volatile__("" : : "m"(p.w[2].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          p_1d40 = (Inst27D8 *) (((u8 *) p_1d40) + 0x1D40);
          asm("" : "+r"(p_1d40)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          *((void * volatile *) (&p.w[0].p)) = v0_18e0;
          {
            Pkt27D8 *a0r;
            asm __volatile__("" : : "m"(p.w[0].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a0r = &p;
            do
            {
              asm("" : "+r"(a0r) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              p.w[1].p = p_9d8;
              func_01B03AE0(a0r);
            }
            while (0);
          }
          p_1c40 = p_1d40 - 1;
          asm __volatile__("" : "+r"(p_1c40)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          {
            void *v1_cc = D_01B106CC;
            Pkt27D8 *a0r = &p;
            *((void * volatile *) (&p.w[0].p)) = p_1d40;
            asm("" : "+r"(v1_cc), "+r"(a0r) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
              register s32 v0_3 asm("$2") = 3; /* DEBT(REG): pin to match ee-gcc register allocation */
              register u8 *v1_9f8 asm("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
              u8 *v0_18e0b;
              u8 *v1_6a0;
              asm("" : "+r"(v0_3)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              *((void * volatile *) (&p.w[3].p)) = v1_cc;
              v1_9f8 = OVL_HI;
              asm("" : "+r"(v1_9f8) : "m"(p.w[3].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              *((volatile s32 *) (&p.w[5].i)) = v0_3;
              asm __volatile__("" : : "m"(p.w[5].i)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              v1_9f8 = v1_9f8 + 0x9F8;
              v0_18e0b = OVL_HI;
              asm("" : "+r"(v0_18e0b) : "r"(v1_9f8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              *((void * volatile *) (&p.w[1].p)) = v1_9f8;
              asm __volatile__("" : : "m"(p.w[1].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              v0_18e0b = v0_18e0b + 0x18E0;
              v1_6a0 = OVL_HI1;
              asm("" : "+r"(v1_6a0) : "r"(v0_18e0b)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              *((void * volatile *) (&p.w[2].p)) = v0_18e0b;
              asm __volatile__("" : : "m"(p.w[2].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              v1_6a0 = v1_6a0 + 0x6A0;
              p.w[4].p = v1_6a0;
            }
            func_01B0E308(a0r);
          }
        }
        {
          u8 *v0_ac0 = OVL_HI;
          register u8 *v1_18e0c asm("$3") = OVL_HI; /* DEBT(REG): pin to match ee-gcc register allocation */
          float f0_10;
          register float f1_05 asm("$f1"); /* DEBT(REG): pin to match ee-gcc register allocation */
          asm("" : "+r"(v0_ac0), "+r"(v1_18e0c) : "f"(f1_05), "r"(d17), "r"(d21), "r"(d23)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          f0_10 = 10.0f;
          v0_ac0 = v0_ac0 + 0xAC0;
          do {
            f1_05 = 0.5f;
            v1_18e0c = v1_18e0c + 0x18E0;
            *((u8 * volatile *) (&p_1c40->p50)) = v1_18e0c;
            asm __volatile__("" : : "m"(p_1c40->p50)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            v0_ac0 = v0_ac0 + 0x20;
            asm __volatile__("" : "+r"(v0_ac0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p_1100 = (VecNode27D8 *) OVL_HI;
            p_12e0 = (RotNode27D8 *) OVL_HI;
            p_1390 = (Trans27D8 *) OVL_HI;
            p_1a30 = (Trans27D8 *) OVL_HI;
            asm("" : "+r"(p_1100), "+r"(p_12e0), "+r"(p_1390), "+r"(p_1a30)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p_1100 = (VecNode27D8 *) (((u8 *) p_1100) + 0x1100);
            p_12e0 = (RotNode27D8 *) (((u8 *) p_12e0) + 0x12E0);
            p_1a30 = (Trans27D8 *) (((u8 *) p_1a30) + 0x1A30);
            p_1390 = (Trans27D8 *) (((u8 *) p_1390) + 0x1390);
          } while (0);
          asm("" : "+r"(p_1100), "+r"(p_12e0), "+r"(p_1a30), "+r"(p_1390)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          {
            RotNode27D8 *p_1290;
            *((void * volatile *) (&p.w[2].p)) = v0_ac0;
            {
              Pkt27D8 *a0r = &p;
              asm __volatile__("" : "+r"(a0r) : "m"(p.w[2].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              *((volatile float *) (&p.w[3].f)) = f0_10;
              p_1290 = p_12e0 - 1;
              *((volatile float *) (&p.w[4].f)) = f1_05;
              asm __volatile__("" : : "m"(p.w[4].f)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              *((void * volatile *) (&p.w[0].p)) = p_11c0;
              p.w[1].p = p_9d8;
              func_01B04AE0(a0r);
            }
            func_002DD0B0(p_11c0 + 0x30, ((u8 *) p_1780) + 0xD0);
            p.w[0].p = p_1290;
            p.w[1].p = p_9d8;
            func_01B03580(&p);
            {
              s32 id = D_01B005F8;
              s32 v0_1555;
              s32 r;
              asm __volatile__("" : "+r"(id)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              v0_1555 = 0x1555;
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
              s32 v1_w30 = p_1290->w30;
              s32 v0_m4000 = -0x4000;
              asm __volatile__("" : "+r"(v1_w30), "+r"(v0_m4000)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              s2_720 = OVL_HI;
              asm __volatile__("" : "+r"(s2_720) : "r"(v0_m4000)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              *((volatile s32 *) (&p_12e0->a1)) = v0_m4000;
              *((volatile s32 *) (&p_12e0->w38)) = v1_w30;
              asm __volatile__("" : : "m"(p_12e0->w38)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
              s2_720 = ((u8 *) s2_720) + 0x720;
              {
                Pkt27D8 *a0r;
                *((void * volatile *) (&p.w[5].p)) = p_1100;
                asm __volatile__("" : : "m"(p.w[5].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                a0r = &p;
                asm __volatile__("" : "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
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
        register void *v0_cc asm("$2") = D_01B106CC; /* DEBT(REG): pin to match ee-gcc register allocation */
        register Pkt27D8 *a0r asm("$4") = &p; /* DEBT(REG): pin to match ee-gcc register allocation */
        register void *v1_1e40 asm("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        asm("" : "+r"(v0_cc), "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        v1_1e40 = &D_01B01E40;
        *((void * volatile *) (&p.w[2].p)) = p_1390;
        *(&p.w[3].p) = v0_cc;
        *((void * volatile *) (&p.w[0].p)) = v1_1e40;
        asm __volatile__("" : : "m"(p.w[0].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        asm("" : "+r"(a0r) : "m"(p.w[5].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
          u32 d5;
          p.w[4].p = D_01B106A0;
          p.w[1].p = D_01B009F8;
        }
        asm __volatile__("" : : "m"(p.w[1].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
          register s32 v1_2 asm("$3") = 2; /* DEBT(REG): pin to match ee-gcc register allocation */
          p.w[5].i = v1_2;
        }
        func_01B0E308(a0r);
      }
      {
        u8 *s0_a18 = D_01B00A18;
        s32 v1_5f0 = D_01B005F0;
        register u8 *v0_18e0 asm("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
        v0_18e0 = OVL_HI;
        asm __volatile__("" : "+r"(v0_18e0) : "r"(s0_a18)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *((void * volatile *) (&p.w[1].p)) = p_9d8;
        *((volatile s32 *) (&p.w[4].i)) = v1_5f0;
        asm __volatile__("" : : "m"(p.w[4].i)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        v0_18e0 = v0_18e0 + 0x18E0;
        {
          s32 v1_2 = 2;
          Pkt27D8 *a0r;
          asm("" : "+r"(v1_2) : "r"(v0_18e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          a0r = &p;
          asm("" : "+r"(a0r) : "r"(v1_2) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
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
      u8 *p_ac0;
      Node1330 *p_1330;
      u8 *p_1260;
      Trans27D8 *p_14e0;
      register VecNode27D8 *p_1130 asm("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
      Node1050 *p_1050;
      register u8 *p_1000 asm("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
      u8 *p_9d8;
      if (!D_01B01221)
      {
        break;
      }
      {
        float f20_1;
        register u8 *v1_hi asm("$3") = OVL_HI; /* DEBT(REG): pin to match ee-gcc register allocation */
        register s32 id;
        s32 r;
        asm("" : "+r"(v1_hi)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_ac0 = OVL_HI;
        asm("" : "+r"(p_ac0) : "r"(v1_hi)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1330 = (Node1330 *) OVL_HI;
        asm("" : "+r"(p_1330) : "r"(p_ac0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1260 = OVL_HI;
        asm("" : "+r"(p_1260) : "r"(p_1330)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_14e0 = (Trans27D8 *) OVL_HI;
        asm("" : "+r"(p_14e0) : "r"(p_1260)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1130 = (VecNode27D8 *) OVL_HI;
        asm("" : "+r"(p_1130) : "r"(p_14e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1050 = (Node1050 *) OVL_HI;
        asm("" : "+r"(p_1050) : "r"(p_1130)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1000 = OVL_HI;
        asm("" : "+r"(p_1000) : "r"(p_1050)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        id = *(s32 *) (v1_hi + 0x5F8);
        asm("" : "+r"(id) : "r"(p_1000)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1130 = (VecNode27D8 *) (((u8 *) p_1130) + 0x1130);
        asm("" : "+r"(p_1130) : "r"(id)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1330 = (Node1330 *) (((u8 *) p_1330) + 0x1330);
        asm("" : "+r"(p_1330) : "r"(p_1130)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1050 = (Node1050 *) (((u8 *) p_1050) + 0x1050);
        asm("" : "+r"(p_1050) : "r"(p_1330)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1260 = p_1260 + 0x1260;
        asm("" : "+r"(p_1260) : "r"(p_1050)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_14e0 = (Trans27D8 *) (((u8 *) p_14e0) + 0x14E0);
        asm("" : "+r"(p_14e0) : "r"(p_1260)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1000 = p_1000 + 0x1000;
        asm("" : "+r"(p_1000) : "r"(p_14e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_ac0 = p_ac0 + 0xAC0;
        r = func_001B4E58(id);
        f20_1 = 1.0f;
        asm __volatile__("" : "+f"(f20_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
          s32 v1_99;
          p_9d8 = D_01B009D8;
          v1_99 = 0x63;
          asm __volatile__("" : "+r"(p_9d8), "+r"(v1_99)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          *((volatile s32 *) (&p.w[2].i)) = r;
          {
            Pkt27D8 *a0r = &p;
            *((volatile s32 *) (&p.w[3].i)) = v1_99;
            *((void * volatile *) (&p.w[0].p)) = p_1000;
            p.w[1].p = p_9d8;
            func_01B0A0C8(a0r);
          }
        }
        p.w[0].p = p_1050;
        p.w[2].p = p_ac0 + 0x20;
        p.w[1].p = p_9d8;
        func_01B09658(&p);
        {
          u8 v0_3 = 3;
          Pkt27D8 *a0r;
          *((void * volatile *) (&p.w[0].p)) = p_1260;
          *((volatile u8 *) (&p_1050->b44)) = v0_3;
          asm __volatile__("" : : "m"(p_1050->b44)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          a0r = &p;
          asm("" : "+r"(a0r) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          p.w[1].p = p_9d8;
          func_01B0A678(a0r);
        }
        p.w[0].p = p_1330;
        p.w[1].p = p_1260;
        p.w[2].p = p_1050;
        p.w[3].p = p_1000;
        func_01B047A0(&p);
        {
          s32 v0_4000 = -0x4000;
          Pkt27D8 *a0r;
          *((volatile float *) (&p_1330->f44)) = f20_1;
          *((volatile s32 *) (&p_1330->w38)) = v0_4000;
          asm __volatile__("" : : "m"(p_1330->w38)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          a0r = &p;
          asm __volatile__("" : "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          *((volatile float *) (&p_1330->f48)) = f20_1;
          *((volatile float *) (&p_1330->f4C)) = f20_1;
          p.w[0].p = p_1130;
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
          void *a3_cc = D_01B106CC;
          void *v1_9f8 = OVL_HI;
          register void *a1_6a0 asm("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
          void *v0_1f40;
          register s32 a2_1 asm("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
          asm __volatile__("" : "+r"(a3_cc) : "r"(v1_9f8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          a1_6a0 = OVL_HI1;
          {
            u8 v0_1 = 1;
            asm("" : "+r"(v1_9f8), "+r"(a1_6a0), "+r"(v0_1) : "r"(a3_cc)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            v1_9f8 = ((u8 *) v1_9f8) + 0x9F8;
            *((volatile u8 *) (&p_14e0->enabled)) = v0_1;
            asm __volatile__("" : : "m"(p_14e0->enabled)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          }
          a1_6a0 = ((u8 *) a1_6a0) + 0x6A0;
          asm __volatile__("" : "+r"(a1_6a0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          v0_1f40 = &D_01B01F40;
          a2_1 = 1;
          asm __volatile__("" : "+r"(v0_1f40), "+r"(a2_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          {
            Pkt27D8 *a0r = &p;
            asm("" : "+r"(a0r) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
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
        register u32 d2 asm("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
        s32 id;
        asm __volatile__("" : "=r"(d2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        id = D_01B005F8;
        {
          s32 a1_m5 = -5;
          func_001C5E90(id, a1_m5, 0);
        }
      }
      {
        u32 s = st->state;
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
      Trans27D8 *p_1390 = &D_01B01390;
      Inst27D8 *p_1e40 = &D_01B01E40;
      Trans27D8 *p_1a30;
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
      VecNode27D8 *p_1160 = &D_01B01160[0];
      u8 *p_9d8 = D_01B009D8;
      RotNode27D8 *p_1290;
      Trans27D8 *p_1a30;
      asm("" : "+r"(p_1160), "+r"(p_9d8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
      *((void * volatile *) (&p.w[0].p)) = p_1160;
      p_1290 = &D_01B01290[0];
      *((void * volatile *) (&p.w[1].p)) = p_9d8;
      {
        Pkt27D8 *a0r = &p;
        asm __volatile__("" : "+r"(a0r) : "m"(p.w[1].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1a30 = &D_01B01A30;
        func_01B09188(a0r);
      }
      {
        float f0 = 0.05f;
        float f1 = 0.012f;
        float f2 = 1.0f;
        register s32 id;
        asm("" : "+f"(f0), "+f"(f1), "+f"(f2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        id = D_01B005F8;
        *((volatile float *) (&p_1160->v[0])) = f0;
        *((volatile float *) (&p_1160->v[2])) = f1;
        *((volatile float *) (&p_1160->v[3])) = f2;
        asm("" : "+r"(id) : "m"(p_1160->v[3]) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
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
        s32 v1_1 = 1;
        register s32 v0_b6 asm("$2") = -0xB6; /* DEBT(REG): pin to match ee-gcc register allocation */
        register u8 one_a2 asm("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register s32 a0_aaab asm("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register s32 a1_ccc asm("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
        *((volatile s32 *) (&p_1a30->w1F4)) = v1_1;
        asm __volatile__("" : : "m"(p_1a30->w1F4)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        one_a2 = 1;
        *((volatile s32 *) (&p_1290->w3C)) = v0_b6;
        asm __volatile__("" : : "m"(p_1290->w3C)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        a0_aaab = 0xAAAB;
        *((volatile u8 *) (&p_1a30->enabled)) = one_a2;
        asm __volatile__("" : : "m"(p_1a30->enabled)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        a1_ccc = 0xCCC;
        asm("" : "+r"(a1_ccc)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *((volatile s32 *) (&p_1290->a0)) = a0_aaab;
        p_1290->w30 = a1_ccc;
        st->timer = 0;
        {
          s32 s = st->state;
          asm("" : "+r"(s) : "r"(a0_aaab), "r"(a1_ccc), "r"(one_a2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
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
        void *v0_1780 = OVL_HI;
        register u8 *p_18e0 asm("$17") = OVL_HI; /* DEBT(REG): pin to match ee-gcc register allocation */
        register Trans27D8 *p_1a30 asm("$22"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register Inst27D8 *p_1d40 asm("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
        Trans27D8 *p_1630;
        register u8 *p_9d8 asm("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register u8 *p_720 asm("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
        asm("" : "+r"(v0_1780), "+r"(p_18e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_18e0 = p_18e0 + 0x18E0;
        asm("" : "+r"(p_18e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        v0_1780 = ((u8 *) v0_1780) + 0x1780;
        asm __volatile__("" : "+r"(v0_1780) : "r"(p_18e0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1a30 = (Trans27D8 *) OVL_HI;
        p_1d40 = (Inst27D8 *) OVL_HI;
        p_1630 = (Trans27D8 *) OVL_HI;
        asm("" : "+r"(p_1a30), "+r"(p_1d40), "+r"(p_1630) : "r"(v0_1780)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1160 = p_1160 + 1;
        asm __volatile__("" : "+r"(p_1160) : "r"(p_1630)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1630 = (Trans27D8 *) (((u8 *) p_1630) + 0x1630);
        asm __volatile__("" : "+r"(p_1630) : "r"(p_1160)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1a30 = (Trans27D8 *) (((u8 *) p_1a30) + 0x1A30);
        asm __volatile__("" : "+r"(p_1a30) : "r"(p_1630)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p_1d40 = (Inst27D8 *) (((u8 *) p_1d40) + 0x1D40);
        asm __volatile__("" : "+r"(p_1d40) : "r"(p_1a30)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(&p.w[1].p) = v0_1780;
        *((void * volatile *) (&p.w[0].p)) = p_18e0;
        asm __volatile__("" : : "m"(p.w[0].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        func_01B03BA8(&p);
        p.w[0].p = p_1160;
        p_9d8 = D_01B009D8;
        p.w[1].p = p_9d8;
        func_01B09188(&p);
        {
          float f0_1 = 1.0f;
          float f1_5;
          void *v0_780;
          asm __volatile__("" : "+f"(f0_1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          f1_5 = 5.0f;
          v0_780 = D_01B00780;
          *((volatile float *) (&p_1160->v[2])) = f0_1;
          asm __volatile__("" : : "m"(p_1160->v[2])); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          p_720 = D_01B00720;
          *((volatile float *) (&p_1160->v[3])) = f1_5;
          asm("" : "+r"(p_720)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
          *((void * volatile *) (&p.w[5].p)) = p_1160;
          {
            Pkt27D8 *a0r;
            asm __volatile__("" : : "m"(p.w[5].p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a0r = &p;
            asm("" : "+r"(a0r) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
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
