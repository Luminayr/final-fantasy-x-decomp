#ifndef IOP_IOPSOUND_TYPES_BGMHDR_H
#define IOP_IOPSOUND_TYPES_BGMHDR_H

/* Shared by 2 modules; built-in types only, so it needs no typedefs. */
typedef struct BgmHdr {
    unsigned int magic;
    short id;
    short bank_id;
    unsigned int unk08;
    unsigned int unk0C;
    int size;
} BgmHdr;

#endif
