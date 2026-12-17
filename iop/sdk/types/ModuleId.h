#ifndef IOP_SDK_TYPES_MODULEID_H
#define IOP_SDK_TYPES_MODULEID_H

/* Shared by 2 modules; built-in types only, so it needs no typedefs. */
typedef struct {
    char *name;
    unsigned short version;
} ModuleId;

#endif
