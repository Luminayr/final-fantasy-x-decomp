#ifndef FFX_SCENE_ANIMATION_RESTART_H
#define FFX_SCENE_ANIMATION_RESTART_H

#include "effect_resource_nodes.h"
#include "particle_node_init.h"

/* State 32 starts the animation in slot 2 with program 10.
 * DEBT(ORDER): Both pointers refer to the same command. Keep resource and
 * transform stores relative to the frame while data uses the call argument. */
static inline void prepareProgram10(AnimationNodeInit *command, AnimationNodeInit *message,
                                    AnimationNode *object, void *data, AnimationPrograms *programs,
                                    ComponentTransformNode *transform, ParticleNode *owner)
{
    /* DEBT(REG): Load the resource in a1 before reusing a1 for the object. */
    register AnimationPrograms *resource asm("$5") = programs;
    /* DEBT(REG): Keep the transform in a3 until the last stack-relative store. */
    register ComponentTransformNode *node asm("$7") = transform;
    /* DEBT(REG): Build the data address in v0 alongside the resource load. */
    register void *table asm("$2") = data;
    message->parent = owner;
    message->index = 10;
    command->resource = resource;
    message->data = table;
    command->transform = node;
    message->object = object;
}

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
