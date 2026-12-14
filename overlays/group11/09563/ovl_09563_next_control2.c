#include "scene_camera.h"

void func_01B022A0(SceneCamera *p)
{
    p->eyeTrack.mode = 0;
    p->refTrack.mode = 0;
    p->rollTrack.mode = 0;
    p->depthTrack.mode = 0;
}

void func_01B022B8(SceneCamera *p, int a, int b, float x, float y)
{
    CameraShake *r = &p->shake;
    r->eyeAmplitude = x;
    r->refAmplitude = y;
    r->eyeSamples = a;
    r->refSamples = b;
    p->mode = 1;
}

void func_01B022D8(SceneCamera *p)
{
    p->mode = 0;
}
