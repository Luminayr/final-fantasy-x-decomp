/* Shared polygon-centroid initializer for group 11 mesh effects. */
#include "common.h"
#include "vu0.h"

typedef struct MeshPolyHdr {
    u8 b00;
    s8 type;            /* 0x01 */
    s16 count;          /* 0x02 */
    u8 pad04[0xC];
} MeshPolyHdr; /* size 0x10 */

typedef struct MeshTri {
    u8 pad00[0xC];
    u16 i0;             /* 0x0C */
    u16 i1;             /* 0x0E */
    u16 i2;             /* 0x10 */
    u8 pad12[0xE];
} MeshTri; /* size 0x20 */

typedef struct MeshQuad {
    u8 pad00[0x10];
    u16 i0;             /* 0x10 */
    u16 i1;             /* 0x12 */
    u16 i2;             /* 0x14 */
    u16 i3;             /* 0x16 */
    u8 pad18[0x10];
} MeshQuad; /* size 0x28 */

typedef struct MeshModel {
    u8 pad00[0x4];
    u32 polyOff;        /* 0x04 */
    u32 vertOff;        /* 0x08 */
    u8 pad0C[0x4];
    s16 totalPolys;     /* 0x10 */
} MeshModel;

typedef struct MeshModelEntry {
    u8 pad00[0x1C];
    MeshModel *model; /* 0x1C */
} MeshModelEntry;

typedef struct MeshElem {
    float pos[4];       /* 0x00 */
    u8 pad10[0x50];
} MeshElem; /* size 0x60 */

typedef struct MeshWork {
    u8 pad00[MESH_CENTROID_OFFSET];
    MeshElem elem[0x12];
} MeshWork;

typedef struct MeshVertex {
    s16 x;
    s16 y;
    s16 z;
} MeshVertex;

extern u8 MESH_MODEL_TABLE[];
extern MeshWork *MESH_WORK;

void func_002DCFD8(float *a0, float *a1, float a2);
void func_002DD020(float *a0, float *a1, float *a2);
MeshModelEntry *MESH_MODEL_ENTRY(void *a0, int a1);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

void MESH_CENTROID_INIT(void)
{
    int j;
    u8 *p;
    float sum[4];
    MeshTri *t;
    MeshElem *el;
    float tmp[4];
    MeshQuad *q;
    int rem;
    int i;

    el = MESH_WORK->elem;
    for (i = 0; i < 0x12; i++, el++) {
        MeshModel *m = MESH_MODEL_ENTRY(MESH_MODEL_TABLE, i + MESH_FIRST_MODEL)->model;
        MeshPolyHdr *hdr;
        MeshVertex *verts;

        sum[0] = 0.0f;
        sum[1] = 0.0f;
        sum[2] = 0.0f;
        sum[3] = 0.0f;
        tmp[3] = 0.0f;

        hdr = (MeshPolyHdr *)((u8 *)m + m->polyOff);
        verts = (MeshVertex *)((u8 *)m + m->vertOff);
        rem = m->totalPolys;

        while (rem > 0) {
            p = (u8 *)hdr + 0x10;

            switch (hdr->type) {
            case 2:
                for (j = 0; j < hdr->count; j++, p += 0x20) {
                    t = (MeshTri *)p;
                    tmp[0] = (float)verts[t->i0].x;
                    tmp[1] = (float)verts[t->i0].y;
                    tmp[2] = (float)verts[t->i0].z;
                    tmp[0] += (float)verts[t->i1].x;
                    tmp[1] += (float)verts[t->i1].y;
                    tmp[2] += (float)verts[t->i1].z;
                    tmp[0] += (float)verts[t->i2].x;
                    tmp[1] += (float)verts[t->i2].y;
                    tmp[2] += (float)verts[t->i2].z;
                    func_002DCFD8(tmp, tmp, 3.0f);
                    func_002DD020(sum, sum, tmp);
                }
                break;

            case 6:
                for (j = 0; j < hdr->count; j++, p += 0x28) {
                    q = (MeshQuad *)p;
                    tmp[0] = (float)verts[q->i0].x;
                    tmp[1] = (float)verts[q->i0].y;
                    tmp[2] = (float)verts[q->i0].z;
                    tmp[0] += (float)verts[q->i1].x;
                    tmp[1] += (float)verts[q->i1].y;
                    tmp[2] += (float)verts[q->i1].z;
                    tmp[0] += (float)verts[q->i2].x;
                    tmp[1] += (float)verts[q->i2].y;
                    tmp[2] += (float)verts[q->i2].z;
                    tmp[0] += (float)verts[q->i3].x;
                    tmp[1] += (float)verts[q->i3].y;
                    tmp[2] += (float)verts[q->i3].z;
                    func_002DCFD8(tmp, tmp, 4.0f);
                    func_002DD020(sum, sum, tmp);
                }
                break;
            }

            rem -= hdr->count;
            hdr = (MeshPolyHdr *)p;
        }

        if (m->totalPolys > 0) {
            func_002DCFD8(sum, sum, (float)m->totalPolys);
        }

        copy_vec(el->pos, sum);
        el->pos[3] = 1.0f;
    }
}
