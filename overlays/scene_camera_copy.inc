/* Both camera updates copy the two aligned vectors in the same order. */
/* DEBT(REG): Keep the quadword source in v0 for both vector loads. */
register u_long128 *src __asm__("$2") = (u_long128 *)s->eye;
/* DEBT(REG): Move each vector through a3 before setting camera arguments. */
register u_long128 _t __asm__("$7");
/* DEBT(ORDER): Form the eye address before loading the first vector. */
__asm__ volatile("" : "+r"(src));
_t = *src;
*(u_long128 *)eye = _t;
/* DEBT(ORDER): Finish storing the eye before preparing the reference. */
__asm__ volatile("");
rp = ref;
/* DEBT(ORDER): Keep the reference destination live across its load. */
__asm__ volatile("" : "+r"(rp));
src = (u_long128 *)s->ref;
/* DEBT(ORDER): Form the reference address before the second load. */
__asm__ volatile("" : "+r"(src));
_t = *src;
*(u_long128 *)rp = _t;
/* DEBT(ORDER): Finish both vector copies before camera calls. */
__asm__ volatile("");
