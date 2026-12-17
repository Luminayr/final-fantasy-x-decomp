#ifndef IOP_SDK_TYPES_IOP_SYS_CLOCK_T_H
#define IOP_SDK_TYPES_IOP_SYS_CLOCK_T_H

/* Shared by 2 modules; built-in types only, so it needs no typedefs. */
typedef struct {
    unsigned int lo;
    unsigned int hi;
} iop_sys_clock_t;

#endif
