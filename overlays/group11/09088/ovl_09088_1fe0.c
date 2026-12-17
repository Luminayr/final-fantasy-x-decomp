#include "scene.h"

#include "ovl_resident.h"
void func_01B01FE0(ParticleManager *o, void *a1, void *a2, int a3)
{
    func_002678E0(o->cfg, a1);
    func_00267A68(o, o->cfg, a2, a3);
    func_01B02628(&o->list);
}
