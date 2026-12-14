#ifndef FFX_PARTICLE_RANDOM_H
#define FFX_PARTICLE_RANDOM_H

/* DEBT(ORDER): Keep the VU read and FPU transfer together.
 * VU0_RAND_UNIT leaves the transfer to the scheduler. */
#define PARTICLE_RANDOM_FLOAT(out) \
    __asm__ volatile( \
        "addi $8, $0, -1\n" \
        "qmtc2 $8, $vf2\n" \
        "vrxor R, $vf2x\n" \
        "vitof0.x $vf2, $vf2\n" \
        "vrnext.x $vf1, R\n" \
        "vadd.x $vf1, $vf1, $vf2\n" \
        "qmfc2 $2, $vf1\n" \
        "mtc1 $2, %0" : "=f"(out) : : "$2", "$8")

#endif
