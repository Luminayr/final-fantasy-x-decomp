#include "common.h"

typedef struct Ovl09212Work_09212_01b02f80 {
    u8 pad00[0x31D0];
    int w31D0;
} Ovl09212Work_09212_01b02f80;

extern Ovl09212Work_09212_01b02f80 *D_01B0A8E8;
void func_01B01C00(void);

void func_01B02F80(void)
{
    Ovl09212Work_09212_01b02f80 *w = D_01B0A8E8;

    if (w->w31D0 > 0) {
        w->w31D0--;
    }
    func_01B01C00();
}
