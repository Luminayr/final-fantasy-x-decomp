#include "common.h"
#include "vu0.h"
#include "ffx/q0.h"
#include "ffx/r0.h"
#include "ffx/u0.h"

void func_001238B0(const u_long128 *src)
{
    register u_long128 value __asm__("$8"); /* DEBT(REG): value in $8 holds the fetched quadword until its aligned store to the global destination. */
    register Quad *dst __asm__("$9"); /* DEBT(REG): dst in $9 holds the address of the global quadword destination. */

    __asm__ volatile("lq %0, 0(%1)" : "=r"(value) : "r"(src) : "memory");
    dst = &D_00580DF0;
    *(u_long128 *)dst = value;
}

__asm__(".align 3");

u8 *func_001238C8(u8 *output, const u8 *source);
INCLUDE_HASM("game/main/sg_1238B0", func_001238C8);

u8 *func_001239CC(u8 *output, const u64 *descs, int count);
INCLUDE_HASM("game/main/sg_1238B0", func_001239CC);


typedef struct SgVertexPair {
    u_long128 position;
    u_long128 normal;
    u_long128 reserved;
} SgVertexPair;

void func_00123BAC(SgVertexPair *dst, const u16 *indices, int count)
{
    register u32 vertices __asm__("$15"); /* DEBT(REG): vertices in $15 holds the base of the indexed vertex attribute array. */
    register u32 normals __asm__("$24"); /* DEBT(REG): normals in $24 holds the base of the indexed vertex attribute array. */
    register u32 index __asm__("$8"); /* DEBT(REG): index in $8 holds the record selector used to address the next vertex. */
    register const u_long128 *src __asm__("$9"); /* DEBT(REG): src in $9 holds the computed address of the indexed vertex data. */
    register u_long128 position __asm__("$11"); /* DEBT(REG): position in $11 holds the fetched attribute quadword retained for output. */
    register u_long128 normal __asm__("$10"); /* DEBT(REG): normal in $10 holds the fetched attribute quadword retained for output. */
    register int zero __asm__("$0"); /* DEBT(REG): zero in $0 holds the architectural zero operand of the loop branch. */

    __asm__("lui %0, %%hi(D_00580E00)" : "=r"(vertices)); /* DEBT(FAKE) */
    __asm__ volatile("lw %0, %%lo(D_00580E00)(%0)" : "+r"(vertices) : : "memory");
    __asm__("lui %0, %%hi(D_00580E04)" : "=r"(normals)); /* DEBT(FAKE) */
    __asm__ volatile("lw %0, %%lo(D_00580E04)(%0)" : "+r"(normals) : : "memory");
    do {
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): Keep memory accesses on their original side of the update of index. */
        index = indices[0];
        src = (const u_long128 *)((index << 4) + vertices);
        __asm__ volatile("lq %0, 0(%1)" : "=r"(position) : "r"(src) : "memory");
        index = indices[1];
        src = (const u_long128 *)((index << 4) + normals);
        __asm__ volatile("lq %0, 0(%1)" : "=r"(normal) : "r"(src) : "memory");
        dst->position = position;
        dst->normal = normal;
        __asm__ volatile("addi     %0, %0, -1\n"
                         "addi     %1, %1, 4\n"
                         "addi     %2, %2, 0x30"
                         : "+r"(count), "+r"(indices), "+r"(dst));
    } while (zero != count);
}

void func_00123C00(u_long128 *out, const s32 *coords);
INCLUDE_HASM("game/main/sg_1238B0", func_00123C00);

void func_00123C40(int value);
INCLUDE_HASM("game/main/sg_1238B0", func_00123C40);

int func_00123C60(void)
{
    int status;

    __asm__ volatile("cfc2.ni %0, $vi28" : "=r"(status));
    return status;
}

void func_00123C6C(void)
{
    BREAK();
}

void func_00123C78(Quad *dst, const u8 *indices, int count, int stride)
{
    register u32 vertices __asm__("$15"); /* DEBT(REG): vertices in $15 holds the base of the indexed vertex attribute array. */
    register int zero __asm__("$0"); /* DEBT(REG): zero in $0 holds the architectural zero operand of the loop branch. */
    register unsigned index __asm__("$8"); /* DEBT(REG): index in $8 holds the record selector used to address the next vertex. */
    register u8 *vertex __asm__("$9"); /* DEBT(REG): vertex in $9 holds the computed address of the indexed vertex data. */

    __asm__("lui %0, %%hi(D_00580E00)" : "=r"(vertices)); /* DEBT(FAKE) */
    __asm__ volatile("lw %0, %%lo(D_00580E00)(%0)" : "+r"(vertices) : : "memory");
    do {
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): Keep memory accesses on their original side of the update of index. */
        index = *(const u16 *)indices;
        indices += stride;
        vertex = (u8 *)((index << 4) + vertices);
        __asm__ volatile("lqc2     $vf8, 0(%2)\n"
                         "vmulax.xyzw ACC, $vf4, $vf8x\n"
                         "vmadday.xyzw ACC, $vf5, $vf8y\n"
                         "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                         "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
                         "vdiv     Q, $vf0w, $vf12w\n"
                         "vwaitq\n"
                         "vmulq.xyzw $vf12, $vf12, Q\n"
                         "vftoi4.xyzw $vf13, $vf12\n"
                         "sqc2     $vf13, 0(%3)\n"
                         "addi     %0, %0, 0x10\n"
                         "addi     %1, %1, -1"
                         : "+r"(dst), "+r"(count)
                         : "r"(vertex), "r"(dst)
                         : "memory");
    } while (zero != count);
}

void func_00123CD0(void)
{
}

void func_00123CD8(const u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/main/sg_1238B0", func_00123CD8);

void func_00123EC4(const u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/main/sg_1238B0", func_00123EC4);
