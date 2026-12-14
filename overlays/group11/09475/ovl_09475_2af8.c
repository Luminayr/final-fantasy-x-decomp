#include "triangle_scene.h"
#include "ffx/model_draw_types.h"

extern s32 Sg_PacketGetPtr(void);
extern void func_01B05078(void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_01B05258(void *);
extern void func_01B05228(void *);
extern u8 *op1_mdc_draw(MdcHdr *, OpMdDrawReq *, void *, void *, void *);

void func_01B02AF8(Matrix model)
{
    OpMdDrawReq draw;
    float mat0[4][4];
    float mat1[4][4];
    float mat2[4][4];
    float mat3[4][4];
    float mat4[4][4];
    TriangleScene *s = D_01B0A068;
    void *p1;
    void *p2;

    {
        /* DEBT(REG): Load the request flags in v1 before fetching the packet. */
        register int c28 __asm__("$3") = 28;
        draw.flags = c28;
    }
    {
        void *pkt = (void *) Sg_PacketGetPtr();
        int c128 = 128;
        int c68 = 68;
        int fadeDuration;
        /* DEBT(REG): Keep the base level in v1 across the alpha calculation. */
        register int t __asm__("$3");
        void *a0m;
        void *a1m;
        /* DEBT(ORDER): Prepare both draw ID bytes before the color stores. */
        __asm__("" : "+r"(c68) : "r"(c128) : "$7");
        /* DEBT(ORDER): Preserve the byte and halfword stores and the packet write before alpha. */
        ((u8 *)&draw.drawId)[0] = c68;
        fadeDuration = TRIANGLE_FADE_FRAMES;
        /* DEBT(ORDER): Keep the fade divisor live instead of folding the division. */
        __asm__ volatile("" : "+r"(fadeDuration));
        *(volatile u8 *)&draw.color.channel[2] = c128;
        p1 = mat1;
        ((volatile u8 *)&draw.drawId)[1] = c128;
        p2 = mat2;
        *(volatile u8 *)&draw.x0A = 0;
        t = 128;
        *(volatile int *)&draw.uv.offset.u = 0;
        a0m = p1;
        *(volatile int *)&draw.uv.offset.v = 0;
        a1m = p2;
        *(volatile u8 *)&draw.color.channel[0] = c128;
        draw.color.channel[1] = c128;
        /* DEBT(CAST): The EE packet address uses a pointer store into the 32-bit request slot. */
        *(void * volatile *)&draw.x04 = pkt;
        ((u16 *)&draw.x0C)[0] = 0;
        ((u16 *)&draw.x0C)[1] = 0;
        draw.color.channel[3] = (s->fadeFrames * 128) / fadeDuration;
        draw.baseLevel = t;
        ((u8 *)&draw.x1C)[0] = 0;
        ((u8 *)&draw.x1C)[1] = 0;
        ((u8 *)&draw.x1C)[2] = 0;
        ((u8 *)&draw.x1C)[3] = 0;
        draw.packet = 0;
        draw.points = 0;
        draw.x3C = 0;
        ((u16 *)&draw.x40)[0] = 0;
        ((u16 *)&draw.x40)[1] = 0;
        draw.x44 = 0;
        draw.x48 = 0;
        draw.lightLevel = 0;
        func_01B05078(a0m, a1m);
    }
    func_002DCE38(mat0, p2, model);
    func_002DCE38(mat0, p1, mat0);
    func_01B05258(mat3);
    func_01B05228(mat4);

    draw.matrix = mat0;
    draw.lightColors = (struct Vec4 *)mat3;
    draw.lightPositions = (struct Vec4 *)mat4;
    draw.localMatrix = model;
    op1_mdc_draw(D_01B0A078, &draw, model, p2, p1);
}
