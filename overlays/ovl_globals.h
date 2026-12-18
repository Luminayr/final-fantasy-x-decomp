#ifndef OVL_GLOBALS_H
#define OVL_GLOBALS_H

/* Frequently referenced resident globals shared across group11 overlay units.
 * Pure C types are used so this header can be included before common.h, and
 * declarations match oef_overlay.h / p6_overlay.h without conflicting with
 * particle_runtime.h (which declares D_006A3924 separately). */
extern int D_00313E48;
extern float D_004F4610[];
extern unsigned char D_006A3930[];
extern unsigned char D_006A3970[];
extern unsigned char D_006A39B0[];
extern unsigned char D_006A3A70[];
extern unsigned char D_006A3AB0[];
extern int D_006A3BC4;

#endif /* OVL_GLOBALS_H */
