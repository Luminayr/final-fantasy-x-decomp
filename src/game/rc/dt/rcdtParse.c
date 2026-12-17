/* tu_166 0x19d608-0x19d688: medium; rcdtParse (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"

u8 *func_0019D608(W3Pair *p)
{
    return p->ptr + p->size;
}

int func_0019D618(W3Pair *p)
{
    return p->size;
}

int func_0019D620(W3Pair *p)
{
    int r;

    r = 0;
    if (p->ptr == 0 || p->size == 0) {
        r = 1;
    }
    return r;
}

W3Reader *func_0019D648(void) {
    W3Reader *p = _rcAlloc(0x8C, D_0056DBB8, 0x17);

    rcdtParseInit(p);
    return p;
}
