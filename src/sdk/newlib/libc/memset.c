/* EE newlib memset. */
#include "common.h"

void *func_002EF0D0(void *dst, int value, int count)
{
    u8 *bytes = dst;
    unsigned remaining = count;

    int shortFill;
    shortFill = remaining < 8;
    if (!shortFill) {
        unsigned offset = (u32)dst & 15;
        u8 *out = dst;

        if (!offset) {
            register unsigned long byte __asm__("$9"); /* DEBT(REG): byte in $9 holds the byte replication intermediates used to build the fill halfword. */
            register unsigned long half __asm__("$8"); /* DEBT(REG): half in $8 holds the byte replication intermediates used to build the fill halfword. */
            unsigned long pattern;
            register unsigned long shifted __asm__("$3"); /* DEBT(REG): shifted in $3 holds the byte replication intermediates used to build the fill halfword. */
            register u_long128 quad __asm__("$8"); /* DEBT(REG): quad in $8 holds the replicated 128-bit fill value used for paired stores. */
            register int small __asm__("$10"); /* DEBT(REG): small in $10 holds the 32-byte minimum for a pair of quadword stores. */

            __asm__("" : "+r"(remaining)); /* DEBT(ORDER): Keep remaining live here before the update of byte. */
            byte = (u8)value;
            small = remaining < 32;
            half = byte;
            __asm__ volatile("" : "+r"(half)); /* DEBT(ORDER): Keep half live here before the update of shifted. */
            shifted = half << 8;
            half = shifted | byte;
            __asm__ volatile("pcpyh %0, %1" : "=r"(pattern) : "r"(half));
            if (!small) {
                __asm__ volatile("pcpyld %0, %1, %1" : "=r"(quad) : "r"(pattern));
                do {
                    int smallBlock;
                    *(volatile u_long128 *)out = quad;
                    remaining -= 32;
                    out += 16;
                    smallBlock = remaining < 32;
                    *(volatile u_long128 *)out = quad;
                    out += 16;
                    if (smallBlock)
                        break;
                } while (1);
            }
            for (;;) {
                shortFill = remaining < 8;

                if (shortFill) {
                    break;
                }
                *(unsigned long long *)out = pattern;
                remaining -= 8;
                out += 8;
            }
            bytes = out;
        }
    }
    {
        unsigned last = 0xffff0000U;
        __asm__("" : "+r"(last)); /* DEBT(ORDER): Keep the byte-loop sentinel available before decrementing the remaining fill length. */
        --remaining;
        last |= 0xffffU;
        if (remaining != last) {
            last = 0xffff0000U;
            __asm__("" : "+r"(last)); /* DEBT(ORDER): Keep last live here before the update of last. */
            last |= 0xffffU;
            do {
                *bytes++ = value;
            } while (--remaining != last);
        }
    }
    return dst;
}
