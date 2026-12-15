#ifndef FFX_OEF2_SOUND_H
#define FFX_OEF2_SOUND_H

#include "ffx/types.h"

int op_oef2_stream_cue(Oef2SoundCue *cue, int channel, int unusedMask);
int op_oef2_se_on(Oef2SoundCue *cue, int pan, int volumeScale);
int op_oef2_se_3d_on(Oef2SoundCue *cue, const float *position, int volumeScale);
int op_oef2_se_3d_move(Oef2SoundCue *cue, const float *position, int volumeScale);
void op_oef2_se_fade_out(Oef2SoundCue *cue, int duration);

#endif
