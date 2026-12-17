#ifndef IOP_SDK_TYPES_IOP_DEVICE_T_H
#define IOP_SDK_TYPES_IOP_DEVICE_T_H

/* Shared by 2 modules; built-in types only, so it needs no typedefs. */
typedef struct {
    const char *name;
    unsigned int type;
    unsigned int version;
    const char *desc;
    void *ops;
} iop_device_t;

#endif
