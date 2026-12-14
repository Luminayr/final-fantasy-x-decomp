#include "scene_camera.h"

             /* 0x190 */

extern char D_01B0ADF0[];
extern char D_01B0AE10[];
extern char D_01B0AE20[];
extern char D_01B0AE30[];
extern int D_01B0B41C;
extern int D_01B0B420;
extern SceneCamera D_01B0B430[];

int Sg_GetCurExecFrames(void);
void func_01B03860(CameraTrack *, float *);
void func_01B03E70(CameraRoll *, float *);
void func_01B04030(CameraDepth *, float *);
void func_01B04248(void *);
int func_002EF240(const char *, ...);
void func_01B01510(int, const char *, int);
void func_002DCE08(void *, void *, void *);
void MsCameraSetRect(int, int, void *);
void MsCameraSetRoll(int, float);
void MsCameraSetScrDpt(int, float);
void func_01B021C8(void *);
void func_001A9EF0(int, int, float *, float *, float *);
float func_01B01BA0(void *, void *);
void func_002B41B0(const char *, ...);

void func_01B02368(SceneCamera *s)
{
    float eye[4] __attribute__((aligned(16)));
    float ref[4] __attribute__((aligned(16)));
    int cam;

    if (Sg_GetCurExecFrames() != 0) {
        u8 mode;
        func_01B03860(&s->refTrack, s->ref);
        func_01B03860(&s->eyeTrack, s->eye);
        func_01B03E70(&s->rollTrack, &s->roll);
        func_01B04030(&s->depthTrack, &s->screenDepth);
        mode = s->mode;
        if (mode != 0) {
            if (mode == 1) {
                func_01B04248(s);
            } else {
                func_002EF240(D_01B0ADF0, mode);
                func_01B01510(14, D_01B0AE10, 305);
            }
        }
    }
    if (s->active == 1) {
        float *rp;
        if (s->useMatrix == 0) {
#include "scene_camera_copy.inc"
        } else {
            func_002DCE08(eye, s->transform, s->eye);
            rp = ref;
            func_002DCE08(rp, s->transform, s->ref);
        }
        cam = D_01B0B41C;
        MsCameraSetRect(cam, 1, eye);
        MsCameraSetRect(cam, 0, rp);
        MsCameraSetRoll(cam, s->roll);
        MsCameraSetScrDpt(cam, s->screenDepth);
        ref[0] = 0.0f;
        ref[1] = 0.0f;
        ref[2] = 0.0f;
        ref[3] = 1.0f;
        func_01B021C8(rp);
        func_001A9EF0(D_01B0B41C, 1, &eye[0], &eye[1], &eye[2]);
        eye[3] = 1.0f;
        eye[1] = 0.0f;
        func_002B41B0(D_01B0AE20, (double)func_01B01BA0(rp, eye));
    }
}
