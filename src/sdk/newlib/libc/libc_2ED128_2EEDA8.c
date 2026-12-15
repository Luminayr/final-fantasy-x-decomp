/* newlib memchr and memcmp */
#include "common.h"
#include "vu0.h"

void *func_002EEDA8(const void *src, int value, int size)
{
    const u8 *p = src;
    unsigned int n = (unsigned int)size;
    unsigned long ch = (u8)value;

    if (n >= 16 && !((u32)p & 15)) {
        const u_long128 *cursor = (const u_long128 *)p;
        register unsigned long pair __asm__("$10"), signBits __asm__("$3"), ones __asm__("$4"); /* DEBT(REG): pair in $10 holds the partially replicated search byte used to build the packed needle and signBits in $3 holds the repeated 0x80 mask selecting each byte's borrow bit and ones in $4 holds the repeated 0x01 lanes subtracted to detect zero bytes. */
        register unsigned long initial __asm__("$2"), shifted __asm__("$3"); /* DEBT(REG): initial in $2 holds the repeated 0x01 subtraction constant before it is moved into the packed-byte test and shifted in $3 holds the partially replicated search byte used to build the packed needle. */
        register u_long128 half __asm__("$8"), pattern __asm__("$9"), signs __asm__("$8"); /* DEBT(REG): half in $8 holds the partially replicated search byte used to build the packed needle and pattern in $9 holds the search byte repeated across all quadword lanes and signs in $8 holds the repeated 0x80 mask selecting each byte's borrow bit. */

        shifted = ch << 8;
        initial = 0x0101010101010101UL;
        __asm__ volatile("" : "+r"(shifted), "+r"(initial)); /* DEBT(ORDER): Keep shifted live here before the update of initial. */
        pair = shifted + ch;
        signBits = 0x8080808080808080UL;
        __asm__ volatile("pcpyh    %0, %2\n"
                         "pcpyld   %1, %0, %0"
                         : "=r"(half), "=r"(pattern)
                         : "r"(pair));
        ones = initial;
        __asm__ volatile("pcpyld %0, %1, %2" : "=r"(signs) : "r"(signBits), "r"(signBits));
        do {
            u_long128 x = *cursor;
            register u_long128 inverse __asm__("$3"), onePerByte __asm__("$10"); /* DEBT(REG): inverse in $3 holds the complemented input used to discard false byte matches and onePerByte in $10 holds the repeated 0x01 lanes subtracted to detect zero bytes. */
            unsigned long high, any __asm__("$2"); /* DEBT(REG): high in $3 holds the upper doubleword folded into the scalar mask and any in $2 holds the folded mask controlling the transition to the byte scan. */
            unsigned long low;

            /* After XOR, (x - 1) & ~x has its high bit set in each zero byte. */
            __asm__ volatile("pxor %0, %1, %2" : "=r"(x) : "r"(x), "r"(pattern));
            __asm__ volatile("pcpyld %0, %1, %2" : "=r"(onePerByte) : "r"(ones), "r"(ones));
            __asm__ volatile("pnor %0, $0, %1" : "=r"(inverse) : "r"(x));
            __asm__ volatile("psubb %0, %1, %2" : "=r"(x) : "r"(x), "r"(onePerByte));
            __asm__ volatile("pand %0, %1, %2" : "=r"(x) : "r"(x), "r"(inverse));
            __asm__ volatile("pand %0, %1, %2" : "=r"(x) : "r"(x), "r"(signs));
            __asm__ volatile("pcpyud %0, %1, %2" : "=r"(high) : "r"(x), "r"(pattern));
            __asm__("" : "=r"(low) : "0"(x)); /* DEBT(FAKE): Expose low from x without emitting a move. */
            any = low | high;
            if (any)
                break;
            n -= 16;
            cursor++;
        } while (n >= 16);
        p = (const u8 *)cursor;
    }
    while (n--) {
        if (*p == ch)
            goto found;
        p++;
    }
    return 0;
found:
    return (void *)p;
}

int func_002EEE88(const void *src1, const void *src2, int size)
{
    const u8 *a = src1;
    const u8 *b = src2;
    unsigned int n = (unsigned int)size;

    if (n >= 16 && !(((u32)a | (u32)b) & 15)) {
        int last;
        do {
            register u_long128 differing __asm__("$8"); /* DEBT(REG): differing in $8 holds the difference mask deciding whether scalar comparison must locate the first mismatch. */
            register unsigned long high __asm__("$10"), different __asm__("$9"); /* DEBT(REG): high in $10 holds the upper doubleword folded into the scalar mask and different in $9 holds the difference mask deciding whether scalar comparison must locate the first mismatch. */
            const u8 *next;
            unsigned long low;
            register u_long128 left __asm__("$3") = *(const u_long128 *)a; /* DEBT(REG): left in $3 holds one of the two quadwords compared by packed XOR. */
            register u_long128 right __asm__("$2") = *(const u_long128 *)b; /* DEBT(REG): right in $2 holds one of the two quadwords compared by packed XOR. */

            a += 16;
            last = n < 32;
            __asm__ volatile("pxor %0, %1, %2" : "=r"(differing) : "r"(right), "r"(left));
            next = b + 16;
            /* PCPYUD places the upper doubleword of differing in high. */
            __asm__ volatile("pcpyud %0, %1, %2" : "=r"(high) : "r"(differing), "r"(last));
            __asm__("" : "=r"(low) : "0"(differing)); /* DEBT(FAKE): Expose low from differing without emitting a move. */
            different = high | low;
            if (!different)
                b = next;
            __asm__ volatile("" : "+r"(b)); /* DEBT(ORDER): Materialize the conditional advance of the right-hand cursor before branching on a differing block. */
            if (different)
                goto mismatch;
            n -= 16;
            if (!last)
                continue;
            goto tail;
        mismatch:
            a -= 16;
            break;
        } while (1);
    }
tail:
    while (n--) {
        if (*a != *b)
            return *a - *b;
        a++;
        b++;
    }
    return 0;
}
