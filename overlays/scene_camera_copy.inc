/* Both camera updates copy the two aligned vectors in the same order. */
__asm__ volatile("lq $7, 0(%0)" : : "r"(s->eye) : "$7", "memory");
__asm__ volatile("sq $7, 0(%0)" : : "r"(eye) : "memory");
rp = ref;
__asm__ volatile("lq $7, 0(%0)" : : "r"(s->ref) : "$7", "memory");
__asm__ volatile("sq $7, 0(%0)" : : "r"(rp) : "memory");
