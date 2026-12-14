/* Overlay 09559: rank 321 control array initializer (0x01B02478..0x01B02570). */
#include "scene_camera.h"

extern int D_01B0BAFC;
extern int D_01B0BB00;
extern SceneCamera D_01B0BB10[3];
extern int D_01B0C7C0;

int func_001CEA70(int, int, int);
void func_001D9F08(int);
int func_001A9DB8(int, int);
void func_01B02D10(SceneCamera *);

void func_01B02478(void) {
    int i;
    SceneCamera *c;

    D_01B0BAFC = func_001CEA70(8, 0, 7);
    func_001D9F08(1);
    func_001A9DB8(D_01B0BAFC, 0);
    func_001A9DB8(D_01B0BAFC, 1);

    c = D_01B0BB10;
    for (i = 2; i >= 0; i--, c++) {
        c->mode = 0;
        c->targetSelect = 0;
        c->useMatrix = 0;
        c->active = 0;
        c->eye[3] = 1.0f;
        c->ref[3] = 1.0f;
        func_01B02D10(c);
        c->pitch = 0.0f;
        c->yaw = 0.0f;
        c->roll = 0.0f;
        c->eye[0] = 0.0f;
        c->eye[1] = 0.0f;
        c->eye[2] = 0.0f;
        c->ref[0] = 0.0f;
        c->ref[1] = 0.0f;
        c->ref[2] = 0.0f;
        c->screenDepth = 1024.0f;
    }

    D_01B0BB00 = 0;
    D_01B0C7C0 = -1;
}
