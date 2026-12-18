/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(Elem3900 *p)
{
    int flag;
    int i;

    D_01B032C0 = D_01B00A78;
    D_01B032C4 = 1;
    i = 0;
    if (D_01B032C0 > 0) {
        register int n __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        do {
            int id = D_01B00A7C[i];
            int a = D_01B007A0;
            p->f00 = id;
            func_001BB930(a, id, &flag, 0, 0, 0, 0, 0);
            p->f08 = 0x23;
            p->f04 = flag & 1;
            func_00108910(func_001B4E58(p->f00), 0x10, p->f10);
            func_01B03778(p->f20, p->f10);
            i++;
            p++;
            n = D_01B032C0;
        } while (i < n);
    }
    return 1;
}
