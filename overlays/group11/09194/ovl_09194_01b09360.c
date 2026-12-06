#include "common.h"

typedef struct 
{
  u8 pad00[0x26];
  u16 h26;
} TrailObj9360;
typedef struct 
{
  u8 pad00[0x920];
  u8 *p920;
  TrailObj9360 *p924;
  u8 *p928;
  u8 pad92C[8];
  float f934;
  u8 pad938[0x0C];
  s32 w944;
} Node9360;
typedef struct 
{
  void *p0;
  u16 cnt[2];
  float (*ptr[2])[4];
} MsgB508;
typedef struct 
{
  u32 w00;
  u32 w04;
  u32 w08;
  u32 w0C;
  u16 h10;
  u16 h12;
  u16 h14;
  u8 b16;
  u8 b17;
  u32 w18;
  u32 w1C;
} PktHdr9360;
typedef struct 
{
  u8 b00;
  u8 b01;
  u16 h02;
  u32 w04;
  unsigned long d08;
} PrimHdr9360;
typedef struct 
{
  u32 col0;
  u32 col1;
  u32 col2;
  u32 col3;
  u16 h10;
  u16 h12;
  u16 h14;
  u16 h16;
} Strip9360;
typedef struct 
{
  u32 w00;
  u32 w04;
  u8 b08;
  u8 pad09[3];
  u32 w0C;
  unsigned long d10;
  u32 w18;
  u32 w1C;
  void *p20;
  void *p24;
  void *p28;
  void *p2C;
  void *p30;
  s32 w34;
  void *p38;
  u32 w3C;
  u32 w40;
  void *p44;
  u8 pad48[0x28];
} DrawParam9360;
extern u32 D_00303550;
extern s32 D_01B00048;
extern u8 D_01B00980[];
extern u8 D_01B00A00[];
extern PktHdr9360 D_01B17B90;
extern void func_002B2F18(s32);
extern s32 func_002B7B20(void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern u32 func_002ECF38(float);
extern void func_01B0B508(void *);

void func_01B09360(Node9360 *s2_arg)
{
  float c0[4];
  float dc0[4];
  float c1[4];
  float dc1[4];
  float v40[4];
  float v50[4];
  float mat60[16];
  float matA0[16];
  MsgB508 mE0;
  DrawParam9360 pF0;
  float alpha;
  float fn;
  float *vtx;
  float *vtx_base;
  PrimHdr9360 *prim;
  register Strip9360 *strip asm("$18");
  register u32 prev1 asm("$16");
  register u32 prev0 asm("$22");
  PktHdr9360 *new_var;
  register s32 i asm("$20");
  s32 cnt;
  float (*src)[4];
  register s32 idx asm("$23");
  float *p_mat60;
  float *p_matA0;
  u16 *cnts;
  float (**ptrs)[4];
  DrawParam9360 *p_pF0;
  PktHdr9360 *new_var2;
  s32 n;
  register s32 n_s1 asm("$17");
  {
    register Node9360 *s2 asm("$18") = s2_arg;
    asm("" : "+r"(s2));
    alpha = s2->f934;
    if (alpha <= 0.0f)
    {
      func_002B2F18(s2->w944);
      return;
    }
    {
      TrailObj9360 *s0 = s2->p924;
      register s32 n0 asm("$17");
      mE0.p0 = s0;
      func_01B0B508(&mE0);
      n0 = s0->h26;
      if (n0 >= 16)
      {
        n0 = 16;
      }
      else if (n0 < 2)
      {
        return;
      }
      {
        u8 *p928 = s2->p928;
        register s32 nm1 asm("$17");
        register float *a0_v50 asm("$4");
        register u8 *a1_d0 asm("$5");
        asm volatile("" : "+r"(p928));
        fn = (float) n0;
        nm1 = n0 - 1;
        asm("" : "+r"(nm1));
        a0_v50 = v50;
        asm volatile("" : "+r"(a0_v50));
        a1_d0 = p928 + 0xD0;
        asm("" : "+r"(a1_d0));
        n = nm1;
        asm("" : : : "$17");
        i = 1;
        func_002DD0B0(a0_v50, a1_d0);
      }
    }
    p_mat60 = mat60;
    func_002DCE38(p_mat60, D_01B00A00, s2->p920 + 0xA0);
    {
      register u32 d2 asm("$2");
      register u32 d4 asm("$4");
      register u32 d7 asm("$7");
      register void *a0_mA0 asm("$4");
      register void *a1_980 asm("$5");
      asm volatile("" : "=r"(d2), "=r"(d4));
      p_matA0 = matA0;
      asm("" : "=r"(d7) : "r"(d2), "r"(d4));
      a1_980 = D_01B00980;
      a0_mA0 = p_matA0;
      asm("" : "+r"(a0_mA0), "+r"(a1_980) : "r"(d7) : "memory");
      func_002DCE38(a0_mA0, a1_980, s2->p920 + 0xA0);
    }
  }
  new_var2 = &D_01B17B90;
  {
    register float *vtx_tmp asm("$30");
    register float *vtx_a2 asm("$6");
    register PrimHdr9360 *prim_v1 asm("$3");
    register u32 w08_val asm("$7");
    register u32 w04_val asm("$6");
    PktHdr9360 *pkt_a0;
    PktHdr9360 *pkt_v0;
    PktHdr9360 *pkt_t1;
    register u16 h12_val asm("$5");
    register float f2_div asm("$f2");
    register float f1_255 asm("$f1");
    register float f0_1 asm("$f0");
    register float *a0_vtx asm("$4");
    register float *a1_v50 asm("$5");
    register u8 t1_4 asm("$9");
    register s32 n_a2 asm("$6");

    pkt_a0 = new_var2;
    vtx_tmp = (float *) ((((u32) pkt_a0) + 0x2F) & 0xFFFFFFF0U);
    pkt_t1 = new_var2;
    asm volatile("" : "+r"(vtx_tmp), "+r"(pkt_t1));
    h12_val = 17;
    asm volatile("" : "+r"(h12_val));
    *((float * volatile *) (&vtx_base)) = vtx_tmp;
    vtx = vtx_tmp;
    {
      register u8 b16_v asm("$2") = 0x48;
      asm volatile("" : "+r"(b16_v));
      *((volatile u8 *) (&pkt_t1->b16)) = b16_v;
    }
    vtx_a2 = vtx_tmp;
    asm volatile("" : "+r"(vtx_a2));
    pkt_v0 = new_var2;
    w08_val = ((u32) vtx_a2) - ((u32) pkt_a0);
    asm volatile("" : "+r"(w08_val), "+r"(pkt_v0));
    f2_div = 64.0f;
    asm volatile("" : "+f"(f2_div));
    *((volatile u16 *) (&pkt_v0->h12)) = h12_val;
    {
      register u16 h10_v asm("$4") = 1;
      asm volatile("" : "+r"(h10_v));
      *((volatile u16 *) (&pkt_v0->h10)) = h10_v;
    }
    prim_v1 = (PrimHdr9360 *) (((u8 *) vtx_a2) + 0x110);
    asm volatile("" : "+r"(prim_v1));
    prim = prim_v1;
    f2_div = f2_div / fn;
    asm volatile("" : "+f"(f2_div));
    a0_vtx = *((float * volatile *) (&vtx_base));
    asm volatile("" : "+r"(a0_vtx));
    *((volatile u32 *) (&D_01B17B90.w00)) = 0;
    {
      register u32 d8 asm("$8");
      asm volatile("" : "=r"(d8));
      w04_val = ((u32) prim_v1) - ((u32) pkt_t1);
      asm volatile("" : "+r"(w04_val) : "r"(d8));
    }
    *((volatile u8 *) (&pkt_v0->b17)) = 0;
    t1_4 = 4;
    asm volatile("" : "+r"(t1_4));
    *((volatile u16 *) (&pkt_v0->h14)) = 0;
    asm volatile("" : : "m"(pkt_v0->h14));
    a1_v50 = v50;
    asm volatile("" : "+r"(a1_v50));
    *((volatile u32 *) (&pkt_v0->w04)) = w04_val;
    strip = (Strip9360 *) (((u8 *) prim_v1) + 0x10);
    asm volatile("" : "+r"(strip));
    *((volatile u32 *) (&pkt_v0->w08)) = w08_val;
    *((volatile u32 *) (&pkt_v0->w0C)) = 0;
    *((volatile u32 *) (&pkt_v0->w1C)) = 0;
    *((volatile u8 *) (&prim_v1->b01)) = t1_4;
    *((volatile u8 *) (&prim_v1->b00)) = 0;
    *((volatile unsigned long *) (&prim_v1->d08)) = 0;
    f1_255 = 255.0f;
    asm volatile("" : "+f"(f1_255));
    f0_1 = 1.0f;
    asm volatile("" : "+f"(f0_1) : : "$17");
    n_a2 = n;
    asm volatile("" : "+r"(n_a2));
    *((volatile float *) (&c1[2])) = f1_255;
    *((volatile float *) (&dc1[3])) = f2_div;
    *((volatile float *) (&v40[3])) = f0_1;
    *((volatile u16 *) (&prim_v1->h02)) = n_a2;
    *((volatile float *) (&c0[0])) = 0.0f;
    *((volatile float *) (&c0[1])) = 0.0f;
    *((volatile float *) (&c0[2])) = f1_255;
    c0[3] = 0.0f;
    dc0[0] = 0.0f;
    dc0[1] = 0.0f;
    dc0[2] = 0.0f;
    dc0[3] = 0.0f;
    c1[0] = 0.0f;
    c1[1] = 0.0f;
    c1[3] = 0.0f;
    dc1[0] = 0.0f;
    dc1[1] = 0.0f;
    dc1[2] = 0.0f;
    func_002DD0B0(a0_vtx, a1_v50);
  }
  {
    s32 next_idx;
    float (**ptr_p)[4];
    register float (**r_ptrs)[4] asm("$16");
    register u16 *cnt_p asm("$2");
    {
      register DrawParam9360 *r_pf0 asm("$2") = &pF0;
      register u16 *r_cnts asm("$9") = mE0.cnt;
      asm volatile("" : "+r"(r_pf0), "+r"(r_cnts));
      p_pF0 = r_pf0;
      asm volatile("" : : "r"(r_pf0));
      r_ptrs = mE0.ptr;
      asm volatile("" : "+r"(r_ptrs));
      cnts = r_cnts;
      asm volatile("" : : "r"(r_cnts));
    }
    ptr_p = &mE0.ptr[1];
    asm volatile("" : "+r"(ptr_p));
    cnt_p = &mE0.cnt[1];
    asm("" : "+r"(cnt_p));
    for (; i >= 0; ptr_p--, i--, cnt_p--)
    {
      cnt = *cnt_p;
      if (cnt > 0)
      {
        register u32 t0 asm("$17");
        u32 t1;
        ptrs = r_ptrs;
        t0 = func_002ECF38(c0[0] + (dc0[0] * fn));
        t0 |= func_002ECF38(c0[3] + ((dc0[3] * fn) * alpha)) << 24;
        t1 = func_002ECF38(c0[2] + (dc0[2] * fn)) << 16;
        t1 |= func_002ECF38(c0[1] + (dc0[1] * fn)) << 8;
        prev0 = t0 | t1;
        t0 = func_002ECF38(c1[0] + (dc1[0] * fn));
        t0 |= func_002ECF38(c1[3] + ((dc1[3] * fn) * alpha)) << 24;
        t1 = func_002ECF38(c1[2] + (dc1[2] * fn)) << 16;
        t1 |= func_002ECF38(c1[1] + (dc1[1] * fn)) << 8;
        prev1 = t0 | t1;
        src = ((*ptr_p) + cnt) - 1;
        i--;
        next_idx = 1;
        goto first_copy;
      }
    }

    goto finish;
    while (i >= 0)
    {
      {
        register u16 *p_cnts asm("$4") = cnts;
        register u16 *c_ptr asm("$2");
        register float (**pp)[4] asm("$3");
        register s32 c asm("$5");
        register float (*base_a0)[4] asm("$4");
        asm("" : "+r"(p_cnts));
        c_ptr = (u16 *) (((u8 *) p_cnts) + (i << 1));
        {
          register float (**p_a1)[4] asm("$5") = ptrs;
          asm("" : "+r"(p_a1));
          pp = (float (**)[4]) (((u8 *) p_a1) + (i << 2));
        }
        asm("" : "+r"(c_ptr), "+r"(pp));
        c = *c_ptr;
        asm("" : "+r"(c));
        base_a0 = *pp;
        asm("" : "+r"(base_a0));
        {
          register u32 off_v0 asm("$2") = ((u32) c) << 4;
          asm volatile("" : "+r"(off_v0));
          cnt = c;
          asm volatile("" : "+r"(cnt));
          base_a0 = (float (*)[4]) (((u8 *) base_a0) + off_v0);
          asm("" : "+r"(base_a0));
          src = base_a0 - 1;
        }
      }
      if (cnt > 0)
      {
        asm("" : : "r"(i), "r"(i), "r"(i), "r"(i));
        i--;
        if (n_s1 > 0)
        {
          register s32 n_a2 asm("$6");
          do
          {
            register u32 t0 asm("$17");
            register u32 t1 asm("$16");
            n = --n_s1;
            *((volatile u32 *) (&strip->col1)) = prev1;
            strip->col0 = prev0;
            t0 = func_002ECF38(c0[0] + (dc0[0] * fn));
            t0 |= func_002ECF38(c0[3] + ((dc0[3] * fn) * alpha)) << 24;
            t1 = func_002ECF38(c0[2] + (dc0[2] * fn)) << 16;
            t1 |= func_002ECF38(c0[1] + (dc0[1] * fn)) << 8;
            prev0 = t0 | t1;
            t0 = func_002ECF38(c1[0] + (dc1[0] * fn));
            t0 |= func_002ECF38(c1[3] + ((dc1[3] * fn) * alpha)) << 24;
            t1 = func_002ECF38(c1[2] + (dc1[2] * fn)) << 16;
            t1 |= func_002ECF38(c1[1] + (dc1[1] * fn)) << 8;
            prev1 = t0 | t1;
            strip->col2 = prev0;
            strip->col3 = prev1;
            strip->h14 = 0;
            strip->h10 = 0;
            strip->h12 = idx;
            next_idx = idx + 1;
            strip->h16 = next_idx;
            strip++;
            first_copy:
            vtx += 4;

            idx = next_idx;
            func_002DD0B0(vtx, src);
            src--;
            vtx[3] = 1.0f;
            fn -= 1.0f;
            n_s1 = n;
            asm("" : "+r"(n_s1));
            if ((--cnt) <= 0)
            {
              break;
            }
            n_a2 = n;
            asm("" : "+r"(n_a2));
          }
          while (n_a2 > 0);
        }
      }
      else
      {
        i--;
      }
    }

  }
  finish:
  {
    register u32 v1_c asm("$3") = 0x80808080U;
    register u32 t0_3550 asm("$8");
    register u32 a2_2404 asm("$6");
    register s32 v0_48 asm("$2");
    register u32 a3_48 asm("$7");
    *(((volatile s8 *) strip) + 1) = -1;
    asm volatile("" : "+r"(v1_c));
    a2_2404 = 0x2404;
    t0_3550 = D_00303550;
    asm volatile("" : "+r"(t0_3550), "+r"(a2_2404));
    {
      register u32 d4 asm("$4");
      register u32 d5 asm("$5");
      register u32 d7 asm("$7");
      asm volatile("" : "=r"(d4), "=r"(d5), "=r"(d7));
      v0_48 = D_01B00048;
      asm volatile("" : "+r"(v0_48) : "r"(d4), "r"(d5), "r"(d7));
    }
    a3_48 = 0x48;
    asm volatile("" : "+r"(a3_48));
    *((volatile u32 *) (&pF0.w00)) = a2_2404;
    {
      register void *a0_pkt asm("$4") = new_var2;
      asm volatile("" : "+r"(a0_pkt));
      *((volatile u32 *) (&pF0.w18)) = v1_c;
      {
        register void *v1_m60 asm("$3") = p_mat60;
        register void *a2_vtx asm("$6");
        register void *t1_mA0 asm("$9");
        register void *a1_pf0 asm("$5");
        asm volatile("" : "+r"(v1_m60));
        a2_vtx = vtx_base;
        asm volatile("" : "+r"(a2_vtx));
        t1_mA0 = p_matA0;
        asm volatile("" : "+r"(t1_mA0));
        a1_pf0 = p_pF0;
        asm volatile("" : "+r"(a1_pf0));
        *((volatile u8 *) (&pF0.b08)) = a3_48;
        *((void * volatile *) (&pF0.p38)) = a2_vtx;
        *((volatile u32 *) (&pF0.w04)) = t0_3550;
        *((void * volatile *) (&pF0.p30)) = t1_mA0;
        *((void * volatile *) (&pF0.p2C)) = v1_m60;
        *((volatile s32 *) (&pF0.w34)) = v0_48;
        *((volatile u32 *) (&pF0.w1C)) = 0;
        *((volatile u32 *) (&pF0.w3C)) = 0;
        *((volatile u32 *) (&pF0.w0C)) = 0;
        *((volatile unsigned long *) (&pF0.d10)) = 0;
        *((volatile u32 *) (&pF0.w40)) = 0;
        *((void * volatile *) (&pF0.p20)) = v1_m60;
        *((void * volatile *) (&pF0.p44)) = v1_m60;
        asm volatile("" : : "m"(pF0.p44));
        pF0.p28 = v1_m60;
        pF0.p24 = v1_m60;
        {
          register s32 ret asm("$2") = func_002B7B20(a0_pkt, a1_pf0);
          register u32 d3 asm("$3");
          asm volatile("" : "=r"(d3));
          D_01B00048 = ret;
          asm volatile("" : : "r"(d3));
        }
      }
    }
  }
}
