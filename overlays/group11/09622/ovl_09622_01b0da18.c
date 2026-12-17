#include "particle_tracker.h"

typedef struct OvlNodeDA18 OvlNodeDA18;

struct OvlNodeDA18 {
    void *vtable;
    OvlNodeDA18 *prev;
    OvlNodeDA18 *next;
    OvlNodeDA18 *tail;
    OvlNodeDA18 *head;
    OvlNodeDA18 *parent;
    u16 child_count;
    u8 flag1A;
    u8 flag1B;
};

typedef struct {
    OvlNodeDA18 *node;
    OvlNodeDA18 *parent;
    ParticleNode *particle;
} InitArgsDA18;

extern u8 g_vtable_da18[];

void ovl_09622_da18(InitArgsDA18 *args)
{
    register InitArgsDA18 *a __asm__("$3") = args; /* DEBT(REG): pin to match ee-gcc register allocation */
    OvlNodeDA18 *node;
    OvlNodeDA18 *parent;
    ParticleTracker *tracker;

    node = args->node;
    parent = args->parent;

    node->flag1A = 0xFF;
    node->head = node;
    node->tail = node;
    node->parent = parent;
    node->flag1B = 0;

    if (parent != 0) {
        node->prev = parent;
        node->next = parent->head;
        if (parent->head == parent) {
            parent->tail = node;
        } else {
            parent->head->prev = node;
        }
        parent->head = node;
        parent->child_count++;
    }

    {
        register ParticleNode *particle __asm__("$4") = a->particle; /* DEBT(REG): pin to match ee-gcc register allocation */
        register ParticleTracker *n2 __asm__("$3") = (ParticleTracker *)a->node; /* DEBT(REG): pin to match ee-gcc register allocation */
        n2->node.vt = (P6NodeVt *)g_vtable_da18;
        n2->particle = particle;
        n2->position[3] = 1.0f;
        n2->flags = 0;
    }
}
