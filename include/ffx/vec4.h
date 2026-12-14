#ifndef FFX_VEC4_H
#define FFX_VEC4_H

/* 4 floats (x y z w); used by the 0x18F000 vector helpers and the 0x2DD000 matrix code */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

#endif
