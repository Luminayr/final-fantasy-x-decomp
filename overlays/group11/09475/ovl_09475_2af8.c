#include "triangle_scene.h"
#include "mdc_draw.h"

extern s32 Sg_PacketGetPtr(void);
extern void func_01B05078(void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_01B05258(void *);
extern void func_01B05228(void *);

void func_01B02AF8(Matrix model)
{
    OverlayDraw draw;
    volatile OverlayDraw *ordered = &draw;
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
        draw.drawIdLo = c68;
        fadeDuration = TRIANGLE_FADE_FRAMES;
        /* DEBT(ORDER): Keep the fade divisor live instead of folding the division. */
        __asm__ volatile("" : "+r"(fadeDuration));
        ordered->blue = c128;
        p1 = mat1;
        ordered->drawIdHi = c128;
        p2 = mat2;
        ordered->x0A = 0;
        t = 128;
        ordered->u = 0;
        a0m = p1;
        ordered->v = 0;
        a1m = p2;
        ordered->red = c128;
        draw.green = c128;
        ordered->packetStart = pkt;
        draw.x0C = 0;
        draw.x0E = 0;
        draw.alpha = (s->fadeFrames * 128) / fadeDuration;
        draw.baseLevel = t;
        draw.x1C = 0;
        draw.x1D = 0;
        draw.x1E = 0;
        draw.x1F = 0;
        draw.clearPacket = 0.0f;
        draw.clearPoints = 0.0f;
        draw.clear3C = 0.0f;
        draw.x40 = 0;
        draw.x42 = 0;
        draw.clear44 = 0.0f;
        draw.clear48 = 0.0f;
        draw.lightLevel = 0;
        func_01B05078(a0m, a1m);
    }
    func_002DCE38(mat0, p2, model);
    func_002DCE38(mat0, p1, mat0);
    func_01B05258(mat3);
    func_01B05228(mat4);

    draw.matrix = mat0;
    draw.lightColors = mat3;
    draw.lightPositions = mat4;
    draw.localMatrix = model;
    op1_mdc_draw(D_01B0A078, mdcRequest(&draw), model, p2, p1);
}
