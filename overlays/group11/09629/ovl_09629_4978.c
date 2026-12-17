#include "common.h"

typedef struct {
    u8 pad00[0xA4];
    u16 flagsA4;
} Node5E20_09629_4978;

void func_01B05E20(Node5E20_09629_4978 **arg)
{
    Node5E20_09629_4978 *n = *arg;
    n->flagsA4 |= 1;
}
