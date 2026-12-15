#include "vu0.h"

typedef struct {
    u8 pad00[0x20];
    float start[4];
    float end[4];
    float delta[4];
    float start2[4];
    float end2[4];
    float delta2[4];
    u8 pad80[0x50];
    float duration;
    int tick;
    u8 padD8[0x10];
    unsigned flags;
} VectorTransition;

typedef struct {
    VectorTransition *transition;
    int enabled;
    float duration;
} TransitionCommand;

void func_01B0B1A0(TransitionCommand *command)
{
    /* DEBT(REG): retain the original EE operand allocation for the two vector deltas. */
    VectorTransition *transition = command->transition;
    int enabled = command->enabled;
    transition->duration = command->duration;
    transition->tick = 0;
    if (enabled) {
        transition->flags |= 1;
    } else {
        float *nextStart = transition->start2;
        float *delta = transition->delta;
        float *end = transition->end;
        float *start = transition->start;
        /* DEBT(REG): Keep nextDelta in $3 for the VU0_SQC2_NR operands. */
        register float *nextDelta __asm__("$3") = transition->delta2;
        /* DEBT(REG): Keep nextEnd in $2 for the VU0_LQC2 operands. */
        register float *nextEnd __asm__("$2") = transition->end2;
        transition->flags &= ~1U;
        VU0_KE_SUB_XYZW(delta, end, start);
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%1)\n"
                         "vsub.xyzw $vf31, $vf31, $vf30"
                         :
                         : "r"(nextEnd), "r"(nextStart)
                         : "memory");
        __asm__ volatile(".set noreorder\n\tsqc2 $vf31, 0(%0)\n\t.set reorder" : : "r"(nextDelta) : "memory");
    }
}
