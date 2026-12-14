#ifndef FFX_P8_PARTICLE_SETUP_H
#define FFX_P8_PARTICLE_SETUP_H

#include "p8_types.h"

/* op_oef2_a_get uses the address name in overlay relocation tables.
 * Resource type 8 contains the particle configuration. */
extern void *func_002B49A0(void *base, int type, int index);

static inline P8PppCfg *P8ParticleConfig(void *base, int index)
{
    return func_002B49A0(base, 8, index);
}

#endif
