#ifndef FFX_SCENE_ANIMATION_RESTART_H
#define FFX_SCENE_ANIMATION_RESTART_H

#include "effect_resource_nodes.h"
#include "particle_node_init.h"

/* State 52 restarts the animation in slot 4 with program 6.
 * DEBT(ORDER): The two pointers alias the same command. Keep the stack-relative
 * stores separate from stores through the call argument. */
static inline void prepareRestart(AnimationNodeInit *command, AnimationNodeInit *message,
                                  AnimationNode *object, ComponentTransformNode *transform,
                                  AnimationPrograms *programs, void *table, ParticleNode *owner)
{
    /* DEBT(REG): Use v1 for the parent while a0 holds the animation node. */
    register ParticleNode *parent asm("$3") = owner;
    command->object = object;
    message->parent = parent;
    command->transform = transform;
    command->resource = programs;
    message->data = table;
    message->index = 6;
}

#endif
