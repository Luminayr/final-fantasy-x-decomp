/* EE newlib strlen. The scalar scan starts at the first block containing NUL. */
#include "common.h"
#include "vu0.h"

int func_002F0840(const char *string)
{
    const char *start = string;
    register const char *scan __asm__("$4") = string; /* DEBT(REG): scan in $4 holds the advancing scan address. */

    if (!((u32)scan & 7)) {
        unsigned offset = (u32)scan & 15;
        register unsigned long ones __asm__("$2") = 0x0101010101010101UL; /* DEBT(REG): ones in $2 holds the repeated 0x01 lanes subtracted to detect zero bytes. */
        register unsigned long signs __asm__("$4"); /* DEBT(REG): signs in $4 holds the repeated 0x80 mask selecting each byte's borrow bit. */
        const char *cursor;

        __asm__("" : "+r"(ones), "+r"(scan)); /* DEBT(ORDER): Materialize the subtraction mask before moving the scan pointer into its advancing cursor. */
        cursor = scan;
        if (!offset) {
            u_long128 block = *(const u_long128 *)cursor;
            register u_long128 quadOnes __asm__("$8"), quadSigns __asm__("$9"); /* DEBT(REG): quadOnes in $8 holds the 16 one-byte lanes subtracted by psubb in the terminator test and quadSigns in $9 holds the 16 sign bits selecting zero-byte candidates after psubb. */
            register u_long128 diff __asm__("$2"); /* DEBT(REG): diff in $2 holds the per-byte subtraction used to form the match mask. */
            register unsigned long high __asm__("$3"), found __asm__("$6"); /* DEBT(REG): high in $3 holds the upper doubleword folded into the scalar mask and found in $6 holds the folded mask controlling the transition to the byte scan. */
            unsigned long low;
            __asm__ volatile("pcpyld %0, %1, %2" : "=r"(quadOnes) : "r"(ones), "r"(ones));
            signs = 0x8080808080808080UL;
            __asm__ volatile("psubb %0, %1, %2" : "=r"(diff) : "r"(block), "r"(quadOnes));
            __asm__ volatile("pnor %0, $0, %1" : "=r"(block) : "r"(block));
            __asm__ volatile("pcpyld %0, %1, %2" : "=r"(quadSigns) : "r"(signs), "r"(signs));
            __asm__ volatile("pand %0, %1, %2" : "=r"(diff) : "r"(diff), "r"(block));
            __asm__ volatile("pand %0, %1, %2" : "=r"(diff) : "r"(diff), "r"(quadSigns));
            __asm__ volatile("pcpyud %0, %1, %2" : "=r"(high) : "r"(diff), "r"(quadOnes));
            low = (unsigned long)diff;
            found = high | low;
            if (!found) {
                unsigned long lower;
                unsigned long mask;
                __asm__("" : "+r"(cursor) : "r"(scan)); /* DEBT(ORDER): Keep the saved scan start and advancing cursor distinct on loop entry. */
                do {
                    register u_long128 next __asm__("$2"); /* DEBT(REG): next in $2 holds the source word being tested for a terminator. */
                    u_long128 inverse;
                    register u_long128 result __asm__("$4"); /* DEBT(REG): result in $4 holds the masked per-byte terminator flags for the next quadword. */
                    cursor += 16;
                    next = *(const u_long128 *)cursor;
                    __asm__ volatile("pnor %0, $0, %1" : "=r"(inverse) : "r"(next));
                    __asm__ volatile("psubb %0, %1, %2" : "=r"(next) : "r"(next), "r"(quadOnes));
                    __asm__ volatile("pand %0, %1, %2" : "=r"(next) : "r"(next), "r"(inverse));
                    __asm__ volatile("pand %0, %1, %2" : "=r"(result) : "r"(next), "r"(quadSigns));
                    __asm__ volatile("pcpyud %0, %1, %2" : "=r"(high) : "r"(result), "r"(found));
                    lower = (unsigned long)result;
                    mask = high | lower;
                } while (!mask);
                __asm__("" : "+r"(cursor)); /* DEBT(ORDER): Keep the cursor increment in the branch-likely delay slot. */
            }
        } else {
            unsigned long word = *(const unsigned long *)cursor;
            unsigned long diff = word - ones;
            unsigned long loopOnes;
            signs = 0x8080808080808080UL;
            if (!(diff & ~word & signs)) {
                unsigned long mask;
                loopOnes = 0x0101010101010101UL;
                do {
                    unsigned long next;
                    unsigned long inverse;
                    cursor += 8;
                    next = *(const unsigned long *)cursor;
                    inverse = ~next;
                    next -= loopOnes;
                    mask = next & inverse & signs;
                } while (!mask);
            }
        }
        scan = cursor;
    }
    while (*scan)
        scan++;
    return scan - start;
}
