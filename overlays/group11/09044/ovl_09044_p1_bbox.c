#include "common.h"
#include "vu0.h"

/* Bounding-box helper linked into every p1 effect overlay: a byte-identical copy of resident func_002B7EA0
 * (src/game/op/op_2B6B50.c). Keep the two in step. */

void func_002B56D8(void *dst, void *a, void *b);

/* One mesh of a bounding-box model: its vertex quads start off bytes from the mesh header. */
typedef struct {
    u8 pad0[8];
    s32 off;
    u8 pad1[6];
    s16 count;
} BboxMesh;

typedef struct {
    BboxMesh *mesh;
    void *mtx;
    u8 pad[8];
} BboxPart;

typedef struct {
    u8 pad0[4];
    u16 count;
    u8 pad1[10];
    BboxPart parts[1];
} BboxModel;

/* Transforms every vertex of every mesh of model and grows the box [min, max] (xyz) around them. */
void func_01B02F68(BboxModel *model, void *view, float *min, float *max)
{
    float m[4][4];
    /* DEBT(REG): mesh, vertex pointer, vertex count and part in s0..s3, as in the original. */
    register BboxMesh *mesh __asm__("$16");
    register u8 *v __asm__("$17");
    register int k __asm__("$18");
    register BboxPart *part __asm__("$19");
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
    part = model->parts;
    if (n <= 0)
        goto end;
next:
    mesh = part->mesh;
    v = (u8 *)(mesh->off + (int)mesh);
    k = mesh->count;
    func_002B56D8(m, view, part->mtx);
    VU0_LQC2(28, 0x0, m);
    VU0_LQC2(29, 0x10, m);
    VU0_LQC2(30, 0x20, m);
    VU0_LQC2(31, 0x30, m);
loop:
    /* DEBT(FAKE): directives only. The original loop test was assembled in noreorder mode with the trapping
     * decrement in the delay slot of the blez; gcc never puts an asm statement in a delay slot. */
    __asm__ volatile(".set noreorder");
    if (k <= 0)
        goto done;
    __asm__ volatile("addi %0, %0, -1" : "+r"(k));
    __asm__ volatile(".set reorder");
    VU0_LQC2(24, 0, v);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf0w");
    VU0_OP("vmini.xyz $vf16, $vf16, $vf24");
    VU0_OP("vmax.xyz $vf17, $vf17, $vf24");
    v += 0x10;
    goto loop;
    /* DEBT(FAKE): an empty loop; its loop note gives the label below the 8-byte loop alignment (the nop before it). */
    do {
    } while (0);
done:
    __asm__ volatile("" : "+r"(n)); /* DEBT(ORDER): count down after the inner loop, not in its exit delay slot. */
    n--;
    part++;
    if (n > 0)
        goto next;
end:
    VU0_SQC2(16, 0, min);
    VU0_SQC2(17, 0, max);
}
