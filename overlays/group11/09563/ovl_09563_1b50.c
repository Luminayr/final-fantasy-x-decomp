#include "scene_camera.h"

             /* 0x190 */

extern char D_01B05C20[];
extern char D_01B05C40[];
extern char D_01B05C68[];
extern int D_01B07014;

int Sg_GetCurExecFrames(void);
void func_01B03048(CameraTrack *, float *);
void func_01B03658(CameraRoll *, float *);
void func_01B03818(CameraDepth *, float *);
void func_01B03A30(void *);
int func_002EF240(const char *, ...);
void func_01B00CF8(int, const char *, int);
void func_002DCE08(void *, void *, void *);
void MsCameraSetRect(int, int, void *);
void MsCameraSetRoll(int, float);
void MsCameraSetScrDpt(int, float);
void func_01B019B0(void *);
void func_001A9EF0(int, int, float *, float *, float *);
float func_01B01388(void *, void *);
void func_002B41B0(const char *, ...);

void func_01B01B50(SceneCamera *s)
{
    float eye[4] __attribute__((aligned(16)));
    float ref[4] __attribute__((aligned(16)));
    int cam;

    if (Sg_GetCurExecFrames() != 0) {
        u8 mode;
        func_01B03048(&s->refTrack, s->ref);
        func_01B03048(&s->eyeTrack, s->eye);
        func_01B03658(&s->rollTrack, &s->roll);
        func_01B03818(&s->depthTrack, &s->screenDepth);
        mode = s->mode;
        if (mode != 0) {
            if (mode == 1) {
                func_01B03A30(s);
            } else {
                func_002EF240(D_01B05C20, mode);
                func_01B00CF8(14, D_01B05C40, 305);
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
        cam = D_01B07014;
        MsCameraSetRect(cam, 1, eye);
        MsCameraSetRect(cam, 0, rp);
        MsCameraSetRoll(cam, s->roll);
        MsCameraSetScrDpt(cam, s->screenDepth);
        ref[0] = 0.0f;
        ref[1] = 0.0f;
        ref[2] = 0.0f;
        ref[3] = 1.0f;
        func_01B019B0(rp);
        func_001A9EF0(D_01B07014, 1, &eye[0], &eye[1], &eye[2]);
        eye[3] = 1.0f;
        eye[1] = 0.0f;
        func_002B41B0(D_01B05C68, (double)func_01B01388(rp, eye));
    }
}
