#ifndef FFX_P8_MOTION_H
#define FFX_P8_MOTION_H

#include "p8_types.h"

typedef struct {
    int cmd, arg;
} P8MotCmd;

/* The interpreter increments pc before fetching a command. A zero wait
 * polls the motion backend selected by kind instead of counting frames. */
typedef struct {
    const P8MotCmd *cmds;
    int id, slot;
    /* DEBT(ORDER): The EE compiler schedules the handle store after done
     * when the handle is declared as a bare pointer. */
    union {
        void *chr;
        u32 address;
    } handle;
    int pc, done;
    s16 wait;
    u16 timer;
    s16 kind;
} P8Motion;

#endif
