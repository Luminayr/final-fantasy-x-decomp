#ifndef FFX_SCENE_TRANSFORM_H
#define FFX_SCENE_TRANSFORM_H

#include "p6_node.h"
#include "transform_node_init.h"

typedef struct {
    SceneVectorNode *object;
    P6Node *parent;
} VectorNodeInit;

typedef struct {
    ComponentTransformNode *object;
    P6Node *parent;
    ComponentTransformNode *componentData;
    SceneVectorNode *position;
    SceneRotationNode *rotation;
    SceneVectorNode *scale;
} SceneTransformInit;

#endif
