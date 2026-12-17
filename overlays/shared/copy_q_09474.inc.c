/* One function shared by containers 09474, 09644: the includer defines SHARED_FN and declares the types and externs. */
static __inline__ void SHARED_FN(void *dst, void *src)
{
    /* DEBT(REG): Keep d in $3 to avoid an extra move. */
    register void *d __asm__("$3") = dst;
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(d) : "memory");
}
