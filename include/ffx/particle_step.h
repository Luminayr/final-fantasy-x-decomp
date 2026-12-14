#ifndef FFX_PARTICLE_STEP_H
#define FFX_PARTICLE_STEP_H

/* _pppRunPart and _pppRunPartFp dispatch the manager's T6_PrOps hooks. */
enum {
    PARTICLE_BEFORE_STEP = 0x10,
    PARTICLE_AFTER_STEP = 0x20,
    PARTICLE_STEP_CALLBACKS = PARTICLE_BEFORE_STEP | PARTICLE_AFTER_STEP
};

#endif
