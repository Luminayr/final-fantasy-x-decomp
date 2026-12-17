#include "scene.h"

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
} Msg3E30_09558_3e30;

extern u8 D_01B00B80[];
extern void func_01B0FBF0(Msg3E30_09558_3e30 *);
extern void func_01B0FFF8(Msg3E30_09558_3e30 *);

void func_01B03E30(Animation *a0, CharacterNode *a1)
{
    Msg3E30_09558_3e30 m;

    m.a0 = a0;
    m.a1 = func_01B03D08;
    m.a2 = a0;
    func_01B0FBF0(&m);

    m.a0 = D_01B00B80;
    m.a1 = a0;
    func_01B0FFF8(&m);

    a0->source = a1;
    a0->state = 0;
}
