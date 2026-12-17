#ifndef IOP_SDK_TYPES_MODULEINFO_H
#define IOP_SDK_TYPES_MODULEINFO_H

/* Shared by 18 modules; built-in types only, so it needs no typedefs. */
typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

#endif
