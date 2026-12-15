/* tu_042 0x124058-0x124440: medium; unk_124058 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/q0.h"
#include "ffx/r0.h"
#include "ffx/u0.h"

void func_00124058(const volatile u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/chr/chr_124058", func_00124058);

void func_00124260(const volatile u16 *records, Vec4 *dst, const Vec4 *matrix);
INCLUDE_HASM("game/chr/chr_124058", func_00124260);

__asm__(".align 3");

void func_001243E8(Vec4 *vectors, int count)
{
    Vec4 *end;
    if (count != 0) {
        count <<= 4;
        MIPS_ADD(end, count, vectors);
        VU0_LQC2(4, 0, vectors);
        do {
            __asm__ volatile("vmul.xyz $vf5, $vf4, $vf4\n"
                             "vaddy.x  $vf5, $vf5, $vf5y\n"
                             "vaddz.x  $vf5, $vf5, $vf5z\n"
                             "vsqrt    Q, $vf5x");
            vectors++;
            VU0_OP("vwaitq");
            VU0_OP("vaddq.x $vf5, $vf0, Q");
            VU0_OP("vdiv Q, $vf0w, $vf5x");
            VU0_OP("vsub.xyzw $vf6, $vf0, $vf0");
            VU0_OP("vmove.xyzw $vf5, $vf4");
            VU0_LQC2(4, 0, vectors);
            VU0_OP("vwaitq");
            VU0_OP("vmulq.xyz $vf6, $vf5, Q");
            VU0_SQC2(6, -16, vectors);
        } while (vectors != end);
    }
}
