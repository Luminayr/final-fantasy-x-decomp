#ifndef IOP_TYPES_SEBHDR_H
#define IOP_TYPES_SEBHDR_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad[16];
    u8 body[4];
} SebHdr;

#endif
