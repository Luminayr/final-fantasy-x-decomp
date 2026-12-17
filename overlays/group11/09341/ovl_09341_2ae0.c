#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x58];
    void *p58;
} OvlSub_09341_2ae0;

typedef struct {
    u8 pad00[0x88];
    OvlSub_09341_2ae0 *sub;
} OvlObj_09341_2ae0;

typedef struct {
    OvlObj_09341_2ae0 *obj;
} Arg4_09341_2ae0;

void ovl_09341_2ae0(Arg4_09341_2ae0 *a)
{
    void *s0 = a->obj->sub->p58;

    func_0010D380(s0, -1, -1);
    func_0010D3A8(s0, -1, -1);
    __asm__("" : : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
}
