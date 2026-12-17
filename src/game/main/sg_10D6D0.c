/* tu_011 0x10d6d0-0x10de98: medium; ~Sg (config/tu_map.tsv) */
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"

void func_0010D6D0(void)
{
    D_0057EAFC = 0;
    D_0057EB00 = 0;
}

s32 func_0010D6E8(void)
{
    func_0011D590(D_0057EAFC, 6);
    D_0057EAFC = 0;
    D_0057EB00 = 0;
    func_001031F8();
}

void func_0010D720(void)
{
    func_0010D6E8();
}

extern char D_00569620[];

void Sg_PLightAllocate(s32 n)
{
    s32 i;

    func_0010D720();
    D_0057EAFC = user_malloc(n * sizeof(SgPointLight), 6, D_00569620, 0x56F);
    D_0057EB00 = n;
    for (i = 0; i < n; i++) {
        D_0057EAFC[i].enabled = 0;
        D_0057EAFC[i].positionW = 1.0f;
        D_0057EAFC[i].colorW = 1.0f;
    }
}

void func_0010D7C8(s32 idx, s32 mask, float x, float y, float z)
{
    SgPointLight *e = &D_0057EAFC[idx];

    if (D_0057EB00 >= idx) {
        if (mask & 1) {
            e->x = x;
        }
        if (mask & 2) {
            e->y = y;
        }
        if (mask & 4) {
            e->z = z;
        }
    }
}

void func_0010D818(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    SgPointLight *entry;
    s32 outside;

    /* DEBT(ORDER): resolve entry before reading the independent limit. */
    entry = &D_0057EAFC[arg0];
    outside = D_0057EB00 < arg0;
    if (outside == 0)
    {
        entry->color[0] = (float) ((float) arg1 / 255.0f);
        entry->color[1] = (float) ((float) arg2 / 255.0f);
        entry->color[2] = (float) ((float) arg3 / 255.0f);
    }
    return;
}

void Sg_PLightGetPos(s32 idx, float *x, float *y, float *z)
{
    SgPointLight *e = &D_0057EAFC[idx];

    if (D_0057EB00 >= idx) {
        if (x) {
            *x = e->x;
        }
        if (y) {
            *y = e->y;
        }
        if (z) {
            *z = e->z;
        }
    }
}

void Sg_PLightGetColor(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    SgPointLight *temp_10;

    temp_10 = &D_0057EAFC[arg0];
    if (D_0057EB00 >= arg0) {
        if (arg1 != 0) {
            *arg1 = (s32) (temp_10->color[0] * 255.0f);
        }
        if (arg2 != 0) {
            *arg2 = (s32) (temp_10->color[1] * 255.0f);
        }
        if (arg3 != 0) {
            *arg3 = (s32) (temp_10->color[2] * 255.0f);
        }
    }
}

void Sg_PLightSetEnable(s32 idx, s32 flag) {
    if (D_0057EB00 >= idx) {
        D_0057EAFC[idx].enabled = flag;
    }
}

s32 func_0010D9C0(s32 idx)
{
    if (D_0057EB00 < idx) {
        return 0;
    }
    return D_0057EAFC[idx].enabled;
}

void func_0010D9F8(s32 idx, float v)
{
    if (D_0057EB00 >= idx) {
        D_0057EAFC[idx].radius = v;
    }
}

float Sg_PLightGetRadius(s32 idx)
{
    if (D_0057EB00 < idx) {
        return 0.0f;
    }
    return D_0057EAFC[idx].radius;
}

void Sg_PLightSetAttenuation(s32 idx, float v)
{
    if (D_0057EB00 >= idx) {
        D_0057EAFC[idx].attenuation = v;
    }
}

float Sg_PLightGetAttenuation(s32 idx)
{
    if (D_0057EB00 < idx) {
        return 0.0f;
    }
    return D_0057EAFC[idx].attenuation;
}

void func_0010DAE8(s32 idx, s32 v)
{
    if (D_0057EB00 >= idx) {
        D_0057EAFC[idx].light = v;
    }
}

s32 Sg_PLightGetLight(s32 idx)
{
    if (D_0057EB00 < idx) {
        return 0;
    }
    return D_0057EAFC[idx].light;
}

void Sg_PLightDefine(s32 idx, float x, float y, float z, float w, s32 a, s32 b, s32 c, s32 d)
{
    if (D_0057EB00 >= idx)
    {
        func_0010D7C8(idx, 7, x, y, z);
        func_0010D818(idx, a, b, c);
        func_0010D9F8(idx, w);
        func_0010DAE8(idx, d);
        Sg_PLightSetAttenuation(idx, 2.0f);
        Sg_PLightSetEnable(idx, 1);
    }
}

void func_0010DC38(Chr *chr, int v)
{
    chr->b194 = v;
}

s8 func_0010DC40(Chr *chr)
{
    return chr->b194;
}

void func_0010DC48(Chr *chr, s32 val, s32 mask)
{
    chr->b194 = ((u8)chr->b194 & ~mask) | val;
}

float sqrtf(float);
double func_002E8E60(double, double);

void func_0010DC60(Chr *chr)
{
    SgPointLight *pl = D_0057EAFC;
    Chr *row = chr;
    s32 i;

    for (i = 0; i < 4; i++, row = (Chr *)((u8 *)row + sizeof(chr->lightColors[0]))) {
        row->lightColors[0][0] = row->lightColors[0][1] = row->lightColors[0][2] = 0.0f;
        row->lightColors[0][3] = 1.0f;
        row->lightDirections[0][0] = row->lightDirections[0][1] = row->lightDirections[0][2] = 0.0f;
        row->lightDirections[0][3] = 1.0f;
    }
    for (i = 0; i < D_0057EB00; i++, pl++) {
        if (pl->enabled != 0) {
            float v[4];
            float d;
            float att;
            s32 idx;
            float *c;
            float *dr;

            v[0] = chr->v6D0.value.x - pl->x;
            v[1] = chr->v6D0.value.y - pl->y;
            v[2] = chr->v6D0.value.z - pl->z;
            d = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
            att = pl->radius - d;
            if (att < 0.0f) {
                continue;
            }
            if (pl->attenuation != 0.0f) {
                att = (float)(1.0 - func_002E8E60((double)(1.0f - att / pl->radius), (double)pl->attenuation));
            } else {
                att = 1.0f;
            }
            idx = pl->light;
            c = chr->lightColors[idx];
            dr = chr->lightDirections[idx];
            c[0] += pl->color[0] * att;
            c[1] += pl->color[1] * att;
            c[2] += pl->color[2] * att;
            dr[0] += v[0] * att;
            dr[1] += v[1] * att;
            dr[2] += v[2] * att;
        }
    }
}
