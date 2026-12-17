#include "common.h"

typedef struct {
    u8 pad00[0x128];
    u32 u128;
    u32 u12C;
} Obj0CE8_09621_bd80;

typedef union Arg0CE8 {
    struct {
        union Arg0CE8 *obj;
        void *val;
    } arg;
    Obj0CE8_09621_bd80 obj;
} Arg0CE8;

void func_01B10CE8(Arg0CE8 *a)
{
    u32 v = (u32)a->arg.val;
    a = a->arg.obj;
    if (v != 0) {
        a->obj.u128 = v;
    } else {
        a->obj.u128 = 0;
    }
}

void func_01B10D08(Arg0CE8 *a)
{
    u32 v = (u32)a->arg.val;
    a = a->arg.obj;
    if (v != 0) {
        a->obj.u12C = v;
    } else {
        a->obj.u12C = 0;
    }
}
