#include "common.h"
#include "ffx/chr_shade.h"

extern void *D_01B00658;
extern s32 D_01B00AB4;
extern float D_01B00BA0;

extern int func_00116068(void);
extern void func_00103788(int);
extern void func_01B01700(float);

int func_01B01B08(void)
{
    if (func_00116068()) {
        if (D_01B00AB4 != 0) {
            D_01B00BA0 -= 0.033333336f;
        } else {
            D_01B00BA0 -= 0.04f;
        }
    }
    D_01B00BA0 = (D_01B00BA0 < 0.0f) ? 0.0f : ((D_01B00BA0 > 1.0f) ? 1.0f : D_01B00BA0);
    {
        void *p = D_01B00658;
        float v = D_01B00BA0;
        __asm__("" : : "r"(p), "f"(v) : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        func_00110540(p, v, 0);
    }
    func_00103788(1);
    func_01B01700(D_01B00BA0);
    if (D_01B00BA0 == 0.0f) {
        return 0;
    }
    return 1;
}
