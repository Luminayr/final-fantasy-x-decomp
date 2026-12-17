#ifndef IOP_SDK_TYPES_IOP_THREAD_T_H
#define IOP_SDK_TYPES_IOP_THREAD_T_H

/* Shared by 3 modules; built-in types only, so it needs no typedefs. */
typedef struct {
    unsigned int attr;
    unsigned int option;
    void *thread;
    unsigned int stacksize;
    unsigned int priority;
} iop_thread_t;

#endif
