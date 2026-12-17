#ifndef IOP_TYPES_SIFCMDSREGDATA_T_H
#define IOP_TYPES_SIFCMDSREGDATA_T_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    SifCmdHeader_t header;
    int index;
    int value;
} SifCmdSRegData_t;

#endif
