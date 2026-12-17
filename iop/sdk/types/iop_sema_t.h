#ifndef IOP_SDK_TYPES_IOP_SEMA_T_H
#define IOP_SDK_TYPES_IOP_SEMA_T_H

/* Shared by 4 modules; built-in types only, so it needs no typedefs. */
typedef struct {
    unsigned int attr;
    unsigned int option;
    int initial;
    int max;
} iop_sema_t;

#endif
