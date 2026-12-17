#ifndef FFX_FUNCS_H
#define FFX_FUNCS_H

/* Every function of the image, declared exactly once. Functions that are C in src/ take their signature from the body;
 * the remaining (INCLUDE_ASM) callees carry the best signature known from their callers. */

#include "ffx/types.h"
#include "ffx/dma_channel.h"
#include "ffx/model_work.h"
#include "ffx/opus_commands.h"

#include "ffx/funcs_chr.h"
#include "ffx/funcs_atel.h"
#include "ffx/funcs_yi.h"
#include "ffx/funcs_battle.h"
#include "ffx/funcs_menu.h"
#include "ffx/funcs_abm.h"
#include "ffx/funcs_op.h"
#include "ffx/funcs_platform.h"
#include "ffx/funcs_misc.h"

#endif /* FFX_FUNCS_H */
