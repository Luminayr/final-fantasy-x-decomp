#ifndef FFX_COLOR_TRANSITION_H
#define FFX_COLOR_TRANSITION_H

#include "common.h"

typedef struct {
    float r, g, b, a;
} EffectColor;

/* Initialization computes target - current. The updater adds delta * step to
 * current and packs the four channels into a single RGBA word. */
typedef struct {
    u8 pad00[0x20];
    EffectColor current;
    EffectColor target;
    EffectColor delta;
    float phase;
    float step;
    s32 remaining;
    u16 flags;
} ColorTransition;

typedef struct {
    ColorTransition *transition;
    struct P6Node *parent;
} ColorTransitionInit;

typedef struct {
    ColorTransition *transition;
    float step;
    s32 repetitions;
} ColorTransitionMessage;

static inline void initWhiteFade(ColorTransition *color)
{
    color->current.b = 255.0f;
    color->target.a = 128.0f;
    color->current.g = 255.0f;
    color->current.r = 255.0f;
    color->current.a = 0.0f;
    color->target.b = 255.0f;
    color->target.g = 255.0f;
    color->target.r = 255.0f;
}

static inline void initWhiteFadeOut(ColorTransition *color)
{
    color->current.b = 255.0f;
    color->current.a = 128.0f;
    color->current.g = 255.0f;
    color->current.r = 255.0f;
    color->target.b = 255.0f;
    color->target.g = 255.0f;
    color->target.r = 255.0f;
    color->target.a = 0.0f;
}

/* Preserve the store order shared by the scene controllers' white fades. */
static inline void orderWhiteFade(ColorTransitionMessage *message, ColorTransition *color, float *alpha)
{
    /* DEBT(FAKE): The dummy pointer output orders target red before the real pointer store. */
    asm("" : "+m"(color->target.r), "=m"(message->transition));
    /* DEBT(FAKE): Repeat the dummy output to order alpha after red and before the pointer. */
    asm("" : "+m"(*alpha), "=m"(message->transition));
}

#endif
