#include "../../trail_effect.h"

extern u32 D_00303550;
extern void *D_01B00048;
extern u8 D_01B00980[];
extern u8 D_01B00A00[];
extern TrailHeader D_01B17B90;
extern void *func_002B7B20(TrailHeader *, TrailDraw *);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern u32 func_002ECF38(float);
extern void func_01B0B508(TrailQuery *);

static inline u32 stripColor(float *base, float *delta, float sample, float opacity)
{
  u32 ra = func_002ECF38(base[0] + delta[0] * sample);
  u32 bg;
  ra |= func_002ECF38(base[3] + (delta[3] * sample) * opacity) << 24;
  bg = func_002ECF38(base[2] + delta[2] * sample) << 16;
  bg |= func_002ECF38(base[1] + delta[1] * sample) << 8;
  return ra | bg;
}

void func_01B09360(void *node, void *unused)
{
  float c0[4];
  float dc0[4];
  float c1[4];
  float dc1[4];
  float v40[4];
  float tipPosition[4];
  float worldMatrix[16];
  float viewMatrix[16];
  TrailQuery query;
  TrailDraw draw;
  float alpha;
  float sample;
  float *vtx;
  float *vtx_base;
  TrailQuad *strip;
  u32 prev1;
  u32 prev0;
  /* DEBT(REG): Keep the span index across color conversions. */
  register s32 i asm("$20");
  s32 cnt;
  float (*src)[4];
  /* DEBT(REG): Retain the vertex index across point copies. */
  register s32 idx asm("$23");
  float *world;
  float *view;
  u16 *cnts;
  u8 **ptrs;
  TrailDraw *request;
  TrailHeader *header;
  s32 n;
  /* DEBT(REG): Keep the remaining segment count across calls. */
  register s32 n_s1 asm("$17");
  {
    TrailEffect *effect = node;
    alpha = effect->stripOpacity;
    if (alpha <= 0.0f)
    {
      func_002B2F18(effect->stripCallbackId);
      return;
    }
    {
      TrailRing *ring = &effect->trail->ring;
      /* DEBT(REG): Clamp the sample count in the segment register. */
      register s32 n0 asm("$17");
      query.ring = ring;
      func_01B0B508(&query);
      n0 = ring->count;
      if (n0 >= 16)
      {
        n0 = 16;
      }
      else if (n0 < 2)
      {
        return;
      }
      {
        TrailTransform *tip = effect->tip;
        /* DEBT(REG): Reuse the count register for the number of segments. */
        register s32 nm1 asm("$17");
        /* DEBT(REG): Stage the tip destination in the first copy argument. */
        register float *a0_v50 asm("$4");
        float *a1_d0;
        /* DEBT(ORDER): Load the tip before converting the sample count. */
        asm volatile("" : "+r"(tip));
        sample = (float) n0;
        nm1 = n0 - 1;
        a0_v50 = tipPosition;
        /* DEBT(ORDER): Form the destination before taking the translation address. */
        asm volatile("" : "+r"(a0_v50));
        a1_d0 = tip->world[3];
        n = nm1;
        /* DEBT(FAKE): Separate the two live ranges of the segment counter. */
        asm("" : : : "$17");
        i = 1;
        func_002DD0B0(a0_v50, a1_d0);
      }
    }
    world = worldMatrix;
    func_002DCE38(world, D_01B00A00, trailWorldMatrix(effect));
    {
      u32 d2;
      /* DEBT(REG): Reserve a0 until the view matrix is ready. */
      register u32 d4 asm("$4");
      u32 d7;
      /* DEBT(REG): Pass the view destination through a0. */
      register void *a0_mA0 asm("$4");
      void *a1_980;
      /* DEBT(FAKE): Occupy temporary registers between matrix calls. */
      asm volatile("" : "=r"(d2), "=r"(d4));
      view = viewMatrix;
      /* DEBT(FAKE): Carry the artificial dependency to the second transform. */
      asm("" : "=r"(d7) : "r"(d2), "r"(d4));
      a1_980 = D_01B00980;
      a0_mA0 = view;
      /* DEBT(ORDER): Keep both matrix arguments live until the second transform. */
      asm("" : "+r"(a0_mA0), "+r"(a1_980) : "r"(d7) : "memory");
      func_002DCE38(a0_mA0, a1_980, trailWorldMatrix(effect));
    }
  }
  header = &D_01B17B90;
  {
    /* DEBT(REG): Keep the aligned vertex base in fp across calls. */
    register float *vtx_tmp asm("$30");
    /* DEBT(REG): Reuse a2 for the vertex base before computing packet offsets. */
    register float *vtx_a2 asm("$6");
    TrailPrim *prim_v1;
    u32 vertexOffset;
    /* DEBT(REG): Hold the primitive offset in a2 until the header store. */
    register u32 primitiveOffset asm("$6");
    TrailHeader *pkt_a0;
    TrailHeader *pkt_v0;
    TrailHeader *pkt_t1;
    /* DEBT(REG): Set up the vertex count in a1 before the offsets. */
    register u16 vertexCount asm("$5");
    float f2_div;
    float f1_255;
    float f0_1;
    float *a0_vtx;
    /* DEBT(REG): Pass the tip as the second copy argument. */
    register float *a1_v50 asm("$5");
    /* DEBT(REG): Hold the quad primitive type in t1 across header stores. */
    register u8 t1_4 asm("$9");
    /* DEBT(REG): Reuse a2 for the primitive count. */
    register s32 n_a2 asm("$6");

    pkt_a0 = header;
    vtx_tmp = (float *) ((((u32) pkt_a0) + sizeof(TrailHeader) + 15) & 0xFFFFFFF0U);
    pkt_t1 = header;
    /* DEBT(ORDER): Align the vertices before setting the blend state. */
    asm volatile("" : "+r"(vtx_tmp), "+r"(pkt_t1));
    vertexCount = 17;
    *((float * volatile *) (&vtx_base)) = vtx_tmp;
    vtx = vtx_tmp;
    {
      u8 b16_v = 0x48;
      /* DEBT(ORDER): Materialize alpha before the vertex count. */
      asm volatile("" : "+r"(b16_v));
      ((volatile TrailHeader *)pkt_t1)->blend.b.alpha = b16_v;
    }
    vtx_a2 = vtx_tmp;
    pkt_v0 = header;
    vertexOffset = ((u32) vtx_a2) - ((u32) pkt_a0);
    /* DEBT(ORDER): Compute the vertex offset before the color slope. */
    asm volatile("" : "+r"(vertexOffset), "+r"(pkt_v0));
    f2_div = 64.0f;
    /* DEBT(ORDER): Keep the slope numerator separate from the division. */
    asm volatile("" : "+f"(f2_div));
    ((volatile TrailHeader *)pkt_v0)->vc = vertexCount;
    {
      /* DEBT(REG): Use a0 for the single primitive group. */
      register u16 h10_v asm("$4") = 1;
      ((volatile TrailHeader *)pkt_v0)->pc = h10_v;
    }
    prim_v1 = (TrailPrim *) (((u8 *) vtx_a2) + 0x110);
    /* DEBT(ORDER): Set the primitive address before dividing the slope. */
    asm volatile("" : "+r"(prim_v1));
    f2_div = f2_div / sample;
    a0_vtx = *((float * volatile *) (&vtx_base));
    /* DEBT(ORDER): Reload the vertex pointer before clearing the model flags. */
    asm volatile("" : "+r"(a0_vtx));
    ((volatile TrailHeader *)&D_01B17B90)->flag = 0;
    {
      /* DEBT(REG): Reserve t0 during primitive offset calculation. */
      register u32 d8 asm("$8");
      /* DEBT(FAKE): Model the unused t0 definition during header setup. */
      asm volatile("" : "=r"(d8));
      primitiveOffset = ((u32) prim_v1) - ((u32) pkt_t1);
    }
    ((volatile TrailHeader *)pkt_v0)->blend.b.alphafix = 0;
    t1_4 = 4;
    ((volatile TrailHeader *)pkt_v0)->nc = 0;
    a1_v50 = tipPosition;
    /* DEBT(ORDER): Form the tip argument before writing packet offsets. */
    asm volatile("" : "+r"(a1_v50));
    ((volatile TrailHeader *)pkt_v0)->pa = primitiveOffset;
    strip = (TrailQuad *)(prim_v1 + 1);
    ((volatile TrailHeader *)pkt_v0)->va = vertexOffset;
    ((volatile TrailHeader *)pkt_v0)->na = 0;
    ((volatile TrailHeader *)pkt_v0)->vna = 0;
    ((volatile TrailPrim *)prim_v1)->ptype = t1_4;
    ((volatile TrailPrim *)prim_v1)->flag = 0;
    ((volatile TrailPrim *)prim_v1)->tex0 = 0;
    f1_255 = 255.0f;
    /* DEBT(ORDER): Keep the blue scale live through color setup. */
    asm volatile("" : "+f"(f1_255));
    f0_1 = 1.0f;
    /* DEBT(ORDER): Separate the unit scale load from the segment count reload. */
    asm volatile("" : "+f"(f0_1) : : "$17");
    n_a2 = n;
    /* DEBT(ORDER): Load the primitive count before storing colors. */
    asm volatile("" : "+r"(n_a2));
    *((volatile float *) (&c1[2])) = f1_255;
    *((volatile float *) (&dc1[3])) = f2_div;
    *((volatile float *) (&v40[3])) = f0_1;
    ((volatile TrailPrim *)prim_v1)->pc = n_a2;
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
    u8 **ptr_p;
    /* DEBT(REG): Keep both span bases across color conversions. */
    register u8 **r_ptrs asm("$16");
    u16 *cnt_p;
    {
      /* DEBT(REG): Hold the draw request in v0 before spilling it. */
      register TrailDraw *r_pf0 asm("$2") = &draw;
      /* DEBT(REG): Take the span count address in t1 before spilling it. */
      register u16 *r_cnts asm("$9") = query.count;
      /* DEBT(ORDER): Finish both stack addresses before loading the spans. */
      asm volatile("" : "+r"(r_pf0), "+r"(r_cnts));
      request = r_pf0;
      r_ptrs = query.points;
      cnts = r_cnts;
    }
    ptr_p = &query.points[1];
    cnt_p = &query.count[1];
    for (; i >= 0; ptr_p--, i--, cnt_p--)
    {
      cnt = *cnt_p;
      if (cnt > 0)
      {
        ptrs = r_ptrs;
        prev0 = stripColor(c0, dc0, sample, alpha);
        prev1 = stripColor(c1, dc1, sample, alpha);
        src = (float (*)[4])*ptr_p + cnt - 1;
        i--;
        next_idx = 1;
        goto first_copy;
      }
    }

    goto finish;
    while (i >= 0)
    {
      {
        /* DEBT(REG): Address the count table through a0. */
        register u16 *p_cnts asm("$4") = cnts;
        /* DEBT(REG): Keep the selected count address in v0. */
        register u16 *c_ptr asm("$2");
        /* DEBT(REG): Keep the selected point address in v1. */
        register u8 **pp asm("$3");
        s32 c;
        /* DEBT(REG): Reuse a0 for the end of the selected span. */
        register float (*base_a0)[4] asm("$4");
        /* DEBT(ORDER): Load the count table before indexing the span. */
        asm("" : "+r"(p_cnts));
        c_ptr = &p_cnts[i];
        {
          /* DEBT(REG): Use a1 for the point table while indexing the count. */
          register u8 **p_a1 asm("$5") = ptrs;
          /* DEBT(ORDER): Keep the point table separate from its indexed address. */
          asm("" : "+r"(p_a1));
          pp = &p_a1[i];
        }
        /* DEBT(ORDER): Compute both addresses before loading the span. */
        asm("" : "+r"(c_ptr), "+r"(pp));
        c = *c_ptr;
        base_a0 = (float (*)[4])*pp;
        {
          u32 off_v0 = (u32)c * sizeof(*base_a0);
          cnt = c;
          base_a0 = (float (*)[4]) (((u8 *) base_a0) + off_v0);
          src = base_a0 - 1;
        }
      }
      if (cnt > 0)
      {
        i--;
        if (n_s1 > 0)
        {
          /* DEBT(REG): Use a2 for the loop termination test. */
          register s32 n_a2 asm("$6");
          do
          {
            n = --n_s1;
            ((volatile TrailQuad *)strip)->colors[1] = prev1;
            strip->colors[0] = prev0;
            prev0 = stripColor(c0, dc0, sample, alpha);
            prev1 = stripColor(c1, dc1, sample, alpha);
            strip->colors[2] = prev0;
            strip->colors[3] = prev1;
            strip->indices[2] = 0;
            strip->indices[0] = 0;
            strip->indices[1] = idx;
            next_idx = idx + 1;
            strip->indices[3] = next_idx;
            strip++;
            first_copy:
            vtx += 4;

            idx = next_idx;
            func_002DD0B0(vtx, src);
            src--;
            vtx[3] = 1.0f;
            sample -= 1.0f;
            n_s1 = n;
            /* DEBT(ORDER): Update the saved segment count before testing the span boundary. */
            asm("" : "+r"(n_s1));
            if ((--cnt) <= 0)
            {
              break;
            }
            n_a2 = n;
            /* DEBT(ORDER): Test the remaining count separately from the span length. */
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
    u32 v1_c = 0x80808080U;
    u32 t0_3550;
    /* DEBT(REG): Keep the draw flags in a2 until the request store. */
    register u32 a2_2404 asm("$6");
    void *packet;
    u32 a3_48;
    ((volatile TrailPrim *)strip)->ptype = -1;
    a2_2404 = 0x2404;
    t0_3550 = D_00303550;
    {
      /* DEBT(REG): Reserve a0 before the packet cursor load. */
      register u32 d4 asm("$4");
      /* DEBT(REG): Reserve a1 before the packet cursor load. */
      register u32 d5 asm("$5");
      /* DEBT(REG): Reserve a3 before the packet cursor load. */
      register u32 d7 asm("$7");
      /* DEBT(FAKE): Occupy argument registers during packet cursor setup. */
      asm volatile("" : "=r"(d4), "=r"(d5), "=r"(d7));
      packet = D_01B00048;
      /* DEBT(FAKE): Tie the cursor load to the temporary argument registers. */
      asm volatile("" : "+r"(packet) : "r"(d4), "r"(d5), "r"(d7));
    }
    a3_48 = 0x48;
    ((volatile TrailDraw *)&draw)->flags = a2_2404;
    {
      void *a0_pkt = header;
      /* DEBT(ORDER): Set the model argument before storing the draw color. */
      asm volatile("" : "+r"(a0_pkt));
      ((volatile TrailDraw *)&draw)->color = v1_c;
      {
        /* DEBT(REG): Keep the shared projection matrix in v1 for repeated stores. */
        register void *v1_m60 asm("$3") = world;
        void *a2_vtx;
        /* DEBT(REG): Hold the lighting matrix in t1 during draw setup. */
        register void *t1_mA0 asm("$9");
        /* DEBT(REG): Pass the draw request in a1. */
        register void *a1_pf0 asm("$5");
        a2_vtx = vtx_base;
        t1_mA0 = view;
        /* DEBT(ORDER): Form the lighting matrix address before the request pointer. */
        asm volatile("" : "+r"(t1_mA0));
        a1_pf0 = request;
        /* DEBT(ORDER): Set the request argument before writing material and vertices. */
        asm volatile("" : "+r"(a1_pf0));
        ((volatile TrailDraw *)&draw)->material = a3_48;
        ((volatile TrailDraw *)&draw)->vertices = a2_vtx;
        ((volatile TrailDraw *)&draw)->context = t0_3550;
        ((volatile TrailDraw *)&draw)->light = t1_mA0;
        ((volatile TrailDraw *)&draw)->projection[3] = v1_m60;
        ((volatile TrailDraw *)&draw)->packet = packet;
        ((volatile TrailDraw *)&draw)->zero1C = 0;
        ((volatile TrailDraw *)&draw)->normals = 0;
        ((volatile TrailDraw *)&draw)->zeroC = 0;
        ((volatile TrailDraw *)&draw)->offset = 0;
        ((volatile TrailDraw *)&draw)->zero40 = 0;
        ((volatile TrailDraw *)&draw)->projection[0] = v1_m60;
        ((volatile TrailDraw *)&draw)->override = v1_m60;
        /* DEBT(ORDER): Complete the override store before the final two matrix stores. */
        asm volatile("" : : "m"(draw.override));
        draw.projection[2] = v1_m60;
        draw.projection[1] = v1_m60;
        {
          void *ret = func_002B7B20(a0_pkt, a1_pf0);
          u32 d3;
          /* DEBT(FAKE): Model an unused temporary after the draw call. */
          asm volatile("" : "=r"(d3));
          D_01B00048 = ret;
          /* DEBT(FAKE): Keep the temporary live through the packet cursor store. */
          asm volatile("" : : "r"(d3));
        }
      }
    }
  }
}
