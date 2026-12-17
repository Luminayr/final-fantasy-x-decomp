#ifndef IOP_SDK_TYPES_SIFDMATRANSFER_T_H
#define IOP_SDK_TYPES_SIFDMATRANSFER_T_H

/* Shared by 6 modules; built-in types only, so it needs no typedefs. */
typedef struct {
    void *src;
    void *dest;
    int size;
    int attr;
} SifDmaTransfer_t;

#endif
