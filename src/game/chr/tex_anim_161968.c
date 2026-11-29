#include "common.h"
#include "ffx/q3.h"
#include "ffx/g1.h"

typedef struct {
    s32 header[2];
    G1Sub160BA8Ent ent[64];
    s8 flags[64];
} TexAnimChannels;

static inline void set_channel_value(G1Sub160BA8Ent *entry, int value)
{
    entry->w04 = value;
    entry->h14 = 0;
    entry->h16 = 0;
    entry->w24 = 0;
    entry->w28 = 0;
    entry->w2C = 0;
    entry->w30 = 0;
    entry->h18 = 0;
    entry->h1A = 0;
}

void func_00161968(int slot, int channel, int value)
{
    Rec78D898 *r = &D_0078D898[slot];

    if (r->p00) {
        TexAnimChannels *work = (TexAnimChannels *)r->w04;
        G1Sub160BA8Ent *entry;

        if (channel == 1) {
            s8 *end;
            G1Sub160BA8Ent *current;
            int active;
            s8 *flag;

            end = work->flags + 64;
            /* Keep the end pointer in a register before setting up the two cursors. */
            __asm__("" : "+r"(end));
            current = work->ent;
            active = 1;
            flag = work->flags;
            do {
                if (*flag++ == active) {
                    entry = current;
                    set_channel_value(entry, value);
                }
                current++;
            } while ((s32)flag < (s32)end);
        } else {
            entry = &work->ent[channel];
            set_channel_value(entry, value);
        }
    }
}

void func_00161A20(int a0, int a1, int a2, int a3) {
    if (a1 == 4) {
        Rec78D898 *r = &D_0078D898[a0];

        if (r->p00 != 0) {
            r->pad_0F[a2] = a3;
            if (r->w08 == 0 || r->w08 != a2) {
                G1Sub160BA8Ent *ent = ((G1Sub160BA8Hdr *)r->w04)->ent; /* DEBT(CAST): Rec78D898.w04 is s32 in q3.h */
                int i;

                r->w08 = a2;
                for (i = 0; i < 64; i++, ent++) {
                    ent->w04 = 0;
                    ent->h14 = 0;
                    ent->h16 = 0;
                    ent->h18 = 0;
                    ent->w2C = 0;
                    ent->w30 = 0;
                    ent->h1A = 0;
                }
            }
        }
    }
}
