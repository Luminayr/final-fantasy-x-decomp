/* tu_280 0x255ea4-0x256098: high; unk_255EA4 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"

#define GIF_CHCR (*(volatile u32 *)0x1000A000) /* GIF DMA channel control; bit 8 = STR (transfer running) */

INCLUDE_HASM("game/sqs/sqs_255EA4", func_00255EA4);

INCLUDE_HASM("game/sqs/sqs_255EA4", func_00255EC8);

INCLUDE_HASM("game/sqs/sqs_255EA4", func_00256074);
