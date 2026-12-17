/* One function shared by containers 09198, 09214, 09327, 09466, 09651, 09750: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(int a)
{
    V6DebugState *hw = &D_2008250;
    void *end = SHARED_S1;
    Oef2Hdr *h;

    if (D_007649A0 == 0) {
        (&D_00703E20)->ovl = &SHARED_S2;
    } else if (hw->h40 & 0x10) {
        (&D_00703E20)->ovl = hw->wA8;
    } else {
        (&D_00703E20)->ovl = &SHARED_S2;
    }
    h = (&D_00703E20)->ovl;
    op_oef2_set2(h);
    func_002B4630(h, SHARED_S3);
    SHARED_S4(opu_init(1, op_oef2_a_get(h, 1, 0), h, end, 0x200, 0, a));
}
