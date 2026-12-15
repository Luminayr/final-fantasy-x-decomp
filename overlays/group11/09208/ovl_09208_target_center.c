#include "vector_ops.h"

typedef struct {
    u8 bytes[0x290];
} Target;

typedef struct {
    u8 pad00[0xB0];
    float origin[4];
    Target targets[8];
    u8 gap[0x1720 - 0xC0 - 8 * sizeof(Target)];
    int count;
    u8 pad1724[0x10];
    u8 flags;
} TargetGroup;

typedef struct {
    Target *target;
    float *result;
} PositionQuery;

typedef struct {
    float position[4];
    float sum[4];
    float origin[4];
    PositionQuery query;
} __attribute__((aligned(16))) CenterFrame;

typedef struct {
    TargetGroup *group;
    float *result;
    const float *origin;
} CenterCommand;

extern void func_002DD0B0(float *, const float *);
extern void func_01B13A60(PositionQuery *);
extern void func_002DD038(float *, const float *, const float *);

void func_01B100E8(CenterCommand *cmd)
{
    CenterFrame buffers;
    /* DEBT(REG): EE places the three vectors at the bottom of the stack frame. */
    /* DEBT(REG): Keep frame in $29 for the assignment from &buffers. */
    register CenterFrame *frame __asm__("$29");
    CenterCommand *command = cmd;
    TargetGroup *group = command->group;
    int i;
    float *result;
    float inverseCount;

    /* DEBT(ORDER): Keep command live across this point. */
    __asm__("" : "+r"(command));
    if (group->flags & 8) {
        func_002DD038(command->result, group->origin, command->origin);
        result = command->result;
    } else {
        i = 0;
        frame = &buffers;
        /* DEBT(ORDER): Keep frame live across this point. */
        __asm__("" : "+r"(frame));
        func_002DD0B0(frame->origin, command->origin);
        buffers.sum[0] = 0.0f;
        buffers.sum[1] = 0.0f;
        buffers.sum[2] = 0.0f;
        buffers.sum[3] = 1.0f;
        for (; i < group->count; i++) {
            /* DEBT(REG): Keep current in $29 for the func_01B13A60 operands. */
            register CenterFrame *current __asm__("$29") = &buffers;
            {
                /* DEBT(REG): retain the EE query setup and target stride scheduling. */
                int stride = sizeof(Target);
                int offset;
                TargetGroup *entry;
                buffers.query.result = buffers.position;
                offset = i * stride;
                entry = (TargetGroup *)((unsigned)offset + (unsigned)group);
                buffers.query.target = entry->targets;
            }
            func_01B13A60(&current->query);
            OVL_VEC3_OP("vsub", buffers.position, buffers.position, buffers.origin);
            OVL_VEC3_OP("vadd", buffers.sum, buffers.sum, buffers.position);
        }
        inverseCount = 1.0f / group->count;
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(buffers.sum) : "memory");
        __asm__ volatile("lqc2 $vf29, 0(%0)" : : "r"(buffers.position) : "memory");
        __asm__ volatile("qmtc2 %0, $vf30" : : "r"(inverseCount));
        __asm__ volatile("vmulx.xyz $vf29, $vf31, $vf30x");
        __asm__ volatile("sqc2 $vf29, 0(%0)" : : "r"(buffers.position) : "memory");
        result = command->result;
        OVL_VEC3_OP("vadd", result, buffers.origin, buffers.position);
    }
    result[3] = 1.0f;
}
