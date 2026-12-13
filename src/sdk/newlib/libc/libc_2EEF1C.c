/* EE newlib memcpy and memmove. */
#include "common.h"

void *func_002EEF1C(void *dst, const void *source, int count)
{
    void *result = dst;
    register u8 *bytes __asm__("$3"); /* DEBT(REG): bytes in $3 holds the byte destination cursor for the remainder after aligned copies. */
    const u8 *src = source;
    int remaining = count;

    int forwardCount;

    bytes = result;

    forwardCount = remaining;
    if ((unsigned)forwardCount >= 32 && !(((u32)src | (u32)result) & 15)) {
        register u_long128 *out __asm__("$7") = (u_long128 *)result; /* DEBT(REG): out in $7 holds the quadword output cursor in the paired 32-byte copy. */
        const u_long128 *in = (const u_long128 *)src;
        int small;
        unsigned long long *out64;
        const unsigned long long *in64;

        do {
            register u_long128 first __asm__("$3") = *in; /* DEBT(REG): first in $3 holds the first quadword held across the count comparison until its store. */
            forwardCount -= 32;
            in++;
            small = (unsigned)forwardCount < 32;
            *out++ = first;
            {
                u_long128 second = *in;
                in++;
                *out++ = second;
            }
        } while (!small);

        out64 = (unsigned long long *)out;
        in64 = (const unsigned long long *)in;
        if ((unsigned)forwardCount >= 8) {
            int done;
            do {
                unsigned long long second = *in64;
                forwardCount -= 8;
                in64++;
                done = (unsigned)forwardCount < 8;
                *out64++ = second;
            } while (!done);
        }
        bytes = (u8 *)out64;
        src = (const u8 *)in64;
    }
    {
        int end;
        int repeat;

        forwardCount--;
        end = -1;
        __asm__("" : : "r"(end), "r"(forwardCount)); /* DEBT(ORDER): Materialize both sides of the byte-tail comparison before copying its sentinel. */
        repeat = end;
        __asm__("" : "+r"(repeat)); /* DEBT(ORDER): Materialize the byte-tail countdown sentinel before testing the loop. */
        if (forwardCount != end) {
            do {
                u8 value = *src;
                forwardCount--;
                src++;
                *bytes++ = value;
            } while (forwardCount != repeat);
        }
    }
    return result;
}

void *func_002EEFCC(void *dst, const void *source, int count)
{
    void *result = dst;
    register u8 *bytes __asm__("$3"); /* DEBT(REG): bytes in $3 holds the byte destination cursor for the remainder after aligned copies. */
    const u8 *src = source;
    int remaining = count;

    int forwardCount;

    bytes = result;

    if ((u32)src < (u32)result) {
        register const u8 *endSrc __asm__("$7") = src + remaining; /* DEBT(REG): endSrc in $7 holds the backward source cursor for the overlapping ranges. */
        register int end __asm__("$2"); /* DEBT(REG): end in $2 holds the -1 sentinel for the decrementing byte-tail count. */
        int repeat;

        int overlap;
        __asm__("" : "+r"(endSrc)); /* DEBT(ORDER): Compute the one-past-last source address before checking for overlap. */
        overlap = (u32)result < (u32)endSrc;
        if (overlap) {
            end = -1;
            __asm__ volatile("" : "+r"(end)); /* DEBT(ORDER): Keep end live here before the update of bytes. */
            bytes = (u8 *)result + remaining;
            remaining--;
            src = endSrc;

            if (remaining == end)
                goto done;

            repeat = end;

            do {
                u8 value;
                src--;
                bytes--;
                value = *src;
                remaining--;
                *bytes = value;
            } while (remaining != repeat);
            return result;
        }
    }
    __asm__("" : "+r"(src), "+r"(remaining)); /* DEBT(ORDER): Hold the source cursor and byte count at entry to the forward-copy path. */
    forwardCount = remaining;
    if ((unsigned)forwardCount >= 32 && !(((u32)src | (u32)bytes) & 15)) {
        register u_long128 *out __asm__("$7") = (u_long128 *)bytes; /* DEBT(REG): out in $7 holds the quadword output cursor in the paired 32-byte copy. */
        const u_long128 *in = (const u_long128 *)src;
        int small;
        unsigned long long *out64;
        const unsigned long long *in64;

        do {
            register u_long128 first __asm__("$3") = *in; /* DEBT(REG): first in $3 holds the first quadword held across the count comparison until its store. */
            forwardCount -= 32;
            in++;
            small = (unsigned)forwardCount < 32;
            *out++ = first;
            {
                u_long128 second = *in;
                in++;
                *out++ = second;
            }
        } while (!small);

        out64 = (unsigned long long *)out;
        in64 = (const unsigned long long *)in;
        if ((unsigned)forwardCount >= 8) {
            int done;
            do {
                unsigned long long second = *in64;
                forwardCount -= 8;
                in64++;
                done = (unsigned)forwardCount < 8;
                *out64++ = second;
            } while (!done);
        }
        bytes = (u8 *)out64;
        src = (const u8 *)in64;
    }
    {
        int end;
        int repeat;

        forwardCount--;
        end = -1;
        __asm__("" : : "r"(end), "r"(forwardCount)); /* DEBT(ORDER): Materialize both sides of the byte-tail comparison before copying its sentinel. */
        repeat = end;
        __asm__("" : "+r"(repeat)); /* DEBT(ORDER): Materialize the byte-tail countdown sentinel before testing the loop. */
        if (forwardCount != end) {
            do {
                u8 value = *src;
                forwardCount--;
                src++;
                *bytes++ = value;
            } while (forwardCount != repeat);
        }
    }
done:
    return result;
}
