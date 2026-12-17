/* tu_279 0x255a08-0x255ea4: low; unk_255A08 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"

#define GIF_CHCR (*(volatile u32 *)0x1000A000) /* GIF DMA channel control; bit 8 = STR (transfer running) */

INCLUDE_HASM("game/sqs/sqs_255A08", func_00255A08);

INCLUDE_HASM("game/sqs/sqs_255A08", func_00255B80);

INCLUDE_HASM("game/sqs/sqs_255A08", func_00255CF8);
