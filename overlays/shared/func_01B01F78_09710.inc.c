/* One function shared by containers 09710, 09710: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float v0[4];

    func_01B03508(D_01B012C8, 6, m1);
    func_002DD0B0(v0, m1[1]);
    v0[1] = 0.0f;
    func_002DD998(v0, v0, 1.0f);
    func_01B03698(m0, v0);
    func_002DD0B0(m0[3], m1[3]);
    m0[3][1] = SHARED_S1;
    func_01B04860(m0, 20.0f);
    func_01B03608(m2, p->pose.scale[0]);
    func_002DCE38(m0, m0, m2);
    func_002DD0C0(&D_006A3930, m0);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B00808;
    return func_00267FA0(p, PARTICLE_STEP_CALLBACKS) == 0;
}
