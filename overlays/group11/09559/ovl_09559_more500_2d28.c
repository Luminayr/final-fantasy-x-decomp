#include "scene_camera.h"

void func_01B02D28(SceneCamera *p, int a, int b, float x, float y)
{
    CameraShake *r = &p->shake;
    r->eyeAmplitude = x;
    r->refAmplitude = y;
    r->eyeSamples = a;
    r->refSamples = b;
    p->mode = 1;
}
