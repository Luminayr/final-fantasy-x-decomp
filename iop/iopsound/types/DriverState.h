#ifndef IOP_TYPES_DRIVERSTATE_H
#define IOP_TYPES_DRIVERSTATE_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct DriverState {
    u8 pad000[0x720];
    Track *se_tracks;   /* 0x720 */
} DriverState;

#endif
