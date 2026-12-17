#ifndef IOP_SDK_TYPES_ATA_DEVINFO_T_H
#define IOP_SDK_TYPES_ATA_DEVINFO_T_H

/* Shared by 2 modules; built-in types only, so it needs no typedefs. */
typedef struct {
    int exists;
    int has_packet;
    unsigned int total_sectors;
    unsigned int security_status;
} ata_devinfo_t;

#endif
