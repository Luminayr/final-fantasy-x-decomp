/* Overlay 09559: rank 69 track selector and dispatcher (0x01B03AA8..0x01B03B9C). */
#include "scene_camera.h"

extern char D_01B0B4D0[];
extern char D_01B0B678[];

void func_01B03BA0(CameraTrack *, float *);
void func_01B03BF0(CameraTrack *, float *);
void func_01B03C30(CameraTrack *, float *);
void func_01B03D08(CameraTrack *, float *);
void func_01B03E40(CameraTrack *, float *);
void func_01B03F70(CameraTrack *, float *);
int func_002EF240(const char *, ...);
void func_01B01768(int, const char *, int);

CameraTrack *func_01B03AA8(SceneCamera *a0, int a1) {
    return (a1 == 0) ? &a0->eyeTrack : &a0->refTrack;
}

void func_01B03AB8(CameraTrack *a0, float *a1) {
    switch (a0->mode) {
        case 0:
            break;
        case 1:
            func_01B03BA0(a0, a1);
            break;
        case 2:
            func_01B03BF0(a0, a1);
            break;
        case 3:
            func_01B03C30(a0, a1);
            break;
        case 4:
            func_01B03D08(a0, a1);
            break;
        case 5:
            func_01B03E40(a0, a1);
            break;
        case 6:
            func_01B03F70(a0, a1);
            break;
        default:
            func_002EF240(D_01B0B678, a0->mode);
            func_01B01768(14, D_01B0B4D0, 0x59C);
            break;
    }
}
