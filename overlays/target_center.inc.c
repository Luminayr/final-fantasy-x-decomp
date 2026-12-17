#include "vector_ops.h"

typedef struct {
    u8 pad00[0x74];
    int actor;
    u8 pad78[0x28];
} Target;

typedef struct {
    Target targets[8];
    u8 pad500[0x20];
    int count;
} TargetGroup;

typedef struct {
    float position[4];
    float sum[4];
    float origin[4];
} __attribute__((aligned(16))) CenterFrame;

typedef struct {
    TargetGroup *group;
    float *result;
    const float *origin;
} CenterCommand;

extern void func_002DD0B0(float *, const float *);
extern void MsGetChrBtlPos(int, float *);
extern float MsGetChrGround(int);

void CENTER_FUNCTION(CenterCommand *cmd)
{
    CenterFrame buffers;
    /* DEBT(REG): EE places the three vectors at the bottom of the stack frame. */
    /* DEBT(REG): Keep frame in $29 for the assignment from &buffers. */
    register CenterFrame *frame __asm__("$29");
    /* DEBT(REG): Keep command in $19 for the func_002DD0B0 operands. */
    register CenterCommand *command __asm__("$19") = cmd;
    /* DEBT(REG): Keep group in $18 for the test (; i < group->count; i++). */
    register TargetGroup *group __asm__("$18") = command->group;
    int i = 0;
    float inverseCount;

    func_002DD0B0(buffers.origin, command->origin);
    frame = &buffers;
    /* DEBT(ORDER): Keep frame live across this point. */
    __asm__("" : "+r"(frame));
    buffers.sum[0] = 0.0f;
    buffers.sum[1] = 0.0f;
    buffers.sum[2] = 0.0f;
    buffers.sum[3] = 1.0f;
    for (; i < group->count; i++) {
        Target *target = &group->targets[i];
        /* DEBT(ORDER): Keep target live across this point. */
        MsGetChrBtlPos(target->actor, buffers.position);
        OVL_VEC3_OP("vsub", buffers.position, buffers.position, frame->origin);
        OVL_VEC3_OP("vadd", buffers.sum, buffers.sum, buffers.position);
    }
    inverseCount = 1.0f / group->count;
    __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(buffers.sum) : "memory");
    __asm__ volatile("lqc2 $vf29, 0(%0)" : : "r"(buffers.position) : "memory");
    __asm__ volatile("qmtc2 %0, $vf30" : : "r"(inverseCount));
    __asm__ volatile("vmulx.xyz $vf29, $vf31, $vf30x");
    __asm__ volatile("sqc2 $vf29, 0(%0)" : : "r"(buffers.position) : "memory");
    {
        /* DEBT(REG): Keep result in $3 for the OVL_VEC3_OP operands. */
        register float *result __asm__("$3") = command->result;
        OVL_VEC3_OP("vadd", result, frame->origin, buffers.position);
#if !USE_GROUND_HEIGHT
        result[3] = 1.0f;
#endif
    }
#if USE_GROUND_HEIGHT
    command->result[1] = MsGetChrGround(group->targets[0].actor);
    command->result[3] = 1.0f;
#endif
}
