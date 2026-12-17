/* One function shared by containers 09474, 09644: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void)
{
    float sp00[4];
    float sp10[4];
    Ovl09474Work_31e8 *w = SHARED_S1;

    sp00[0] = 0.0f;
    sp00[1] = w->fEC8;
    sp10[0] = -20.0f;
    sp10[2] = -10.0f;
    sp10[3] = 1.0f;
    sp00[2] = 0.0f;
    sp00[3] = 0.0f;
    sp10[1] = 0.0f;
    SHARED_S2(sp00, w->fC80, sp10);
}
