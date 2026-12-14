#include "ffx/dma_channel.h"
int func_002DA610(int, int);

void func_01B05658(void *p)
{
    while (func_002DA610(1, 0) & 0x10) {}
    func_002DBF78(DMA_GIF_CHANNEL, 0, 0);
    func_002DBA28(DMA_GIF_CHANNEL, DMA_SCRATCHPAD_CHAIN(p));
}
