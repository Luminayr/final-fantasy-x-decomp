/* Overlay 09559: rank 560 control transform setter (0x01B06408..0x01B06478). */
#include "scene_camera.h"
#include "vu0.h"

SceneCamera *func_01B02810(int);
void func_0026BE48(void *, int);
void func_002DCF48(void *, void *);

void func_01B06408(u_long128 *a0, int a1) {
    SceneCamera *c = func_01B02810(0);
    c->useMatrix = 1;
    func_0026BE48(c->transform, -a1 - 0x4000);
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(&c->transform[3]), "r"(a0)
                     : "$7", "memory");
    func_002DCF48(c->transpose, c->transform);
}
