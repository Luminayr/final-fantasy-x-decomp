/* tu_365 0x2f032c-0x2f0840: high; unk_2F032C (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/w11.h"
#include "ffx/v7.h"

char *func_002F0458(const char *string, int c)
{
    const u8 *p = (const u8 *)string;
    unsigned long target;
    unsigned mis8;

    mis8 = (u32)p & 7;
    target = (u8)c;
    if (!mis8) {
        unsigned long ones;
        unsigned long signs;
        register unsigned long half __asm__("$10"); /* DEBT(REG): half in $10 holds the partially replicated search character used to build the doubleword needle. */
        register unsigned long shifted __asm__("$3") = target << 8; /* DEBT(REG): shifted in $3 holds the partially replicated search character used to build the doubleword needle. */
        register unsigned long word __asm__("$2"); /* DEBT(REG): word in $2 holds the partially replicated search character used to build the doubleword needle. */
        register unsigned long pattern __asm__("$7"); /* DEBT(REG): pattern in $7 holds the search byte replicated across the word compared by XOR. */
        unsigned misaligned;

        ones = 0x0101010101010101UL;
        __asm__("" : "+r"(shifted), "+r"(ones), "+r"(pattern)); /* DEBT(ORDER): Separate the shifted search byte and subtraction mask from the next replication step. */
        half = shifted + target;
        misaligned = (u32)p & 15;
        word = half << 16;
        signs = 0x8080808080808080UL;
        word += half;
        half = word << 32;
        pattern = word + half;
        if (!misaligned) {
            do {
                u_long128 block;
                register u_long128 quadOnes __asm__("$10"), quadSigns __asm__("$6"); /* DEBT(REG): quadOnes in $10 holds the 16 one-byte lanes subtracted by psubb in the terminator test and quadSigns in $6 holds the 16 sign bits selecting zero-byte candidates after psubb. */
                register u_long128 needles __asm__("$8"); /* DEBT(REG): needles in $8 holds the search byte replicated across the word compared by XOR. */
                u_long128 diff, inverse __asm__("$3"); /* DEBT(REG): diff in $2 holds the per-byte subtraction used to form the match mask and inverse in $3 holds the complemented input used to discard false byte matches. */
                register unsigned long high __asm__("$3"); /* DEBT(REG): high in $3 holds the upper doubleword folded into the scalar mask. */
                unsigned long low;
                unsigned long matchHigh;
                register unsigned long matchLow __asm__("$3"); /* DEBT(REG): matchLow in $3 holds the halves of the character-match mask folded before deciding to scan bytes. */

                __asm__("" : "+r"(ones) : "r"(p)); /* DEBT(ORDER): Keep the input address and repeated subtraction constant live at the start of the packed-byte test. */
                block = *(const u_long128 *)p;
                __asm__ volatile("pcpyld %0, %1, %2" : "=r"(quadOnes) : "r"(ones), "r"(ones));
                __asm__ volatile("pnor %0, $0, %1" : "=r"(inverse) : "r"(block));
                __asm__ volatile("psubb %0, %1, %2" : "=r"(diff) : "r"(block), "r"(quadOnes));
                __asm__ volatile("pcpyld %0, %1, %2" : "=r"(quadSigns) : "r"(signs), "r"(signs));
                __asm__ volatile("pand %0, %1, %2" : "=r"(diff) : "r"(diff), "r"(inverse));
                __asm__ volatile("pcpyld %0, %1, %2" : "=r"(needles) : "r"(pattern), "r"(pattern));
                __asm__ volatile("pand %0, %1, %2" : "=r"(diff) : "r"(diff), "r"(quadSigns));
                __asm__ volatile("pcpyud %0, %1, %2" : "=r"(high) : "r"(diff), "r"(pattern));
                __asm__("" : "=r"(low) : "0"(diff)); /* DEBT(FAKE): Expose low from diff without emitting a move. */
                high = low | high;
                if (high)
                    goto bytes;
                __asm__ volatile("pxor %0, %1, %2" : "=r"(diff) : "r"(block), "r"(needles));
                __asm__ volatile("psubb %0, %1, %2" : "=r"(inverse) : "r"(diff), "r"(quadOnes));
                __asm__ volatile("pnor %0, $0, %1" : "=r"(diff) : "r"(diff));
                signs = 0x8080808080808080UL;
                __asm__ volatile("pand %0, %1, %2" : "=r"(inverse) : "r"(inverse), "r"(diff));
                __asm__ volatile("pand %0, %1, %2" : "=r"(inverse) : "r"(inverse), "r"(quadSigns));
                ones = 0x0101010101010101UL;
                __asm__ volatile("pcpyud %0, %1, %2" : "=r"(matchHigh) : "r"(inverse), "r"(target));
                __asm__("" : "=r"(matchLow) : "0"(inverse)); /* DEBT(FAKE): Expose matchLow from inverse without emitting a move. */
                matchLow = matchHigh | matchLow;
                if (matchLow)
                    break;
                p += 16;
            } while (1);
        } else {
            register unsigned long first __asm__("$9") = *(const volatile unsigned long *)p; /* DEBT(REG): first in $9 holds the source word being tested for a terminator. */
            unsigned long delta;
            unsigned long inverse = ~first;
            register unsigned long loopOnes __asm__("$9"); /* DEBT(REG): loopOnes in $9 holds the repeated 0x01 lanes subtracted to detect zero bytes. */

            delta = first - ones;
            if ((delta & inverse & signs) == 0) {
                delta = first ^ pattern;
                inverse = delta - ones;
                delta = ~delta;
                inverse &= delta;
                inverse &= signs;
                if (!inverse) {
                    loopOnes = ones;
                    do {
                        unsigned long value;
                        p += 8;
                        value = *(const unsigned long *)p;
                        delta = value - loopOnes;
                        inverse = ~value;
                        {
                            unsigned long hasZero = delta & inverse & signs;
                            if (hasZero)
                                goto bytes;
                            delta = value ^ pattern;
                        }
                        inverse = ~delta;
                        delta -= loopOnes;
                    } while (!(delta & inverse & signs));
                }
            }
        }
    }
bytes:
    {
        unsigned long byte;
        unsigned long found;
        goto read_byte;
        do {
            if (byte == target)
                break;
            p++;
        read_byte:
            byte = *p;
        } while (byte);
        found = *p;
        {
            char *result = 0;
            __asm__("" : "+r"(result)); /* DEBT(ORDER): Keep result live here before the return of found == target ? (char *)p : result. */
            return found == target ? (char *)p : result;
        }
    }
}
