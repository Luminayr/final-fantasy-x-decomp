#include "common.h"
#include "vu0.h"

typedef struct {
    float pos[4];
    float vel[4];
    float rate;
    u16 frame;
    u16 age;
    u16 lifetime;
    u8 pad2A[6];
} Particle;

extern Particle *func_01B02D80(void);
extern unsigned short func_0010B948(void *);
struct Chr;
struct Vec4;
extern void func_00107428(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

static inline float random_unit(void)
{
    union { int bits; float value; } r;
    /* DEBT(REG): Keep bits in $2 for the VU0_RAND_UNIT operands. */
    register int bits __asm__("$2");
    VU0_RAND_UNIT(bits);
    r.bits = bits;
    return r.value;
}

void func_01B02DB8(void *model, int count, float bias, float scale)
{
    int points;
    /* DEBT(REG): retain the point count in v0 until the loop constants are ready. */
    int raw = func_0010B948(model);
    int end = -1;
    int life = 8;
    float one = 1.0f;
    /* DEBT(REG): Keep half in $19 for the random_unit operands. */
    register double half __asm__("$19") = 0.5;
    float rate = 0.001f;
    points = raw;
    /* Keep the pre-decrement in the loop test, after the particle stores. */
    while (({
        --count != end;
    })) {
        Particle *p = func_01B02D80();
        double z;
        if (!p)
            break;
        p->lifetime = life;
        p->age = 0;
        p->frame = 0;
        func_00107428(model, (int)(points * random_unit()), 0, (struct Vec4 *)p->pos);
        p->pos[3] = one;
        p->rate = (random_unit() + one) * rate;
        p->vel[0] = (random_unit() + bias) * scale;
        z = random_unit() - half;
        p->vel[2] = z + z;
        p->vel[1] = (random_unit() + half) * -3.0;
    }
}
