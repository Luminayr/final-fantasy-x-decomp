#include "scene.h"

extern u8 *func_001E4F58(s32, s32 *);
extern s32 func_01B030D8(s32);
extern s32 func_001E4E08(unsigned char);

typedef struct {
    u8 pad00[0x56];
    u8 done;
} WaitCommand;

void func_01B02EC0(WaitCommand *command) {
    s32 n;
    u8 *list;
    u8 self;
    s32 done = 1;
    s32 i;

    list = func_001E4F58(9, &n);
    self = func_01B030D8(-1);
    for (i = 0; i < n; i++) {
        u8 c = list[i];
        if (c != self && func_001E4E08(c) != 0) {
            done = 0;
        }
    }
    if (done == 1) {
        command->done = 1;
    }
}
