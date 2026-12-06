#include "common.h"

typedef struct 
{
  u8 pad00[0x18];
  u32 state;
  int frame;
  int timer;
  u8 pad24[0x0C];
  u8 sub30[0xA0];
  u8 subD0[0xA0];
  u8 sub170[0xA0];
  u8 sub210[0x20];
  float f230;
  float f234;
  float f238;
  float f23C;
  u8 sub240[0x20];
  float f260;
  float f264;
  float f268;
  float f26C;
  u8 sub270[0x20];
  u8 sub290[0x0C];
  float f29C;
  u8 sub2A0[0x20];
  u8 sub2C0[0x10];
  u8 sub2D0[0x20];
  u8 sub2F0[0x0C];
  float f2FC;
  u8 sub300[0x20];
  u8 sub320[0x0C];
  float f32C;
  u8 sub330[0x20];
  u8 sub350[0x10];
  u8 sub360[0x20];
  u8 sub380[0x10];
  u8 sub390[0x20];
  u8 sub3B0[0x10];
  u8 sub3C0[0x20];
  u8 sub3E0[0x10];
  u8 sub3F0[0x20];
  u8 sub410[0x10];
  u8 sub420[0x150];
  u8 sub570[0x150];
  u8 sub6C0[0x150];
  u8 sub810[0x20];
  float f830;
  float f834;
  float f838;
  float f83C;
  float f840;
  float f844;
  float f848;
  float f84C;
  u8 pad850[0x20];
  u8 sub870[0x18];
  u32 w888;
  u8 pad88C[0x5F4];
  u8 subE80[0x18];
  u32 wE98;
  u8 padE9C[0x5F4];
  u8 sub1490[0x18];
  u32 w14A8;
  u8 pad14AC[0x4434];
  u8 sub58E0[0x18];
  u32 w58F8;
  u8 pad58FC[0x4434];
  u8 sub9D30[0x144];
  u8 sub9E74[0x10];
} OvlObjC098;
typedef struct 
{
  void *w00;
  OvlObjC098 *obj;
} OvlCtxC098;
extern u32 D_01B004D8;
extern u32 D_01B0059C;
extern u8 D_01B005A8;
extern u8 D_01B006C0[];
extern u8 D_01B00750[];
extern u8 D_01B00978[];
extern u8 D_01B00998[];
extern u8 D_01B181D0[];
extern s32 func_001B4E18(u32);
extern u8 *MsGetBattleList(s32, s32 *);
extern u32 func_01B0B430(void *, void *, s32, void *, void *);
extern void func_01B0BAA8(void *, void *, void *, s32, void *, void *);
extern void func_01B0BF68(void *, void *, void *, void *, s32);
extern void func_01B0CB98(void *);
extern void func_01B0CDF0(void *);
extern void func_01B0E6D0(void *);
extern void func_01B0EC10(void *);
extern void func_01B0EF58(void *);
extern void func_01B0EFC8(void *);
extern void func_01B0F068(void *);
extern void func_01B0F170(void *);
extern void func_01B11D68(void *);
extern void func_01B12E90(void *);
extern void func_01B13B48(void *);
extern void func_01B15400(void *);
extern void func_01B15438(void *);
extern void func_01B16D00(void *);
void func_01B0C098(OvlCtxC098 *ctx)
{
  register OvlObjC098 *obj asm("$18") = ctx->obj;
  volatile u32 *new_var;
  u32 pad00[4];
  union 
  {
    u32 w[12];
    float f[12];
    u8 b[48];
    struct 
    {
      u32 pad10[4];
      u32 w2[6];
    } s;
  } msg;
  struct 
  {
    s32 count;
    void *m1;
    void *m2;
    void *m3;
    void *m4;
    void *m5;
    s32 target_id;
    void *slots[24];
  } st;
  again:
  switch (obj->state)
  {
    case 0:
    {
      register u8 *p asm("$16");
      s32 i;
      u32 *mp;
      u32 *mp2;
      u8 *s8_2a0;
      {
      s32 r_10ad = func_001B4E18(D_01B0059C);
      register s32 d5 asm("$5");
      asm volatile("" : "=r"(d5));
      if (r_10ad == 0x10AD)
      {
        u32 id = D_01B0059C;
        register s32 t asm("$5");
        register void *a0p asm("$4");
        mp = msg.w;
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        asm volatile("" : : "m"(mp[1]));
        asm volatile("" : : "r"(obj->subD0));
        t = 0x10AE;
        asm volatile("" : "+r"(t));
        *((volatile u32 *) (&msg.w[2])) = id;
        a0p = mp;
        asm volatile("" : "+r"(a0p));
        *((volatile u32 *) (&msg.w[0])) = (u32) obj->subD0;
        *((volatile u8 *) (&msg.b[12])) = 0;
        asm volatile("" : : "m"(msg.b[12]));
        asm volatile("" : : "r"(obj->sub170));
        st.target_id = t;
        func_01B0EFC8(a0p);
      }
      else
      {
        u32 id = D_01B0059C;
        register s32 t asm("$5");
        register void *a0p asm("$4");
        mp = msg.w;
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        asm volatile("" : : "m"(mp[1]), "r"(d5));
        asm volatile("" : : "r"(obj->sub170));
        t = 0x10AD;
        asm volatile("" : "+r"(t));
        *((volatile u32 *) (&msg.w[2])) = id;
        a0p = mp;
        asm volatile("" : "+r"(a0p));
        *((volatile u32 *) (&msg.w[0])) = (u32) obj->sub170;
        *((volatile s32 *) (&st.target_id)) = t;
        asm volatile("" : : "m"(st.target_id));
        asm volatile("" : : "r"(obj->subD0));
        msg.b[12] = 0;
        func_01B0EFC8(a0p);
      }
      }
      {
        register u32 d978 asm("$3");
        register u32 id asm("$5");
        {
          register u32 d5 asm("$5");
          asm volatile("" : "=r"(d5) : "m"(D_01B005A8));
          d978 = (u32) D_01B00978;
          asm volatile("" : "+r"(d978) : "r"(d5), "m"(D_01B005A8));
        }
        id = D_01B005A8;
        asm volatile("" : "+r"(d978), "+r"(id));
        *((volatile u32 *) (&mp[1])) = d978;
        asm volatile("" : : "m"(mp[1]));
        {
          register void *a0p asm("$4") = mp;
          asm volatile("" : : "r"(obj->sub30));
          asm volatile("" : "+r"(a0p));
          *((volatile u32 *) (&msg.w[2])) = id;
          *((volatile u32 *) (&msg.w[0])) = (u32) obj->sub30;
          asm volatile("" : : "m"(msg.w[0]));
          i = 0;
          asm volatile("" : "+r"(i));
          msg.b[12] = 0;
          func_01B0EFC8(a0p);
        }
      }
      p = MsGetBattleList(0xB, &st.count);
      {
        register void *r5 asm("$5");
        register void *r2 asm("$2");
        register void *r3 asm("$3");
        register void *r4 asm("$4");
        r5 = obj->sub270;
        r2 = obj->sub290;
        r3 = obj->sub390;
        r4 = obj->sub3B0;
        asm("" : "+r"(r5), "+r"(r2), "+r"(r3), "+r"(r4));
        *((void * volatile *) (&st.slots[3])) = r5;
        *((void * volatile *) (&st.slots[7])) = r2;
        *((void * volatile *) (&st.slots[11])) = r3;
        *((void * volatile *) (&st.slots[15])) = r4;
        r5 = obj->sub2C0;
        r2 = obj->sub420;
        r3 = obj->sub2D0;
        r4 = obj->sub2F0;
        asm("" : "+r"(r5), "+r"(r2), "+r"(r3), "+r"(r4));
        *((void * volatile *) (&st.slots[12])) = r5;
        *((void * volatile *) (&st.slots[4])) = r2;
        *((void * volatile *) (&st.slots[13])) = r3;
        *((void * volatile *) (&st.slots[18])) = r4;
        r5 = obj->sub3C0;
        r2 = obj->sub3E0;
        r3 = obj->sub330;
        r4 = obj->sub350;
        asm("" : "+r"(r5), "+r"(r2), "+r"(r3), "+r"(r4));
        *((void * volatile *) (&st.slots[17])) = r5;
        *((void * volatile *) (&st.slots[21])) = r2;
        *((void * volatile *) (&st.slots[1])) = r3;
        *((void * volatile *) (&st.slots[5])) = r4;
        r5 = obj->sub570;
        r2 = obj->sub300;
        r3 = obj->sub320;
        r4 = obj->sub3F0;
        asm("" : "+r"(r5), "+r"(r2), "+r"(r3), "+r"(r4));
        *((void * volatile *) (&st.slots[19])) = r5;
        *((void * volatile *) (&st.slots[20])) = r2;
        *((void * volatile *) (&st.slots[0])) = r3;
        *((void * volatile *) (&st.slots[23])) = r4;
        r5 = obj->sub410;
        r2 = obj->sub360;
        r3 = obj->sub380;
        r4 = obj->sub6C0;
        asm("" : "+r"(r5), "+r"(r2), "+r"(r3), "+r"(r4));
        *((void * volatile *) (&st.slots[2])) = r5;
        *((void * volatile *) (&st.slots[6])) = r2;
        *((void * volatile *) (&st.slots[10])) = r3;
        *((void * volatile *) (&st.slots[8])) = r4;
        r5 = obj->sub210;
        r2 = obj->sub240;
        r3 = obj->sub870;
        r4 = obj->subE80;
        asm("" : "+r"(r5), "+r"(r2), "+r"(r3), "+r"(r4));
        asm volatile("" : "+r"(r4));
        s8_2a0 = obj->sub2A0;
        mp2 = msg.s.w2;
        asm volatile("" : "+r"(s8_2a0), "+r"(mp2));
        st.slots[16] = r5;
        st.slots[22] = r2;
        st.slots[9] = r3;
        st.slots[14] = r4;
      }
      for (; i < st.count; i++, p++)
      {
        {
          register s32 r_res = func_001B4E18(*p);
          register s32 r_tid asm("$5") = st.target_id;
          asm("" : "+r"(r_tid));
          if (r_res == r_tid)
          {
            break;
          }
        }
      }

      if (st.target_id == 0x10AE)
      {
        register u32 d5 asm("$5");
        register u32 id asm("$3");
        asm volatile("" : "=r"(d5));
        id = *p;
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        asm volatile("" : : "m"(mp[1]), "r"(d5));
        {
          register void *a0p asm("$4") = mp;
          asm volatile("" : "+r"(a0p));
          *((volatile u32 *) (&msg.w[2])) = id;
          msg.w[0] = (u32) obj->sub170;
          msg.b[12] = 0;
          func_01B0EFC8(a0p);
        }
      }
      else
      {
        register u32 id asm("$3") = *p;
        register u32 d978 asm("$2");
        register void *a0p asm("$4");
        {
          register u32 d4 asm("$4");
          asm("" : "=r"(d4));
          d978 = (u32) D_01B00978;
          asm("" : "+r"(id), "+r"(d978) : "r"(d4));
        }
        a0p = mp;
        asm volatile("" : "+r"(a0p));
        *((volatile u32 *) (&mp[1])) = d978;
        msg.w[2] = id;
        msg.w[0] = (u32) obj->subD0;
        msg.b[12] = 0;
        func_01B0EFC8(a0p);
      }
      {
        register float f20 asm("$f20");
        register float f21 asm("$f21");
        register u32 t2 asm("$2");
        register u32 t3 asm("$3");
        register u32 t4 asm("$4");
        register u32 t5 asm("$5");
        t3 = (u32) st.slots[3];
        asm("" : "+r"(t3));
        asm volatile("" : "=r"(t5));
        asm("" : : "r"(D_01B00978), "r"(t5));
        asm volatile("" : "=r"(t4));
        msg.w[0] = t3;
        asm("" : : "r"(D_01B00750), "r"(t4));
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        f20 = 1.0f;
        asm volatile("" : "+f"(f20));
        func_01B11D68(mp);
        asm volatile("");
        f21 = -5.0f;
        asm volatile("" : "+f"(f21));
        t2 = (u32) st.slots[7];
        asm("" : "+r"(t2));
        msg.w[0] = (u32) obj->sub30;
        msg.w[1] = t2;
        func_01B0EC10(mp);
        *((volatile float *) (&obj->f29C)) = f20;
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        t3 = (u32) st.slots[11];
        asm("" : "+r"(t3) : "m"(mp[1]));
        msg.w[0] = t3;
        func_01B12E90(mp);
        t4 = (u32) st.slots[15];
        asm("" : "+r"(t4));
        msg.w[0] = (u32) obj->sub30;
        *((volatile u32 *) (&msg.w[1])) = t4;
        func_01B0EF58(mp);
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        msg.w[0] = (u32) s8_2a0;
        func_01B11D68(mp);
        t5 = (u32) st.slots[12];
        asm("" : "+r"(t5));
        msg.w[0] = (u32) obj->sub30;
        msg.w[1] = t5;
        func_01B0E6D0(mp);
        t2 = (u32) st.slots[4];
        t3 = (u32) st.slots[3];
        t5 = (u32) st.slots[11];
        asm("" : "+r"(t2), "+r"(t3), "+r"(t5));
        *((volatile u32 *) (&msg.s.w2[0])) = t2;
        *((volatile u32 *) (&msg.s.w2[3])) = t3;
        *((volatile u32 *) (&msg.s.w2[4])) = t5;
        *((volatile u32 *) (&msg.s.w2[5])) = (u32) s8_2a0;
        mp2[2] = (u32) D_01B00750;
        mp2[1] = (u32) D_01B00978;
        func_01B13B48(mp2);
        asm("" : : "r"(obj->sub30));
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        t2 = (u32) st.slots[13];
        asm("" : "+r"(t2) : "m"(mp[1]));
        msg.w[0] = t2;
        func_01B11D68(mp);
        t3 = (u32) st.slots[18];
        asm("" : "+r"(t3));
        msg.w[0] = (u32) obj->subD0;
        msg.w[1] = t3;
        new_var = (volatile u32 *) (&msg.w[0]);
        func_01B0EC10(mp);
        *((volatile float *) (&obj->f2FC)) = f20;
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        t5 = (u32) st.slots[17];
        asm("" : "+r"(t5) : "m"(mp[1]));
        msg.w[0] = t5;
        func_01B12E90(mp);
        t2 = (u32) st.slots[21];
        asm("" : "+r"(t2));
        msg.w[0] = (u32) obj->subD0;
        msg.w[1] = t2;
        func_01B0EF58(mp);
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        t3 = (u32) st.slots[1];
        asm("" : "+r"(t3) : "m"(mp[1]));
        msg.w[0] = t3;
        func_01B11D68(mp);
        t4 = (u32) st.slots[5];
        asm("" : "+r"(t4));
        msg.w[0] = (u32) obj->subD0;
        *((volatile u32 *) (&msg.w[1])) = t4;
        func_01B0E6D0(mp);
        t5 = (u32) st.slots[19];
        asm volatile("" : "+r"(t5));
        {
          register void *a0p asm("$4") = mp;
          asm volatile("" : "+r"(a0p));
          *new_var = t5;
          *((volatile u32 *) (&mp[2])) = (u32) D_01B00750;
          *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
          asm volatile("" : : "m"(mp[1]));
          t2 = (u32) st.slots[13];
          t3 = (u32) st.slots[17];
          t5 = (u32) st.slots[1];
          asm("" : "+r"(t2), "+r"(t3), "+r"(t5));
          msg.w[3] = t2;
          msg.w[4] = t3;
          msg.w[5] = t5;
          func_01B13B48(a0p);
        }
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        t2 = (u32) st.slots[20];
        asm("" : "+r"(t2) : "m"(mp[1]));
        msg.w[0] = t2;
        func_01B11D68(mp);
        t3 = (u32) st.slots[0];
        asm("" : "+r"(t3));
        msg.w[0] = (u32) obj->sub170;
        msg.w[1] = t3;
        func_01B0EC10(mp);
        *((volatile float *) (&obj->f32C)) = f20;
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        t5 = (u32) st.slots[23];
        asm("" : "+r"(t5) : "m"(mp[1]));
        msg.w[0] = t5;
        func_01B12E90(mp);
        t2 = (u32) st.slots[2];
        asm("" : "+r"(t2));
        msg.w[0] = (u32) obj->sub170;
        msg.w[1] = t2;
        func_01B0EF58(mp);
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        t3 = (u32) st.slots[6];
        asm("" : "+r"(t3) : "m"(mp[1]));
        msg.w[0] = t3;
        func_01B11D68(mp);
        t4 = (u32) st.slots[10];
        asm("" : "+r"(t4));
        msg.w[0] = (u32) obj->sub170;
        *((volatile u32 *) (&msg.w[1])) = t4;
        func_01B0E6D0(mp);
        t5 = (u32) st.slots[8];
        asm volatile("" : "+r"(t5));
        {
          register void *a0p asm("$4") = mp;
          asm volatile("" : "+r"(a0p));
          *new_var = t5;
          *((volatile u32 *) (&mp[2])) = (u32) D_01B00750;
          *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
          asm volatile("" : : "m"(mp[1]));
          t2 = (u32) st.slots[20];
          t3 = (u32) st.slots[23];
          t5 = (u32) st.slots[6];
          asm("" : "+r"(t2), "+r"(t3), "+r"(t5));
          msg.w[3] = t2;
          msg.w[4] = t3;
          msg.w[5] = t5;
          func_01B13B48(a0p);
        }
        asm("" : : "r"(D_01B00750), "r"(D_01B00750), "r"(D_01B00750), "r"(D_01B00750), "r"(D_01B00750), "r"(D_01B00750), "r"(D_01B00750), "r"(D_01B00750));
        asm("" : : "r"(D_01B00750), "r"(D_01B00750), "r"(D_01B00750), "r"(D_01B00750), "r"(D_01B00750), "r"(D_01B00750), "r"(D_01B00750), "r"(D_01B00750), "r"(s8_2a0));
        *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
        t2 = (u32) st.slots[16];
        asm("" : "+r"(t2) : "m"(mp[1]));
        msg.w[0] = t2;
        func_01B11D68(mp);
        {
          register float f12 asm("$f0") = 12.0f;
          register void *a0p asm("$4");
          asm volatile("" : "+f"(f12));
          a0p = mp;
          asm volatile("" : "+r"(a0p));
          *((volatile float *) (&obj->f234)) = f21;
          *((volatile u32 *) (&obj->f238)) = 0;
          *((volatile float *) (&obj->f23C)) = f20;
          *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
          *((volatile float *) (&obj->f230)) = f12;
          t3 = (u32) st.slots[22];
          asm("" : "+r"(t3) : "m"(obj->f230));
          msg.w[0] = t3;
          func_01B11D68(a0p);
        }
        {
          register void *a0_9 asm("$4") = st.slots[9];
          register void *a1_d asm("$5") = obj->subD0;
          register s32 a2_z asm("$6");
          register void *a3_16 asm("$7");
          register void *t0_19 asm("$8");
          register float fm12 asm("$f0");
          asm volatile("" : "+r"(a0_9), "+r"(a1_d));
          *((volatile float *) (&obj->f264)) = f21;
          a2_z = 0;
          asm volatile("" : "+r"(a2_z));
          *((volatile float *) (&obj->f26C)) = f20;
          fm12 = -12.0f;
          asm volatile("" : "+f"(fm12));
          a3_16 = st.slots[16];
          asm volatile("" : "+r"(a3_16));
          *((volatile u32 *) (&obj->f268)) = 0;
          t0_19 = st.slots[19];
          asm volatile("" : "+r"(t0_19));
          asm("" : : "r"(obj->subD0), "r"(obj->subD0), "r"(obj->subD0), "r"(obj->subD0), "r"(obj->subD0), "r"(obj->subD0), "r"(obj->subD0), "r"(obj->subD0), "r"(obj->subD0), "r"(obj->subD0));
          asm("" : : "r"(obj->subD0), "r"(obj->subD0), "r"(obj->subD0), "r"(obj->subD0), "r"(obj->subD0));
          obj->f260 = fm12;
          func_01B0B430(a0_9, a1_d, a2_z, a3_16, t0_19);
        }
        {
          register u32 rv0 asm("$2") = func_01B0B430(st.slots[14], obj->sub170, 1, st.slots[22], st.slots[8]);
          register void *a0p asm("$4");
          t3 = D_01B004D8;
          asm("" : "=r"(t4) : "r"(rv0));
          t2 = (u32) D_01B006C0;
          asm volatile("" : "+r"(t3), "+r"(t2) : "r"(t4));
          *((volatile u32 *) (&mp[1])) = (u32) D_01B00978;
          asm volatile("" : : "m"(mp[1]));
          {
            register u32 p9e asm("$16") = 0x9e74;
            asm volatile("" : "+r"(p9e));
            p9e = (u32) (((u8 *) obj) + p9e);
            asm volatile("" : "+r"(p9e));
            a0p = mp;
            asm volatile("" : "+r"(a0p));
            t5 = (u32) st.slots[4];
            asm volatile("" : "+r"(t5));
            *((volatile u32 *) (&msg.w[2])) = t5;
            *((volatile u32 *) (&mp[3])) = t2;
            *((volatile u32 *) (&msg.w[4])) = t3;
            *new_var = p9e;
            msg.w[5] = 0;
            func_01B15438(a0p);
            msg.w[0] = p9e;
          }
        }
      }
      msg.w[1] = 0;
      func_01B15400(mp);
      obj->timer = 0xF;
      obj->state++;
      break;
    }

    case 1:
    {
      u32 *mp;
      if (obj->timer > 0)
      {
        break;
      }
      mp = msg.w;
      mp[1] = (u32) D_01B00998;
      msg.w[0] = (u32) obj->sub810;
      func_01B0CB98(mp);
      {
        register float fz asm("$f1") = 0.0f;
        register void *a0p asm("$4");
        register float f255 asm("$f0");
        register float f64 asm("$f2");
        register float f05 asm("$f3");
        asm volatile("" : "+f"(fz));
        a0p = mp;
        f255 = 255.0f;
        f64 = 64.0f;
        asm volatile("" : "+r"(a0p), "+f"(f255), "+f"(f64));
        obj->f830 = f255;
        asm volatile("" : : "m"(obj->f830));
        obj->f83C = f64;
        asm volatile("" : : "m"(obj->f83C));
        obj->f84C = fz;
        asm volatile("" : : "m"(obj->f84C));
        obj->f838 = f255;
        asm volatile("" : : "m"(obj->f838));
        obj->f834 = f255;
        asm volatile("" : : "m"(obj->f834));
        obj->f848 = fz;
        asm volatile("" : : "m"(obj->f848));
        obj->f844 = fz;
        asm volatile("" : : "m"(obj->f844));
        obj->f840 = fz;
        asm volatile("" : : "m"(obj->f840));
        f05 = 0.05f;
        asm volatile("" : "+f"(f05));
        msg.w[0] = (u32) obj->sub810;
        ((float *) mp)[1] = f05;
        asm volatile("" : : "m"(((float *) mp)[1]));
        mp[2] = 1;
        func_01B0CDF0(a0p);
      }
      obj->state = 10;
      goto again;
    }

    case 10:
      obj->state = 11;
      obj->timer = 0x26;
      break;

    case 11:
      if (obj->timer > 0)
    {
      break;
    }
      func_01B0BAA8(obj->sub1490, obj->sub30, obj->subD0, 0, obj->sub210, obj->sub570);
      func_01B0BAA8(obj->sub58E0, obj->sub30, obj->subD0, 1, obj->sub240, obj->sub6C0);
      obj->timer = 0x28;
      obj->state++;
      break;

    case 12:
      if (obj->timer > 0)
    {
      break;
    }
      func_01B0BF68(obj->sub9D30, obj->sub30, obj->sub420, D_01B181D0, 0x60000);
      obj->timer = 0x3C;
      obj->state++;
      break;

    case 13:
      if (obj->timer > 0)
    {
      break;
    }
      obj->state = 10000;
      goto again;

    case 10000:
    {
      register u32 v1_888 asm("$3") = obj->w888;
      register u32 flags asm("$17");
      register u32 v0_tmp asm("$2") = obj->w14A8;
      register u32 a0_e98 asm("$4");
      register u32 v1_58f8 asm("$3");
      flags = v1_888 & 0x4E20;
      v0_tmp = flags & v0_tmp;
      a0_e98 = obj->wE98;
      v0_tmp &= a0_e98;
      v1_58f8 = obj->w58F8;
      flags = v0_tmp & v1_58f8;
      if (flags != 0)
      {
        st.m1 = obj->subD0;
        func_01B0F170(&st.m1);
        st.m2 = obj->subD0;
        func_01B0F068(&st.m2);
        st.m3 = obj->sub170;
        func_01B0F170(&st.m3);
        st.m4 = obj->sub170;
        func_01B0F068(&st.m4);
        st.m5 = ctx->w00;
        func_01B16D00(&st.m5);
      }
      break;
    }

  }


  obj->timer--;
}
