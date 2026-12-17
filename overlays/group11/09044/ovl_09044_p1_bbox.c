#include "common.h"
#include "ffx/types.h"
#include "ffx/mdc_model.h"
#include "vu0.h"

/* Bounding-box helper linked into every p1 effect overlay: a byte-identical copy of resident func_002B7EA0
 * (src/game/op/op_2B6B50.c). Keep the two in step. */

void func_002B56D8(void *dst, void *a, void *b);

/* Transforms every vertex of every mesh of model and grows the box [min, max] (xyz) around them. */
void func_01B02F68(MdcHdr *model, void *view, float *min, float *max)
{
    float m[4][4];
    register OmdH *mesh __asm__("$16"); /* DEBT(REG): hold the OMD base while resolving the vertex table. */
    register Vec4 *v __asm__("$17"); /* DEBT(REG): preserve the vertex cursor across the matrix call. */
    register int k __asm__("$18"); /* DEBT(REG): count down vertices in the VU loop delay slot. */
    register MdcModelEntry *part __asm__("$19"); /* DEBT(REG): retain the entry across matrix calls. */
    int n;

    min[2] = 16777216.0f;
    min[1] = 16777216.0f;
    min[0] = 16777216.0f;
    max[2] = -16777216.0f;
    max[1] = -16777216.0f;
    max[0] = -16777216.0f;
    VU0_LQC2(16, 0, min);
    VU0_LQC2(17, 0, max);
    n = model->count;
    part = model->entries;
    if (n <= 0)
        goto end; /* DEBT(GOTO): preserve ee-gcc CFG */
next:
    mesh = (OmdH *)part->pkt;
    v = (Vec4 *)(mesh->va + (int)mesh);
    k = mesh->vc;
    func_002B56D8(m, view, part->mat);
    VU0_LQC2(28, 0x0, m);
    VU0_LQC2(29, 0x10, m);
    VU0_LQC2(30, 0x20, m);
    VU0_LQC2(31, 0x30, m);
loop:
    /* DEBT(FAKE): directives only. The original loop test was assembled in noreorder mode with the trapping
     * decrement in the delay slot of the blez; gcc never puts an asm statement in a delay slot. */
    __asm__ volatile(".set noreorder");
    if (k <= 0)
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
    __asm__ volatile("addi %0, %0, -1" : "+r"(k));
    __asm__ volatile(".set reorder");
    VU0_LQC2(24, 0, v);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf0w");
    VU0_OP("vmini.xyz $vf16, $vf16, $vf24");
    VU0_OP("vmax.xyz $vf17, $vf17, $vf24");
    v++;
    goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    /* DEBT(FAKE): an empty loop; its loop note gives the label below the 8-byte loop alignment (the nop before it). */
    do {
    } while (0);
done:
    __asm__ volatile("" : "+r"(n)); /* DEBT(ORDER): count down after the inner loop, not in its exit delay slot. */
    n--;
    part++;
    if (n > 0)
        goto next; /* DEBT(GOTO): preserve ee-gcc CFG */
end:
    VU0_SQC2(16, 0, min);
    VU0_SQC2(17, 0, max);
}
