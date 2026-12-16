#include "scene.h"

#include "ovl_resident.h"
struct Chr;
extern float func_00110AF0(struct Chr *chr);
extern struct Chr *func_01B06880(void);
extern void func_01B069A8(void *);

void func_01B03860(P8PObj *obj) {
    struct Chr *chr = func_01B06880();
    float sc;

    func_001072F8(chr, 0, obj->basis.matrix[0]);
    sc = 1000.0f / func_00110AF0(chr);
    func_002DD998(obj->basis.matrix[0], obj->basis.matrix[0], sc);
    func_002DD998(obj->basis.matrix[1], obj->basis.matrix[1], sc);
    func_002DD998(obj->basis.matrix[2], obj->basis.matrix[2], sc);
    func_01B069A8(obj->trans.f);
}
