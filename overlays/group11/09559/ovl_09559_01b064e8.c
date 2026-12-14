/* Overlay 09559: rank 89 wrappers around control track/ramp setters (0x01B064E8..0x01B06810). */
#include "scene_camera.h"

SceneCamera *func_01B02810(int);
void func_01B02928(SceneCamera *, int, CameraPoint *, int, int);
void func_01B029B0(SceneCamera *, int, CameraPoint *, float *, int, int);
void func_01B02C48(SceneCamera *, float, float, int);
void func_01B02C80(SceneCamera *, float *, int, int);
void func_01B02CC8(SceneCamera *, float *, float *, int, int);

void func_01B064E8(CameraPoint *a0, int a1, int a2) {
    func_01B02928(func_01B02810(0), 0, a0, a1, a2 - func_01B02810(0)->frame);
}

void func_01B06558(CameraPoint *a0, float *a1, int a2, int a3) {
    func_01B029B0(func_01B02810(0), 0, a0, a1, a2, a3 - func_01B02810(0)->frame);
}

void func_01B065D8(CameraPoint *a0, int a1, int a2) {
    func_01B02928(func_01B02810(0), 1, a0, a1, a2 - func_01B02810(0)->frame);
}

void func_01B06648(CameraPoint *a0, float *a1, int a2, int a3) {
    func_01B029B0(func_01B02810(0), 1, a0, a1, a2, a3 - func_01B02810(0)->frame);
}

void func_01B066C8(float *a0, int a1, int a2) {
    func_01B02C80(func_01B02810(0), a0, a1, a2 - func_01B02810(0)->frame);
}

void func_01B06730(float *a0, float *a1, int a2, int a3) {
    func_01B02CC8(func_01B02810(0), a0, a1, a2, a3 - func_01B02810(0)->frame);
}

void func_01B067A8(float a0, float a1, int a2) {
    func_01B02C48(func_01B02810(0), a0, a1, a2 - func_01B02810(0)->frame);
}
