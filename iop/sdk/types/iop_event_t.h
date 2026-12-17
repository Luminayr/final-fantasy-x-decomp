#ifndef IOP_SDK_TYPES_IOP_EVENT_T_H
#define IOP_SDK_TYPES_IOP_EVENT_T_H

/* Shared by 6 modules; built-in types only, so it needs no typedefs. */
typedef struct {
    unsigned int attr;
    unsigned int option;
    unsigned int bits;
} iop_event_t;

#endif
