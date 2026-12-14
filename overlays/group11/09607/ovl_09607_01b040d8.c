#include "model_particle_scene.h"

extern ParticleScene9607 *D_01B0BC98;

void func_01B040D8(void)
{
    D_01B0BC98->sourceModel.flags |= 1;
}

void func_01B040F0(void)
{
    D_01B0BC98->sourceModel.flags &= ~1;
}
