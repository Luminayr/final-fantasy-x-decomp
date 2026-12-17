/* One function shared by containers 09436, 09493: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(P8PObj *ctx)
{
    sceVu0FMATRIX m;
    sceVu0FVECTOR v;
    void *s0;
    float s;

    s0 = SHARED_S1(-1, 0);
    func_001072F8(s0, 0, m);
    s = 1000.0f / func_00110AF0(s0);
    func_002DD998(m[0], m[0], s);
    func_002DD998(m[1], m[1], s);
    func_002DD998(m[2], m[2], s);
    v[0] = 0.0f;
    v[1] = 7.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    func_002DCE08(ctx->trans.f, m, v);
}
