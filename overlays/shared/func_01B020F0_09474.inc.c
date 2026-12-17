/* One function shared by containers 09474, 09644: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void)
{
    Ovl09474Work_20f0 *s1 = SHARED_S1;
    P9Camera *s0;

    SHARED_S2(0);
    s0 = SHARED_S3(0);
    s0->useTransform = 1;
    func_002DD128(s0);
    func_002DD318(s0, s0, s1->fEC8);
    {
        u_long128 *dst = &s0->transform.q[3];
        u_long128 *src = &s1->vC60;
        /* DEBT(REG): Carry the camera translation through a3. */
        /* DEBT(ORDER): Materialize both vector addresses before the load. */
        MMI_COPY_LQ_A3(dst, src);
        MMI_COPY_SQ_A3(dst);
        /* DEBT(ORDER): Finish the matrix store before leaving the setup block. */
    }
}
