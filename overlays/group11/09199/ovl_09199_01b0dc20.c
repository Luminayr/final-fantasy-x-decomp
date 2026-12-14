#include "particle_tracker.h"
#include "p6_attach.h"

extern P6NodeVt g_vt_dc20;

void func_01B0DC20(ParticleTrackerInit *a)
{
    P6LinkChild(&a->node->node, (P6Node *)a->parent);
    a->node->node.vt = &g_vt_dc20;
    a->node->particle = a->particle;
    a->node->position[3] = 1.0f;
    a->node->flags = 0;
}
